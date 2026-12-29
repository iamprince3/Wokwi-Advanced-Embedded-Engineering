#pragma once
#include <math.h>
// Synthetic single-peak PV model, not an actual converter or panel design.
struct MPPT {
  double voltage=9,power=0,chargeWh=0,lastG=-1,lastT=25,stepV=.35;int direction=1;bool fault=false;
  static double voc(double g,double t){return 22.0-0.075*(t-25)+0.5*log(fmax(.1,g));}
  static double current(double v,double g,double t){double x=fmin(1.0,fmax(0.0,v/voc(g,t)));return 5*g*(1-pow(x,7));}
  static double watts(double v,double g,double t){return v*current(v,g,t);}
  static double optimum(double g,double t){return voc(g,t)*pow(1.0/8.0,1.0/7.0);}
  void tick(double g,double t,bool disabled=false){
    if(disabled||!isfinite(g)||!isfinite(t)||g<.1||g>1.2||t<0||t>65){fault=true;power=0;return;}
    if(fault){power=0;return;}
    double maxV=fmin(20.0,voc(g,t)*.98);
    if(lastG<0||fabs(lastG-g)>.12||fabs(lastT-t)>4)stepV=.6;
    voltage=fmin(maxV,fmax(1.0,voltage));double base=watts(voltage,g,t);
    double probe=fmin(maxV,fmax(1.0,voltage+direction*stepV));
    double pp=watts(probe,g,t);
    if(pp>base){voltage=probe;power=pp;stepV=fmin(.6,stepV*1.06);}
    else{direction=-direction;stepV=fmax(.025,stepV*.55);power=base;}
    chargeWh+=power/3600.0;lastG=g;lastT=t;
  }
  void recover(){fault=false;lastG=-1;stepV=.35;direction=1;}
};
