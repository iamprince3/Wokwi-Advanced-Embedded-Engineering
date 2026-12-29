#pragma once
#include "core.h"
inline bool near(double a,double b,double e){return fabs(a-b)<=e;}
template<class Check> void run(Check ck){

 Station s;ck(s.step(60,true,true,true)==0,"idle");
 ck(s.step(75,true,true,true)==1,"lead A");
 ck(s.step(50,true,true,true)==1,"hysteresis");
 ck(s.step(50,false,true,true)==2,"failover B");
 ck(s.step(80,false,false,true)==0&&s.alarm,"no pump");
 s.reset();ck(!s.alarm,"reset");
 ck(s.step(90,true,true,true)==2,"balance runtime");
 ck(s.step(30,true,true,true)==0,"level stop");
 ck(s.step(100,true,true,false)==0,"disabled");
 ck(s.step(-1,true,true,true)==0&&s.alarm,"invalid sensor");

}
