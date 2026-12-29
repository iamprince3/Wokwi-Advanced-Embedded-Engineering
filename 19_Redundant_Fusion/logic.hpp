#pragma once
#include <stdint.h>
#include <math.h>
struct Fusion {
  struct Frame{uint8_t source,seq;int16_t centi;uint16_t crc;};
  struct Slot{bool valid=false;uint8_t seq=0;int16_t centi=0;uint32_t ms=0;};
  Slot s[3]; uint32_t accepted=0,badCrc=0,stale=0,invalid=0;double estimate=0;uint8_t used=0;bool degraded=true;
  static uint16_t crc16(const Frame& f){
    uint16_t crc=0xffff;uint16_t raw=uint16_t(f.centi);
    uint8_t bytes[4]={f.source,f.seq,uint8_t(raw>>8),uint8_t(raw)};
    for(uint8_t b:bytes){crc^=uint16_t(b)<<8;for(int j=0;j<8;j++)crc=(crc&0x8000)?uint16_t((crc<<1)^0x1021):uint16_t(crc<<1);}
    return crc;
  }
  bool receive(Frame f,uint32_t t){
    if(f.source>=3||f.centi<-2000||f.centi>12000){++invalid;return false;}
    if(crc16(f)!=f.crc){++badCrc;return false;}
    Slot& h=s[f.source];uint8_t dist=uint8_t(f.seq-h.seq);
    // After timeout accept fresh sequence for sender restart; no real bus or security guarantee.
    if(h.valid&&uint32_t(t-h.ms)<=500&&(dist==0||dist>=128)){++stale;return false;}
    h.valid=true;h.seq=f.seq;h.centi=f.centi;h.ms=t;++accepted;return true;
  }
  void fuse(uint32_t t){
    double v[3];uint8_t n=0;for(auto &h:s)if(h.valid&&uint32_t(t-h.ms)<=500)v[n++]=h.centi*.01;
    for(uint8_t i=0;i<n;i++)for(uint8_t j=i+1;j<n;j++)if(v[j]<v[i]){double q=v[i];v[i]=v[j];v[j]=q;}
    used=0;degraded=true;
    if(n==3){estimate=v[1];used=3;degraded=(v[2]-v[0]>2.0);}
    else if(n==2 && v[1]-v[0]<=2){estimate=(v[1]+v[0])*.5;used=2;}
    else if(n==1){estimate=v[0];used=1;}
    else if(n==2){used=0;} // disagreement: keep last estimate but invalidate output
  }
};
