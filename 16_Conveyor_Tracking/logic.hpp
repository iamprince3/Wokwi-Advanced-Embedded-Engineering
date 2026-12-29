#pragma once
#include <stdint.h>
struct Conveyor {
  struct Item { uint32_t id, due; bool reject; };
  static const uint8_t capacity=12;
  Item queue[capacity]; uint8_t head=0, count=0;
  uint32_t pos=0, nextId=1, accepted=0, good=0, reject=0, dropped=0, aborted=0, invalid=0;
  uint32_t lastMotion=0, gateUntil=0; uint8_t phase=0;
  bool fault=false, gate=false;
  // 4 Gray-code encoder states; forward and reverse accepted.
  void encoder(uint8_t q,uint32_t t) {
    const int8_t delta[16]={0,1,-1,0,-1,0,0,1,1,0,0,-1,0,-1,1,0};
    q &=3; int8_t d=delta[4*phase+q];
    if((phase^q)==3){++invalid;fault=true;}
    phase=q;
    if(d==1){++pos;lastMotion=t;}
    if(d==-1){fault=true; ++invalid;} // reversal invalid for this one-way virtual line
  }
  bool enqueue(uint16_t optical,uint16_t size) {
    if(fault||count==capacity){++dropped;return false;}
    bool bad=optical<450||optical>850||size<400||size>700;
    queue[(head+count)%capacity]={nextId++,pos+40,bad};++count;++accepted;return true;
  }
  void tick(uint32_t t,bool command) {
    if(command && count && uint32_t(t-lastMotion)>1200)fault=true;
    if(fault){gate=false;return;}
    while(count && int32_t(pos-queue[head].due)>=0){
      if(queue[head].reject){++reject;gateUntil=t+250;gate=true;}else ++good;
      head=(head+1)%capacity;--count;
    }
    if(gate&&int32_t(t-gateUntil)>=0)gate=false;
  }
  void recover(uint32_t t){aborted+=count;count=0;head=0;fault=false;gate=false;lastMotion=t;}
};
