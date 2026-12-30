#include "logic.hpp"
#include <iostream>
#include <cstdlib>
long N=0;void c(bool x,const char*s){++N;if(!x){std::cerr<<"FAIL "<<s<<" check "<<N<<"\n";std::exit(2);}}
int main(){

Loop m; auto y=m.step(511,0,false,false); c(y.run&&!y.alarm,"normal");
for(int i=0;i<2;i++)c(!m.step(0,0,false,false).alarm,"debounce");
c(m.step(0,0,false,false).alarm,"low latch");c(m.step(511,0,false,true).alarm,"early reset denied");
m.step(511,0,false,false);c(!m.step(511,0,false,true).alarm,"healthy reset");
for(int i=0;i<3;i++){y=m.step(1023,0,false,false);}
c(y.alarm,"high latch");
for(int a=0;a<=1023;a++){y=m.step(a,0,false,false);c(y.metric2>=0&&y.metric2<=100,"bounded span");}

std::cout<<"PASS "<<N<<" assertions\n";}
