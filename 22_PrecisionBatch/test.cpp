#include "logic.hpp"
#include <iostream>
#include <cstdlib>
long N=0;void c(bool x,const char*s){++N;if(!x){std::cerr<<"FAIL "<<s<<" check "<<N<<"\n";std::exit(2);}}
int main(){

for(int a=0;a<=1023;a+=127){for(int b=0;b<=1023;b+=127){Batch m;auto y=m.step(a,b,false,true);double target=m.target;
for(int i=0;i<1200&&!m.done;i++){y=m.step(a,b,false,false);c(y.metric1<=target+1e-9,"no overfill");c(!(y.run&&y.warn),"exclusive valve");}
c(m.done&&target-m.mass<=1,"batch reaches tolerance"); y=m.step(a,b,true,false); c(y.alarm&&!y.run&&!y.warn,"fault inhibits dosing");}}

std::cout<<"PASS "<<N<<" assertions\n";}
