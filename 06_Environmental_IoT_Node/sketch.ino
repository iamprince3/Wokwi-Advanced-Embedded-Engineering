// 06 — Smart Environmental IoT Node (ESP32, Wokwi virtual lab)
// Serial JSON only. Wi-Fi association to the virtual Wokwi-GUEST AP is not delivery to an external endpoint.
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <inttypes.h>
namespace env {
constexpr uint16_t ADC_MAX=4095, DARK_ON=2800, DARK_OFF=2300;
constexpr uint32_t SAMPLE_MS=2500, WIFI_TRY_MS=10000, WIFI_RETRY_MS=15000;
constexpr uint32_t elapsed(uint32_t now,uint32_t then){return now-then;}
bool validDht(float t,float h){return isfinite(t)&&isfinite(h)&&t>=-40.0f&&t<=80.0f&&h>=0.0f&&h<=100.0f;}
bool validLight(int v){return v>=0&&v<=ADC_MAX;}
bool alarmNext(bool prev,float t,float h){return prev ? !(t<=28.0f&&h<=70.0f) : t>=30.0f||h>=75.0f;}
bool darknessNext(bool prev,int raw){return prev?raw>DARK_OFF:raw>=DARK_ON;}
enum class WifiState:uint8_t{TRYING,CONNECTED,BACKOFF};
enum class WifiAction:uint8_t{NONE,START,STOP};
struct WifiManager {
 WifiState state=WifiState::TRYING;uint32_t entered=0;bool initialized=false;
 WifiAction step(uint32_t now,bool connected){
  if(!initialized){initialized=true;entered=now;state=connected?WifiState::CONNECTED:WifiState::TRYING;return connected?WifiAction::NONE:WifiAction::START;}
  if(connected){if(state!=WifiState::CONNECTED){state=WifiState::CONNECTED;entered=now;}return WifiAction::NONE;}
  if(state==WifiState::CONNECTED){state=WifiState::BACKOFF;entered=now;return WifiAction::STOP;}
  if(state==WifiState::TRYING && elapsed(now,entered)>=WIFI_TRY_MS){state=WifiState::BACKOFF;entered=now;return WifiAction::STOP;}
  if(state==WifiState::BACKOFF && elapsed(now,entered)>=WIFI_RETRY_MS){state=WifiState::TRYING;entered=now;return WifiAction::START;}
  return WifiAction::NONE;
 }
};
const char* wifiLabel(WifiState st){switch(st){case WifiState::TRYING:return "trying";case WifiState::CONNECTED:return "connected";default:return "backoff";}}
struct State {
 bool dhtValid=false,lightValid=false,alarm=false,dark=false;float temperature=0,humidity=0;int raw=0;uint32_t sequence=0,stamp=0,invalidDht=0,invalidLight=0;
 void update(float t,float h,int light,bool inject,uint32_t now){
  ++sequence;stamp=now;dhtValid=!inject&&validDht(t,h);lightValid=validLight(light);
  if(dhtValid){temperature=t;humidity=h;alarm=alarmNext(alarm,t,h);}else{++invalidDht;alarm=false;}
  if(lightValid){raw=light;dark=darknessNext(dark,light);}else{++invalidLight;dark=false;}
 }
};
int telemetry(char* dst,size_t size,const State& s,WifiState wifi){
 char t[16]="null",h[16]="null",light[16]="null";
 if(s.dhtValid){snprintf(t,sizeof t,"%.1f",double(s.temperature));snprintf(h,sizeof h,"%.1f",double(s.humidity));}
 if(s.lightValid)snprintf(light,sizeof light,"%d",s.raw);
 return snprintf(dst,size,"{\"type\":\"environment\",\"seq\":%" PRIu32 ",\"sample_ms\":%" PRIu32 ",\"temperature_c\":%s,\"humidity_pct\":%s,\"light_adc\":%s,\"dht_valid\":%s,\"light_valid\":%s,\"alarm\":%s,\"dark\":%s,\"fault\":%s,\"wifi\":\"%s\",\"delivery\":\"serial_only\",\"invalid_dht\":%" PRIu32 ",\"invalid_light\":%" PRIu32 "}",s.sequence,s.stamp,t,h,light,s.dhtValid?"true":"false",s.lightValid?"true":"false",s.alarm?"true":"false",s.dark?"true":"false",(s.dhtValid&&s.lightValid)?"false":"true",wifiLabel(wifi),s.invalidDht,s.invalidLight);
}
}
#ifdef ARDUINO
#include <Arduino.h>
#include <DHTesp.h>
#include <WiFi.h>
constexpr uint8_t PIN_DHT=21, PIN_LDR=34, PIN_FAULT_IN=27, PIN_NET=26, PIN_ALARM=25, PIN_FAULT=23;
DHTesp dht;static env::State state;static env::WifiManager network;static uint32_t lastSample=0;
void setup(){
 Serial.begin(115200);pinMode(PIN_FAULT_IN,INPUT_PULLUP);pinMode(PIN_NET,OUTPUT);pinMode(PIN_ALARM,OUTPUT);pinMode(PIN_FAULT,OUTPUT);
 digitalWrite(PIN_NET,LOW);digitalWrite(PIN_ALARM,LOW);digitalWrite(PIN_FAULT,HIGH);analogReadResolution(12);dht.setup(PIN_DHT,DHTesp::DHT22);
 WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(false);
 lastSample=millis();Serial.println("ENV_READY DHT22 sample=2500ms ADC1 WiFi=Wokwi-GUEST delivery=serial_only");
}
void loop(){
 const uint32_t now=millis();const bool connected=WiFi.status()==WL_CONNECTED;
 const auto action=network.step(now,connected);
 if(action==env::WifiAction::START){WiFi.begin("Wokwi-GUEST","",6);Serial.println("WIFI_ATTEMPT Wokwi-GUEST");}
 if(action==env::WifiAction::STOP){WiFi.disconnect(false,false);Serial.println("WIFI_BACKOFF local_telemetry_continues");}
 digitalWrite(PIN_NET,network.state==env::WifiState::CONNECTED?HIGH:LOW);
 if(env::elapsed(now,lastSample)>=env::SAMPLE_MS){
  lastSample=now;TempAndHumidity data=dht.getTempAndHumidity();const bool inject=digitalRead(PIN_FAULT_IN)==LOW;
  state.update(data.temperature,data.humidity,analogRead(PIN_LDR),inject,millis());digitalWrite(PIN_ALARM,state.alarm?HIGH:LOW);digitalWrite(PIN_FAULT,state.dhtValid&&state.lightValid?LOW:HIGH);
  char line[448];int n=env::telemetry(line,sizeof line,state,network.state);if(n>=0&&size_t(n)<sizeof line)Serial.println(line);else Serial.println("SERIAL_FORMAT_ERROR");
 }
 delay(20);
}
#endif
