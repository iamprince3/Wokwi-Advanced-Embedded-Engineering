#pragma once
#include <math.h>
struct Thermal {
  double T[3]={25,25,25}, u[3]={0,0,0}, target[3]={39,42,40};
  double energy=0; bool fault=false;
  // Synthetic discrete thermal model, dt=1 virtual s, C=100 J/K. Independent heater power 80 W.
  static void step(double x[3],const double p[3],double ambient){
    double n[3];for(int i=0;i<3;i++){double cross=0; for(int j=0;j<3;j++)if(j!=i)cross+=0.4*(x[j]-x[i]);
    n[i]=x[i]+(80*p[i]-1.6*(x[i]-ambient)+cross)/100.0;} for(int i=0;i<3;i++)x[i]=n[i];
  }
  void tick(double ambient,bool bad){
    if(bad||!isfinite(ambient)||ambient<5||ambient>40)fault=true;
    for(int i=0;i<3;i++)if(!isfinite(T[i])||T[i]>55)fault=true;
    if(fault){for(int i=0;i<3;i++)u[i]=0;return;}
    double best=1e30,bestp[3]={0,0,0};
    // Finite-set, 15-step constant-input prediction with shared 120W budget.
    for(int a=0;a<=2;a++)for(int b=0;b<=2;b++)for(int c=0;c<=2;c++){
      if(a+b+c>3)continue;
      double p[3]={a*.5,b*.5,c*.5};double v[3]={T[0],T[1],T[2]};
      double score=0;for(int k=0;k<15;k++){step(v,p,ambient);for(int i=0;i<3;i++){double e=v[i]-target[i];score+=e*e+200*fmax(0,v[i]-48)*fmax(0,v[i]-48);}}
      for(int i=0;i<3;i++){score+=4*p[i]+5*fabs(p[i]-u[i]);}
      if(score<best){best=score;for(int i=0;i<3;i++)bestp[i]=p[i];}
    }
    for(int i=0;i<3;i++)u[i]=bestp[i];
    step(T,u,ambient);energy+=80*(u[0]+u[1]+u[2]);
  }
  bool recover(bool clear){if(!clear)return false;for(int i=0;i<3;i++)if(!isfinite(T[i])||T[i]>50)return false;fault=false;return true;}
};
