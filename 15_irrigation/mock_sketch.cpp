#ifndef ARDUINO
#include <cassert>
#include <cstdio>
#define ARDUINO 1
constexpr int OUTPUT=1,HIGH=1,LOW=0,A0=50,A1=51;
int adc[64]={0},out[64]={0};
void delay(int){} void analogReadResolution(int){} void pinMode(int,int){}
int analogRead(int p){return adc[p];} void digitalWrite(int p,int v){out[p]=v;}
struct SerialType {void begin(int){} operator bool()const{return true;} template<class T>void print(T){} template<class T>void println(T){}} Serial;
#include "15_irrigation.ino"
constexpr int GREEN=25,RED=26;
void set(int a,int b){adc[32]=a*4095/100;adc[33]=b*4095/100;}
int main(){setup();assert(fail==0);set(10,20);loop();assert(out[GREEN]==1);loop();loop();assert(out[RED]==0);set(100,20);loop();loop();loop();assert(out[RED]==1&&out[GREEN]==0);puts("PASS sketch fixture + mock interactive GPIO behavior");}

#endif
