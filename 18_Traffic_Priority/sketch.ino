#include <Arduino.h>
#include "logic.hpp"
// Simulated intersection demonstration only. LEDs are indicators, not real traffic installation.
Traffic model;const int NR=22,NY=23,NG=24,ER=25,EY=26,EG=27,PED=28,REQ=31;
uint32_t prev=0;bool seen=false;uint32_t n=0;
void setup(){Serial.begin(115200);const int outputs[]={NR,NY,NG,ER,EY,EG,PED};for(int p:outputs)pinMode(p,OUTPUT);pinMode(REQ,INPUT_PULLUP);digitalWrite(NR,HIGH);digitalWrite(ER,HIGH);}
void loop(){bool r=digitalRead(REQ)==LOW;if(r&&!seen)model.arrivals(false,false,true);seen=r;
 uint32_t now=millis();if(uint32_t(now-prev)<500){delay(2);return;}prev=now;++n;
 model.arrivals(n%3==0,n%5==0,false);model.tick();
 digitalWrite(NR,model.nr());digitalWrite(NY,model.ny());digitalWrite(NG,model.ng());digitalWrite(ER,model.er());digitalWrite(EY,model.ey());digitalWrite(EG,model.eg());digitalWrite(PED,model.pedestrian());
 Serial.print("phase:");Serial.print((int)model.state);Serial.print(",NS_queue:");Serial.print(model.nsQ);Serial.print(",EW_queue:");Serial.print(model.ewQ);Serial.print(",ped_served:");Serial.println(model.pedServed);
}
