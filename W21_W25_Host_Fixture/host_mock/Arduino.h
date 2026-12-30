#pragma once
#include <stdint.h>
#include <iostream>
constexpr int A0=54,A1=55,OUTPUT=1,INPUT_PULLUP=2,LOW=0,HIGH=1;
inline uint32_t simtime=0;inline int adc[2]={500,700},digin[2]={1,1},dout[60]={},mode[60]={};
inline uint32_t millis(){return simtime;}
inline int analogRead(int p){return adc[p-A0];}
inline int digitalRead(int p){return digin[p-15];}
inline void pinMode(int p,int m){mode[p]=m;}
inline void digitalWrite(int p,int x){dout[p]=x;}
struct SerialMock{void begin(int){}template<class T>void print(T x){std::cout<<x;}void print(double x,int){std::cout<<x;}template<class T>void println(T x){std::cout<<x<<"\n";}};
inline SerialMock Serial;
