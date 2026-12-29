#ifndef ARDUINO
#include "core.h"
#include <cstdio>
int main(){for(int k=0;k<3;k++)for(int n=0;n<5;n++){auto r=measure(325,14,.05*n,0,k);printf("%d,%d,%.9f,%.9f,%.9f,%.9f\n",k,n,r.vr,r.ir,r.p,r.thd);}}
#endif
