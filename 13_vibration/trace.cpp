#ifndef ARDUINO
#include "core.h"
#include <cstdio>
int main(){Watch w;double a[N],b[N];for(int t=0;t<8;t++){for(int n=0;n<N;n++){a[n]=sin(2*kPi*5*n/N);b[n]=(t<4?1:4)*cos(2*kPi*9*n/N);}auto x=feat(a),y=feat(b);w.step(x,y);printf("%d,%d,%d,%.9f,%.9f,%d\n",t,x.bin,y.bin,x.rms,y.rms,w.alarm);}}
#endif
