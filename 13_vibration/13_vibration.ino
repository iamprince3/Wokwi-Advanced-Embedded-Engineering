#include "fixture.h"
int pass=0,fail=0;
void setup(){analogReadResolution(12);pinMode(25,OUTPUT);pinMode(26,OUTPUT);Serial.begin(115200);delay(500);run([](bool ok,const char* name){Serial.print(ok?"PASS ":"FAIL ");Serial.println(name);if(ok)pass++;else fail++;});Serial.print("TOTAL PASS ");Serial.print(pass);Serial.print(" FAIL ");Serial.println(fail);}
Watch w;
void loop(){
 int a=(long)analogRead(32)*100/4095,b=(long)analogRead(33)*100/4095;
 bool status=false,alarm=false;
 double x[N],y[N];for(int i=0;i<N;i++){x[i]=a/20.0*sin(2*kPi*5*i/N);y[i]=b/20.0*cos(2*kPi*9*i/N);}auto f=feat(x),h=feat(y);w.step(f,h);status=f.valid&&h.valid;alarm=w.alarm;Serial.print("RMS A/B=");Serial.print(f.rms);Serial.print("/");Serial.println(h.rms);
 digitalWrite(25,status?HIGH:LOW);digitalWrite(26,alarm?HIGH:LOW);delay(1000);
}
