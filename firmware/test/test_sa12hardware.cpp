// Probelauf der echten Hardwareschicht (hw/Sa12Hardware.cpp) an einer nachgebildeten Grundplatine:
// 595-Kette, Wächter, 12 Messchips BL0942 am gemeinsamen UART, CF1 von Kanal 1, Relais mit Ansprechzeit, Drehstromnetz.
#include "Sa12Hardware.h"
#include "SwitchActuatorChannel.h"
#include "hardware/dma.h"
#include "pico/time.h"
#include <SPI.h>
#include <Wire.h>
#include <cassert>
#include <random>
#include <vector>
FakeOpenknx openknx; WireMock Wire; FakeSpi SPI; static FakePio fp; PIO pio1 = &fp;
int8_t sa12PhaseClass(uint8_t);
int8_t swaReadMeasure(uint8_t, bl0942::SensorData &);
static std::mt19937 rng(7);
struct World {
  double t = 1000;               // us
  double base = 4294967296.0 - 12e6; // der 32-Bit-Zähler läuft im Test über
  double volt[12], amp[12], lag[12], ilag[12], opSet[12], opReset[12]; bool chips = true, cf1Wire = true;
  uint8_t sr[6] = {}, out[6] = {}; bool latch = false; double lastLatch = 0, maxGap = 0;
  bool relay[12] = {}; double coil[12][2]; int pulses = 0; double minPulse = 1e9, maxPulse = 0; int maxCoils = 0;
  struct Ev { int ch; bool on; double at; }; std::vector<Ev> ev;
  std::vector<uint8_t> frame; double txFree = 0; int txQueued = 0; std::vector<double> txDone; double mosiLow = -1; bool garbage = true;
  bool wp[12] = {}; int cf1Mode = 0; int configs = 0;
  int idRaw = 0; long spiBytes = 0, latches = 0; std::vector<uint32_t> leds;   // Basis-Kennung (ADC-Rohwert), Zähler, Lichtpunkte
  bool rx = false; uint8_t *dst = nullptr; uint need = 0; double replyEnd = -1; std::vector<uint8_t> reply; int badReq = 0;
  void (*isr)() = nullptr; double nextEdge = 0; alarm_callback_t cb = nullptr; double cbAt = 0; int id = 0; bool inIrq = false;
  double turns(double x) const { const double s = x / 1e6; return 50.02 * s + 0.03 * (1 - cos(s / 3)) ; }
  double wave(int c, double x, bool cur) const { const double y = 2 * M_PI * (turns(x - 570) - lag[c] - (cur ? ilag[c] : 0)); return sin(y) + 0.03 * sin(3 * y) + 0.02 * sin(5 * y); }
  int selected() const { int s = -1, n = 0; for (int c = 0; c < 12; c++) if (!(out[c / 2] & (1 << Sa12::posCs(c)))) { s = c; n++; } assert(n <= 1); return s; }
  double zeroAfter(double x, double l) const { double k = ceil(turns(x) - l + 1e-9), z = x; for (int i = 0; i < 8; i++) z += (k - (turns(z) - l)) / 50e-6; return z; }
  void onLatch() {
    maxGap = max(maxGap, t - lastLatch); lastLatch = t; latches++; int coils = 0;
    for (int c = 0; c < 12; c++) for (int k = 0; k < 2; k++) {
      const int bit = 1 << (k ? Sa12::posSet(c) : Sa12::posReset(c)); const bool was = out[c / 2] & bit, is = sr[c / 2] & bit; coils += is;
      if (is && !was) { coil[c][k] = t; pulses++; ev.push_back({c, (bool)k, t + (k ? opSet[c] : opReset[c])}); }
      if (!is && was) { minPulse = min(minPulse, t - coil[c][k]); maxPulse = max(maxPulse, t - coil[c][k]); } }
    maxCoils = max(maxCoils, coils); memcpy(out, sr, 6);
  }
  void setLatch(bool v) { if (v && !latch) onLatch(); latch = v; }
  void byteDone(uint8_t b) {
    if (garbage) return; frame.push_back(b);
    if (frame[0] == 0x58 && frame.size() == 2) { const int c = selected(); const uint8_t r = frame[1]; frame.clear(); if (c >= 0 && chips) answer(c, r); }
    else if (frame[0] == 0xA8 && frame.size() == 6) { uint8_t s = 0; for (int i = 0; i < 5; i++) s += frame[i];
      if ((uint8_t)~s == frame[5]) { if (frame[1] == 0x1D) for (bool &w : wp) w = frame[2] == 0x55; else if (frame[1] == 0x18 && wp[0]) { cf1Mode = frame[2] & 3; configs++; nextEdge = t; } } frame.clear(); }
    else if (frame[0] != 0x58 && frame[0] != 0xA8) { badReq++; garbage = true; frame.clear(); }
  }
  void answer(int c, uint8_t r) {
    reply.clear(); auto put = [&](uint32_t v, int n) { while (n--) { reply.push_back(v); v >>= 8; } };
    if (r == 0xAA) { reply.push_back(0x55); put(amp[c] * 325097, 3); put(volt[c] * 13854.4, 3); put(0, 3); put(volt[c] * amp[c] * 703.7, 3); put(5, 3); put(20000, 2); put(0, 4); }
    else { assert(r == 1 || r == 2); const double a = r == 2 ? volt[c] * 860 : amp[c] * 5000; put((uint32_t)((int)(wave(c, t, r == 1) * a + 300 + (int)(rng() % 200))) & 0xFFFFF, 3); }
    uint8_t s = 0x58 + (r == 0xAA ? 0 : r); for (uint8_t b : reply) s += b; reply.push_back(~s);
    if (rx && dst) { replyEnd = t + 150 + reply.size() * 1042; assert(reply.size() == need); }
  }
  void go(double us) {
    const double end = t + us;
    while (true) { // Ereignisse in Zeitfolge
      double e = end; int k = 0;
      if (!txDone.empty() && txDone[0] < e) { e = txDone[0]; k = 1; }
      if (replyEnd > 0 && replyEnd < e) { e = replyEnd; k = 2; }
      if (!inIrq && cb && cbAt < e) { e = cbAt; k = 3; }
      if (!inIrq && isr && cf1Wire && volt[0] > 10 && nextEdge < e) { e = nextEdge; k = 4; }
      if (e > t) t = e; if (!k) break;
      if (k == 1) { txDone.erase(txDone.begin()); const uint8_t b = txB[0]; txB.erase(txB.begin()); byteDone(b); }
      if (k == 2) { memcpy(dst, reply.data(), reply.size()); need = 0; replyEnd = -1; }
      if (k == 3) { auto f = cb; cb = nullptr; inIrq = true; t += 4; f(id, nullptr); inIrq = false; }
      if (k == 4) { inIrq = true; if (cf1Mode != 0 || t > 1) isr(); inIrq = false; nextEdge = cf1Mode == 2 ? zeroAfter(t - 570 + 100, lag[0]) + 570 : t + 37000; }
    }
  }
  std::vector<uint8_t> txB;
  void put(uint8_t b) { txFree = max(txFree, t) + 1041.7; txDone.push_back(txFree); txB.push_back(b); }
} w;
uint32_t time_us_32() { w.go(1.5); return (uint32_t)(uint64_t)(w.base + w.t); } uint32_t micros() { return time_us_32(); } uint32_t millis() { w.go(0.5); return (uint32_t)(w.t / 1000); }
void delayMicroseconds(uint32_t u) { w.go(u); } void busy_wait_us_32(uint32_t u) { w.t += u; }
void pinMode(int, int) {} void digitalWrite(int p, int v) { if (p == SA12_PIN_LATCH) w.setLatch(v); } int digitalRead(int) { return 1; } int analogRead(int p) { assert(p == 28); return w.idRaw + (int)(rng() % 9) - 4; }
void attachInterrupt(int p, void (*f)(), int m) { assert(p == 22 && m == FALLING); w.isr = f; }
void FakeSpi::transfer(uint8_t b) { w.spiBytes++; assert(w.txDone.empty() || !"Schieben waehrend UART"); memmove(w.sr + 1, w.sr, 5); w.sr[0] = b; w.garbage = true; w.frame.clear(); w.go(82); }
int pio_claim_unused_sm(PIO, bool) { static int n = 0; return n++; }
static bool isTx(uint s) { return s == 1; }
void pio_sm_set_enabled(PIO, uint s, bool e) { if (s == 2) w.rx = e; }
void pio_sm_clear_fifos(PIO, uint s) { if (isTx(s)) { w.txDone.clear(); w.txB.clear(); w.txFree = w.t; } }
void pio_gpio_init(PIO, uint p) { if (p != 7) return; if (w.mosiLow > 0 && w.t - w.mosiLow > 33 * 104.2) { w.garbage = false; w.frame.clear(); } w.mosiLow = -1; }
void pio_sm_put(PIO, uint s, uint32_t v) { if (isTx(s)) { assert(w.txDone.size() < 9); w.put(v); } else if (s == 0) w.leds.push_back(v); } void pio_sm_put_blocking(PIO p, uint s, uint32_t v) { pio_sm_put(p, s, v); }
bool pio_sm_is_tx_fifo_full(PIO, uint) { return w.txDone.size() >= 9; } bool pio_sm_is_tx_fifo_empty(PIO, uint) { return w.txDone.size() <= 1; }
void gpio_set_function(uint p, int) { if (p == 7) { w.txDone.clear(); w.txB.clear(); } } void gpio_init(uint) {} void gpio_put(uint p, int v) { if (p == 15) w.setLatch(v); if (p == 7 && !v) w.mosiLow = w.t; } void gpio_set_dir(uint, int) {}
void dma_channel_configure(uint, const dma_channel_config *, volatile void *d, const volatile void *, uint n, bool) { w.dst = (uint8_t *)d; w.need = n; w.replyEnd = -1; } void dma_channel_abort(uint) { w.need = 0; w.replyEnd = -1; } bool dma_channel_is_busy(uint) { return w.need > 0; }
alarm_id_t add_alarm_in_us(uint64_t u, alarm_callback_t f, void *, bool) { assert(u > 0 && u < 40000); assert(!w.cb); w.cb = f; w.cbAt = w.t + u; return ++w.id; } bool cancel_alarm(alarm_id_t) { w.cb = nullptr; return true; }

