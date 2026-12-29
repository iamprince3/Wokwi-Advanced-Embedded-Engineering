#pragma once
#include <stdint.h>
// Toy intersection only. Phases in discrete virtual seconds, not timing guidance for real roads.
struct Traffic {
  enum Phase:uint8_t { NS,NS_Y,ALL_A,EW,EW_Y,ALL_B,PED,ALL_P };
  Phase state=ALL_A, resume=EW;uint8_t age=0,nsQ=0,ewQ=0;bool request=false;
  uint16_t servedNS=0,servedEW=0,pedServed=0;
  void arrivals(bool n,bool e,bool p){if(n&&nsQ<30)++nsQ;if(e&&ewQ<30)++ewQ;if(p)request=true;}
  void change(Phase p){state=p;age=0;}
  void tick(){
    ++age;
    switch(state){
    case NS: if(nsQ){--nsQ;++servedNS;} if(age>=8||(age>=3&&(request||ewQ>nsQ+2)))change(NS_Y);break;
    case NS_Y: if(age>=2)change(ALL_A);break;
    case ALL_A: if(age>=1){if(request){request=false;++pedServed;resume=EW;change(PED);}else change(EW);}break;
    case EW: if(ewQ){--ewQ;++servedEW;} if(age>=8||(age>=3&&(request||nsQ>ewQ+2)))change(EW_Y);break;
    case EW_Y:if(age>=2)change(ALL_B);break;
    case ALL_B:if(age>=1){if(request){request=false;++pedServed;resume=NS;change(PED);}else change(NS);}break;
    case PED:if(age>=4)change(ALL_P);break;
    case ALL_P:if(age>=1)change(resume);break;
    }
  }
  bool ng()const{return state==NS;} bool eg()const{return state==EW;}
  bool ny()const{return state==NS_Y;}bool ey()const{return state==EW_Y;}
  bool pedestrian()const{return state==PED;}
  bool nr()const{return !ng()&&!ny();}bool er()const{return !eg()&&!ey();}
};
