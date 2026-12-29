#include <Arduino.h>
#include "logic.hpp"
MPPT model;const int TRACK=10,FAULT=11,IN_DISABLE=15,IN_RESET=16,IN_SUN=26,IN_TEMP=27;
uint32_t prev=0;bool held=false;
void setup(){Serial.begin(115200);analogReadResolution(10);pinMode(TRACK,OUTPUT);pinMode(FAULT,OUTPUT);pinMode(IN_DISABLE,INPUT_PULLUP);pinMode(IN_RESET,INPUT_PULLUP);}
void loop(){uint32_t now=millis();bool r=digitalRead(IN_RESET)==LOW;if(r&&!held)model.recover();held=r;
 if(uint32_t(now-prev)<200){delay(2);return;}prev=now;
 double g=.25+.75*analogRead(IN_SUN)/1023.0,temp=10+45.0*analogRead(IN_TEMP)/1023.0;
 model.tick(g,temp,digitalRead(IN_DISABLE)==LOW);
 double optimum=MPPT::watts(MPPT::optimum(g,temp),g,temp);
 digitalWrite(TRACK,!model.fault&&model.power/optimum>.98);digitalWrite(FAULT,model.fault);
 Serial.print("Voltage_V:");Serial.print(model.voltage);Serial.print(",Power_W:");Serial.print(model.power);Serial.print(",Optimum_W:");Serial.print(optimum);Serial.print(",energy_Wh:");Serial.print(model.chargeWh,4);Serial.print(",fault:");Serial.println(model.fault);
}
