#include "WebServer.h"
#include "Config.h"
#include "AudioDSP.h"
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <Update.h>
AsyncWebServer server(80); AsyncWebSocket ws("/ws");
static bool isAuthed(AsyncWebServerRequest *req){ if(req->hasHeader("Cookie")){ String c=req->header("Cookie"); if(c.indexOf("DLMS_AUTH=1")>=0) return true; } return false; }
void webServerInit(){
  server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
  server.on("/login", HTTP_POST, [](AsyncWebServerRequest *req){
    String u=req->hasParam("user",true)?req->getParam("user",true)->value():"";
    String p=req->hasParam("pass",true)?req->getParam("pass",true)->value():"";
    if(u==String(g_sys.adminUser) && p==String(g_sys.adminPass)){ auto *res=req->beginResponse(200,"application/json","{\"ok\":true}"); res->addHeader("Set-Cookie","DLMS_AUTH=1; Path=/"); req->send(res); } else req->send(401,"application/json","{\"ok\":false}");
  });
  server.on("/api/state", HTTP_GET, [](AsyncWebServerRequest *req){
    if(!isAuthed(req)){ req->send(401); return; }
    JsonDocument doc;
    doc["fw"]=FW_VERSION; doc["hw"]=HW_VERSION; doc["serial"]=g_sys.serial; doc["device"]=g_sys.deviceName;
    for(int i=0;i<2;i++){ doc["in"][i]["gain"]=g_preset.input[i].gainDb; doc["in"][i]["mute"]=g_preset.input[i].mute; doc["in"][i]["label"]=g_preset.input[i].label; }
    for(int i=0;i<4;i++){
      auto &o=doc["out"][i]; o["label"]=g_preset.output[i].label; o["gain"]=g_preset.output[i].gainDb; o["delay"]=g_preset.output[i].delayMs; o["thr"]=g_preset.output[i].limiterThreshold; o["mute"]=g_preset.output[i].mute; o["invert"]=g_preset.output[i].invert; o["clip"]=g_preset.output[i].clipCount;
      o["xover"]["hpfEn"]=g_preset.output[i].xover.hpfEn; o["xover"]["hpfFreq"]=g_preset.output[i].xover.hpfFreq; o["xover"]["hpfType"]=g_preset.output[i].xover.hpfType; o["xover"]["hpfSlope"]=g_preset.output[i].xover.hpfSlope;
      o["xover"]["lpfEn"]=g_preset.output[i].xover.lpfEn; o["xover"]["lpfFreq"]=g_preset.output[i].xover.lpfFreq; o["xover"]["lpfType"]=g_preset.output[i].xover.lpfType; o["xover"]["lpfSlope"]=g_preset.output[i].xover.lpfSlope;
      for(int b=0;b<NUM_EQ_BANDS;b++){ o["eq"][b]=g_preset.output[i].eq[b].gainDb; o["eqQ"][b]=g_preset.output[i].eq[b].q; }
      o["route"][0]=g_preset.routing[i][0]; o["route"][1]=g_preset.routing[i][1];
    }
    doc["name"]=g_preset.name; doc["preset"]=g_preset.activePreset; doc["master"]=g_preset.masterVolume;
    String s; serializeJson(doc,s); req->send(200,"application/json",s);
  });
  server.on("/api/backup", HTTP_GET, [](AsyncWebServerRequest *req){
    if(!isAuthed(req)){ req->send(401); return; }
    JsonDocument doc; doc["preset"]=g_preset.name; for(int i=0;i<4;i++){ doc["out"][i]["gain"]=g_preset.output[i].gainDb; doc["out"][i]["delay"]=g_preset.output[i].delayMs; }
    String s; serializeJson(doc,s); req->send(200,"application/json",s);
  });
  server.on("/api/preset/save", HTTP_POST, [](AsyncWebServerRequest *req){ int slot=req->hasParam("slot",true)?req->getParam("slot",true)->value().toInt():0; if(req->hasParam("name",true)){ String n=req->getParam("name",true)->value(); strncpy(g_preset.name,n.c_str(),23); } g_preset.activePreset=slot; presetSave(slot); req->send(200,"application/json","{\"ok\":true}"); });
  server.on("/api/preset/load", HTTP_POST, [](AsyncWebServerRequest *req){ int slot=req->hasParam("slot",true)?req->getParam("slot",true)->value().toInt():0; if(presetLoad(slot)){ g_preset.activePreset=slot; dsp.updateAllCoeffs(); } req->send(200,"application/json","{\"ok\":true}"); });
  server.on("/api/copy", HTTP_POST, [](AsyncWebServerRequest *req){ int src=req->hasParam("src",true)?req->getParam("src",true)->value().toInt():0; int dst=req->hasParam("dst",true)?req->getParam("dst",true)->value().toInt():1; presetCopyOutput(src,dst); dsp.updateAllCoeffs(); req->send(200,"application/json","{\"ok\":true}"); });
  server.on("/api/factory", HTTP_POST, [](AsyncWebServerRequest *req){ if(!isAuthed(req)){req->send(401); return;} factoryReset(); req->send(200,"application/json","{\"ok\":true}"); });
  server.on("/api/change-pass", HTTP_POST, [](AsyncWebServerRequest *req){ if(!isAuthed(req)){req->send(401); return;} if(req->hasParam("pass",true)){ String p=req->getParam("pass",true)->value(); strncpy(g_sys.adminPass,p.c_str(),31); sysSave(); } req->send(200,"application/json","{\"ok\":true}"); });
  server.on("/update", HTTP_POST, [](AsyncWebServerRequest *req){ req->send(200,"application/json","{\"ok\":true}"); ESP.restart(); }, [](AsyncWebServerRequest *req, String fn, size_t idx, uint8_t *data, size_t len, bool final){ if(!idx){ Update.begin(UPDATE_SIZE_UNKNOWN); } Update.write(data,len); if(final){ Update.end(true); } });
  ws.onEvent([](AsyncWebSocket *s, AsyncWebSocketClient *c, AwsEventType t, void *arg, uint8_t *data, size_t len){
    if(t!=WS_EVT_DATA) return; JsonDocument doc; if(deserializeJson(doc,data,len)) return; String type=doc["type"]|"";
    if(type=="param"){ int ch=doc["ch"]|0; String target=doc["target"]|""; float v=doc["value"]|0;
      if(target=="gain") g_preset.output[ch].gainDb=v;
      else if(target=="master") g_preset.masterVolume=v;
      else if(target=="delay"){ g_preset.output[ch].delayMs=v; g_preset.output[ch].delayMeters=v*0.343f; }
      else if(target=="thr") g_preset.output[ch].limiterThreshold=v;
      else if(target=="x_hpfEn") g_preset.output[ch].xover.hpfEn=(v>0.5);
      else if(target=="x_hpfFreq") g_preset.output[ch].xover.hpfFreq=v;
      else if(target=="x_hpfType") g_preset.output[ch].xover.hpfType=(int)v;
      else if(target=="x_hpfSlope") g_preset.output[ch].xover.hpfSlope=(int)v;
      else if(target=="x_lpfEn") g_preset.output[ch].xover.lpfEn=(v>0.5);
      else if(target=="x_lpfFreq") g_preset.output[ch].xover.lpfFreq=v;
      else if(target=="x_lpfType") g_preset.output[ch].xover.lpfType=(int)v;
      else if(target=="x_lpfSlope") g_preset.output[ch].xover.lpfSlope=(int)v;
      else if(target=="eq"){ int b=doc["band"]|0; g_preset.output[ch].eq[b].gainDb=v; }
      else if(target=="eqQ"){ int b=doc["band"]|0; g_preset.output[ch].eq[b].q=v; }
      else if(target=="route"){ int inp=doc["input"]|0; g_preset.routing[ch][inp]=v; }
      else if(target=="mute") g_preset.output[ch].mute=(v>0.5);
      else if(target=="invert") g_preset.output[ch].invert=(v>0.5);
      dsp.updateAllCoeffs();
    } else if(type=="clearClip"){ for(int i=0;i<4;i++) g_preset.output[i].clipCount=0; }
  });
  server.addHandler(&ws); server.begin();
}
void webSocketLoop(){
  static unsigned long last=0; if(millis()-last>80){ last=millis(); JsonDocument doc; for(int i=0;i<2;i++){ doc["vuIn"][i]=g_vuIn[i]; doc["vuInPeak"][i]=g_vuInPeak[i]; } for(int i=0;i<4;i++){ doc["vuOut"][i]=g_vuOut[i]; doc["vuOutPeak"][i]=g_vuOutPeak[i]; doc["clip"][i]=g_preset.output[i].clipCount; } String s; serializeJson(doc,s); ws.textAll(s); } ws.cleanupClients();
}