static void run(double s) { const double e = w.t + s * 1e6; while (w.t < e) { sa12Driver.service(); w.go(20 + rng() % 400 + (rng() % 50 == 0 ? 6000 : 0)); } } // Hauptschleife mit Aussetzern
static double check(const char *was, bool timed, bool expectCurrent) {
  w.ev.clear(); for (int r = 0; r < 4; r++) { for (int c = 0; c < 12; c++) sa12Driver.GPIOdigitalWrite((r % 2 ? SA12_VPIN_RESET : SA12_VPIN_SET) + c, 1); run(1.3); }
  assert(w.ev.size() == 48); double worst = 0; int near = 0;
  for (auto &e : w.ev) { const bool cur = !e.on && expectCurrent && w.amp[e.ch] >= 0.3; double x = (w.turns(e.at + (e.on ? 0 : 500)) - w.lag[e.ch] - (cur ? w.ilag[e.ch] : 0)) * 2; const double err = fabs(x - round(x)) * 10000; worst = max(worst, err); near += err < 500; if (timed && err >= 500) printf("    Kanal %d %s %.0f us\n", e.ch + 1, e.on ? "ein" : "aus", (x - round(x)) * 10000); }
  printf("%s: 48 Schaltungen, groesster Abstand zum Nulldurchgang %.0f us, %d unter 0,5 ms\n", was, worst, near); if (timed) assert(worst < 500); else assert(near < 24); return worst; }
