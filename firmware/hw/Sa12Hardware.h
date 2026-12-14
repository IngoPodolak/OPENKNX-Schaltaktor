#pragma once
// Hardwareschicht des OpenKNX-Schaltaktors 12-fach: Universal-Controllerfront (RP2040) + Grundplatine.
// Die Grundplatine hat keinen Controller. Die Front bedient über X1 (SPI hinter dem Isolator):
//   6 x 74HC595 -> ULN2003A -> 24 Relaisspulen, dazu die /CS-Leitungen der 12 Messchips BL0942
//   Wächter 74LVC1G123 an LATCH (ohne Impulse nach ca. 0,2 s: Register hochohmig)
// Das Modul OFM-SwitchActuator spricht nur "Pins" an. Diese Schicht stellt sie als virtuelle Pins bereit
// (GPIO-Erweiterung Nr. 1 des OpenKNX-GPIO-Managers) und übersetzt sie in Registerbilder, Spulenimpulse,
// Lichtpunkte und Tasten.
#include "OpenKNX.h"
#include "Sa12Logic.h"

// Anschlüsse des RP2040 auf der Universal-Controllerfront (common/controllerfront)
#define SA12_PIN_MISO 4
#define SA12_PIN_MEN 5       // X1.10, beim Schaltaktor high-aktiv: Messtakt an die BL0942 durchschalten
#define SA12_PIN_SCK 6
#define SA12_PIN_MOSI 7
#define SA12_PIN_LED_DATA 8
#define SA12_PIN_IN_CLK 11
#define SA12_PIN_IN_LOAD 12
#define SA12_PIN_IN_DATA 13
#define SA12_PIN_LATCH 15
#define SA12_PIN_IRQ 22      // Nulldurchgang des Messchips Kanal 1 (zurzeit nicht ausgewertet)
#define SA12_PIN_BASE_ID 28

// virtuelle Pins (untere 8 Bit der Pinnummer 0x01xx)
#define SA12_VPIN_SET 0x00    // + Kanal 0..11
#define SA12_VPIN_RESET 0x10
#define SA12_VPIN_CS 0x20     // low = Messchip gewählt
#define SA12_VPIN_EN 0x30     // ohne Funktion (die Messchips sind dauernd versorgt)
#define SA12_VPIN_STATUS 0x40 // high = Lichtpunkt des Kanals an
#define SA12_VPIN_SWITCH 0x50 // low = Taster gedrückt
#define SA12_VPIN_FUSE 0x60   // high = Vorsicherung des Kanals ausgelöst (Lichtpunkt rot)

#define SA12_LEDS 14          // 0 NETZ, 1 HAND, 2..13 Kanal 1..12
#define SA12_LED_LEVEL 20     // Helligkeit 0..255; die Front hängt am Bus
#define SA12_REFRESH_MS 50    // Registerbild und Wächterimpuls mindestens so oft

class Sa12Driver : public OpenKNX::GPIO::Base
{
  public:
    int init() override;
    void GPIOpinMode(uint8_t pin, int mode, bool preset, int status) override;
    void GPIOdigitalWrite(uint8_t pin, int status) override;
    bool GPIOdigitalRead(uint8_t pin) override;
    inline const bool isInitialized() override { return true; }
    inline OpenKNX::GPIO::GPIOInitState getInitState() override { return OpenKNX::GPIO::GPIOInitState::OK; }

    void service();           // aus der Hauptschleife, so oft wie möglich
    float baseIdVolt();
    uint16_t keys() const { return _keys; }
    bool keysValid() const { return _keysValid; }

  private:
    void flush();             // 6 Byte schieben, LATCH-Flanke (übernimmt und triggert den Wächter)
    void readKeys();
    void showLeds();

    Sa12::Coils _coils;
    int8_t _selected = -1;
    bool _spiReady = false;
    uint32_t _lastFlush = 0, _lastKeys = 0;
    uint16_t _status = 0, _fuse = 0, _keys = 0;
    bool _keysValid = false, _ledDirty = true;
    int _sm = -1;
};

// Eigenes kleines Modul: hält die Hardwareschicht am Laufen (Wächter, Spulenimpulse, Tasten, Lichtpunkte)
class Sa12HardwareModule : public OpenKNX::Module
{
  public:
    const std::string name() override { return "SA12-Hardware"; }
    const std::string version() override { return "0.1"; }
    void setup(bool configured) override;
    void loop() override;
    void showHelp() override;
    bool processCommand(const std::string cmd, bool diagnoseKo) override;
};

extern Sa12Driver sa12Driver;
extern Sa12HardwareModule openknxSa12HardwareModule;
