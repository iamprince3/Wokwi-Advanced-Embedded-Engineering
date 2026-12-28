// Mega 2560 - closed-loop virtual motor speed demonstrator.
// No motor/drive hardware model: first-order plant in firmware, separately wired tach pulse output.
#include <Arduino.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

constexpr uint8_t PWM_PIN=9, TACH_OUT=7, TACH_IN=2;
constexpr uint8_t START_PIN=22, STOP_PIN=23, LOSS_PIN=24, RESET_PIN=25;
constexpr uint8_t RUN_LED=26, FAULT_LED=27;
constexpr float KP=.085f, KI=.24f, KD=.003f;
constexpr float RPM_MAX=3000.0f, TAU=.45f, PPR=2.0f;
constexpr uint32_t PLANT_MS=20, CONTROL_MS=100, LOG_MS=500;
volatile uint32_t lastRise=0, measuredPeriod=0;
volatile bool gotRise=false;
bool running=false, fault=false, tachLevel=false;
bool lastStart=false,lastReset=false,overrideSP=false,overrideLoad=false;
uint32_t lastControl=0,lastPlant=0,lastLog=0,lastTachToggle=0,startTime=0;
float plantRPM=0, sensedRPM=0, integral=0, prevPV=0, setpoint=1200, loadPct=0;
int pwmDuty=0;
char line[56]; uint8_t lineLen=0; bool overflowLine=false;

