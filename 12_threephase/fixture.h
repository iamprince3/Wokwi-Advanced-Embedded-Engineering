#pragma once
#include "core.h"
inline bool near(double a,double b,double e){return fabs(a-b)<=e;}
template<class Check> void run(Check ck){

 for(int ph=0;ph<3;ph++){auto r=measure(325,14,0.2,0,ph);
 ck(r.ok,"quality valid");ck(near(r.vr,325*sqrt(.52),.001),"voltage RMS");
 ck(near(r.ir,14/sqrt(2.),.001),"current RMS");
 ck(near(r.p,2275,.001),"real power");ck(near(r.thd,.2,.001),"fifth harmonic ratio");
 ck(near(r.pf,1/sqrt(1.04),.001),"true power factor");}
 ck(near(measure(325,14,0,kPi/3,0).pf,.5,.001),"phase offset");
 ck(!measure(0,14,0,0,0).ok,"zero amplitude");
 ck(!measure(NAN,14,0,0,0).ok,"invalid value");

}
