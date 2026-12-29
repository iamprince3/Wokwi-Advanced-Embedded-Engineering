#pragma once
#include <cmath>

 constexpr int N=64;constexpr double kPi=3.141592653589793;
 struct Features{double rms=0,peak=0;int bin=0;bool valid=false;};
 Features feat(const double *x){Features f;double re[N],im[N],mean=0;
 for(int i=0;i<N;i++){if(!std::isfinite(x[i])||fabs(x[i])>50)return f;mean+=x[i]/N;}
 double ss=0;
 for(int i=0;i<N;i++){re[i]=x[i]-mean;im[i]=0;ss+=re[i]*re[i];}
 // In-place radix-2 FFT, bit reversal.
 for(int i=1,j=0;i<N;i++){int bit=N>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j){double t=re[i];re[i]=re[j];re[j]=t;}}
 for(int len=2;len<=N;len*=2)for(int i=0;i<N;i+=len)for(int j=0;j<len/2;j++){
 double t=-2*kPi*j/len,c=cos(t),s=sin(t);int a=i+j,b=a+len/2;
 double u=re[b]*c-im[b]*s,v=re[b]*s+im[b]*c;
 re[b]=re[a]-u;im[b]=im[a]-v;re[a]+=u;im[a]+=v;}
 for(int k=1;k<N/2;k++){double a=2*hypot(re[k],im[k])/N;if(a>f.peak){f.peak=a;f.bin=k;}}
 f.rms=sqrt(ss/N);f.valid=true;return f;
 }
 struct Watch{int bad=0;bool alarm=false;
 void step(Features a,Features b){if(!a.valid||!b.valid){alarm=true;return;}
 if(a.rms>2||b.rms>2||fabs(a.rms-b.rms)>1){if(++bad>=3)alarm=true;}else bad=0;}
 void reset(){bad=0;alarm=false;}
 };
