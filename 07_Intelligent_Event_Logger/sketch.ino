struct Event;
struct Chain;
/*
 * Intelligent Event Data Logger | educational ESP32 + virtual SPI microSD
 * All event data are simulated. No claim of physical power-loss resilience.
 * Host: g++ -std=c++11 -DHOST_TEST -x c++ sketch.ino -o test && ./test
 */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#ifndef HOST_TEST
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#else
#include <cassert>
#include <iostream>
#endif

enum EventCode : uint8_t { BOOT=1, BUTTON_EDGE=2, TEST_EVENT=3, OVERFLOW=4 };
struct Event {
  uint32_t seq, boot, ms;
  uint8_t code;
  int32_t value;
};
static const size_t RECORD_BYTES=88;
static const uint8_t QUEUE_CAPACITY=8;
static const uint32_t RECORD_LIMIT=512;

uint32_t crc32(const char *data) {
  uint32_t c=0xffffffffUL;
  while (*data) {
    c ^= (uint8_t)*data++;
    for (uint8_t i=0; i<8; ++i) c=(c>>1)^((c&1U)?0xedb88320UL:0U);
  }
  return c ^ 0xffffffffUL;
}
bool encodeRecord(const Event &e, char *out, size_t capacity) {
  char prefix[RECORD_BYTES];
  int n=snprintf(prefix,sizeof prefix,"%lu,%lu,%lu,%u,%ld",
      (unsigned long)e.seq,(unsigned long)e.boot,(unsigned long)e.ms,
      (unsigned)e.code,(long)e.value);
  if(n<=0 || (size_t)n>=sizeof prefix)return false;
  n=snprintf(out,capacity,"%s,%08lX",prefix,(unsigned long)crc32(prefix));
  return n>0 && (size_t)n<capacity;
}
bool validCode(uint8_t code) { return code>=BOOT && code<=OVERFLOW; }
bool decodeRecord(const char *line, Event &e) {
  unsigned long seq,boot,ms,crc; unsigned code; long val; int consumed=0;
  if(!line || strlen(line)>=RECORD_BYTES)return false;
  if(sscanf(line,"%lu,%lu,%lu,%u,%ld,%8lx%n",&seq,&boot,&ms,&code,&val,&crc,&consumed)!=6 ||
     consumed<=0 || line[consumed]!='\0' ||
     seq==0 || boot==0 || seq>UINT32_MAX || boot>UINT32_MAX || ms>UINT32_MAX ||
     code>255 || !validCode((uint8_t)code) || val<INT32_MIN || val>INT32_MAX ||
     crc>UINT32_MAX) return false;
  Event candidate={(uint32_t)seq,(uint32_t)boot,(uint32_t)ms,(uint8_t)code,(int32_t)val};
  char canonical[RECORD_BYTES];
  if(!encodeRecord(candidate,canonical,sizeof canonical)||strcmp(canonical,line)!=0)return false;
  e=candidate;
  return true;
}
struct Chain {
  uint32_t count=0, seq=0, boot=0, ms=0;
  bool accept(const Event &e) {
    if(count>=RECORD_LIMIT || e.seq!=seq+1 || !validCode(e.code)) return false;
    if(e.code==BOOT) {
      if(e.boot!=boot+1 || e.value!=0) return false;
    } else if(boot==0 || e.boot!=boot || e.ms<ms ||
              (e.code==OVERFLOW && e.value<=0) ||
              (e.code==BUTTON_EDGE && e.value!=1)) return false;
    ++count;seq=e.seq;boot=e.boot;ms=e.ms;
    return true;
  }
};
struct Pending { uint32_t ms; uint8_t code; int32_t value; };
struct Ring {
  Pending a[QUEUE_CAPACITY]={};
  uint8_t head=0,size=0;
  uint32_t dropped=0;
  bool put(Pending p) {
    if(size==QUEUE_CAPACITY) { if(dropped<INT32_MAX)++dropped; return false; }
    a[(head+size)%QUEUE_CAPACITY]=p;++size;return true;
  }
  bool peek(Pending &p) const { if(!size)return false;p=a[head];return true; }
  bool pop(Pending &p) {if(!peek(p))return false;head=(head+1)%QUEUE_CAPACITY;--size;return true;}
};
#ifndef HOST_TEST
static const uint8_t PIN_CS=5, PIN_SCK=18, PIN_MISO=19, PIN_MOSI=23, PIN_BTN=25, PIN_OK=26, PIN_FAULT=27;
static const char LOG_PATH[]="/events.csv";
Ring queue;
Chain chain;
bool healthy=false;
uint32_t lastFlush=0, changedAt=0, lastCommitAt=0, rawChanges=0;
bool lastRaw=false, stable=false;
uint32_t accepted=0, droppedTotal=0;
bool scanFile(Chain &result, bool dump);
bool commitEvent(uint8_t code,uint32_t capturedMs,int32_t value);
void fail(const char *msg);
void enqueue(uint8_t code,int32_t value);
void drainOne();
void drainAll();
void handleCommand(char ch);

