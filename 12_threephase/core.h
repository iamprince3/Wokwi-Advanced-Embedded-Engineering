#pragma once
#include <cmath>

 constexpr int N=64; constexpr double kPi=3.141592653589793;
 struct Meter {double vr=0,ir=0,p=0,pf=0,thd=0;bool ok=false;};
 Meter measure(double a,double b,double h,double phi,int phase){
 Meter r;if(!std::isfinite(a)||!std::isfinite(b)||!std::isfinite(h)||!std::isfinite(phi)||a<=0||a>500||b<=0||b>100||h<0||h>1||phase<0||phase>2)return r;
 double vv=0,ii=0,vi=0,s1=0,c1=0,s5=0,c5=0;
 for(int k=0;k<N;k++){double t=2*kPi*k/N-2*kPi*phase/3;
 double v=a*(sin(t)+h*sin(5*t)),i=b*sin(t-phi);
 vv+=v*v;ii+=i*i;vi+=v*i;s1+=v*sin(t);c1+=v*cos(t);s5+=v*sin(5*t);c5+=v*cos(5*t);}
 r.vr=sqrt(vv/N);r.ir=sqrt(ii/N);r.p=vi/N;r.pf=r.p/(r.vr*r.ir);r.thd=hypot(s5,c5)/hypot(s1,c1);r.ok=true;return r;
 }
