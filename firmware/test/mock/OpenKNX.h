#pragma once
// Nachbildung der Umgebung (Arduino, RP2040, OpenKNX) für test_sa12hardware.cpp: gerade so viel, wie Sa12Hardware.cpp benutzt.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
using std::max; using std::min;
typedef unsigned int uint;
#define OUTPUT 1
#define INPUT 0
#define HIGH 1
#define LOW 0
#define FALLING 2
#define MSBFIRST 1
#define SPI_MODE0 0
#define OPENKNX_SWA_BL0942_UREF 13854.4
#define OPENKNX_SWA_BL0942_IREF 325097.0
#define OPENKNX_SWA_BL0942_PREF 703.7
#define OPENKNX_SWA_BL0942_EREF 6040.0
uint32_t micros(); uint32_t millis(); uint32_t time_us_32();
void delayMicroseconds(uint32_t);
void pinMode(int, int); void digitalWrite(int, int); int digitalRead(int); int analogRead(int); inline void analogReadResolution(int) {}
inline int digitalPinToInterrupt(int p) { return p; }
void attachInterrupt(int, void (*)(), int);
#define logInfoP(...) (printf("  "), printf(__VA_ARGS__), printf("\n"))
#define logErrorP logInfoP
namespace OpenKNX {
  namespace GPIO { enum class GPIOInitState { OK };
    struct Base { virtual int init() = 0; virtual void GPIOpinMode(uint8_t, int, bool, int) = 0; virtual void GPIOdigitalWrite(uint8_t, int) = 0;
      virtual bool GPIOdigitalRead(uint8_t) = 0; virtual const bool isInitialized() = 0; virtual GPIOInitState getInitState() = 0; }; }
  struct Module { virtual const std::string name() = 0; virtual const std::string version() = 0; virtual void setup(bool) {} virtual void loop() {}
    virtual void showHelp() {} virtual bool processCommand(const std::string, bool) { return false; } virtual void savePower() {} virtual bool restorePower() { return false; }
    virtual uint16_t flashSize() { return 0; } virtual void writeFlash() {} virtual void readFlash(const uint8_t *, const uint16_t) {} };
}
struct FakeFlash { std::string d; size_t r = 0; int saves = 0; void save() { saves++; } void writeByte(uint8_t b) { d += (char)b; } void writeWord(uint16_t w) { writeByte(w >> 8); writeByte(w); }
  uint8_t readByte() { return d[r++]; } uint16_t readWord() { uint16_t a = readByte(); return a << 8 | readByte(); } };
struct FakeOpenknx { FakeFlash flash; struct { void printHelpLine(const char *, const char *) {} } console; };
extern FakeOpenknx openknx;
