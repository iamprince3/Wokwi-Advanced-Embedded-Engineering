#include "Arduino.h"
#include <cassert>
void setup();void loop();
int main(){setup();assert(mode[10]==OUTPUT&&mode[11]==OUTPUT&&mode[12]==OUTPUT);assert(mode[15]==INPUT_PULLUP&&mode[16]==INPUT_PULLUP);
for(int k=0;k<500;k++){simtime=(k+1)*100;adc[0]=k<100?510:k<200?950:510;adc[1]=700;digin[0]=(k>=230&&k<300)?0:1;digin[1]=(k==0||k==350)?0:1;loop();assert(dout[10]==0||dout[10]==1);assert(dout[11]==0||dout[11]==1);assert(dout[12]==0||dout[12]==1);}std::cout<<"FIXTURE PASS: 500 loop iterations, 1505 GPIO/setup assertions\n";}
