// RP2040 two-axis open-loop virtual stepper controller; no real industrial machine.
#include <Arduino.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
constexpr uint8_t XS=2,XD=3,YS=4,YD=5,EN=6,XMIN=8,XMAX=9,YMIN=10,YMAX=11,ESTOP=12,HOME_BTN=13,RESET_BTN=14,RUN_LED=15,FAULT_LED=16;
constexpr int32_t MAX_STEPS=1000; constexpr float STEPS_PER_MM=25.0f; // assumed 8mm/rev, 200 full steps/rev
constexpr uint32_t MOVE_US=2500,SEEK_US=4000,BACKOFF_US=4000,LATCH_US=7000;
constexpr uint32_t MAX_HOME_STEPS=1500, BACKOFF_STEPS=20;
enum State{UNHOMED,SEEK_X,BACK_X,REL_X,LATCH_X,SEEK_Y,BACK_Y,REL_Y,LATCH_Y,HOMED,MOVING,FAULT};
void enter(State s);
State state=UNHOMED;
const char* stateName[]={"UNHOMED","SEEK_X","BACK_X","REL_X","LATCH_X","SEEK_Y","BACK_Y","REL_Y","LATCH_Y","HOMED","MOVING","FAULT"};
int32_t px=0,py=0,tx=0,ty=0,ax=0,ay=0,total=0,done=0,errX=0,errY=0,dirX=0,dirY=0;
uint32_t lastStep=0,homeSteps=0,stateMs=0,lastLog=0;bool lastHome=false,lastReset=false,positionValid=false;
char line[64];uint8_t nline=0;bool overflowLine=false;

