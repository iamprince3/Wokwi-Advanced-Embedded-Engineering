#include <Arduino.h>
// Educational synthetic 4-cell monitor. No connection to real cells or HV system.
const uint8_t CELL[4]={PA0,PA1,PA2,PA3};
const uint8_t TEMP=PA4,FAN=PA6,READY=PB0,ALARM=PB1,RESET_PIN=PB12;
enum Reason : uint8_t { OK, UV, OV, HOT, SENSOR };
struct Sample { int16_t c[4]; int16_t t; bool valid; };
struct Monitor { Reason fault; uint8_t good; };
struct Decision { bool permit; uint8_t fan; uint16_t spread; uint8_t soc; };
int clampI(int v,int lo,int hi){return v<lo?lo:(v>hi?hi:v);}
int16_t mv(uint16_t adc,int16_t offset){return clampI(2500+(int32_t)adc*2000/1023+offset,2000,5000);}
int16_t tc(uint16_t adc){return -10+(int32_t)adc*100/1023;}
bool validRaw(uint16_t raw){return raw>2 && raw<1021;}
Decision evaluate(Monitor &m,const Sample &s,bool reset){
  int16_t lo=s.c[0],hi=s.c[0]; int32_t total=0;
  for(uint8_t i=0;i<4;i++){if(s.c[i]<lo)lo=s.c[i];if(s.c[i]>hi)hi=s.c[i];total+=s.c[i];}
  Reason now=!s.valid?SENSOR:(lo<3000?UV:(hi>4250?OV:(s.t>=55?HOT:OK)));
  bool healthy=s.valid && lo>=3100 && hi<=4150 && s.t<=49;
  if(now!=OK){m.fault=now;m.good=0;}
  else if(healthy){if(m.good<3)m.good++;}
  else m.good=0;
  if(reset && m.good>=3 && healthy)m.fault=OK;
  uint16_t spread=hi-lo;
  int fan=clampI((s.t-30)*9+(spread>150?35:0),0,255);
  if(m.fault==HOT || m.fault==SENSOR)fan=255;
  Decision d={m.fault==OK && now==OK,(uint8_t)fan,spread,(uint8_t)clampI((total/4-3000)*100/1200,0,100)};
  return d;
}
Monitor state={OK,0};
int16_t offsetMv[4]={0,0,0,0};
uint16_t assertN=0, assertPass=0;
void ck(bool pass){assertN++;if(pass)assertPass++;}
void selfTest(){
  assertN=assertPass=0;
  Monitor m={OK,0}; Sample s={{3700,3700,3700,3700},25,true};
  ck(evaluate(m,s,false).permit); ck(evaluate(m,s,false).soc==58);
  s.c[0]=2999; ck(!evaluate(m,s,false).permit && m.fault==UV);
  s.c[0]=3099; ck(!evaluate(m,s,true).permit);
  s.c[0]=3700; ck(!evaluate(m,s,true).permit);ck(!evaluate(m,s,true).permit);
  ck(evaluate(m,s,true).permit);
  s.c[1]=4251; ck(!evaluate(m,s,false).permit && m.fault==OV);
  s.c[1]=3700;s.t=55;ck(evaluate(m,s,false).fan==255 && m.fault==HOT);
  s.t=25;s.valid=false;ck(!evaluate(m,s,true).permit && m.fault==SENSOR);
  ck(mv(0,0)==2500 && mv(1023,0)==4500);
  ck(mv(512,100)-mv(512,0)==100);
  ck(tc(0)==-10 && tc(1023)==90);ck(!validRaw(0)&&validRaw(512)&&!validRaw(1023));
  m={OK,0};s={{3600,3900,3700,3700},43,true};ck(evaluate(m,s,false).spread==300 && evaluate(m,s,false).fan==152);
  Serial.print("SELFTEST ");Serial.print(assertPass);Serial.print("/");Serial.println(assertN);
}
const char* reason(Reason r){switch(r){case UV:return "UV";case OV:return "OV";case HOT:return "HOT";case SENSOR:return "SENSOR";default:return "OK";}}
uint32_t nextRead=0,nextLog=0; bool prevButton=false;uint32_t buttonSince=0;bool resetIssued=false;
char command[32];uint8_t lineN=0;
void parseCommands(){
 while(Serial.available()){
  char c=Serial.read();if(c=='\r')continue;
  if(c=='\n'){
   command[lineN]=0;
   if(command[0]=='t')selfTest();
   else if(command[0]=='c'){
    int ch=0,off=0;
    if(sscanf(command+1,"%d %d",&ch,&off)==2 && ch>=1 && ch<=4 && off>=-100 && off<=100){
      offsetMv[ch-1]=off;Serial.println("CALIBRATION ACCEPTED (synthetic mV)");
    }else Serial.println("USE c 1..4 -100..100");
   }else Serial.println("COMMANDS: t | c channel offset_mV");
   lineN=0;
  }else if(lineN<sizeof(command)-1)command[lineN++]=c;
 }
}
void setup(){
 Serial.begin(115200);analogReadResolution(10);analogWriteResolution(8);
 for(uint8_t i=0;i<4;i++)pinMode(CELL[i],INPUT_ANALOG);
 pinMode(TEMP,INPUT_ANALOG);pinMode(FAN,OUTPUT);pinMode(READY,OUTPUT);pinMode(ALARM,OUTPUT);pinMode(RESET_PIN,INPUT_PULLUP);
 digitalWrite(READY,LOW);digitalWrite(ALARM,LOW);analogWrite(FAN,0);
 Serial.println("BMS-4 | ADC1 synthetic monitor | 2500..4500 mV, -10..90 C");selfTest();
}
void loop(){
 parseCommands();uint32_t n=millis();bool pressed=digitalRead(RESET_PIN)==LOW;
 if(pressed!=prevButton){buttonSince=n;prevButton=pressed;resetIssued=false;}
 if((int32_t)(n-nextRead)<0)return;nextRead=n+100;
 Sample s={{0,0,0,0},0,true};
 for(uint8_t i=0;i<4;i++){uint16_t a=analogRead(CELL[i]);s.c[i]=mv(a,offsetMv[i]);s.valid=s.valid&&validRaw(a);}
 uint16_t a=analogRead(TEMP);s.t=tc(a);s.valid=s.valid&&validRaw(a);
 bool reset=pressed&&!resetIssued&&(uint32_t)(n-buttonSince)>=30;
 if(reset)resetIssued=true;
 Decision d=evaluate(state,s,reset);
 digitalWrite(READY,d.permit?HIGH:LOW);digitalWrite(ALARM,d.permit?LOW:HIGH);analogWrite(FAN,d.fan);
 if((int32_t)(n-nextLog)>=0){nextLog=n+500;Serial.print("CELL mV ");
 for(uint8_t i=0;i<4;i++){Serial.print(s.c[i]);Serial.print(" ");}
 Serial.print("| T C ");Serial.print(s.t);Serial.print(" | spread mV ");Serial.print(d.spread);
 Serial.print(" | SOC estimate % ");Serial.print(d.soc);Serial.print(" | FAN PWM ");Serial.print(d.fan);
 Serial.print(" | permit ");Serial.print(d.permit);Serial.print(" | fault ");Serial.println(reason(state.fault));}
}
