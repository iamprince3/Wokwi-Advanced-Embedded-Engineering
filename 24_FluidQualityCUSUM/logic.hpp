#pragma once
#include <stdint.h>
struct Output {bool run,warn,alarm;double metric1,metric2;};

struct Fluid {
 double cum=0,ewma=0;bool alarm=false,init=false;
 Output step(int a,int b,bool fault,bool reset){
 double ppm=200.0*a/1023,baseline=10+40.0*b/1023;
 if(!init){ewma=ppm;init=true;}else ewma=.2*ppm+.8*ewma;
 cum+=ppm-baseline-2;if(cum<0)cum=0;if(cum>1000)cum=1000;
 if(cum>=100||fault)alarm=true;
 if(reset&&!fault&&ppm<=baseline+2){alarm=false;cum=0;}
 return {!alarm,cum>=40,alarm,ewma,cum};
 }
};