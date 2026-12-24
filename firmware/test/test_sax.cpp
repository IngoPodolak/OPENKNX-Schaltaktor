// Probelauf der Kanalfunktionen: echter Code von SaxModule und OFM-SwitchActuator (gepatcht) mit den Standardwerten der
// ETS-Applikation, nachgebildeten Relais, Lasten und Messwerten.   Aufruf: test_sax <param.bin> (siehe param_abbild.py)
#include "SaxModule.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <set>
uint32_t simMs = 1; bool simLog = false; Knx knx; OpenknxMock openknx;
static bool relay[12]; static double load_[12]; static int8_t cls[12]; static double temp = 30; static bool warnLed, dead; static int both, flips[12]; static uint16_t keys; static int pair_ = -1; static bool isPair[12];
static uint32_t nextRead[12];
void GpioMock::digitalWrite(int p, int v) { if (!v) return; const int c = p & 15, k = p & 0xF0; if ((k != 0 && k != 0x10) || c > 11) return; const bool on = k == 0; if (relay[c] != on) flips[c]++; relay[c] = on; for (int i = 0; i < 11; i++) if (isPair[i]) assert(!(relay[i] && relay[i + 1])); if (pair_ >= 0 && relay[pair_] && relay[pair_ + 1]) both++; }
int GpioMock::digitalRead(int p) { return !(keys & (1 << (p & 15))); }
static double motorEnd = -1; // Antrieb auf pair_: Endschalter schaltet nach dieser Laufzeit (s) ab
static double pos = 50, tUp = 20, tDown = 18; static uint32_t lastPos;
static double amp(int c) { if (dead) return 0; if (c == pair_) return relay[c] && pos > 0 ? 0.6 : 0; if (pair_ >= 0 && c == pair_ + 1) return relay[c] && pos < 100 ? 0.6 : 0; return relay[c] ? load_[c] : 0; }
int8_t swaReadMeasure(uint8_t c, bl0942::SensorData &d) { if (dead) return -1; if ((int32_t)(simMs - nextRead[c]) < 0) return 0; nextRead[c] = simMs + 480; d.voltage = 230; d.current = amp(c); d.watt = 230 * amp(c); d.energy = 0; d.frequency = 50; return 1; }
int8_t sa12PhaseClass(uint8_t c) { return cls[c]; } float sa12Ampere(uint8_t c) { return amp(c); } float sa12Temperature() { return temp; } void sa12Warn(bool on) { warnLed = on; }
extern SwitchActuatorModule openknxSwitchActuatorModule;
static std::vector<uint8_t> image;
static void bits(int off, uint8_t mask, int shift, int v) { uint8_t &b = knx.par[off]; b = (b & ~mask) | (v << shift & mask); }
#define SAXP(n, c, v) bits(SAX_Ch1##n + (c) * (SAX_Ch2TimeUp - SAX_Ch1TimeUp), SAX_Ch1##n##Mask, SAX_Ch1##n##Shift, v)
#define SWAP(n, c, v) bits(SWA_ParamBlockOffset + (c) * SWA_ParamBlockSize + SWA_##n, SWA_##n##Mask, SWA_##n##Shift, v)
static void run(double s) { for (const uint32_t e = simMs + (uint32_t)(s * 1000); (int32_t)(simMs - e) < 0; simMs += 5) {
    if (pair_ >= 0) { const double dt = (simMs - lastPos) / 1000.0; if (relay[pair_]) pos = max(0., pos - 100 * dt / tUp); if (relay[pair_ + 1]) pos = min(100., pos + 100 * dt / tDown); } lastPos = simMs;
    openknxSwitchActuatorModule.loop(); openknxSaxModule.loop(true); } }
