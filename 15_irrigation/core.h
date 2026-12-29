#pragma once
#include <cmath>

 struct Soil{double storage=30,total_in=0,total_out=0,unexplained=0;int bad=0;bool alarm=false;int command=0;
 bool step(double flow,double evap,double moisture,bool valid){
 if(!valid||!std::isfinite(flow)||!std::isfinite(evap)||!std::isfinite(moisture)||flow<0||flow>10||evap<0||evap>2||moisture<0||moisture>100){alarm=true;command=0;return false;}
 double delta=flow-evap;double prediction=storage+delta;
 double drainage=prediction>100?prediction-100:0;double dry=prediction<0?-prediction:0;
 prediction+=dry-drainage;double residual=prediction-moisture;
 total_in+=flow+dry;total_out+=evap+drainage;unexplained+=residual;storage=moisture;
 if(residual>2){if(++bad>=3)alarm=true;}else bad=0;
 if(alarm)command=0;else if(moisture<25)command=1;else if(moisture>40)command=0;
 return true;
 }
 void reset(){alarm=false;bad=0;command=0;}
 };
