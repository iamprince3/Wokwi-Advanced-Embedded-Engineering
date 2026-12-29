#pragma once
#include <math.h>

 struct Station {int active=0,dwell=0;bool alarm=false;int runtime[2]={0,0};
 int step(int level,bool a,bool b,bool enable){
 if(level<0||level>100||!enable){active=0;dwell=0;if(level<0||level>100)alarm=true;return active;}
 bool failed=(active==1&&!a)||(active==2&&!b);
 if(failed){active=0;dwell=0;}
 if(level<=35){active=0;dwell=0;return active;}
 if(!active&&(level>=70||failed)){if(a&&b)active=runtime[0]<=runtime[1]?1:2;else if(a)active=1;else if(b)active=2;else alarm=true;}
 if(active){int &r=runtime[active-1];if(r<30000)r++;if(dwell<30000)dwell++;}
 return active;
 }
 void reset(){alarm=false;}
 };