static void bus(int ko, double v) { auto &g = knx.getGroupObject(ko); g.v = v; g.raw[0] = (uint8_t)v; g.init = true; openknxSwitchActuatorModule.processInputKo(g); openknxSaxModule.processInputKo(g); }
static int swaKo(int ch, int i) { return SWA_KoOffset + ch * SWA_KoBlockSize + i; }
static int saxKo(int ch, int i) { return SAX_KoCh1UpDown + ch * (SAX_KoCh2UpDown - SAX_KoCh1UpDown) + i; }
static void start(std::function<void()> cfg) {
  openknxSwitchActuatorModule.~SwitchActuatorModule(); new (&openknxSwitchActuatorModule) SwitchActuatorModule(); openknxSaxModule.~SaxModule(); new (&openknxSaxModule) SaxModule();
  knx.par.assign(200000, 0); std::copy(image.begin(), image.end(), knx.par.begin()); knx.go.clear(); std::fill(relay, relay + 12, false); std::fill(flips, flips + 12, 0); std::fill(load_, load_ + 12, 1.0); std::fill(cls, cls + 12, -1); temp = 30; dead = false; pair_ = -1; both = 0; keys = 0; std::fill(isPair, isPair + 12, false);
  for (int c = 0; c < 12; c++) SWAP(ChActive, c, 1);
  cfg(); openknxSwitchActuatorModule.setup(true); openknxSaxModule.setup(true); openknxSwitchActuatorModule.processAfterStartupDelay(); openknxSaxModule.processAfterStartupDelay(); run(4); }
