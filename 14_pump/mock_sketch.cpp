#ifndef ARDUINO
#include <cassert>
#include <cstdio>
#define ARDUINO 1
constexpr int OUTPUT=1,HIGH=1,LOW=0,A0=50,A1=51;
int adc[64]={0},out[64]={0};
void delay(int){} void analogReadResolution(int){} void pinMode(int,int){}
int analogRead(int p){return adc[p];} void digitalWrite(int p,int v){out[p]=v;}
struct SerialType {void begin(int){} operator bool()const{return true;} template<class T>void print(T){} template<class T>void println(T){}} Serial;
#include "14_pump.ino"
constexpr int GREEN=8,RED=9;
void set(int a,int b){adc[A0]=a*1023/100;adc[A1]=b*1023/100;}
int main(){setup();assert(fail==0);set(80,10);loop();assert(out[GREEN]==1);set(50,50);loop();assert(out[GREEN]==1);set(80,100);loop();assert(out[GREEN]==0&&out[RED]==1);set(10,50);loop();assert(out[GREEN]==0);puts("PASS sketch fixture + mock interactive GPIO behavior");}

#endif
