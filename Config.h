#pragma once
#include <Arduino.h>
#include <Preferences.h>
#define SAMPLE_RATE 48000
#define BLOCK_SIZE 128
#define MAX_DELAY_SAMPLES 960
#define NUM_EQ_BANDS 15
#define NUM_PRESETS 10
#define FW_VERSION "DLMS-PRO v2.0.0"
#define HW_VERSION "DLMS-HW Rev C"
const float EQ_FREQS[NUM_EQ_BANDS]={25,40,63,100,160,250,400,630,1000,1600,2500,4000,6300,10000,16000};
enum XoverType { XOVER_OFF=0, XOVER_BUTTERWORTH=1, XOVER_LINKWITZ=2, XOVER_BESSEL=3 };
struct EQBand{ float gainDb=0; float q=1.0f; int type=1; };
struct Xover{
  bool hpfEn=false; float hpfFreq=80; int hpfType=XOVER_LINKWITZ; int hpfSlope=24;
  bool lpfEn=false; float lpfFreq=12000; int lpfType=XOVER_LINKWITZ; int lpfSlope=24;
};
struct ChannelStrip{
  char label[16]="OUT";
  float gainDb=0;
  EQBand eq[NUM_EQ_BANDS];
  Xover xover;
  float limiterThreshold=-3.0f; float limiterAttack=5.0f; float limiterRelease=100.0f; float limiterRatio=10.0f; bool limiterLookahead=true;
  float compThreshold=-12; float compRatio=3; float compAttack=10; float compRelease=150; bool compEn=false;
  float gateThreshold=-60; bool gateEn=false;
  float delayMs=0; float delayMeters=0; int delaySamples=0;
  bool mute=false; bool invert=false; bool solo=false;
  uint32_t clipCount=0; float peakHold=0;
};
struct DLMSPreset{
  char name[24]="Preset 1";
  ChannelStrip input[2];
  ChannelStrip output[4];
  float routing[4][2]={{1,0},{0,1},{1,0},{0,1}};
  int activePreset=0;
  float masterVolume=0;
};
struct SystemConfig{
  char deviceName[32]="DLMS-ESP32S3-PRO";
  char wifiAPSSID[32]="DLMS-ESP32S3-PRO";
  char wifiAPPass[32]="dlms12345";
  char wifiSTA_SSID[32]=""; char wifiSTA_Pass[32]="";
  char adminUser[16]="admin"; char adminPass[32]="admin";
  bool wifiSTA=false; bool otaEnabled=true;
  char serial[16]="DLMS2026-0001";
};
extern DLMSPreset g_preset;
extern SystemConfig g_sys;
extern volatile float g_vuIn[2];
extern volatile float g_vuOut[4];
extern volatile float g_vuInPeak[2];
extern volatile float g_vuOutPeak[4];
void configInit();
bool presetSave(int slot);
bool presetLoad(int slot);
void presetCopyOutput(int src,int dst);
void sysSave(); void sysLoad(); void factoryReset();
