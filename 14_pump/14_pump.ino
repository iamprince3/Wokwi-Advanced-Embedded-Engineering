#include "fixture.h"
int pass=0,fail=0;
void setup(){pinMode(8,OUTPUT);pinMode(9,OUTPUT);Serial.begin(115200);delay(500);run([](bool ok,const char* name){Serial.print(ok?"PASS ":"FAIL ");Serial.println(name);if(ok)pass++;else fail++;});Serial.print("TOTAL PASS ");Serial.print(pass);Serial.print(" FAIL ");Serial.println(fail);}
Station s;
void loop(){
 int a=(long)analogRead(A0)*100/1023,b=(long)analogRead(A1)*100/1023;
 bool status=false,alarm=false;
 bool aa=b<50,bb=b<25||(b>=50&&b<75);int m=s.step(a,aa,bb,true);status=m!=0;alarm=s.alarm;Serial.print("pump=");Serial.println(m);
 digitalWrite(8,status?HIGH:LOW);digitalWrite(9,alarm?HIGH:LOW);delay(1000);
}