int main(int, char **a) {
  setvbuf(stdout, nullptr, _IONBF, 0); std::ifstream f(a[1], std::ios::binary); image.assign(std::istreambuf_iterator<char>(f), {}); assert(image.size() > 14000);
  puts("1 Schalten aller Kanaele");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); });
  for (int c = 0; c < 12; c++) { bus(swaKo(c, SWA_KoChSwitch), 1); run(.3); assert(relay[c]); assert(knx.go[swaKo(c, SWA_KoChStatus)].v == 1); } for (int c = 0; c < 12; c++) { bus(swaKo(c, SWA_KoChSwitch), 0); run(.3); assert(!relay[c]); }
  keys = 4; run(.1); keys = 0; run(1); assert(relay[2]); keys = 4; run(.1); keys = 0; run(1); assert(!relay[2]);
  puts("1b Taste lange halten: schaltet einmal je Druck, erst nach dem Loslassen wieder");
  { int f0 = flips[2]; keys = 4; run(3); assert(relay[2] && flips[2] == f0 + 1); run(2); assert(relay[2] && flips[2] == f0 + 1); // 5 s gehalten
    keys = 0; run(.5); assert(relay[2] && flips[2] == f0 + 1);                                                                 // Loslassen schaltet nicht
    keys = 4; run(.1); keys = 0; run(.5); assert(!relay[2] && flips[2] == f0 + 2);                                             // kurzer Druck danach: aus
    keys = 4; run(.05); keys = 0; run(.05); keys = 4; run(.05); keys = 0; run(.5); assert(relay[2] && flips[2] == f0 + 3);       // Prellen 50 ms: ein Schaltvorgang
    keys = 4; run(.3); keys = 0; run(.3); keys = 4; run(.3); keys = 0; run(.5); assert(relay[2] && flips[2] == f0 + 5);         // zwei getrennte Drücke: zweimal
    bus(swaKo(2, SWA_KoChSwitch), 0); run(.5); assert(!relay[2]); }
  puts("1c Taste beim Start gedrückt: kein Schalten, bis sie losgelassen und neu gedrückt wird");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); keys = 2; });
  assert(!relay[1]); run(3); assert(!relay[1]); keys = 0; run(.5); keys = 2; run(.3); keys = 0; run(.5); assert(relay[1]);
  puts("1d Taste halten bei Sperre und Treppenlicht");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SWAP(ChStairLightActive, 5, 1); });
  { const int f0 = flips[5]; keys = 1 << 5; run(4); keys = 0; run(.5); assert(relay[5] && flips[5] == f0 + 1); // Treppenlicht: ein Start, nicht alle 250 ms
    bus(swaKo(0, SWA_KoChLock), 1); run(.3); const bool r0 = relay[0]; const int g0 = flips[0];
    keys = 1; run(3); keys = 0; run(.5); assert(flips[0] - g0 <= 1); printf("  Sperre aktiv, Taste 3 s: %d Schaltvorgang (vorher bis zu 12)\n", flips[0] - g0); (void)r0;
    bus(swaKo(0, SWA_KoChLock), 0); run(.3); }
  openknxSaxModule.processCommand("sax", false);
  puts("2 Nur messen: Relais dauerhaft ein, auch als Option");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SAXP(FunctionSel, 1, 6); SAXP(MeasureOnly, 0, 1); });
  assert(relay[0] && relay[1] && !relay[2]); bus(swaKo(0, SWA_KoChSwitch), 0); run(1); assert(relay[0]); openknxSaxModule.processCommand("sax", false);
  puts("3 Drehstrom: drei Kanaele gemeinsam, Phasen und Drehfeld");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SAXP(FunctionSel, 3, SAX_THREE); });
  for (int c = 0; c < 12; c++) cls[c] = c % 3; run(3); bus(swaKo(3, SWA_KoChSwitch), 1); run(1); assert(relay[3] && relay[4] && relay[5] && !relay[6]); simLog = true; cls[4] = 2; cls[5] = 1; run(3); simLog = false; bus(swaKo(3, SWA_KoChSwitch), 0); run(1); assert(!relay[3] && !relay[4] && !relay[5]);
  puts("4 Rollladen mit gemessener Fahrzeit");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SAXP(FunctionSel, 0, SAX_SHUTTER); SAXP(RuntimeMode, 0, 1); pair_ = 0; pos = 50; });
  simLog = true; bus(saxKo(0, 10), 1); run(90); simLog = false; printf("  Lage %.0f %%, beide Relais zugleich: %d\n", pos, both); assert(both == 0 && !relay[0] && !relay[1] && pos < 1);
  { const double a = pos; bus(saxKo(0, 9), 1); bus(saxKo(0, 0), 1); run(3); assert(!relay[0] && !relay[1] && pos == a); bus(saxKo(0, 9), 0); } // Sperre: keine Fahrbefehle
  bus(saxKo(0, 2), 40); run(40); printf("  Ziel 40 %%, erreicht %.1f %%\n", pos); assert(fabs(pos - 40) < 4 && both == 0);
  bus(saxKo(0, 0), 1); run(1); bus(saxKo(0, 0), 0); run(1); bus(saxKo(0, 0), 1); run(1); assert(both == 0); bus(saxKo(0, 1), 0); run(1); assert(!relay[0] && !relay[1]);
  puts("5 Ueberlast: groesste Verbraucher werden abgeworfen");
  auto last = [] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SAXP(FunctionSel, 9, SAX_THREE); };
  start(last); for (int c = 0; c < 12; c++) load_[c] = c == 4 ? 15 : 10; for (int c = 0; c < 10; c++) bus(swaKo(c, SWA_KoChSwitch), 1); run(5); for (int c = 0; c < 12; c++) assert(relay[c]);
  simLog = true; run(50); assert(relay[4]); run(20); assert(!relay[4] && warnLed); run(60); simLog = false; double sum = 0; for (int c = 0; c < 12; c++) sum += amp(c); printf("  Summe danach %.0f A\n", sum); assert(sum <= 120);
  int fl = flips[4]; bus(swaKo(4, SWA_KoChSwitch), 1); run(5); assert(!relay[4] && flips[4] == fl); assert(knx.go[swaKo(4, SWA_KoChStatus)].v == 0); // gesperrt, Status am Bus stimmt
  for (int c = 0; c < 4; c++) bus(swaKo(c, SWA_KoChSwitch), 0); run(590); bus(swaKo(4, SWA_KoChSwitch), 1); run(1); assert(!relay[4]); simLog = true; run(30); simLog = false; bus(swaKo(4, SWA_KoChSwitch), 1); run(1); assert(relay[4] && !warnLed);
  puts("6 Uebertemperatur, mit Oeffner und Drehstrom-Gruppe");
  start([&] { last(); SWAP(ChOperationMode, 1, 1); }); load_[1] = 12; load_[10] = 11; bus(swaKo(1, SWA_KoChSwitch), 1); run(1); assert(!relay[1]); bus(swaKo(1, SWA_KoChSwitch), 0); bus(swaKo(9, SWA_KoChSwitch), 1); run(2); assert(relay[1] && relay[9] && relay[10]);
  temp = 70; run(20); assert(relay[1] && warnLed); simLog = true; temp = 78; run(15); assert(!relay[1] && relay[10]); run(30); simLog = false; assert(!relay[9] && !relay[10] && !relay[11]);
  puts("7 Zwangsfuehrung und Thermostat flattern waehrend des Abwurfs nicht");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SAXP(ForceActive, 0, 1); }); load_[0] = 14; bus(saxKo(0, 18), 3); run(1); assert(relay[0]); temp = 90; run(20); assert(!relay[0]); fl = flips[0]; run(60); assert(flips[0] == fl); temp = 30; run(605); assert(relay[0]);
  puts("7b Speichern und Zuruecklesen");
  start([] { SAXP(FunctionSel, 0, SAX_SHUTTER); SAXP(FunctionSel, 4, SAX_SWITCH); SAXP(CountersOn, 4, 1); SAXP(RuntimeMode, 0, 1); pair_ = 0; pos = 50; }); bus(saxKo(0, 10), 1); run(90); bus(saxKo(0, 2), 70); run(40); for (int i = 0; i < 5; i++) { bus(swaKo(4, SWA_KoChSwitch), 1); run(11); bus(swaKo(4, SWA_KoChSwitch), 0); run(1); }
  openknx.flash = {}; openknxSaxModule.writeFlash(); { const auto d = openknx.flash.d; start([] {}); openknx.flash.d = d; openknx.flash.r = 0; openknxSaxModule.readFlash(d.data(), d.size()); openknx.flash.d.clear(); openknxSaxModule.writeFlash(); assert(openknx.flash.d == d); } openknx.flash = {};
  puts("7 Wiedereinschalten erst nach der eingestellten Zeit (gerade und ungerade Millisekunden)");
  for (int odd = 0; odd < 2; odd++) {
    start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); SAXP(AutoOn, 2, 1); const int o = SAX_Ch1RestartTime + 2 * (SAX_Ch2TimeUp - SAX_Ch1TimeUp); knx.par[o] = 0; knx.par[o + 1] = 10; });
    bus(swaKo(2, SWA_KoChSwitch), 1); run(2); assert(relay[2]); simMs += (simMs & 1) != odd; bus(swaKo(2, SWA_KoChSwitch), 0); for (int i = 0; i < 9; i++) { run(1); assert(!relay[2]); } run(3); assert(relay[2]); }
  puts("8 Grundplatine ohne Netz");
  start([] { for (int c = 0; c < 12; c++) SAXP(FunctionSel, c, SAX_SWITCH); }); bus(swaKo(0, SWA_KoChSwitch), 1); run(2); dead = true; run(5); dead = false; run(5); assert(relay[0]);
  puts("9 Zufallsbedienung aller Funktionen");
  srand(3); const int fn[] = {0, 1, 2, 3, 4, 6, 7, 10, 11, 12, 13, 14}; for (int r = 0; r < 60; r++) { start([&] { for (int c = 0; c < 12; c++) { const int k = fn[rand() % 12]; SAXP(FunctionSel, c, k); SAXP(RuntimeMode, c, rand() % 2); SAXP(ForceActive, c, rand() % 2); SAXP(AutoOn, c, rand() % 4 == 0); } }); { int c = 0; auto sel = [](int c) { return (knx.par[SAX_Ch1FunctionSel + c * (SAX_Ch2TimeUp - SAX_Ch1TimeUp)] & SAX_Ch1FunctionSelMask) >> SAX_Ch1FunctionSelShift; }; while (c < 12) { const int k = sel(c); if ((k == 3 || k == 4 || k >= 10) && c < 11) { isPair[c] = true; c += 2; } else if (k == 2 && c < 10) c += 3; else c++; } } for (int i = 0; i < 400; i++) { bus(100 + rand() % 1200, rand() % 4 ? rand() % 2 : rand() % 101); if (rand() % 9 == 0) keys = 1 << rand() % 12; else keys = 0; cls[rand() % 12] = rand() % 4 - 1; if (rand() % 50 == 0) temp = 20 + rand() % 70; run((rand() % 400) / 1000.0); } openknxSaxModule.processCommand("sax", false); openknxSaxModule.savePower(); openknx.flash = {}; openknxSaxModule.writeFlash(); assert(openknx.flash.d.size() == openknxSaxModule.flashSize()); openknxSaxModule.readFlash(openknx.flash.d.data(), openknx.flash.d.size()); }
  puts("Kanalfunktionen: Probelauf bestanden"); }
