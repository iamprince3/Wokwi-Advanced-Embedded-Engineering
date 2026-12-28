#include <Arduino.h>
// One Mega, two physical simulator UARTs wired TTL cross-over. No RS485 electrical layer.
const uint32_t BAUD=9600, T15=1719,T35=4011, TIMEOUT=250000;
const uint8_t SLAVE=1, LED_ACT=22,LED_OK=23,LED_ERR=24;
uint16_t regs[4]={0,0,0,0};
enum Error : uint8_t { RESP, DROP, EXCEPTION };
struct Rx {uint8_t b[64];uint8_t n;uint32_t last;bool bad;};
enum Event:uint8_t {NONE,FRAME,DISCARD};
uint8_t buildResponse(const uint8_t*,uint8_t,uint8_t*,uint16_t*,Error&);
Event pollRx(HardwareSerial&,Rx&);
void clearRx(Rx&);
uint16_t crc16(const uint8_t*p,uint8_t n){uint16_t c=0xFFFF;while(n--){c^=*p++;for(uint8_t k=0;k<8;k++)c=(c&1)?((c>>1)^0xA001):(c>>1);}return c;}
uint16_t be(const uint8_t*p){return ((uint16_t)p[0]<<8)|p[1];}
uint8_t appendCrc(uint8_t*p,uint8_t n){uint16_t c=crc16(p,n);p[n++]=c&255;p[n++]=c>>8;return n;}
bool crcOK(const uint8_t*p,uint8_t n){return n>=4 && crc16(p,n-2)==((uint16_t)p[n-2]|((uint16_t)p[n-1]<<8));}
uint8_t buildResponse(const uint8_t*p,uint8_t n,uint8_t*out,uint16_t*r,Error &kind){
 kind=DROP;if(n!=8||!crcOK(p,n)||p[0]!=SLAVE)return 0;
 out[0]=p[0];out[1]=p[1];uint16_t addr=be(p+2),arg=be(p+4);uint8_t len=0;
 if(p[1]==3){
  if(arg<1||arg>4){out[1]|=0x80;out[2]=3;kind=EXCEPTION;len=3;}
  else if(addr>=4||arg>4-addr){out[1]|=0x80;out[2]=2;kind=EXCEPTION;len=3;}
  else{out[2]=arg*2;len=3;for(uint8_t j=0;j<arg;j++){uint16_t x=r[addr+j];out[len++]=x>>8;out[len++]=x&255;}kind=RESP;}
 }else if(p[1]==6){
  if(addr==0||addr>=4){out[1]|=0x80;out[2]=2;kind=EXCEPTION;len=3;}
  else{r[addr]=arg;for(uint8_t j=2;j<6;j++)out[j]=p[j];len=6;kind=RESP;}
 }else{out[1]|=0x80;out[2]=1;kind=EXCEPTION;len=3;}
 return appendCrc(out,len);
}
Rx serverRx={{0},0,0,false},clientRx={{0},0,0,false};
Event pollRx(HardwareSerial &port,Rx &r){
 uint32_t now=micros();
 if(r.n && (uint32_t)(now-r.last)>=T35)return r.bad?DISCARD:FRAME;
 while(port.available()){
  now=micros();uint8_t x=port.read();
  if(r.n && (uint32_t)(now-r.last)>T15)r.bad=true;
  if(r.n<sizeof(r.b))r.b[r.n++]=x;else r.bad=true;
  r.last=now;
 }
 return NONE;
}
void clearRx(Rx&r){r.n=0;r.bad=false;r.last=0;}
void printHex(const uint8_t*b,uint8_t n){for(uint8_t j=0;j<n;j++){if(b[j]<16)Serial.print('0');Serial.print(b[j],HEX);Serial.print(' ');}Serial.println();}
uint8_t req[8],expFunc=3;uint16_t expAddr=0,expArg=0;uint32_t sent=0,notBefore=0;bool pending=false;
uint16_t okN=0,errN=0,timeoutN=0,exceptionN=0;char expect='r';
void result(bool ok,const char* msg){Serial.print(msg);Serial.print(" | expected scenario ");Serial.print(expect);Serial.print(" | ok ");Serial.print(okN);Serial.print(" errors ");Serial.print(errN);Serial.print(" timeout ");Serial.print(timeoutN);Serial.print(" exception ");Serial.println(exceptionN);digitalWrite(LED_OK,ok?HIGH:LOW);digitalWrite(LED_ERR,ok?LOW:HIGH);pending=false;notBefore=micros()+T35;}
void sendRequest(char cmd){
 if(pending||(int32_t)(micros()-notBefore)<0){Serial.println("BUSY; retry after transaction");return;}
 expect=cmd;uint8_t addr=cmd=='a'?2:1,fn=cmd=='w'?6:3;uint16_t start=cmd=='e'?9:(cmd=='w'?1:0),qty=cmd=='w'?0x1234:2;
 req[0]=addr;req[1]=fn;req[2]=start>>8;req[3]=start;req[4]=qty>>8;req[5]=qty;appendCrc(req,6);
 if(cmd=='c')req[7]^=0x01;
 expFunc=fn;expAddr=start;expArg=qty;uint8_t len=cmd=='t'?4:8;
 clearRx(clientRx);Serial.print("CLIENT TX ");printHex(req,len);
 Serial1.write(req,len);sent=micros();pending=true;
 digitalWrite(LED_OK,LOW);digitalWrite(LED_ERR,LOW);
}
void selfTest(){
 uint8_t p[8]={1,3,0,0,0,2,0,0},out[64];Error kind;uint16_t r[4]={0x1234,0xABCD,0,0};
 uint8_t n=appendCrc(p,6);uint8_t pass=0,total=0;
 #define CHECK(x) do{++total;if(x)++pass;}while(0)
 CHECK(n==8&&p[6]==0xC4&&p[7]==0x0B);CHECK(crcOK(p,8));
 uint8_t k=buildResponse(p,8,out,r,kind);CHECK(k==9&&kind==RESP&&out[2]==4&&be(out+3)==0x1234&&be(out+5)==0xABCD&&crcOK(out,k));
 p[7]^=1;CHECK(buildResponse(p,8,out,r,kind)==0&&kind==DROP);p[7]^=1;
 p[0]=2;appendCrc(p,6);CHECK(buildResponse(p,8,out,r,kind)==0&&kind==DROP);
 p[0]=1;p[3]=9;appendCrc(p,6);CHECK(buildResponse(p,8,out,r,kind)==5&&kind==EXCEPTION&&out[2]==2);
 p[3]=0;p[5]=0;appendCrc(p,6);CHECK(buildResponse(p,8,out,r,kind)==5&&out[2]==3);
 p[1]=6;p[3]=1;p[4]=0x56;p[5]=0x78;appendCrc(p,6);CHECK(buildResponse(p,8,out,r,kind)==8&&r[1]==0x5678);
 p[3]=0;appendCrc(p,6);CHECK(buildResponse(p,8,out,r,kind)==5&&out[2]==2);
 p[1]=0x55;appendCrc(p,6);CHECK(buildResponse(p,8,out,r,kind)==5&&out[2]==1);
 CHECK(buildResponse(p,4,out,r,kind)==0);
 Serial.print("SELFTEST ");Serial.print(pass);Serial.print("/");Serial.println(total);
}
const char* cmds="rwcaet";uint8_t autoIndex=0;bool autoMode=true;uint32_t nextAuto=0;
void setup(){Serial.begin(115200);Serial1.begin(BAUD,SERIAL_8N2);Serial2.begin(BAUD,SERIAL_8N2);pinMode(LED_ACT,OUTPUT);pinMode(LED_OK,OUTPUT);pinMode(LED_ERR,OUTPUT);selfTest();nextAuto=millis()+500;Serial.println("MODBUS RTU 9600 8N2 | UART1<->UART2 fixture | r read, w write, c corrupt, a wrong address, e exception, t truncated, s auto, h selftest");}
void loop(){
 regs[0]=analogRead(A0);digitalWrite(LED_ACT,regs[1]?HIGH:LOW);
 if(Serial.available()){char c=Serial.read();if(c=='s'){autoMode=true;autoIndex=0;nextAuto=millis()+100;}else if(c=='h')selfTest();else if(c=='r'||c=='w'||c=='c'||c=='a'||c=='e'||c=='t'){autoMode=false;sendRequest(c);}}
 Event se=pollRx(Serial2,serverRx);
 if(se!=NONE){Serial.print("SERVER RX ");printHex(serverRx.b,serverRx.n);
  uint8_t out[64];Error kind;uint8_t n=se==FRAME?buildResponse(serverRx.b,serverRx.n,out,regs,kind):0;
  if(n){Serial.print("SERVER TX ");printHex(out,n);Serial2.write(out,n);}else Serial.println("SERVER DROP");
  clearRx(serverRx);}
 Event ce=pollRx(Serial1,clientRx);
 if(ce!=NONE){Serial.print("CLIENT RX ");printHex(clientRx.b,clientRx.n);
  if(pending){bool base=ce==FRAME&&crcOK(clientRx.b,clientRx.n)&&clientRx.b[0]==SLAVE;
   if(base&&clientRx.n==5&&clientRx.b[1]==(expFunc|0x80)){exceptionN++;result(expect=='e'&&clientRx.b[2]==2,"EXCEPTION");}
   else if(base&&clientRx.b[1]==expFunc&&((expFunc==3&&clientRx.n==3+2*expArg+2&&clientRx.b[2]==2*expArg)||(expFunc==6&&clientRx.n==8&&be(clientRx.b+2)==expAddr&&be(clientRx.b+4)==expArg))){okN++;result(expect=='r'||expect=='w',"VALID RESPONSE");}
   else{errN++;result(false,"INVALID RESPONSE");}}
  clearRx(clientRx);}
 if(pending&&(uint32_t)(micros()-sent)>=TIMEOUT){timeoutN++;result(expect=='c'||expect=='a'||expect=='t',"TIMEOUT");}
 if(autoMode&&!pending&&(int32_t)(millis()-nextAuto)>=0){if(autoIndex<6){sendRequest(cmds[autoIndex++]);nextAuto=millis()+800;}else{autoMode=false;Serial.println("FIXTURE COMPLETE; use serial commands to repeat");}}
}
