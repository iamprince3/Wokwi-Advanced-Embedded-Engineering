#include <Arduino.h>
#include "logic.hpp"
Heartbeat model;
uint32_t last=0, report=0; bool prevReset=false;
void setup(){Serial.begin(115200);for(int p=10;p<=12;p++)pinMode(p,OUTPUT);pinMode(15,INPUT_PULLUP);pinMode(16,INPUT_PULLUP);}
void loop(){uint32_t t=millis();if(uint32_t(t-last)<100)return;last=t;bool pressed=digitalRead(16)==LOW;bool fault=digitalRead(15)==LOW;
Output y=model.step(analogRead(A0),analogRead(A1),fault,pressed&&!prevReset);prevReset=pressed;
digitalWrite(10,y.run);digitalWrite(11,y.warn);digitalWrite(12,y.alarm);
if(uint32_t(t-report)>=500){report=t;Serial.print("M1:");Serial.print(y.metric1,3);Serial.print(",M2:");Serial.print(y.metric2,3);Serial.print(",Run:");Serial.print(y.run);Serial.print(",Warn:");Serial.print(y.warn);Serial.print(",Alarm:");Serial.println(y.alarm);}
}
