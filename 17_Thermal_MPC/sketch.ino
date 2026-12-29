#include <Arduino.h>
#include "logic.hpp"
Thermal model;const int OUT[]={18,19,21};const int LED_FAULT=23,IN_SENSOR_FAULT=25,IN_RESET=26,IN_AMBIENT=34;
uint32_t prev=0;
void setup(){Serial.begin(115200);analogReadResolution(12);for(int p:OUT)pinMode(p,OUTPUT);pinMode(LED_FAULT,OUTPUT);pinMode(IN_SENSOR_FAULT,INPUT_PULLUP);pinMode(IN_RESET,INPUT_PULLUP);}
void loop(){
 uint32_t now=millis();if(uint32_t(now-prev)<200){delay(2);return;}prev=now;
 bool bad=digitalRead(IN_SENSOR_FAULT)==LOW;if(digitalRead(IN_RESET)==LOW)model.recover(!bad);
 double ambient=20+10.0*analogRead(IN_AMBIENT)/4095.0;model.tick(ambient,bad);
 for(int i=0;i<3;i++)digitalWrite(OUT[i],model.u[i]>(0.5*(now/200%2)));
 digitalWrite(LED_FAULT,model.fault);
 Serial.print("T1:");Serial.print(model.T[0]);Serial.print(",T2:");Serial.print(model.T[1]);Serial.print(",T3:");Serial.print(model.T[2]);Serial.print(",ambient:");Serial.print(ambient);Serial.print(",P_W:");Serial.print(80*(model.u[0]+model.u[1]+model.u[2]));Serial.print(",fault:");Serial.println(model.fault);
}