int main() {
  setvbuf(stdout, nullptr, _IONBF, 0);
  for (int c = 0; c < 12; c++) { w.volt[c] = 230; w.amp[c] = c % 4 ? 2 : 0; w.lag[c] = (c % 3) / 3.0; w.ilag[c] = c == 5 ? 0.1 : 0.02; w.opSet[c] = 8000 + 200 * c; w.opReset[c] = 6000 + 100 * c; }
  openknxSa12HardwareModule.setup(true); sa12Driver.init();
  // Falsche Grundplatine: Dimmer (4,7 kΩ -> 1,05 V), Heizungsaktor (10 kΩ -> 1,65 V), keine Basis (3,3 V), Wert in der Lücke.
  // Erwartung: kein Byte über X1, keine LATCH-Flanke (Wächter hält die Basis aus), NETZ blinkt rot, keine Freigabe.
  for (int raw : {1309, 2048, 4095, 1690}) {
    w.idRaw = raw; w.leds.clear(); run(3);
    assert(!sa12Driver.baseReleased() && sa12Driver.kennung().fehler());
    assert(w.spiBytes == 0 && w.latches == 0 && !w.latch && w.pulses == 0);
    bool rot = false, aus = false;
    for (size_t i = 0; i + 13 < w.leds.size(); i += 14) { rot |= w.leds[i] == (20u << 16); aus |= w.leds[i] == 0; }
    assert(rot && aus);
    sa12Driver.GPIOdigitalWrite(SA12_VPIN_SET + 2, 1); run(0.5); assert(w.spiBytes == 0 && w.pulses == 0);   // Schaltbefehl wirkt nicht
  }
  printf("Falsche Grundplatine: gesperrt, kein Schieben, keine LATCH-Flanke, NETZ blinkt rot\n");
  // Richtige Basis (0 V, mit Rauschen): wird frei, danach normaler Betrieb
  w.idRaw = 4; w.lastLatch = w.t; run(3.5); assert(sa12Driver.baseReleased() && w.latches > 0); w.maxGap = 0;
  run(20);
  assert(w.configs >= 1 && w.cf1Mode == 2 && !w.wp[0]);                        // CF1 umgestellt, Schreibschutz wieder zu
  openknxSa12HardwareModule.processCommand("sa12 netz", false);
  for (int c = 0; c < 12; c++) assert(sa12PhaseClass(c) == c % 3);
  bl0942::SensorData d; assert(swaReadMeasure(3, d) == 1 && fabs(d.voltage - 230) < 1 && fabs(d.current - 2 * (3 % 4 ? 1 : 0)) < 0.01);
  assert(fabs(sa12Driver.temperature() - 30) < 0.1); Wire.celsius = -7.5; run(12); assert(fabs(sa12Driver.temperature() + 7.5) < 0.1); Wire.sensor = false; run(45); assert(std::isnan(sa12Driver.temperature())); Wire.sensor = true; Wire.celsius = 71; run(15); assert(fabs(sa12Driver.temperature() - 71) < 0.1); // Gerätetemperatur
  check("nicht eingemessen", false, false);
  char b[64]; for (int c = 0; c < 12; c++) { snprintf(b, 64, "sa12 zeit %d %.1f %.1f", c + 1, w.opSet[c] / 1000, w.opReset[c] / 1000); openknxSa12HardwareModule.processCommand(b, false); }
  assert(openknx.flash.saves == 12); openknxSa12HardwareModule.processCommand("sa12 zeit 13 1 1", false); openknxSa12HardwareModule.processCommand("sa12 zeit x", false); assert(openknx.flash.saves == 12);
  openknxSa12HardwareModule.writeFlash(); assert(openknx.flash.d.size() == openknxSa12HardwareModule.flashSize()); for (int c = 0; c < 12; c++) sa12Driver.operateTime(c, 0, 0);
  openknxSa12HardwareModule.readFlash((const uint8_t *)openknx.flash.d.data(), openknx.flash.d.size()); assert(sa12Driver.operateTime(11, true) == 102);
  run(20); check("mit CF1", true, true);
  openknxSa12HardwareModule.savePower(); w.ev.clear(); { const double t = w.t; sa12Driver.GPIOdigitalWrite(SA12_VPIN_SET, 1); while (w.ev.empty()) sa12Driver.service(); assert(w.ev[0].at - w.opSet[0] - t < 1500); } openknxSa12HardwareModule.restorePower(); // Busausfall: sofort
  w.volt[0] = 0; run(15); assert(sa12PhaseClass(0) == -1); for (int c = 1; c < 12; c++) assert(sa12PhaseClass(c) == c % 3);  // Kanal 1 spannungslos
  w.volt[0] = 230; w.cf1Wire = false; run(40); check("ohne CF1", true, true); for (int c = 0; c < 12; c++) assert(sa12PhaseClass(c) == c % 3);
  w.cf1Wire = true; w.nextEdge = w.t; run(20); check("CF1 wieder da", true, true);
  w.chips = false; run(5); assert(!sa12Driver.baseAlive()); assert(swaReadMeasure(3, d) == -1); w.chips = true; for (bool &x : w.wp) x = false; w.cf1Mode = 0; w.nextEdge = w.t; // Netzausfall der Grundplatine: Chips wie ab Werk
  for (int c = 0; c < 12; c++) w.lag[c] = ((2 * c) % 3) / 3.0; run(40); assert(w.cf1Mode == 2); for (int c = 0; c < 12; c++) assert(sa12PhaseClass(c) == (2 * c) % 3); // danach Linksfeld
  check("nach Netzausfall", true, true);
  printf("Impulse %.1f..%.1f ms, hoechstens %d Spulen zugleich, groesster Abstand der LATCH-Flanken %.0f ms, verstuemmelte Anfragen %d\n", w.minPulse / 1000, w.maxPulse / 1000, w.maxCoils, w.maxGap / 1000, w.badReq);
  assert(w.minPulse > 74000 && w.maxPulse < 105000 && w.maxCoils <= 4 && w.maxGap < 120000);
  puts("Sa12Hardware: Probelauf bestanden"); }
