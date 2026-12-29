#ifndef ARDUINO
#include "core.h"
#include <cstdio>
int main(){Soil q;for(int t=0;t<5;t++){double moisture=30+(t<2?4*(t+1):8+(t-1));q.step(5,1,moisture,true);printf("%d,%.9f,%.9f,%.9f,%d\n",t,q.storage,q.unexplained,q.total_in-q.total_out,q.alarm);}}
#endif
