// RP2040 digital measurement and logic analyzer - real virtual edges and timer captures.
#include <Arduino.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
constexpr uint8_t CLOCK_IN=2, PWM_IN=3, PWM_OUT=4, MARKER=5;
constexpr uint32_t GATE_MS=1000;
struct EdgeCapture{
  volatile uint32_t prevRise=0,fallTime=0,periodSum=0,highSum=0,cycles=0,rises=0;
  volatile bool sawRise=false,sawFall=false;
};
struct Sample{uint32_t periodSum,highSum,cycles,rises;};
void captureEdge(EdgeCapture& c,uint8_t pin);
Sample take(EdgeCapture& c);
void describe(const char* name,Sample s,uint8_t pin);
EdgeCapture clockCap,pwmCap;
int pwmFrequency=1000,dutyPercent=50,oldFreq=-1,oldDuty=-1;
bool potMode=true;uint32_t lastGate=0;char line[48];uint8_t nline=0;bool overflowLine=false;

void captureEdge(EdgeCapture& c,uint8_t pin){
 uint32_t now=micros();
 if(digitalRead(pin)==HIGH){
   if(c.sawRise&&c.sawFall){
     uint32_t p=now-c.prevRise,h=c.fallTime-c.prevRise;
     if(p>0&&p<2000000UL&&h<=p&&c.cycles<100000UL&&c.periodSum<=UINT32_MAX-p&&c.highSum<=UINT32_MAX-h){
       c.periodSum+=p;c.highSum+=h;c.cycles++;
     }
   }
   c.prevRise=now;c.sawRise=true;c.sawFall=false;c.rises++;
 }else if(c.sawRise){c.fallTime=now;c.sawFall=true;}
}
void clockISR(){captureEdge(clockCap,CLOCK_IN);}
void pwmISR(){captureEdge(pwmCap,PWM_IN);}
Sample take(EdgeCapture& c){
 noInterrupts();Sample s={c.periodSum,c.highSum,c.cycles,c.rises};c.periodSum=c.highSum=c.cycles=c.rises=0;interrupts();return s;
}
void applyPWM(){
 if(oldFreq==pwmFrequency&&oldDuty==dutyPercent)return;
 analogWriteFreq(pwmFrequency);analogWriteRange(1000);
 analogWrite(PWM_OUT,dutyPercent*10);
 oldFreq=pwmFrequency;oldDuty=dutyPercent;
}
bool numberArg(const char* s,long lo,long hi,long& v){
 if(!*s)return false;
 char* end;v=strtol(s,&end,10);return end!=s&&!*end&&v>=lo&&v<=hi;
}
void describe(const char* name,Sample s,uint8_t pin){
 Serial.print(name);Serial.print(" cycles=");Serial.print(s.cycles);Serial.print(" rises=");Serial.print(s.rises);
 if(!s.cycles||!s.periodSum){Serial.print(" NO_COMPLETE_CYCLE_LEVEL=");Serial.println(digitalRead(pin)==HIGH?"HIGH":"LOW");return;}
 // Mean measured period and high-time ratio; never substitute requested PWM frequency.
 float hz=1000000.0f*s.cycles/s.periodSum;
 float duty=100.0f*s.highSum/s.periodSum;
 Serial.print(" frequency_hz=");Serial.print(hz,3);
 Serial.print(" duty_pct=");Serial.print(duty,2);
 Serial.print(" period_us=");Serial.println((float)s.periodSum/s.cycles,3);
}
void report(uint32_t elapsed){
 digitalWrite(MARKER,HIGH);
 Sample c=take(clockCap),p=take(pwmCap);
 digitalWrite(MARKER,LOW);
 Serial.print("MEAS_GATE ms=");Serial.print(elapsed);
 Serial.print(" pwm_command_hz=");Serial.print(pwmFrequency);
 Serial.print(" pwm_command_pct=");Serial.println(dutyPercent);
 describe("CLOCK_MEASURED",c,CLOCK_IN);describe("PWM_MEASURED",p,PWM_IN);
}
void cmd(char* c){
 long n;
 if(!strncmp(c,"F ",2)&&numberArg(c+2,100,2000,n)){pwmFrequency=n;Serial.println("F_OK");}
 else if(!strncmp(c,"D ",2)&&numberArg(c+2,0,100,n)){dutyPercent=n;potMode=false;Serial.println("D_OK");}
 else if(!strcmp(c,"POT")){potMode=true;Serial.println("POT_MODE");}
 else if(!strcmp(c,"STATUS")){Serial.print("COMMAND frequency=");Serial.print(pwmFrequency);Serial.print(" duty=");Serial.println(dutyPercent);}
 else Serial.println("CMD F 100..2000|D 0..100|POT|STATUS");
}
void serviceSerial(){while(Serial.available()){
 char c=(char)Serial.read();if(c=='\r')continue;
 if(c=='\n'){if(!overflowLine){line[nline]='\0';cmd(line);}else Serial.println("ERR long");nline=0;overflowLine=false;}
 else if(nline<sizeof(line)-1&&!overflowLine)line[nline++]=c;else overflowLine=true;
}}
void setup(){
 pinMode(CLOCK_IN,INPUT);pinMode(PWM_IN,INPUT);pinMode(PWM_OUT,OUTPUT);pinMode(MARKER,OUTPUT);digitalWrite(MARKER,LOW);
 analogReadResolution(10);Serial.begin(115200);
 uint32_t started=millis();while(!Serial&&(uint32_t)(millis()-started)<1500)delay(10);
 attachInterrupt(digitalPinToInterrupt(CLOCK_IN),clockISR,CHANGE);
 attachInterrupt(digitalPinToInterrupt(PWM_IN),pwmISR,CHANGE);
 applyPWM();lastGate=millis();
 Serial.println("PICO_MEAS_READY Actual virtual edge timing; clock 1k; GP4->GP3 PWM loopback");
}
void loop(){
 serviceSerial();if(potMode)dutyPercent=(int)roundf(100.0f*analogRead(A0)/1023.0f);applyPWM();
 uint32_t now=millis(),elapsed=now-lastGate;
 if(elapsed>=GATE_MS){lastGate=now;report(elapsed);}
}
