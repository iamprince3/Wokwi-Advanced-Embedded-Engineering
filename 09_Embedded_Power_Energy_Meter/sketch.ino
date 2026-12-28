/*
 * Embedded Power/Energy Meter — Arduino Mega 2560, educational synthetic fixture.
 * ONLY the load slider is read via ADC. Voltage/current are generated mathematically.
 * Never connect mains, no metrology, billing or certified instrumentation claim.
 * Host: g++ -std=c++11 -DHOST_TEST -x c++ sketch.ino -o test && ./test
 */
#include <stdint.h>
#include <math.h>
#ifndef HOST_TEST
#include <Arduino.h>
#include <LiquidCrystal.h>
#else
#include <cassert>
#include <iostream>
#endif

static const float PI_F=3.14159265358979323846f;
static const float SQRT2_F=1.4142135623730950488f;
static const uint16_t SAMPLE_COUNT=200; // 4 cycles x 50 samples
static const float SAMPLE_DT_S=.0004f; // 2.5 kHz synthetic rate; 50 Hz
static const float WINDOW_S=SAMPLE_COUNT*SAMPLE_DT_S;
enum Mode : uint8_t { UNITY=0, LAG=1, LEAD=2, REVERSE=3 };
struct Result {
  float vrms,irms,realW,apparentVA,pf;
  bool pfValid;
};
struct SelfTest;
float phaseFor(Mode mode) {
  switch(mode){case LAG:return PI_F/3;case LEAD:return -PI_F/3;case REVERSE:return PI_F;default:return 0;}
}
const char *modeName(Mode m) {
  switch(m){case LAG:return "LAG60";case LEAD:return "LEAD60";case REVERSE:return "REVERSE";default:return "UNITY";}
}
struct Sampler {
  float st[50],ct[50];
  bool ready;
  Sampler():ready(false){}
  void init(){
    for(uint8_t k=0;k<50;++k){float phase=2*PI_F*k/50;st[k]=sinf(phase);ct[k]=cosf(phase);}
    ready=true;
  }
  bool measure(float voltageRms,float currentRms,Mode mode,Result &out) {
    if(!ready || !isfinite(voltageRms) || !isfinite(currentRms) ||
       voltageRms<0 || voltageRms>300 || currentRms<0 || currentRms>10 || mode>REVERSE)return false;
    float phi=phaseFor(mode),cp=cosf(phi),sp=sinf(phi);
    float sv2=0,si2=0,svi=0;
    for(uint16_t k=0;k<SAMPLE_COUNT;++k) {
      uint8_t j=k%50;
      float v=SQRT2_F*voltageRms*st[j];
      float i=SQRT2_F*currentRms*(st[j]*cp-ct[j]*sp);
      sv2+=v*v;si2+=i*i;svi+=v*i;
    }
    Result r;
    r.vrms=sqrtf(sv2/SAMPLE_COUNT);r.irms=sqrtf(si2/SAMPLE_COUNT);
    r.realW=svi/SAMPLE_COUNT;r.apparentVA=r.vrms*r.irms;
    r.pfValid=r.apparentVA>.0001f;
    r.pf=r.pfValid?r.realW/r.apparentVA:0;
    if(r.pf>1)r.pf=1;
    if(r.pf<-1)r.pf=-1;
    out=r;
    return true;
  }
};
struct Energy {
  // Accumulate in Wh, split import/export, compensated to reduce floating-point loss.
  float importWh=0,exportWh=0,compImport=0,compExport=0;
  uint32_t windows=0;
  static void addComp(float x,float &total,float &correction) {
    float y=x-correction,t=total+y;correction=(t-total)-y;total=t;
  }
  bool integrate(float watts) {
    if(!isfinite(watts)||fabsf(watts)>3000||windows==UINT32_MAX)return false;
    const float wh=watts*WINDOW_S/3600;
    if(wh>=0)addComp(wh,importWh,compImport);
    else addComp(-wh,exportWh,compExport);
    ++windows;
    return true;
  }
  float syntheticSeconds() const {return windows*WINDOW_S;}
  float netWh() const {return importWh-exportWh;}
  void reset(){importWh=exportWh=compImport=compExport=0;windows=0;}
};
static bool closeTo(float x,float target,float tolerance){return fabsf(x-target)<=tolerance;}
struct SelfTest {
  unsigned passed=0,executed=0;
  void check(bool ok){++executed;if(ok)++passed;}
};
SelfTest testCore() {
  SelfTest t;Sampler s;s.init();Result r;Energy e;
  t.check(s.measure(230,5,UNITY,r));t.check(closeTo(r.vrms,230,.02f));
  t.check(closeTo(r.irms,5,.002f));t.check(closeTo(r.realW,1150,.1f));t.check(closeTo(r.apparentVA,1150,.1f));
  t.check(r.pfValid&&closeTo(r.pf,1,.0002f));
  t.check(s.measure(230,5,LAG,r));t.check(closeTo(r.realW,575,.1f));t.check(closeTo(r.pf,.5f,.0002f));
  t.check(s.measure(230,5,LEAD,r));t.check(closeTo(r.realW,575,.1f));t.check(closeTo(r.pf,.5f,.0002f));
  t.check(s.measure(230,5,REVERSE,r));t.check(closeTo(r.realW,-1150,.1f));t.check(closeTo(r.pf,-1,.0002f));
  t.check(s.measure(230,0,UNITY,r));t.check(r.irms==0&&r.realW==0&&!r.pfValid&&r.apparentVA==0);
  t.check(s.measure(0,5,UNITY,r));t.check(!r.pfValid&&r.realW==0&&r.vrms==0);
  t.check(!s.measure(-1,5,UNITY,r));t.check(!s.measure(301,5,UNITY,r));
  t.check(!s.measure(230,11,UNITY,r));t.check(!s.measure(NAN,5,UNITY,r));t.check(!s.measure(230,INFINITY,UNITY,r));
  // 45,000 windows of 80 ms = exactly one synthetic hour.
  bool all=true;
  for(uint32_t k=0;k<45000UL;++k) if(!e.integrate(1150))all=false;
  t.check(all);t.check(e.windows==45000UL);t.check(closeTo(e.syntheticSeconds(),3600,.01f));
  t.check(closeTo(e.importWh,1150,.005f));t.check(e.exportWh==0);
  all=true;
  for(uint32_t k=0;k<45000UL;++k)if(!e.integrate(-575))all=false;
  t.check(all);t.check(closeTo(e.exportWh,575,.005f));t.check(closeTo(e.netWh(),575,.01f));
  t.check(!e.integrate(NAN));t.check(!e.integrate(3100));
  e.reset();t.check(e.windows==0&&e.importWh==0&&e.exportWh==0&&e.netWh()==0);
  return t;
}
#ifndef HOST_TEST
static const uint8_t MODE_BTN=2, RESET_BTN=3, LED_OK=6, LED_REVERSE=7, POT_PIN=A0;
LiquidCrystal lcd(22,23,24,25,26,27);
Sampler sampler;
Energy energy;
Mode mode=UNITY;
bool hold=false,manualFixture=false;
float fixtureAmps=5;
uint32_t nextWindow=0,lastPrint=0,lateWindows=0;
struct Button {
  uint8_t pin;bool raw,stable;uint32_t changed;
  explicit Button(uint8_t p):pin(p),raw(false),stable(false),changed(0){}
  void init(){pinMode(pin,INPUT_PULLUP);raw=stable=(digitalRead(pin)==LOW);changed=millis();}
  bool pressed(uint32_t now){
    bool v=digitalRead(pin)==LOW;
    if(v!=raw){raw=v;changed=now;}
    if(raw!=stable&&(uint32_t)(now-changed)>=35){stable=raw;return stable;}
    return false;
  }
};
Button modeButton(MODE_BTN),resetButton(RESET_BTN);
Result lastResult={0,0,0,0,0,false};
void printResult(Result r, float amps);
void resetEnergy();
void command(char ch);
void display(Result r);
void printResult(Result r,float amps) {
  Serial.print("METER mode=");Serial.print(modeName(mode));
  Serial.print(" source=");Serial.print(manualFixture?"fixture":"pot");
  Serial.print(" set_A=");Serial.print(amps,3);
  Serial.print(" Vrms=");Serial.print(r.vrms,3);
  Serial.print(" Irms=");Serial.print(r.irms,3);
  Serial.print(" W=");Serial.print(r.realW,3);
  Serial.print(" VA=");Serial.print(r.apparentVA,3);
  Serial.print(" PF=");if(r.pfValid)Serial.print(r.pf,4);else Serial.print("NA");
  Serial.print(" import_Wh=");Serial.print(energy.importWh,5);
  Serial.print(" export_Wh=");Serial.print(energy.exportWh,5);
  Serial.print(" synthetic_s=");Serial.print(energy.syntheticSeconds(),3);
  Serial.print(" windows=");Serial.print(energy.windows);
  Serial.print(" late_windows=");Serial.println(lateWindows);
}
void display(Result r) {
  // Clear individual rows to avoid leftover digits without LCD clear flicker.
  for(uint8_t row=0;row<4;++row){lcd.setCursor(0,row);lcd.print("                    ");}
  lcd.setCursor(0,0);lcd.print("SYNTH ");lcd.print(modeName(mode));if(hold)lcd.print(" HOLD");
  lcd.setCursor(0,1);lcd.print("V ");lcd.print(r.vrms,1);lcd.print(" I ");lcd.print(r.irms,2);
  lcd.setCursor(0,2);lcd.print("W ");lcd.print(r.realW,1);lcd.print(" PF ");if(r.pfValid)lcd.print(r.pf,2);else lcd.print("NA");
  lcd.setCursor(0,3);lcd.print("+");lcd.print(energy.importWh,3);lcd.print(" -");lcd.print(energy.exportWh,3);lcd.print("Wh");
}
void resetEnergy(){energy.reset();lateWindows=0;Serial.println("ENERGY RESET");}
void command(char ch) {
  if(ch=='U'||ch=='u')mode=UNITY;
  else if(ch=='L'||ch=='l')mode=LAG;
  else if(ch=='C'||ch=='c')mode=LEAD;
  else if(ch=='R'||ch=='r')mode=REVERSE;
  else if(ch=='F'||ch=='f'){manualFixture=true;fixtureAmps=5;Serial.println("FIXTURE 5A");}
  else if(ch=='N'||ch=='n'){manualFixture=true;fixtureAmps=0;Serial.println("FIXTURE 0A");}
  else if(ch=='A'||ch=='a'){manualFixture=false;Serial.println("POT CONTROL");}
  else if(ch=='Z'||ch=='z')resetEnergy();
  else if(ch=='H'||ch=='h'){hold=!hold;Serial.print("HOLD=");Serial.println(hold?"ON":"OFF");}
  else if(ch=='T'||ch=='t') {
    SelfTest t=testCore();Serial.print("SELFTEST ");Serial.print(t.passed);Serial.print("/");Serial.println(t.executed);
  } else if(ch!='\r'&&ch!='\n')Serial.println("U unity L lag C lead R reverse F 5A N 0A A pot Z reset H hold T test");
}
void setup() {
  Serial.begin(115200);lcd.begin(20,4);
  modeButton.init();resetButton.init();pinMode(LED_OK,OUTPUT);pinMode(LED_REVERSE,OUTPUT);
  sampler.init();
  Serial.println("POWER METER READY — synthetic 230V/50Hz fixture; no mains");
  Serial.println("U unity L lag C lead R reverse F 5A N 0A A pot Z reset H hold T test");
  nextWindow=millis();
}
void loop() {
  uint32_t now=millis();
  if(modeButton.pressed(now)){mode=(Mode)((mode+1)%4);Serial.println(modeName(mode));}
  if(resetButton.pressed(now))resetEnergy();
  for(uint8_t k=0;k<8&&Serial.available();++k)command((char)Serial.read());
  now=millis();
  if((int32_t)(now-nextWindow)>=0) {
    // Compute complete synthetic windows at nominal 80ms cadence.
    // If scheduler late, skip catch-up and record lateness; energy only represents executed windows.
    uint32_t overdue=now-nextWindow;if(overdue>=80)++lateWindows;
    nextWindow=now+80;
    float amps=manualFixture?fixtureAmps:10.0f*analogRead(POT_PIN)/1023.0f;
    if(!sampler.measure(230,amps,mode,lastResult)){Serial.println("MODEL ERROR");return;}
    if(!hold && !energy.integrate(lastResult.realW)) {hold=true;Serial.println("ENERGY LIMIT");}
    digitalWrite(LED_OK,lastResult.irms>.01f && lastResult.realW>=0?HIGH:LOW);
    digitalWrite(LED_REVERSE,lastResult.realW<-.01f?HIGH:LOW);
    if((uint32_t)(now-lastPrint)>=500){lastPrint=now;printResult(lastResult,amps);display(lastResult);}
  }
  delay(2);
}
#else
int main() {
  SelfTest t=testCore();assert(t.passed==t.executed);
  std::cout<<"HOST CORE ONLY: "<<t.passed<<"/"<<t.executed<<" baseline assertions passed\n";
  Sampler s;s.init();unsigned checks=0;
  for(int a=0;a<=1023;++a)for(int mode=0;mode<=3;++mode){
    float amps=10.0f*a/1023.0f;Result r;
    assert(s.measure(230,amps,(Mode)mode,r));
    assert(closeTo(r.vrms,230,.02f));assert(closeTo(r.irms,amps,.005f));
    assert(closeTo(r.realW,230*amps*cosf(phaseFor((Mode)mode)),.15f));
    assert(r.pfValid==(a>0));checks+=5;
  }
  std::cout<<"HOST CORE ONLY: "<<checks<<" full-ADC-range/mode assertions passed\n";
}
#endif
