#include "logic.hpp"
#include <iostream>
#include <cstdlib>
long N=0;void c(bool x,const char*s){++N;if(!x){std::cerr<<"FAIL "<<s<<" check "<<N<<"\n";std::exit(2);}}
int main(){

Fluid m; auto y=m.step(100,511,false,false);c(!y.alarm,"clean fluid");
for(int i=0;i<20;i++){y=m.step(230,511,false,false);}
c(y.alarm,"drift alarm");
c(m.step(230,511,false,true).alarm,"unsafe reset refused");c(!m.step(100,511,false,true).alarm,"clean reset");c(m.step(100,511,true,false).alarm,"disconnect latch");
for(int a=0;a<=1023;a++){y=m.step(a,511,false,false);c(y.metric2>=0&&y.metric2<=1000,"bounded CUSUM");}

std::cout<<"PASS "<<N<<" assertions\n";}
