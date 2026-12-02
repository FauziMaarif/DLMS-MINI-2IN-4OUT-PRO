#include "Config.h"
#include "AudioDSP.h"
Preferences prefs;
void configInit(){ prefs.begin("dlms",false); sysLoad(); }
bool presetSave(int slot){ char k[16]; snprintf(k,16,"preset%d",slot); prefs.putBytes(k,&g_preset,sizeof(DLMSPreset)); return true; }
bool presetLoad(int slot){ char k[16]; snprintf(k,16,"preset%d",slot); if(prefs.getBytesLength(k)!=sizeof(DLMSPreset)) return false; prefs.getBytes(k,&g_preset,sizeof(DLMSPreset)); return true; }
void presetCopyOutput(int src,int dst){ char tmp[16]; strncpy(tmp,g_preset.output[dst].label,16); g_preset.output[dst]=g_preset.output[src]; strncpy(g_preset.output[dst].label,tmp,16); }
void sysSave(){ prefs.putBytes("sys",&g_sys,sizeof(SystemConfig)); }
void sysLoad(){ if(prefs.getBytesLength("sys")!=sizeof(SystemConfig)){ sysSave(); return; } prefs.getBytes("sys",&g_sys,sizeof(SystemConfig)); }
void factoryReset(){ prefs.clear(); sysLoad(); g_preset=DLMSPreset(); presetSave(0); }
