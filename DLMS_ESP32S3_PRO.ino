#include <Arduino.h>
#include <LittleFS.h>
#include <WiFi.h>
#include <esp_task_wdt.h>
#include "Config.h"
#include "AudioDSP.h"
#include "WebServer.h"
#include "DisplayUI.h"
#include "driver/i2s_std.h"
DLMSPreset g_preset;
SystemConfig g_sys;
volatile float g_vuIn[2]={0,0}; volatile float g_vuOut[4]={0,0,0,0};
volatile float g_vuInPeak[2]={0,0}; volatile float g_vuOutPeak[4]={0,0,0,0};
i2s_chan_handle_t tx0=NULL, rx0=NULL, tx1=NULL;
void i2sInit(){
  i2s_chan_config_t c0=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0,I2S_ROLE_MASTER); c0.auto_clear=true; i2s_new_channel(&c0,&tx0,&rx0);
  i2s_std_config_t s0={.clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(SAMPLE_RATE),.slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,I2S_SLOT_MODE_STEREO),.gpio_cfg={.mclk=GPIO_NUM_4,.bclk=GPIO_NUM_5,.ws=GPIO_NUM_6,.dout=GPIO_NUM_8,.din=GPIO_NUM_7,.invert_flags={.mclk_inv=false,.bclk_inv=false,.ws_inv=false}}};
  s0.clk_cfg.mclk_multiple=I2S_MCLK_MULTIPLE_256; i2s_channel_init_std_mode(tx0,&s0); i2s_channel_init_std_mode(rx0,&s0); i2s_channel_enable(tx0); i2s_channel_enable(rx0);
  i2s_chan_config_t c1=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_1,I2S_ROLE_MASTER); i2s_new_channel(&c1,&tx1,NULL);
  i2s_std_config_t s1={.clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(SAMPLE_RATE),.slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,I2S_SLOT_MODE_STEREO),.gpio_cfg={.mclk=GPIO_NUM_4,.bclk=GPIO_NUM_9,.ws=GPIO_NUM_10,.dout=GPIO_NUM_11,.din=I2S_GPIO_UNUSED,.invert_flags={.mclk_inv=false,.bclk_inv=false,.ws_inv=false}}};
  s1.clk_cfg.mclk_multiple=I2S_MCLK_MULTIPLE_256; i2s_channel_init_std_mode(tx1,&s1); i2s_channel_enable(tx1);
}
void audioTask(void* pv){
  int32_t rxBuf[BLOCK_SIZE*2]; int32_t tx0b[BLOCK_SIZE*2]; int32_t tx1b[BLOCK_SIZE*2]; float inL[BLOCK_SIZE],inR[BLOCK_SIZE]; float o1[BLOCK_SIZE],o2[BLOCK_SIZE],o3[BLOCK_SIZE],o4[BLOCK_SIZE]; size_t br,bw;
  esp_task_wdt_add(NULL);
  while(true){ esp_task_wdt_reset(); i2s_channel_read(rx0,rxBuf,sizeof(rxBuf),&br,portMAX_DELAY); int n=br/8; for(int i=0;i<n;i++){ inL[i]=(float)rxBuf[i*2]/2147483647.0f; inR[i]=(float)rxBuf[i*2+1]/2147483647.0f; } dsp.processBlock(inL,inR,o1,o2,o3,o4,n); for(int i=0;i<n;i++){ tx0b[i*2]=(int32_t)(o1[i]*2147483647.0f); tx0b[i*2+1]=(int32_t)(o2[i]*2147483647.0f); tx1b[i*2]=(int32_t)(o3[i]*2147483647.0f); tx1b[i*2+1]=(int32_t)(o4[i]*2147483647.0f); } i2s_channel_write(tx0,tx0b,n*8,&bw,portMAX_DELAY); i2s_channel_write(tx1,tx1b,n*8,&bw,portMAX_DELAY); }
}
void setup(){
  Serial.begin(115200); esp_task_wdt_init(5,true); LittleFS.begin(true); configInit(); presetLoad(0); dsp.init(); i2sInit(); displayInit(); webServerInit();
  WiFi.mode(WIFI_AP); WiFi.softAP(g_sys.wifiAPSSID,g_sys.wifiAPPass); if(g_sys.wifiSTA && strlen(g_sys.wifiSTA_SSID)>0){ WiFi.mode(WIFI_AP_STA); WiFi.begin(g_sys.wifiSTA_SSID,g_sys.wifiSTA_Pass); }
  Serial.println("DLMS PRO READY AP 192.168.4.1");
  xTaskCreatePinnedToCore(audioTask,"Audio",8192,NULL,6,NULL,1);
  xTaskCreatePinnedToCore(displayTask,"Display",8192,NULL,1,NULL,0);
}
void loop(){ encoderPoll(); webSocketLoop(); vTaskDelay(10/portTICK_PERIOD_MS); }
