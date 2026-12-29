#ifndef ARDUINO
#include "core.h"
#include <cstdio>
int main(){Station s;int level[]={60,75,50,50,80,30};for(int t=0;t<6;t++){int a=t<3,b=t<4;int m=s.step(level[t],a,b,true);printf("%d,%d,%d,%d,%d,%d\n",t,level[t],a,b,m,s.alarm);}}
#endif
