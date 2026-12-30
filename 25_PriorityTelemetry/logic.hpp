#pragma once
#include <stdint.h>
struct Output {bool run,warn,alarm;double metric1,metric2;};

struct Telemetry {
 bool q[8]={};int n=0,credit=0;uint32_t sent=0,drop=0,generated=0,seq=0;
 Output step(int a,int b,bool fault,bool reset){
 if(reset){n=credit=0;sent=drop=generated=seq=0;}
 int arrivals=1+3*a/1023;int refill=4*b/1023;credit+=refill;if(credit>8)credit=8;
 bool urgent=(seq++%7)==0;
 for(int j=0;j<arrivals;j++){bool high=urgent&&j==0;generated++;
 if(n<8)q[n++]=high;else if(high){int k=0;while(k<n&&q[k])k++;if(k<n){for(int p=k;p<n-1;p++)q[p]=q[p+1];q[n-1]=true;drop++;}else drop++;}else drop++;}
 if(!fault)while(n>0&&credit>0){int k=0;while(k<n&&!q[k])k++;if(k==n)k=0;for(int p=k;p<n-1;p++)q[p]=q[p+1];n--;credit--;sent++;}
 return {!fault,n>=6,drop>0,double(n),double(drop)};
 }
};