#include "fixture.h"
int pass=0,fail=0;
void setup(){analogReadResolution(12);pinMode(25,OUTPUT);pinMode(26,OUTPUT);Serial.begin(115200);delay(500);run([](bool ok,const char* name){Serial.print(ok?"PASS ":"FAIL ");Serial.println(name);if(ok)pass++;else fail++;});Serial.print("TOTAL PASS ");Serial.print(pass);Serial.print(" FAIL ");Serial.println(fail);}
Grid g;
void loop(){
 int a=(long)analogRead(32)*100/4095,b=(long)analogRead(33)*100/4095;
 bool status=false,alarm=false;
 int m=g.step(a,b,50,true);status=m!=0;alarm=m!=15; Serial.print("mask=");Serial.println(m);
 digitalWrite(25,status?HIGH:LOW);digitalWrite(26,alarm?HIGH:LOW);delay(1000);
}