void fail(const char *msg) {
  healthy=false;digitalWrite(PIN_FAULT,HIGH);digitalWrite(PIN_OK,LOW);
  Serial.print("FAULT: ");Serial.println(msg);
}
bool scanFile(Chain &result,bool dump) {
  result=Chain();
  if(!SD.exists(LOG_PATH))return true;
  File f=SD.open(LOG_PATH,FILE_READ);
  if(!f)return false;
  char line[RECORD_BYTES]; size_t n=0;
  bool valid=true;
  while(f.available()) {
    int b=f.read();
    if(b<0){valid=false;break;}
    if(b=='\n') {
      line[n]='\0';Event e;
      if(!decodeRecord(line,e)||!result.accept(e)){valid=false;break;}
      if(dump){Serial.print("RECORD ");Serial.println(line);}
      n=0;
    } else {
      // Canonical records use LF only; never silently ignore malformed bytes.
      if(b=='\r'||n>=sizeof(line)-1){valid=false;break;}
      line[n++]=(char)b;
    }
  }
  if(n!=0)valid=false; // torn last record, fail closed (no destructive repair)
  f.close();
  return valid;
}
bool commitEvent(uint8_t code,uint32_t capturedMs,int32_t value) {
  if(!healthy)return false;
  if(chain.count>=RECORD_LIMIT){fail("LOG FULL; preserved");return false;}
  Event e={chain.seq+1, (code==BOOT)?(chain.boot+1):chain.boot,capturedMs,code,value};
  Chain proposal=chain;
  if(!proposal.accept(e)){fail("CHRONOLOGY/CODE REJECTED");return false;}
  char line[RECORD_BYTES+2];
  if(!encodeRecord(e,line,sizeof line-1)){fail("ENCODING");return false;}
  size_t n=strlen(line);line[n++]='\n';line[n]='\0';
  File f=SD.open(LOG_PATH,FILE_APPEND);
  if(!f){fail("OPEN APPEND");return false;}
  size_t written=f.write((const uint8_t*)line,n);
  f.flush();f.close();
  if(written!=n){fail("SHORT WRITE; inspect card");return false;}
  // Verify reopened file against expected complete chain, not merely write return.
  Chain observed;
  if(!scanFile(observed,false)||observed.count!=proposal.count||observed.seq!=proposal.seq||
      observed.boot!=proposal.boot||observed.ms!=proposal.ms) {
    fail("REOPEN VERIFY FAILED");return false;
  }
  chain=proposal;
  lastCommitAt=millis();
  Serial.print("COMMIT ");Serial.print(line);
  return true;
}
void enqueue(uint8_t code,int32_t value) {
  if(!healthy){Serial.println("REJECT: logger fault");return;}
  if(queue.put(Pending{millis(),code,value}))++accepted;
  else {++droppedTotal;Serial.println("DROP_NEWEST");}
}
void drainOne() {
  if(!healthy)return;
  Pending p;
  if(queue.peek(p)) {
    if(commitEvent(p.code,p.ms,p.value))queue.pop(p);
  } else if(queue.dropped) {
    // Drop count summary follows retained input chronology.
    uint32_t d=queue.dropped;
    if(commitEvent(OVERFLOW,millis(),(int32_t)d))queue.dropped=0;
  }
}
void drainAll() {
  while(healthy&&(queue.size||queue.dropped))drainOne();
}
void handleCommand(char ch) {
  if(ch=='E'||ch=='e')enqueue(TEST_EVENT,42);
  else if(ch=='B'||ch=='b') {
    // Controlled burst, 12 events queued without a drain between them.
    for(uint8_t k=0;k<12;++k)enqueue(TEST_EVENT,k);
  } else if(ch=='V'||ch=='v') {
    drainAll();
    Chain observed;
    bool valid=scanFile(observed,true);
    Serial.print("VERIFY ");Serial.print(valid?"PASS":"FAIL");Serial.print(" records=");
    Serial.print(observed.count);Serial.print(" last_seq=");Serial.print(observed.seq);
    Serial.print(" boot=");Serial.println(observed.boot);
    if(!valid || observed.seq!=chain.seq)fail("VERIFY CHAIN");
  } else if(ch=='S'||ch=='s') {
    Serial.print("STATUS health=");Serial.print(healthy?"OK":"FAULT");
    Serial.print(" queued=");Serial.print(queue.size);Serial.print(" accepted=");Serial.print(accepted);
    Serial.print(" dropped_session=");Serial.print(droppedTotal);Serial.print(" committed=");
    Serial.println(chain.count);
  } else if(ch=='R'||ch=='r') {
    drainAll();if(healthy){Serial.println("SOFT RESET: SD closed");Serial.flush();ESP.restart();}
    else Serial.println("RESET refused while logger fault");
  } else if(ch!='\r'&&ch!='\n')Serial.println("Commands E test | B burst | V verify | S status | R soft reset");
}
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BTN,INPUT_PULLUP);pinMode(PIN_OK,OUTPUT);pinMode(PIN_FAULT,OUTPUT);
  digitalWrite(PIN_OK,LOW);digitalWrite(PIN_FAULT,LOW);
  lastRaw=stable=(digitalRead(PIN_BTN)==LOW);
  changedAt=millis();
  SPI.begin(PIN_SCK,PIN_MISO,PIN_MOSI,PIN_CS);
  if(!SD.begin(PIN_CS,SPI,4000000)) { fail("SD INIT");return; }
  if(!scanFile(chain,false)){fail("EXISTING JOURNAL INVALID; left untouched");return;}
  healthy=true;
  if(!commitEvent(BOOT,millis(),0))return;
  Serial.println("LOGGER READY: E test | B burst | V verify | S status | R soft reset");
}
void loop() {
  const uint32_t now=millis();
  bool raw=(digitalRead(PIN_BTN)==LOW);
  if(raw!=lastRaw){lastRaw=raw;changedAt=now;++rawChanges;}
  if(raw!=stable && (uint32_t)(now-changedAt)>=35) {
    stable=raw;
    if(stable)enqueue(BUTTON_EDGE,1);
  }
  // Bounded UART work keeps button handling responsive.
  for(uint8_t k=0; k<16 && Serial.available(); ++k)handleCommand((char)Serial.read());
  if((uint32_t)(now-lastFlush)>=150){lastFlush=now;drainOne();}
  digitalWrite(PIN_OK,healthy && (uint32_t)(now-lastCommitAt)<250);
  delay(5);
}
#else
int main() {
  unsigned tests=0;
  auto ck=[&](bool b){assert(b);++tests;};
  ck(crc32("123456789")==0xcbf43926UL);
  Event source={1,1,0,BOOT,0},decoded;char line[RECORD_BYTES];
  ck(encodeRecord(source,line,sizeof line));ck(decodeRecord(line,decoded));
  ck(decoded.seq==1&&decoded.boot==1&&decoded.code==BOOT);
  char original[RECORD_BYTES];strcpy(original,line);line[2]='9';ck(!decodeRecord(line,decoded));strcpy(line,original);
  ck(!decodeRecord("1,1,0,1,0,00000000",decoded));ck(!decodeRecord("1,1,0,1,0,00000000extra",decoded));
  Chain c;ck(c.accept(source));ck(c.accept(Event{2,1,100,BUTTON_EDGE,1}));
  ck(!c.accept(Event{2,1,120,TEST_EVENT,0}));ck(!c.accept(Event{3,1,99,TEST_EVENT,0}));
  ck(!c.accept(Event{3,2,1,TEST_EVENT,0}));ck(!c.accept(Event{3,2,1,BOOT,1}));
  ck(c.accept(Event{3,2,1,BOOT,0}));ck(c.accept(Event{4,2,1,TEST_EVENT,42}));
  ck(!c.accept(Event{5,2,2,OVERFLOW,0}));ck(c.accept(Event{5,2,2,OVERFLOW,4}));
  Ring q;for(int k=0;k<12;++k)ck(q.put(Pending{(uint32_t)k,TEST_EVENT,k})==(k<8));
  ck(q.size==8&&q.dropped==4);Pending p;
  for(int k=0;k<8;++k){ck(q.pop(p));ck(p.value==k);}
  ck(!q.pop(p));for(int k=0;k<8;++k)ck(q.put(Pending{0,TEST_EVENT,k}));
  for(int k=0;k<8;++k){ck(q.pop(p));ck(p.value==k);}
  Chain cap;ck(cap.accept(source));
  for(uint32_t k=2;k<=RECORD_LIMIT;++k)ck(cap.accept(Event{k,1,k,TEST_EVENT,-1}));
  ck(!cap.accept(Event{RECORD_LIMIT+1,1,RECORD_LIMIT+1,TEST_EVENT,0}));
  std::cout<<"HOST CORE ONLY: "<<tests<<" assertions passed\n";
}
#endif
