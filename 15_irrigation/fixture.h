#pragma once
#include "core.h"
inline bool near(double a,double b,double e){return fabs(a-b)<=e;}
template<class Check> void run(Check ck){

 Soil s;ck(s.step(0,1,29,true),"normal valid");ck(near(s.unexplained,0.,1e-9),"normal mass balance");
 ck(s.step(0,1,20,true)&&s.command==1,"dry command");
 ck(s.step(5,1,24,true)&&s.command==1,"hysteresis");
 ck(s.step(5,1,28,true),"normal rise");ck(!s.alarm,"no false alarm");
 // Separate known leak: 3 liters missing on consecutive one-minute fixtures.
 Soil q;for(int k=0;k<3;k++)q.step(5,1,31+k,true);
 ck(q.alarm&&q.command==0,"persistent deficit");
 ck(near(q.unexplained,9.,1e-9),"leak residual 9 L");
 ck(near(30+q.total_in-q.total_out-q.unexplained,q.storage,1e-9),"mass accounting");
 q.reset();ck(!q.alarm&&!q.command,"reset");ck(!q.step(NAN,0,20,true)&&q.alarm,"invalid sensor");

}
