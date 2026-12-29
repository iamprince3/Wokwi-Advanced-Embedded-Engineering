#include "fixture.h"
int pass=0,fail=0;
void setup(){analogReadResolution(12);pinMode(14,OUTPUT);pinMode(15,OUTPUT);Serial.begin(115200);for(int i=0;i<300&&!Serial;i++)delay(10);run([](bool ok,const char* name){Serial.print(ok?"PASS ":"FAIL ");Serial.println(name);if(ok)pass++;else fail++;});Serial.print("TOTAL PASS ");Serial.print(pass);Serial.print(" FAIL ");Serial.println(fail);}

void loop(){
 int a=(long)analogRead(26)*100/4095,b=(long)analogRead(27)*100/4095;
 bool status=false,alarm=false;
 double ratio=b/100.0;auto r=measure(50+2.75*a,14,ratio,0,0);auto r1=measure(50+2.75*a,14,ratio,0,1);auto r2=measure(50+2.75*a,14,ratio,0,2);status=r.ok&&r1.ok&&r2.ok;alarm=r.thd>.10;Serial.print("3phase power=");Serial.print(r.p+r1.p+r2.p);Serial.print(" THD5=");Serial.println(r.thd);
 digitalWrite(14,status?HIGH:LOW);digitalWrite(15,alarm?HIGH:LOW);delay(1000);
}
