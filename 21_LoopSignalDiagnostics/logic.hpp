#pragma once
#include <stdint.h>
struct Output {bool run,warn,alarm;double metric1,metric2;};

struct Loop {
 int bad=0,good=0; bool alarm=false; double filtered=0;
 Output step(int a,int /* spare */,bool fault,bool reset){
 double ma=24.0*a/1023.0; if(fault) ma=0; 
 filtered=0.25*ma+0.75*filtered;
 bool hard=ma<3.6||ma>21.0, warn=ma<3.8||ma>20.5;
 if(hard){bad=bad<3?bad+1:3;good=0;}else{bad=0;good=good<3?good+1:3;}
 if(bad==3){alarm=true;}
 if(reset&&good==3){alarm=false;}
 double span=100*(ma-4)/16;if(span<0)span=0;if(span>100)span=100;
 return {!alarm&&!hard,warn,alarm,ma,span};
 }
};