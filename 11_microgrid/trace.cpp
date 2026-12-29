#ifndef ARDUINO
#include "core.h"
#include <cstdio>
int main(){Grid g;int p[]={50,50,15,0,100,100,-1,100};int q[]={30,30,20,0,0,0,0,0};for(int t=0;t<8;t++){int m=g.step(p[t],q[t],t<2?50:20,true);printf("%d,%d,%d,%d,%d\n",t,p[t],q[t],m,g.fault);}}
#endif