float clampf(float v,float lo,float hi){return v<lo?lo:(v>hi?hi:v);}
bool pressed(uint8_t p){return digitalRead(p)==LOW;}
void tachISR(){
  uint32_t now=micros();
  if(gotRise){uint32_t p=now-lastRise;if(p>=2000UL&&p<=1000000UL) measuredPeriod=p;}
  lastRise=now;gotRise=true;
}
float readTach(uint32_t now){
  noInterrupts(); uint32_t p=measuredPeriod,age=now-lastRise;bool ready=gotRise;interrupts();
  if(!ready||p==0||age>650000UL)return 0.0f;
  return clampf(60000000.0f/(PPR*p),0.0f,4000.0f);
}
void setPWM(int d){pwmDuty=constrain(d,0,255);analogWrite(PWM_PIN,pwmDuty);}
void stopRun(){running=false;integral=0;prevPV=sensedRPM;setPWM(0);}
void latchFault(const char* why){stopRun();fault=true;digitalWrite(FAULT_LED,HIGH);Serial.print("FAULT ");Serial.println(why);}
void startRun(){
  if(fault||pressed(STOP_PIN)||pressed(LOSS_PIN)){Serial.println("START_REJECTED interlock");return;}
  if(!running){integral=0;prevPV=sensedRPM;running=true;startTime=millis();Serial.println("RUN_START virtual plant");}
}
void resetFault(){
  if(pressed(STOP_PIN)||pressed(LOSS_PIN)){Serial.println("RESET_REJECTED switch active");return;}
  stopRun();fault=false;digitalWrite(FAULT_LED,LOW);Serial.println("RESET_OK STOPPED");
}
void plantTick(float dt){
  const float target=RPM_MAX*(pwmDuty/255.0f)*(1.0f-.35f*loadPct/100.0f);
  // Bounded Euler integration of explicitly virtual first-order plant.
  plantRPM=clampf(plantRPM+(target-plantRPM)*clampf(dt/TAU,0.0f,1.0f),0.0f,RPM_MAX);
}
void tachTick(uint32_t now){
  // Two pulses per virtual revolution, electrically looped D7 -> interrupt D2.
  if(pressed(LOSS_PIN)||plantRPM<50.0f){tachLevel=false;digitalWrite(TACH_OUT,LOW);lastTachToggle=now;return;}
  uint32_t half=(uint32_t)(15000000.0f/plantRPM);
  if((uint32_t)(now-lastTachToggle)>=half){
    lastTachToggle=now;tachLevel=!tachLevel;digitalWrite(TACH_OUT,tachLevel?HIGH:LOW);
  }
}
void controlTick(uint32_t now){
  float pv=readTach(micros());
  sensedRPM += .55f*(pv-sensedRPM);
  if(pv==0 && sensedRPM<2)sensedRPM=0;
  if(!running||fault){setPWM(0);integral=0;prevPV=sensedRPM;return;}
  if(setpoint<40.0f){setPWM(0);integral=0;prevPV=sensedRPM;return;}
  if((uint32_t)(now-startTime)>1600 && setpoint>250 && pwmDuty>45 && pv==0){
    latchFault("TACH_TIMEOUT");return;
  }
  const float dt=CONTROL_MS*.001f,error=setpoint-sensedRPM;
  float iNext=clampf(integral+KI*error*dt,0,255);
  float derivative=-KD*(sensedRPM-prevPV)/dt; // derivative on measured PV, not SP.
  float proportional=KP*error;
  float proposed=proportional+iNext+derivative;
  // Track the saturation boundary to avoid integral windup and sub-limit stalling.
  if(proposed>255&&error>0)integral=clampf(255-proportional-derivative,0,255);
  else if(proposed<0&&error<0)integral=clampf(-proportional-derivative,0,255);
  else integral=iNext;
  setPWM((int)roundf(clampf(proportional+integral+derivative,0,255)));
  prevPV=sensedRPM;
}
bool numberArg(const char* s,long lo,long hi,long& value){
  if(!*s)return false;
  char* end;value=strtol(s,&end,10);
  return end!=s&&*end=='\0'&&value>=lo&&value<=hi;
}
void status(){
  Serial.print("MOTOR state=");Serial.print(fault?"FAULT":running?"RUN":"STOP");
  Serial.print(" sp_rpm=");Serial.print(setpoint,0);
  Serial.print(" tach_measured_rpm=");Serial.print(sensedRPM,1);
  Serial.print(" plant_model_rpm=");Serial.print(plantRPM,1);
  Serial.print(" pwm=");Serial.print(pwmDuty);
  Serial.print(" load_pct=");Serial.println(loadPct,0);
}
void command(char* c){
  long v;
  if(!strcmp(c,"START"))startRun();
  else if(!strcmp(c,"STOP")){stopRun();Serial.println("STOP_OK PWM_ZERO");}
  else if(!strcmp(c,"RESET"))resetFault();
  else if(!strcmp(c,"POT")){overrideSP=false;overrideLoad=false;Serial.println("POT_MODE");}
  else if(!strcmp(c,"STATUS"))status();
  else if(!strncmp(c,"SP ",3)&&numberArg(c+3,0,2400,v)){setpoint=v;overrideSP=true;Serial.println("SP_OK");}
  else if(!strncmp(c,"LOAD ",5)&&numberArg(c+5,0,100,v)){loadPct=v;overrideLoad=true;Serial.println("LOAD_OK");}
  else Serial.println("CMD START|STOP|RESET|SP 0..2400|LOAD 0..100|POT|STATUS");
}
void serviceSerial(){while(Serial.available()){
  char c=(char)Serial.read();if(c=='\r')continue;
  if(c=='\n'){if(!overflowLine){line[lineLen]='\0';command(line);}else Serial.println("ERR command too long");lineLen=0;overflowLine=false;}
  else if(lineLen<sizeof(line)-1&&!overflowLine)line[lineLen++]=c;else overflowLine=true;
}}
void setup(){
  pinMode(PWM_PIN,OUTPUT);pinMode(TACH_OUT,OUTPUT);pinMode(TACH_IN,INPUT);
  pinMode(START_PIN,INPUT_PULLUP);pinMode(STOP_PIN,INPUT_PULLUP);pinMode(LOSS_PIN,INPUT_PULLUP);pinMode(RESET_PIN,INPUT_PULLUP);
  pinMode(RUN_LED,OUTPUT);pinMode(FAULT_LED,OUTPUT);setPWM(0);digitalWrite(TACH_OUT,LOW);
  attachInterrupt(digitalPinToInterrupt(TACH_IN),tachISR,RISING);
  Serial.begin(115200);lastStart=pressed(START_PIN);lastReset=pressed(RESET_PIN);
  Serial.println("MEGA_MOTOR_READY explicitly virtual plant; D7->D2 tach loopback; STOPPED");
}
void loop(){
  uint32_t now=millis();bool bStart=pressed(START_PIN),bReset=pressed(RESET_PIN);
  if(pressed(STOP_PIN))stopRun(); // immediate, STOP priority
  if(bReset&&!lastReset)resetFault();
  if(bStart&&!lastStart&&!pressed(STOP_PIN))startRun();
  lastStart=bStart;lastReset=bReset;
  serviceSerial();
  if(!overrideSP)setpoint=2400.0f*analogRead(A0)/1023.0f;
  if(!overrideLoad)loadPct=100.0f*analogRead(A1)/1023.0f;
  if((uint32_t)(now-lastPlant)>=PLANT_MS){lastPlant=now;plantTick(.001f*PLANT_MS);}
  tachTick(micros());
  if((uint32_t)(now-lastControl)>=CONTROL_MS){lastControl=now;controlTick(now);}
  digitalWrite(RUN_LED,running&&!fault?HIGH:LOW);
  digitalWrite(FAULT_LED,fault?HIGH:LOW);
  if((uint32_t)(now-lastLog)>=LOG_MS){lastLog=now;status();}
}
