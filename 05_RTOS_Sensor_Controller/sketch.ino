// 05 — Real-Time Multi-task Sensor Controller (ESP32, Wokwi virtual lab)
// Pure deterministic control functions below are shared directly with host_tests.cpp.
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

namespace rt {
constexpr uint16_t ALARM_ON=3000, ALARM_OFF=2400, ADC_MAX=4095;
constexpr uint32_t DEBOUNCE_MS=40, DEADLINE_MS=100, STALE_MS=350;
constexpr uint32_t elapsed(uint32_t now,uint32_t earlier){return now-earlier;}
bool alarmNext(bool prev,uint16_t raw){return prev ? raw>ALARM_OFF : raw>=ALARM_ON;}
bool validAdc(int raw){return raw>=0 && raw<=ADC_MAX;}
struct Debouncer {
  bool stable=false, candidate=false; uint32_t changedAt=0;
  bool update(bool pressed,uint32_t now){
    if(pressed!=candidate){candidate=pressed;changedAt=now;}
    if(candidate!=stable && elapsed(now,changedAt)>=DEBOUNCE_MS){stable=candidate;return stable;}
    return false;
  }
};
struct Metrics {
  uint32_t sensorCount=0,buttonCount=0,deadlineMisses=0,maxAge=0,lastSample=0,lastSeq=0,sampleSeqGaps=0;
  bool haveSample=false,alarm=false,marker=false;
  uint16_t latestRaw=0;
  bool sample(uint32_t now,uint32_t stamp,uint32_t seq,int raw){
    const uint32_t age=elapsed(now,stamp); if(age>maxAge)maxAge=age;
    if(age>DEADLINE_MS)++deadlineMisses;
    if(!validAdc(raw))return false;
    if(haveSample){const uint32_t delta=seq-lastSeq;if(delta==0||delta>0x7FFFFFFFU)return false;sampleSeqGaps+=delta-1;}
    haveSample=true;lastSample=stamp;lastSeq=seq;++sensorCount;latestRaw=uint16_t(raw);alarm=alarmNext(alarm,latestRaw);return true;
  }
  void button(){++buttonCount;marker=!marker;}
  bool stale(uint32_t now)const{return !haveSample||elapsed(now,lastSample)>STALE_MS;}
};
}

#ifdef ARDUINO
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <freertos/event_groups.h>
#include <inttypes.h>

