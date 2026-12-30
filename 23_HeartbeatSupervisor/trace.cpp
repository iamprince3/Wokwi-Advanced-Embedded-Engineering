#include "logic.hpp"
#include <iostream>
int main(){Heartbeat m;std::cout<<"tick,adc_a,adc_b,fault,reset,metric1,metric2,run,warn,alarm\n";for(int k=0;k<500;k++){int a=k<100?510:(k<200?950:510),b=700;bool f=k>=230&&k<300,r=k==0||k==350;auto y=m.step(a,b,f,r);std::cout<<k<<","<<a<<","<<b<<","<<f<<","<<r<<","<<y.metric1<<","<<y.metric2<<","<<y.run<<","<<y.warn<<","<<y.alarm<<"\n";}}