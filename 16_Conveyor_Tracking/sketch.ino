#include <Arduino.h>
#include "logic.hpp"
Conveyor model;
const int LED_RUN=10,LED_GATE=11,LED_FAULT=12,IN_JAM=15,IN_RESET=16;
const int IN_OPT=26,IN_SPEED=27;
uint32_t prev=0,telemetry=0,feed=0;uint8_t qi=0;bool resetHeld=false;
void setup(){Serial.begin(115200);analogReadResolution(10);const int outputs[]={LED_RUN,LED_GATE,LED_FAULT};for(int p:outputs)pinMode(p,OUTPUT);pinMode(IN_JAM,INPUT_PULLUP);pinMode(IN_RESET,INPUT_PULLUP);}
void loop(){
 uint32_t now=millis();bool held=digitalRead(IN_RESET)==LOW;
 if(held&&!resetHeld){model.recover(now);}resetHeld=held;
 bool jam=digitalRead(IN_JAM)==LOW;uint32_t interval=15+(1023-analogRead(IN_SPEED))/16;
 const uint8_t phase[]={0,1,3,2};
 if(!jam&&!model.fault&&uint32_t(now-prev)>=interval){prev=now;qi=(qi+1)&3;model.encoder(phase[qi],now);}
 if(!model.fault&&uint32_t(now-feed)>=1800){feed=now;model.enqueue(analogRead(IN_OPT),550);}
 model.tick(now,true);
 digitalWrite(LED_RUN,!model.fault&&!jam);digitalWrite(LED_GATE,model.gate);digitalWrite(LED_FAULT,model.fault);
 if(uint32_t(now-telemetry)>=500){telemetry=now;Serial.print("position:");Serial.print(model.pos);Serial.print(",queued:");Serial.print(model.count);Serial.print(",good:");Serial.print(model.good);Serial.print(",reject:");Serial.print(model.reject);Serial.print(",aborted:");Serial.print(model.aborted);Serial.print(",fault:");Serial.println(model.fault);}
 delay(2);
}
