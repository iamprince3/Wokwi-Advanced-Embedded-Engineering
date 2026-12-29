#include <Arduino.h>
#include "logic.hpp"
Fusion model;const int OK=18, DEG=19, LOST=21,IN_CRC=25,IN_LOSS=26,IN_OUTLIER=27,IN_SIGNAL=34;
uint8_t seq=0;uint32_t prev=0;
void setup(){Serial.begin(115200);analogReadResolution(12);const int outputs[]={OK,DEG,LOST};for(int p:outputs)pinMode(p,OUTPUT);const int inputs[]={IN_CRC,IN_LOSS,IN_OUTLIER};for(int p:inputs)pinMode(p,INPUT_PULLUP);}
void loop(){uint32_t now=millis();if(uint32_t(now-prev)<100){delay(2);return;}prev=now;++seq;
 int16_t base=2000+int16_t(5000.0*analogRead(IN_SIGNAL)/4095.0);
 bool corrupt=digitalRead(IN_CRC)==LOW,missing=digitalRead(IN_LOSS)==LOW,outlier=digitalRead(IN_OUTLIER)==LOW;
 for(uint8_t i=0;i<3;i++){if(missing&&i==2)continue;Fusion::Frame f={i,seq,int16_t(base+60*(int(i)-1)+(outlier&&i==1?1000:0)),0};f.crc=Fusion::crc16(f);if(corrupt&&i==0)f.crc^=1;model.receive(f,now);}
 model.fuse(now);digitalWrite(OK,model.used==3&&!model.degraded);digitalWrite(DEG,model.used>0&&model.degraded);digitalWrite(LOST,model.used==0);
 if(seq%5==0){Serial.print("estimate:");Serial.print(model.estimate);Serial.print(",sources:");Serial.print(model.used);Serial.print(",CRC_reject:");Serial.print(model.badCrc);Serial.print(",degraded:");Serial.println(model.degraded);}
}
