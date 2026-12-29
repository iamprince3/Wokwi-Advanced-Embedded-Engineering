#pragma once
#include "core.h"
inline bool near(double a,double b,double e){return fabs(a-b)<=e;}
template<class Check> void run(Check ck){

 Grid g;
 ck(g.step(50,30,50,true)==0,"restore debounce");
 ck(g.step(50,30,50,true)==15,"all four served");
 ck(g.step(15,20,20,true)==1,"drop low priority");
 ck(g.step(0,0,20,true)==0,"no capacity");
 ck(g.step(100,0,20,true)==0,"recovery delay");
 ck(g.step(100,0,20,true)==15,"recovery");
 ck(g.step(-1,0,20,true)==0&&g.fault,"invalid input");
 ck(g.step(100,0,50,true)==0,"latched invalid fault");
 g.reset();ck(!g.fault,"explicit diagnostic reset");
 Grid transition;transition.step(50,0,20,true);ck(transition.step(100,0,20,true)==0,"changed surplus resets debounce");
 for(int pv=0;pv<=100;pv+=10)for(int grid=0;grid<=100;grid+=10){
 Grid q;q.step(pv,grid,40,true);int m=q.step(pv,grid,40,true),used=0;
 for(int i=0;i<4;i++)if(m&(1<<i))used+=30-i*5;
 ck(used<=pv+grid+20,"bounded served power");}

}
