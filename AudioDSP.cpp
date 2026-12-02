#include "AudioDSP.h"
DSPCore dsp;
static float dbToLin(float db){ return powf(10.0f,db/20.0f); }
void Biquad::setPeaking(float f,float q,float g,float sr){ float A=powf(10.0f,g/40.0f); float w0=2*M_PI*f/sr; float al=sinf(w0)/(2*q); float cs=cosf(w0); float a0=1+al/A; b0=(1+al*A)/a0; b1=(-2*cs)/a0; b2=(1-al*A)/a0; a1=(-2*cs)/a0; a2=(1-al/A)/a0; }
void Biquad::setLowShelf(float f,float q,float g,float sr){ float A=powf(10.0f,g/40.0f); float w0=2*M_PI*f/sr; float al=sinf(w0)/(2*q); float cs=cosf(w0); float sA=sqrtf(A); float a0=(A+1)+(A-1)*cs+2*sA*al; b0=A*((A+1)-(A-1)*cs+2*sA*al)/a0; b1=2*A*((A-1)-(A+1)*cs)/a0; b2=A*((A+1)-(A-1)*cs-2*sA*al)/a0; a1=-2*((A-1)+(A+1)*cs)/a0; a2=((A+1)+(A-1)*cs-2*sA*al)/a0; }
void Biquad::setHighShelf(float f,float q,float g,float sr){ float A=powf(10.0f,g/40.0f); float w0=2*M_PI*f/sr; float al=sinf(w0)/(2*q); float cs=cosf(w0); float sA=sqrtf(A); float a0=(A+1)-(A-1)*cs+2*sA*al; b0=A*((A+1)+(A-1)*cs+2*sA*al)/a0; b1=-2*A*((A-1)+(A+1)*cs)/a0; b2=A*((A+1)-(A-1)*cs-2*sA*al)/a0; a1=2*((A-1)-(A+1)*cs)/a0; a2=((A+1)-(A-1)*cs-2*sA*al)/a0; }
void Biquad::setLPF(float f,float q,float sr){ float w0=2*M_PI*f/sr; float al=sinf(w0)/(2*q); float cs=cosf(w0); float a0=1+al; b0=((1-cs)/2)/a0; b1=(1-cs)/a0; b2=((1-cs)/2)/a0; a1=(-2*cs)/a0; a2=(1-al)/a0; }
void Biquad::setHPF(float f,float q,float sr){ float w0=2*M_PI*f/sr; float al=sinf(w0)/(2*q); float cs=cosf(w0); float a0=1+al; b0=((1+cs)/2)/a0; b1=-(1+cs)/a0; b2=((1+cs)/2)/a0; a1=(-2*cs)/a0; a2=(1-al)/a0; }
void EQ15::update(ChannelStrip &ch,float sr){ for(int i=0;i<NUM_EQ_BANDS;i++){ if(ch.eq[i].type==0) bands[i].setLowShelf(EQ_FREQS[i],ch.eq[i].q,ch.eq[i].gainDb,sr); else if(ch.eq[i].type==2) bands[i].setHighShelf(EQ_FREQS[i],ch.eq[i].q,ch.eq[i].gainDb,sr); else bands[i].setPeaking(EQ_FREQS[i],ch.eq[i].q,ch.eq[i].gainDb,sr); } }
float EQ15::process(float x){ for(int i=0;i<NUM_EQ_BANDS;i++) x=bands[i].process(x); return x; }
void XoverFilter::update(ChannelStrip &ch,float sr){
  hpfStages=0; lpfStages=0;
  if(ch.xover.hpfEn){
    float q=0.7071f; if(ch.xover.hpfType==XOVER_BESSEL) q=0.5773f; if(ch.xover.hpfType==XOVER_LINKWITZ && ch.xover.hpfSlope==12) q=0.5f;
    int st = (ch.xover.hpfSlope==24)?2:1; if(ch.xover.hpfType==XOVER_BUTTERWORTH && ch.xover.hpfSlope==18) st=2;
    hpfStages=st; for(int i=0;i<st;i++) hpf[i].setHPF(ch.xover.hpfFreq,q,sr);
  }
  if(ch.xover.lpfEn){
    float q=0.7071f; if(ch.xover.lpfType==XOVER_BESSEL) q=0.5773f; if(ch.xover.lpfType==XOVER_LINKWITZ && ch.xover.lpfSlope==12) q=0.5f;
    int st = (ch.xover.lpfSlope==24)?2:1; if(ch.xover.lpfType==XOVER_BUTTERWORTH && ch.xover.lpfSlope==18) st=2;
    lpfStages=st; for(int i=0;i<st;i++) lpf[i].setLPF(ch.xover.lpfFreq,q,sr);
  }
}
float XoverFilter::process(float x){ for(int i=0;i<hpfStages;i++) x=hpf[i].process(x); for(int i=0;i<lpfStages;i++) x=lpf[i].process(x); return x; }
void Limiter::update(ChannelStrip &ch,float sr){ ac=expf(-1.0f/(sr*ch.limiterAttack/1000.0f)); rc=expf(-1.0f/(sr*ch.limiterRelease/1000.0f)); }
float Limiter::process(float x,ChannelStrip &ch){
  // Lookahead 1ms: delay line 48 samples
  float delayed = lookBuf[lookIdx]; lookBuf[lookIdx]=x; lookIdx=(lookIdx+1)%48;
  float ax=fabsf(x); if(ax>env) env=ac*env+(1-ac)*ax; else env=rc*env+(1-rc)*ax;
  float th=dbToLin(ch.limiterThreshold); if(env<=th) return delayed;
  float over=20*log10f(env/th); float red=over*(1.0f-1.0f/ch.limiterRatio); return delayed*dbToLin(-red);
}
void Compressor::update(ChannelStrip &ch,float sr){ ac=expf(-1.0f/(sr*ch.compAttack/1000.0f)); rc=expf(-1.0f/(sr*ch.compRelease/1000.0f)); }
float Compressor::process(float x,ChannelStrip &ch,float sr){
  if(!ch.compEn) return x; float ax=fabsf(x); if(ax>env) env=ac*env+(1-ac)*ax; else env=rc*env+(1-rc)*ax;
  float th=dbToLin(ch.compThreshold); if(env<=th) return x; float over=20*log10f(env/th); float red=over*(1.0f-1.0f/ch.compRatio); return x*dbToLin(-red);
}
float DelayLine::process(float x,int d){ if(d<=0) return x; int r=wpos-d; if(r<0) r+=MAX_DELAY_SAMPLES; float y=buf[r]; buf[wpos]=x; wpos=(wpos+1)%MAX_DELAY_SAMPLES; return y; }
void DSPCore::init(){ updateAllCoeffs(); }
void DSPCore::updateAllCoeffs(){ for(int i=0;i<2;i++) eqIn[i].update(g_preset.input[i],SAMPLE_RATE); for(int i=0;i<4;i++){ eqOut[i].update(g_preset.output[i],SAMPLE_RATE); xover[i].update(g_preset.output[i],SAMPLE_RATE); limOut[i].update(g_preset.output[i],SAMPLE_RATE); compOut[i].update(g_preset.output[i],SAMPLE_RATE); } }
void DSPCore::processBlock(float* inL,float* inR,float* o1,float* o2,float* o3,float* o4,int n){
  float* ins[2]={inL,inR}; float* outs[4]={o1,o2,o3,o4};
  for(int s=0;s<n;s++){
    float inP[2];
    for(int i=0;i<2;i++){ float v=ins[i][s]*dbToLin(g_preset.input[i].gainDb); if(g_preset.input[i].mute) v=0; if(g_preset.input[i].gateEn && fabsf(v)<dbToLin(g_preset.input[i].gateThreshold)) v=0; v=eqIn[i].process(v); inP[i]=v; if(s==0){ g_vuIn[i]=fabsf(v); if(v>g_vuInPeak[i]) g_vuInPeak[i]=v; } }
    for(int o=0;o<4;o++){
      ChannelStrip &ch=g_preset.output[o];
      float v=inP[0]*g_preset.routing[o][0]+inP[1]*g_preset.routing[o][1];
      v=eqOut[o].process(v);
      v=xover[o].process(v);
      v=compOut[o].process(v,ch,SAMPLE_RATE);
      int ds=(int)(ch.delayMs*SAMPLE_RATE/1000.0f); v=delayOut[o].process(v,ds);
      v=limOut[o].process(v,ch);
      v*=dbToLin(ch.gainDb+ g_preset.masterVolume); if(ch.mute) v=0; if(ch.solo){ /* solo handled in UI */ } if(ch.invert) v=-v;
      if(fabsf(v)>=0.999f) ch.clipCount++;
      v=constrain(v,-0.999f,0.999f); outs[o][s]=v; if(s==0){ g_vuOut[o]=fabsf(v); if(v>g_vuOutPeak[o]) g_vuOutPeak[o]=v; }
    }
  }
}
float DSPCore::calcResponse(ChannelStrip &ch,float freq,float sr){ return 0; }
