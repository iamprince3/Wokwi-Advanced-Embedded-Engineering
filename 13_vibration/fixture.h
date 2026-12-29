#pragma once
#include "core.h"
inline bool near(double a,double b,double e){return fabs(a-b)<=e;}
template<class Check> void run(Check ck){

 double a[N],b[N];for(int i=0;i<N;i++){a[i]=sin(2*kPi*5*i/N);b[i]=cos(2*kPi*9*i/N);}
 auto x=feat(a),y=feat(b);
 ck(x.valid&&y.valid,"valid channels");ck(x.bin==5&&y.bin==9,"FFT bins");
 ck(near(x.rms,sqrt(.5),.0001)&&near(y.rms,sqrt(.5),.0001),"RMS");
 ck(near(x.peak,1.,.0001),"FFT amplitude");
 Watch w;w.step(x,y);ck(!w.alarm,"normal");
 for(int i=0;i<N;i++)b[i]*=4;
 y=feat(b);w.step(x,y);w.step(x,y);ck(!w.alarm,"persistence");
 w.step(x,y);ck(w.alarm,"anomaly");
 w.reset();b[0]=NAN;w.step(x,feat(b));ck(w.alarm,"sensor invalid");

}