constexpr uint8_t PIN_POT=34, PIN_BUTTON=27, PIN_ALARM=25, PIN_MARKER=26, PIN_FAULT=23;
constexpr TickType_t SAMPLE_TICKS=pdMS_TO_TICKS(100),BUTTON_TICKS=pdMS_TO_TICKS(20);
constexpr uint8_t QUEUE_CAP=8;
constexpr EventBits_t START_BIT=1;
enum class Kind:uint8_t { ADC, KEY };
struct Event { Kind kind; uint32_t stamp,seq; int value; };
static QueueHandle_t events=nullptr;
static EventGroupHandle_t startGate=nullptr;
static portMUX_TYPE countMux=portMUX_INITIALIZER_UNLOCKED;
static uint32_t sensorDrops=0,buttonDrops=0;
static TaskHandle_t handles[3]={nullptr,nullptr,nullptr};
static void gate(){xEventGroupWaitBits(startGate,START_BIT,pdFALSE,pdTRUE,portMAX_DELAY);}
static void put(const Event& e){
  if(xQueueSend(events,&e,0)!=pdTRUE){
    portENTER_CRITICAL(&countMux);
    if(e.kind==Kind::ADC)++sensorDrops;else ++buttonDrops;
    portEXIT_CRITICAL(&countMux);
  }
}
static void sampleTask(void*){
  gate();TickType_t wake=xTaskGetTickCount();uint32_t seq=0;
  for(;;){const int raw=analogRead(PIN_POT);put(Event{Kind::ADC,millis(),++seq,raw});vTaskDelayUntil(&wake,SAMPLE_TICKS);}
}
static void buttonTask(void*){
  gate();TickType_t wake=xTaskGetTickCount();rt::Debouncer deb;uint32_t seq=0;
  for(;;){const uint32_t now=millis();if(deb.update(digitalRead(PIN_BUTTON)==LOW,now))put(Event{Kind::KEY,now,++seq,1});vTaskDelayUntil(&wake,BUTTON_TICKS);}
}
static void coordinatorTask(void*){
  gate();rt::Metrics m;uint32_t lastReport=millis();
  for(;;){
    Event e{};const bool got=xQueueReceive(events,&e,pdMS_TO_TICKS(40))==pdTRUE;
    const uint32_t now=millis();
    if(got){
      if(e.kind==Kind::ADC){const bool old=m.alarm;if(m.sample(now,e.stamp,e.seq,e.value)&&old!=m.alarm)Serial.printf("ALARM=%s raw=%u ms=%" PRIu32 "\n",m.alarm?"ON":"OFF",unsigned(m.latestRaw),now);}
      else {m.button();Serial.printf("KEY press_count=%" PRIu32 " marker=%u\n",m.buttonCount,unsigned(m.marker));}
    }
    const bool stale=m.stale(now);digitalWrite(PIN_ALARM, !stale&&m.alarm?HIGH:LOW);digitalWrite(PIN_MARKER,m.marker?HIGH:LOW);digitalWrite(PIN_FAULT,stale?HIGH:LOW);
    if(rt::elapsed(now,lastReport)>=1000){
      lastReport=now;uint32_t sd,bd;portENTER_CRITICAL(&countMux);sd=sensorDrops;bd=buttonDrops;portEXIT_CRITICAL(&countMux);
      Serial.printf("{\"type\":\"rtos\",\"ms\":%" PRIu32 ",\"samples\":%" PRIu32 ",\"presses\":%" PRIu32 ",\"raw\":%u,\"alarm\":%s,\"marker\":%s,\"stale\":%s,\"queue\":%u,\"sensor_drops\":%" PRIu32 ",\"key_drops\":%" PRIu32 ",\"seq_gaps\":%" PRIu32 ",\"deadline_misses\":%" PRIu32 ",\"max_age_ms\":%" PRIu32 "}\n",now,m.sensorCount,m.buttonCount,unsigned(m.latestRaw),m.alarm?"true":"false",m.marker?"true":"false",stale?"true":"false",unsigned(uxQueueMessagesWaiting(events)),sd,bd,m.sampleSeqGaps,m.deadlineMisses,m.maxAge);
    }
  }
}
static void startupFault(){digitalWrite(PIN_FAULT,HIGH);Serial.println("INIT_FAIL");for(uint8_t i=0;i<3;++i)if(handles[i])vTaskDelete(handles[i]);while(true)delay(1000);}
void setup(){
  Serial.begin(115200);pinMode(PIN_BUTTON,INPUT_PULLUP);pinMode(PIN_ALARM,OUTPUT);pinMode(PIN_MARKER,OUTPUT);pinMode(PIN_FAULT,OUTPUT);digitalWrite(PIN_ALARM,LOW);digitalWrite(PIN_MARKER,LOW);digitalWrite(PIN_FAULT,HIGH);
  analogReadResolution(12);
  events=xQueueCreate(QUEUE_CAP,sizeof(Event));startGate=xEventGroupCreate();if(!events||!startGate||SAMPLE_TICKS==0||BUTTON_TICKS==0)startupFault();
  if(xTaskCreate(sampleTask,"sample_100ms",3072,nullptr,2,&handles[0])!=pdPASS)startupFault();
  if(xTaskCreate(buttonTask,"key_20ms",3072,nullptr,2,&handles[1])!=pdPASS)startupFault();
  if(xTaskCreate(coordinatorTask,"coordinator",4096,nullptr,3,&handles[2])!=pdPASS)startupFault();
  Serial.println("RTOS_READY sample=100ms key=20ms queue=8 deadline=100ms");xEventGroupSetBits(startGate,START_BIT);
}
void loop(){delay(1000);}
#endif
