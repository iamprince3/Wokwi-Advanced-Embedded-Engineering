#pragma once
#include <cmath>

struct Grid { int soc=50, mask=0, ticks=0, pending=0; bool fault=false;
 int step(int pv,int grid,int soc_in,bool valid){
 if(fault)return 0;
 if(!valid||pv<0||pv>100||grid<0||grid>100||soc_in<0||soc_in>100){fault=true;mask=0;ticks=0;pending=0;return 0;}
 soc=soc_in; int battery=soc>=30?20:0; int budget=pv+grid+battery;
 int next=0;const int cost[4]={30,25,20,15};
 for(int k=0;k<4;k++){if(budget>=cost[k]){next|=1<<k;budget-=cost[k];}else break;}
 // Drop immediately; require two consecutive surplus ticks before restoring.
 if((next&mask)!=mask){mask&=next;ticks=0;pending=mask;}
 else if(next!=mask){if(pending!=next){pending=next;ticks=0;}if(++ticks>=2){mask=next;ticks=0;}}
 else {ticks=0;pending=mask;}
 return mask;
 }
 void reset(){fault=false;mask=0;ticks=0;pending=0;}
};
