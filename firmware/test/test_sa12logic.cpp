#include "Sa12Logic.h"
#include <cassert>
#include <cstdio>
#include <string_view>
using namespace Sa12;
int main(){
  // Registerbelegung gegen die Netzliste der Platine (U6..U16)
  const char* net[6][8]={{"","RST1","SET1","RST2","SET2","CS1","CS2",""},{"","","CS4","CS3","SET4","RST4","SET3","RST3"},
   {"","RST5","SET5","RST6","SET6","CS5","CS6",""},{"","","CS8","CS7","SET8","RST8","SET7","RST7"},
   {"","RST9","SET9","RST10","SET10","CS9","CS10",""},{"","","CS12","CS11","SET12","RST12","SET11","RST11"}};
  char b[16];
  for(int ch=0;ch<12;ch++){
    snprintf(b,16,"SET%d",ch+1); assert(std::string_view(net[ch/2][posSet(ch)])==b);
    snprintf(b,16,"RST%d",ch+1); assert(std::string_view(net[ch/2][posReset(ch)])==b);
    snprintf(b,16,"CS%d",ch+1); assert(std::string_view(net[ch/2][posCs(ch)])==b);
  }
  Image idle=build(0,0,-1); assert(idle.reg[0]==0x60&&idle.reg[1]==0x0C);   // nur /CS high
  Image s=build(1,0,3); assert(s.reg[0]==(0x60|0x04)); assert(s.reg[1]==0x08); // SET1, CS4 low
  // Impulse: 12 Anforderungen -> nie mehr als 4, jede genau einmal 75 ms
  Coils c; for(int i=0;i<12;i++) c.request(i,i%2);
  int pulses[12]={0}; uint16_t last=0; unsigned t=0;
  for(;t<2000&&!c.idle();t++){ c.tick(t); assert(c.active()<=4); assert(!(c.setMask()&c.resetMask()));
    uint16_t a=c.setMask()|c.resetMask(); for(int i=0;i<12;i++) if((a&~last)&(1<<i)){pulses[i]++; assert(((c.setMask()>>i)&1)==(i%2));} last=a; }
  for(int i=0;i<12;i++) assert(pulses[i]==1); assert(t>=225&&t<240);
  // Gegenanforderung waehrend des Impulses: erst danach die andere Spule
  Coils d; d.request(0,true); d.tick(0); d.request(0,false); d.tick(10); assert(d.setMask()==1&&d.resetMask()==0); d.tick(75); assert(d.setMask()==0&&d.resetMask()==1);
  bool v; assert(parseKeys(0xFFFF,v)==0&&v); assert(parseKeys(0xFEFF,v)==0x8000); assert(parseKeys(0xFDFF,v)==0x0001); assert(parseKeys(0x7FFF,v)==0x0040);
  assert(parseKeys(0xFFFE,v)==0x0080); assert(parseKeys(0xFFEF,v)==0x0800); parseKeys(0x0000,v); assert(!v);
  puts("Sa12Logic: alle Tests bestanden"); }
