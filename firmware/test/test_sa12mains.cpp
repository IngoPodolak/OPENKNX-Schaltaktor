// Rechnertest für Phasenlage, Netzuhr und Schaltzeitpunkt (Sa12Mains.h) mit nachgebildetem Netz.
#include "Sa12Mains.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace Sa12;
static std::mt19937 rng(1);
static double noise(double s) { return std::normal_distribution<double>(0, s)(rng); }
// Netz mit langsam schwankender Frequenz; Phase in Umdrehungen zur Zeit t (us)
struct Mains { double f0, df; double turns(double t) const { const double s=t/1e6; return f0*s + df*(1-cos(2*M_PI*s/20))*20/(2*M_PI); } };
struct Sim { Mains m; double delay; double lag[12]; double jitter;
  double value(int ch,double t,bool rect=false)const{ const double x=2*M_PI*(m.turns(t-delay)-lag[ch]);
    const double y=sin(x)+0.04*sin(3*x)+0.03*sin(5*x+0.5); return rect?(fabs(y)>0.8?y:0):y; } };
static bool fit(const Sim&s,int ch,double&t,float period,uint32_t&z,float&q,bool rect=false,double off=0){
  WaveFit f; for(int i=0;i<10;i++){ const double ts=t+2083+20; f.add((uint32_t)(uint64_t)(t+2083+off),(int32_t)(s.value(ch,ts+noise(s.jitter),rect)*200000+1500+noise(1000))); t+=6500+fabs(noise(150)); }
  float a; return f.solve(period,z,a,q); }