bool pressed(uint8_t p){return digitalRead(p)==LOW;}
void enable(bool active){digitalWrite(EN,active?LOW:HIGH);}
void status(){
 Serial.print("POS state=");Serial.print(stateName[state]);Serial.print(" valid=");Serial.print(positionValid?1:0);
 Serial.print(" x_steps=");Serial.print(px);Serial.print(" y_steps=");Serial.print(py);
 Serial.print(" x_mm=");Serial.print(px/STEPS_PER_MM,2);Serial.print(" y_mm=");Serial.println(py/STEPS_PER_MM,2);
}
void enter(State s){
 state=s;stateMs=millis();homeSteps=0;lastStep=micros();
 Serial.print("STATE ");Serial.println(stateName[s]);
}
void fault(const char* why){enable(false);digitalWrite(XS,LOW);digitalWrite(YS,LOW);positionValid=false;enter(FAULT);Serial.print("FAULT ");Serial.println(why);}
bool conflicting(){return (pressed(XMIN)&&pressed(XMAX))||(pressed(YMIN)&&pressed(YMAX));}
bool pulseDue(uint32_t interval){uint32_t now=micros();if((uint32_t)(now-lastStep)<interval)return false;lastStep=now;return true;}
void dirs(int x,int y){if(x)digitalWrite(XD,x>0?HIGH:LOW);if(y)digitalWrite(YD,y>0?HIGH:LOW);delayMicroseconds(5);}
void pulse(bool x,bool y){
 if(x)digitalWrite(XS,HIGH);
 if(y)digitalWrite(YS,HIGH);
 delayMicroseconds(5);
 if(x)digitalWrite(XS,LOW);
 if(y)digitalWrite(YS,LOW);
}
void home(){
 if(state==FAULT||state==MOVING||state==SEEK_X||state==BACK_X||state==REL_X||state==LATCH_X||state==SEEK_Y||state==BACK_Y||state==REL_Y||state==LATCH_Y){Serial.println("HOME_REJECTED busy_or_fault");return;}
 if(pressed(ESTOP)||conflicting()){fault("INTERLOCK");return;}
 positionValid=false;enable(true);dirs(-1,0);enter(SEEK_X);
}
void resetFault(){
 if(pressed(ESTOP)||conflicting()){Serial.println("RESET_REJECTED");return;}
 enable(false);positionValid=false;enter(UNHOMED);Serial.println("RESET_OK REQUIRE_HOME");
}
void homeTick(){
 bool x=state>=SEEK_X&&state<=LATCH_X;
 bool y=state>=SEEK_Y&&state<=LATCH_Y;if(!x&&!y)return;
 uint8_t minp=x?XMIN:YMIN,maxp=x?XMAX:YMAX;
 State seek=x?SEEK_X:SEEK_Y,back=x?BACK_X:BACK_Y,release=x?REL_X:REL_Y,latch=x?LATCH_X:LATCH_Y;
 if(state==seek){
   if(pressed(minp)){dirs(x?1:0,y?1:0);enter(back);return;}
   if(homeSteps>=MAX_HOME_STEPS){fault(x?"X_HOME_TIMEOUT":"Y_HOME_TIMEOUT");return;}
   if(pulseDue(SEEK_US)){pulse(x,y);homeSteps++;}
 }else if(state==back){
   if(pressed(maxp)){fault("BACKOFF_MAX_LIMIT");return;}
   if(homeSteps>=BACKOFF_STEPS){enter(release);return;}
   if(pulseDue(BACKOFF_US)){pulse(x,y);homeSteps++;}
 }else if(state==release){
   if(!pressed(minp)){dirs(x?-1:0,y?-1:0);enter(latch);return;}
   if((uint32_t)(millis()-stateMs)>10000){fault("HOME_SWITCH_STUCK");return;}
 }else if(state==latch){
   if(pressed(minp)){
    if(x){px=0;dirs(0,-1);enter(SEEK_Y);}
    else{py=0;positionValid=true;enter(HOMED);Serial.println("HOME_DONE X0 Y0 RELEASE_HOME_SWITCHES");}
    return;
   }
   if(homeSteps>=300){fault("HOME_RELATCH_TIMEOUT");return;}
   if(pulseDue(LATCH_US)){pulse(x,y);homeSteps++;}
 }
}
bool parseMove(const char* s,float& x,float& y){
 char* end; x=strtof(s,&end);if(end==s||!isfinite(x))return false;
 if(*end!=' ')return false;
 while(*end==' ')end++;
 const char* ystart=end;y=strtof(ystart,&end);
 while(*end==' ')end++;
 return end!=ystart&&!*end&&isfinite(y)&&x>=0&&x<=MAX_STEPS/STEPS_PER_MM&&y>=0&&y<=MAX_STEPS/STEPS_PER_MM;
}
void moveTo(float mmx,float mmy){
 if(state!=HOMED||!positionValid){Serial.println("MOVE_REJECTED HOME_REQUIRED");return;}
 if(pressed(ESTOP)||conflicting()){fault("MOVE_INTERLOCK");return;}
 int32_t nx=lroundf(mmx*STEPS_PER_MM),ny=lroundf(mmy*STEPS_PER_MM);
 if(nx<0||nx>MAX_STEPS||ny<0||ny>MAX_STEPS){Serial.println("MOVE_REJECTED SOFT_LIMIT");return;}
 tx=nx;ty=ny;int32_t dx=tx-px,dy=ty-py;
 ax=abs(dx);ay=abs(dy);total=max(ax,ay);dirX=dx>0?1:dx<0?-1:0;dirY=dy>0?1:dy<0?-1:0;
 if(!total){Serial.println("MOVE_DONE ZERO_DISTANCE");return;}
 done=errX=errY=0;enable(true);dirs(dirX,dirY);enter(MOVING);
}
void moveTick(){
 if(!pulseDue(MOVE_US))return;
 errX+=ax;errY+=ay;bool sx=errX>=total,sy=errY>=total;
 if(sx)errX-=total;
 if(sy)errY-=total;
 // Direction-sensitive hard switches; a home switch may remain active for only 20 outward pulses.
 if(sx&&((dirX<0&&pressed(XMIN))||(dirX>0&&pressed(XMAX))||(dirX>0&&px>20&&pressed(XMIN)))){fault("X_LIMIT");return;}
 if(sy&&((dirY<0&&pressed(YMIN))||(dirY>0&&pressed(YMAX))||(dirY>0&&py>20&&pressed(YMIN)))){fault("Y_LIMIT");return;}
 if((sx&&(px+dirX<0||px+dirX>MAX_STEPS))||(sy&&(py+dirY<0||py+dirY>MAX_STEPS))){fault("SOFT_LIMIT");return;}
 pulse(sx,sy);if(sx)px+=dirX;if(sy)py+=dirY;done++;
 if(done==total){
  if(px!=tx||py!=ty){fault("DDA_MISMATCH");return;}
  enter(HOMED);Serial.print("MOVE_DONE ");status();
 }
}
void command(char* c){
 float x,y;
 if(!strcmp(c,"HOME"))home();else if(!strcmp(c,"RESET"))resetFault();
 else if(!strcmp(c,"STOP")){fault("STOP_REHOME_REQUIRED");}
 else if(!strcmp(c,"STATUS"))status();
 else if(!strncmp(c,"MOVE ",5)){if(parseMove(c+5,x,y))moveTo(x,y);else Serial.println("MOVE_REJECTED INVALID_OR_SOFT_LIMIT");}
 else Serial.println("CMD HOME|RESET|MOVE x_mm y_mm (0..40)|STOP|STATUS");
}
void serialService(){while(Serial.available()){
 char c=(char)Serial.read();if(c=='\r')continue;
 if(c=='\n'){if(!overflowLine){line[nline]='\0';command(line);}else Serial.println("ERR long");nline=0;overflowLine=false;}
 else if(nline<sizeof(line)-1&&!overflowLine)line[nline++]=c;else overflowLine=true;
}}
void setup(){
 const uint8_t outs[]={XS,XD,YS,YD,EN,RUN_LED,FAULT_LED};for(uint8_t p:outs)pinMode(p,OUTPUT);
 const uint8_t ins[]={XMIN,XMAX,YMIN,YMAX,ESTOP,HOME_BTN,RESET_BTN};for(uint8_t p:ins)pinMode(p,INPUT_PULLUP);
 enable(false);digitalWrite(XS,LOW);digitalWrite(YS,LOW);Serial.begin(115200);
 uint32_t started=millis();while(!Serial&&(uint32_t)(millis()-started)<1500)delay(10);
 lastHome=pressed(HOME_BTN);lastReset=pressed(RESET_BTN);
 Serial.println("PICO_XY_READY open-loop virtual position; REQUIRE_HOME; manual simulated limit switches");
}
void loop(){
 if((pressed(ESTOP)||conflicting())&&state!=FAULT)fault("E_STOP_OR_CONFLICT");
 bool h=pressed(HOME_BTN),r=pressed(RESET_BTN);
 if(r&&!lastReset)resetFault();
 if(h&&!lastHome&&!pressed(ESTOP))home();
 lastHome=h;lastReset=r;
 serialService();
 if(state==MOVING)moveTick();else homeTick();
 digitalWrite(RUN_LED,state==MOVING||(state>=SEEK_X&&state<=LATCH_Y)?HIGH:LOW);
 digitalWrite(FAULT_LED,state==FAULT?HIGH:LOW);
 if((uint32_t)(millis()-lastLog)>=1000){lastLog=millis();status();}
}
