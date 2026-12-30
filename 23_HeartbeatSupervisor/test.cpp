#include "logic.hpp"
#include <iostream>
#include <cstdlib>
long N=0;void c(bool x,const char*s){++N;if(!x){std::cerr<<"FAIL "<<s<<" check "<<N<<"\n";std::exit(2);}}
int main(){

Heartbeat m;auto y=m.step(0,0,false,false);c(y.run,"first heartbeat");for(int i=0;i<8;i++) y=m.step(0,0,true,false);c(y.alarm&&!y.run,"lease expires");y=m.step(0,0,true,true);c(y.alarm,"fault reset denied");y=m.step(0,0,false,true);c(y.run&&!y.alarm,"fresh heartbeat reset");
Heartbeat w;w.now=4294967000U;w.last=w.now;w.next=w.now;w.seen=true;for(int i=0;i<12;i++)c(w.step(0,0,false,false).run,"wrap-safe heartbeat");
for(int a=0;a<1024;a+=64){Heartbeat z;for(int i=0;i<50;i++)c(z.step(a,1023,false,false).run,"healthy schedule");}

std::cout<<"PASS "<<N<<" assertions\n";}
