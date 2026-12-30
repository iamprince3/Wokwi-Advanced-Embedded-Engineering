#include "logic.hpp"
#include <iostream>
#include <cstdlib>
long N=0;void c(bool x,const char*s){++N;if(!x){std::cerr<<"FAIL "<<s<<" check "<<N<<"\n";std::exit(2);}}
int main(){

Telemetry m;for(int i=0;i<200;i++){m.step(1023,1023,false,false);c(m.n<=8&&m.n>=0,"queue bound");c(m.sent+m.drop+uint32_t(m.n)==m.generated,"record conservation");c(m.credit>=0&&m.credit<=8,"token bound");}c(m.drop==0,"matched rate no loss");
for(int i=0;i<20;i++){auto y=m.step(1023,0,true,false);c(!y.run,"link inhibited");c(m.sent+m.drop+uint32_t(m.n)==m.generated,"overload conservation");}c(m.drop>0,"overload flagged");
m.step(0,1023,false,false);c(m.n<8,"drain on return");m.step(0,1023,false,true);c(m.drop==0,"reset counters");

std::cout<<"PASS "<<N<<" assertions\n";}
