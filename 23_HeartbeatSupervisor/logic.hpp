#pragma once
#include <stdint.h>
struct Output {bool run,warn,alarm;double metric1,metric2;};

struct Heartbeat {
 uint32_t now=0,last=0,next=0;bool seen=false,alarm=false;
 Output step(int a,int b,bool fault,bool reset){
 now+=100;uint32_t period=100+500UL*a/1023, lease=700+500UL*b/1023;
 bool got=!fault&&uint32_t(now-next)<0x80000000UL;
 if(got){last=now;next=now+period;seen=true;}
 uint32_t age=now-last;
 if((seen&&age>lease)||(!seen&&now>lease))alarm=true;
 if(reset&&seen&&age<=period&&!fault)alarm=false;
 return {seen&&!alarm&&age<=lease,seen&&age>lease/2,alarm,double(age),double(lease)};
 }
};