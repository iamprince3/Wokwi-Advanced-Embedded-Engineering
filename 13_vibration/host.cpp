#ifndef ARDUINO
#include "fixture.h"
#include <cstdio>
int main(){int p=0,f=0;run([&](bool ok,const char* s){std::printf("%s %s\n",ok?"PASS":"FAIL",s);if(ok)p++;else f++;});std::printf("TOTAL PASS %d FAIL %d\n",p,f);return f?1:0;}

#endif
