#include <Arduino.h>
// Educational virtual controller only: LEDs represent actuators, not real safety control.
enum Mode:uint8_t { IDLE, FILL, MIX, DRAIN, ALARM };
struct Inputs{bool start,stop,estop,guardFault,overload,levelHigh,levelLow,reset;};
struct Controller{Mode mode;uint32_t entered;uint8_t reason;bool startWas;bool resetWas;};
struct Out{bool pump,mixer,drain,alarm,ready;};
struct Debounce{bool stable,raw;uint32_t changed;};
bool debounce(Debounce&,bool,uint32_t);
const uint32_t FILL_LIMIT=5000,MIX_TIME=3000,DRAIN_LIMIT=5000;
Out outputs(const Controller &c){return {c.mode==FILL,c.mode==MIX,c.mode==DRAIN,c.mode==ALARM,c.mode==IDLE};}
void step(Controller &c,const Inputs&i,uint32_t t){
 bool startEdge=i.start&&!c.startWas;bool resetEdge=i.reset&&!c.resetWas;c.startWas=i.start;c.resetWas=i.reset;
 uint8_t fault=i.estop?1:(i.guardFault?2:(i.overload?3:((i.levelHigh&&i.levelLow)?4:0)));
 if(fault){c.mode=ALARM;c.reason=fault;c.entered=t;return;}
 if(c.mode==ALARM){if(resetEdge&&!i.start&&!i.stop){c.mode=IDLE;c.reason=0;c.entered=t;}return;}
 if(i.stop){c.mode=IDLE;c.entered=t;return;}
 uint32_t e=t-c.entered;
 switch(c.mode){
 case IDLE:if(startEdge&&i.levelLow&&!i.levelHigh){c.mode=FILL;c.entered=t;}break;
 case FILL:
  if(i.levelHigh){c.mode=MIX;c.entered=t;}
  else if(e>=FILL_LIMIT){c.mode=ALARM;c.reason=5;c.entered=t;}break;
 case MIX:if(e>=MIX_TIME){c.mode=DRAIN;c.entered=t;}break;
 case DRAIN:
  if(i.levelLow){c.mode=IDLE;c.entered=t;}
  else if(e>=DRAIN_LIMIT){c.mode=ALARM;c.reason=6;c.entered=t;}break;
 default:c.mode=ALARM;c.reason=7;c.entered=t;break;
 }
}
bool debounce(Debounce &d,bool raw,uint32_t now){if(raw!=d.raw){d.raw=raw;d.changed=now;}if(now-d.changed>=25)d.stable=d.raw;return d.stable;}
const uint8_t PINS[8]={PA0,PA1,PA2,PA3,PA4,PA5,PA6,PA7};
const uint8_t PUMP=PB0,MIXER=PB1,VALVE=PB10,FAULT=PB11,READY=PB12;
Debounce db[8];Controller ctrl={IDLE,0,0,false,false};
const char* modeName(Mode m){switch(m){case FILL:return "FILL";case MIX:return "MIX";case DRAIN:return "DRAIN";case ALARM:return "ALARM";default:return "IDLE";}}
uint16_t passN=0,totalN=0;
void ck(bool x){totalN++;if(x)passN++;}
void selfTest(){
 passN=totalN=0;Controller c={IDLE,0,0,false,false};Inputs i={false,false,false,false,false,false,true,false};
 i.start=true;step(c,i,100);ck(c.mode==FILL&&outputs(c).pump);
 i.start=false;i.levelLow=false;i.levelHigh=true;step(c,i,1000);ck(c.mode==MIX&&outputs(c).mixer);
 step(c,i,3999);ck(c.mode==MIX);step(c,i,4000);ck(c.mode==DRAIN&&outputs(c).drain);
 i.levelHigh=false;i.levelLow=true;step(c,i,4500);ck(c.mode==IDLE);
 step(c,i,4600);ck(c.mode==IDLE);i.start=true;step(c,i,4700);ck(c.mode==FILL);
 i.estop=true;step(c,i,4701);ck(c.mode==ALARM&&c.reason==1&&!outputs(c).pump);
 i.estop=false;i.reset=true;step(c,i,4702);ck(c.mode==ALARM);i.start=false;i.reset=false;step(c,i,4703);i.reset=true;step(c,i,4704);ck(c.mode==IDLE);
 i.reset=false;i.start=true;step(c,i,5000);i.start=false;i.levelLow=false;step(c,i,10000);ck(c.reason==5&&c.mode==ALARM);
 c={DRAIN,100,0,false,false};step(c,i,5100);ck(c.reason==6);
 c={MIX,100,0,false,false};i.guardFault=true;step(c,i,101);ck(c.reason==2);
 i.guardFault=false;i.overload=true;step(c,i,102);ck(c.reason==3);
 i.overload=false;i.levelLow=i.levelHigh=true;step(c,i,103);ck(c.reason==4);
 i.levelHigh=false;i.stop=true;c={FILL,100,0,false,false};step(c,i,110);ck(c.mode==IDLE);
 Debounce d={false,false,0};ck(!debounce(d,true,10));ck(!debounce(d,false,15));ck(!debounce(d,true,20));ck(!debounce(d,true,44));ck(debounce(d,true,45));
 for(uint8_t m=0;m<=ALARM;m++){c.mode=(Mode)m;Out o=outputs(c);ck((int)o.pump+(int)o.mixer+(int)o.drain<=1);if(c.mode==ALARM)ck(!o.pump&&!o.mixer&&!o.drain);}
 Serial.print("SELFTEST ");Serial.print(passN);Serial.print("/");Serial.println(totalN);
}
void setup(){
 Serial.begin(115200);for(uint8_t i=0;i<8;i++){pinMode(PINS[i],INPUT_PULLUP);bool a=digitalRead(PINS[i])==LOW;db[i]={a,a,millis()};}
 ctrl.startWas=db[0].stable;ctrl.resetWas=db[7].stable;pinMode(PUMP,OUTPUT);pinMode(MIXER,OUTPUT);pinMode(VALVE,OUTPUT);pinMode(FAULT,OUTPUT);pinMode(READY,OUTPUT);
 digitalWrite(PUMP,LOW);digitalWrite(MIXER,LOW);digitalWrite(VALVE,LOW);digitalWrite(FAULT,LOW);digitalWrite(READY,LOW);
 Serial.println("FAULT-TOLERANT TRAINING CONTROLLER | virtual process only");selfTest();
}
uint32_t lastLog=0;Mode prevMode=ALARM;
void loop(){
 uint32_t n=millis();bool a[8];for(uint8_t k=0;k<8;k++)a[k]=debounce(db[k],digitalRead(PINS[k])==LOW,n);
 // Fault and Stop assertions use raw OR debounced state; healthy release must debounce.
 Inputs i={a[0],a[1]||db[1].raw,a[2]||db[2].raw,a[3]||db[3].raw,a[4]||db[4].raw,a[5],a[6],a[7]};
 step(ctrl,i,n);Out o=outputs(ctrl);
 digitalWrite(PUMP,o.pump);digitalWrite(MIXER,o.mixer);digitalWrite(VALVE,o.drain);digitalWrite(FAULT,o.alarm);digitalWrite(READY,o.ready);
 if(ctrl.mode!=prevMode||n-lastLog>=500){prevMode=ctrl.mode;lastLog=n;
 Serial.print("STATE ");Serial.print(modeName(ctrl.mode));Serial.print(" reason ");Serial.print(ctrl.reason);Serial.print(" | P/M/D ");Serial.print(o.pump);Serial.print("/");Serial.print(o.mixer);Serial.print("/");Serial.print(o.drain);
 Serial.print(" | high/low ");Serial.print(i.levelHigh);Serial.print("/");Serial.println(i.levelLow);}
 if(Serial.available()&&Serial.read()=='t')selfTest();
}
