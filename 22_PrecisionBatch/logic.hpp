#pragma once
#include <stdint.h>
struct Output {bool run,warn,alarm;double metric1,metric2;};

struct Batch {
 double mass=0,target=600;bool alarm=false,done=false;
 Output step(int a,int b,bool fault,bool reset){
 if(reset){mass=0;alarm=false;done=false;target=100+900.0*a/1023;}
 if(fault)alarm=true;
 double rate=10+90.0*b/1023, rem=target-mass;
 bool fast=rem>35&&!alarm&&!done, slow=rem>1&&!fast&&!alarm&&!done;
 if(fast||slow){double add=0.1*rate*(fast?1:0.2);if(add>rem)add=rem;mass+=add;}
 if(target-mass<=1)done=true;
 return {fast,slow,alarm,mass,target-mass};
 }
};