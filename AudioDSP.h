#pragma once
#include "Config.h"
#include <math.h>
struct Biquad{
  float b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
  void setPeaking(float f,float q,float g,float sr);
  void setLowShelf(float f,float q,float g,float sr);
  void setHighShelf(float f,float q,float g,float sr);
  void setLPF(float f,float q,float sr);
  void setHPF(float f,float q,float sr);
  inline float process(float x){ float y=b0*x+z1; z1=b1*x-a1*y+z2; z2=b2*x-a2*y; return y; }
  void reset(){z1=z2=0;}
};
class EQ15{ public: Biquad bands[NUM_EQ_BANDS]; void update(ChannelStrip &ch,float sr); float process(float x); };
class XoverFilter{
public: Biquad hpf[2], lpf[2]; int hpfStages=0,lpfStages=0;
  void update(ChannelStrip &ch,float sr);
  float process(float x);
};
class Limiter{ public: float env=0,ac=0,rc=0; float lookBuf[64]={0}; int lookIdx=0; void update(ChannelStrip &ch,float sr); float process(float x,ChannelStrip &ch); };
class Compressor{ public: float env=0; void update(ChannelStrip &ch,float sr); float process(float x,ChannelStrip &ch,float sr); float ac=0,rc=0; };
class DelayLine{ public: float buf[MAX_DELAY_SAMPLES]={0}; int wpos=0; float process(float x,int d); };
class DSPCore{
public: EQ15 eqIn[2], eqOut[4]; XoverFilter xover[4]; Limiter limOut[4]; Compressor compOut[4]; DelayLine delayOut[4];
  void init(); void updateAllCoeffs();
  void processBlock(float* inL,float* inR,float* o1,float* o2,float* o3,float* o4,int n);
  float calcResponse(ChannelStrip &ch,float freq,float sr);
};
extern DSPCore dsp;