int main(){
  // Rahmen: Lesen und Schreiben
  uint8_t p[4]={0x34,0x12,0x0F,0}; p[3]=~(uint8_t)(0x58+2+0x34+0x12+0x0F); int32_t v; assert(parseWave(2,p,v)&&v==(int32_t)0xFFFF1234);
  p[0]^=1; assert(!parseWave(2,p,v)); uint8_t w[6]; writeFrame(REG_OT_FUNX,FUNX_CF1_ZX_V,w); assert(w[0]==0xA8&&w[1]==0x18&&w[2]==0x26&&w[5]==(uint8_t)~(uint8_t)(0xA8+0x18+0x26));
  EdgeFilter e; for(int i=0;i<200;i++) assert(!e.good(i*7000u)); int g=0; for(int i=0;i<20;i++) g+=e.good(5000000u+i*20000u); assert(g==10);
  double worst=0, worstFall=0; int groups=0;
  for(int run=0;run<40;run++){
    Sim s; s.m={50+0.05*sin(run),0.04}; s.delay=570; s.jitter=run%2?60:10; for(int c=0;c<12;c++) s.lag[c]=((c*(1+run%2))%3)/3.0;
    const double t0=4294967296.0-6e6;                       // läuft mitten im Test über den 32-Bit-Überlauf
    const bool cf1=run%4<2; MainsClock clk; Offset off[12]; float delay=570; double t=t0; double edge=t0;
    auto feed=[&](double until){ if(!cf1) return; for(;;){ double k=ceil(s.m.turns(edge)-s.lag[0]+1e-6); double x=edge; for(int i=0;i<6;i++) x+=(k-(s.m.turns(x)-s.lag[0]))*20000; if(x>until) return; if(clk.update((uint32_t)(uint64_t)(x+noise(15)))) for(auto&o:off)o.reset(); edge=x+1000; } };
    for(int round=0;round<40;round++) for(int j=0;j<(cf1?1:2);j++){
      t+=(j?6000:400000); feed(t); const int ch=(!cf1&&j==0)?0:round%12; uint32_t z; float q; assert(fit(s,ch,t,clk.period(),z,q)); assert(q<0.15); feed(t);
      if(!cf1&&j==0){ if(clk.update(z-(int32_t)lroundf(off[0].known()?off[0].value():delay))) for(auto&o:off)o.reset(); }
      if(clk.valid((uint32_t)(uint64_t)t)) off[ch].add(clk.offsetOf(z),clk.period());
      if(cf1&&off[0].known()) delay=wrapHalf(off[0].value(),clk.period()); }
    int n=0; for(int c=0;c<12;c++) if(off[c].known()){ n++; assert(phaseClass(off[c].value()-delay,clk.period())==(int)lround(s.lag[c]*3)); 
      // Schaltzeitpunkt gegen den wahren Nulldurchgang
      for(double dt:{0.,3000.,7000.,400000.}){ const uint32_t at=clk.nextZero(off[c].value()-delay,(uint32_t)(uint64_t)(t+dt)); const double real=t+(int32_t)(at-(uint32_t)(uint64_t)t); assert(real>=t+dt-1&&real<t+dt+10300);
        double x=(s.m.turns(real)-s.lag[c])*2; const double err=fabs(x-round(x))*10000; (cf1?worst:worstFall)=fmax(cf1?worst:worstFall,err); } }
    assert(n>=10); groups++; }
  printf("groesster Fehler des Schaltzeitpunkts: mit CF1 %.0f us, ohne CF1 %.0f us (%d Laeufe)\n",worst,worstFall,groups);
  assert(worst<350&&worstFall<900);
  // Strom eines Netzteils (nur Spitzen): Lage noch brauchbar
  { Sim s; s.m={50,0}; s.delay=0; s.jitter=10; s.lag[0]=0; double t=1e6; int ok=0,n=0; for(int i=0;i<50;i++){ uint32_t z; float q; t+=3137; if(fit(s,0,t,20000,z,q,true)&&q<0.6f){ n++; double x=s.m.turns(z); if(fabs(x-round(x))*20000<1500) ok++; } } printf("Stromspitzen: %d von %d Messungen verwertbar, %d davon auf 1,5 ms genau\n",n,50,ok); assert(n>25&&ok>n*8/10); }
  // Unbrauchbares wird verworfen
  { WaveFit f; for(int i=0;i<10;i++) f.add(i*6500,(int)noise(100000)); uint32_t z; float a,q; bool r=f.solve(20000,z,a,q); assert(!r||q>0.2f); f.reset(); for(int i=0;i<10;i++) f.add(i*20000,5); assert(!f.solve(20000,z,a,q)); }
  // Ausreißer: einzelne Störflanke ändert nichts, dauerhaft neue Lage startet die Uhr neu
  { MainsClock c; uint32_t t=0; for(int i=0;i<50;i++,t+=20000) c.update(t); const float o=c.offsetOf(t); assert(!c.update(t-13000)); assert(fabsf(wrapHalf(c.offsetOf(t)-o,20000))<1); bool r=false; for(int i=0;i<8;i++) r|=c.update(t+=20000+(i==0?7000:0)); assert(r); assert(!c.valid(t+4000000)); }
  // Zuordnung L1/L2/L3
  { int8_t cls[4]={1,2,0,-1}; uint8_t fx[4]={0,0,0,0},o[4]; int8_t sh=-1; assignPhases(cls,fx,4,sh,o); assert(o[0]==1&&o[1]==2&&o[2]==3&&o[3]==0);
    cls[0]=-1; assignPhases(cls,fx,4,sh,o); assert(o[0]==0&&o[1]==2&&o[2]==3); fx[1]=1; assignPhases(cls,fx,4,sh,o); assert(o[1]==1&&o[2]==2); }
  { uint32_t f[12]={}; const uint32_t n=4294967000u; f[0]=n+5000; f[3]=n+1800; f[5]=n+1900; f[7]=n+1801; uint32_t at; assert(firstGroup(0xA9,f,n,4,at)==0xA8&&at==n+1800); assert(firstGroup(0xA9,f,n,2,at)==0x28); }
  puts("Sa12Mains: alle Tests bestanden"); }
