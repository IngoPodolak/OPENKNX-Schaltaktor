#pragma once
// Hardwareschicht des OpenKNX-Schaltaktors 12-fach: Universal-Controllerfront (RP2040) + Grundplatine.
// Die Grundplatine hat keinen Controller. Die Front bedient über X1 (hinter dem Isolator):
//   6 x 74HC595 -> ULN2003A -> 24 Relaisspulen, dazu je Messchip eine Auswahlleitung (SPI: SCK, MOSI, LATCH)
//   12 x BL0942 als UART (9600 Baud): Anfrage über MOSI an alle zugleich, die Antwort des gewählten Chips kommt über MISO.
//   SCK ruht dabei, die Registerinhalte bleiben also stehen.
//   Wächter 74LVC1G123 an LATCH (ohne Impulse nach ca. 0,2 s: Register hochohmig)
// Das Modul OFM-SwitchActuator spricht nur "Pins" an. Diese Schicht stellt sie als virtuelle Pins bereit
// (GPIO-Erweiterung Nr. 1 des OpenKNX-GPIO-Managers) und übersetzt sie in Registerbilder, Spulenimpulse,
// Lichtpunkte und Tasten.
#include "OpenKNX.h"
#include "Sa12Logic.h"
#include "Sa12Mains.h"
#include "Sa12Temp.h"
#include "BasisKennung.h"   // common/firmware: Kennung der Grundplatine (X1.14)

// Anschlüsse des RP2040 auf der Universal-Controllerfront (common/controllerfront)
#define SA12_PIN_MISO 4
#define SA12_PIN_CS_ADC 5    // X1.10, beim Schaltaktor ohne Funktion
#define SA12_PIN_SCK 6
#define SA12_PIN_MOSI 7
#define SA12_PIN_LED_DATA 8
#define SA12_PIN_IN_CLK 11
#define SA12_PIN_IN_LOAD 12
#define SA12_PIN_IN_DATA 13
#define SA12_PIN_LATCH 15
#define SA12_PIN_IRQ 22      // CF1 des Messchips von Kanal 1: low in der positiven, high in der negativen Halbwelle
#define SA12_PIN_BASE_ID 28

// virtuelle Pins (untere 8 Bit der Pinnummer 0x01xx)
#define SA12_VPIN_SET 0x00    // + Kanal 0..11
#define SA12_VPIN_RESET 0x10
#define SA12_VPIN_CS 0x20     // ohne Funktion (die Hardwareschicht fragt die Messchips selbst ab)
#define SA12_VPIN_EN 0x30     // ohne Funktion (die Messchips sind dauernd versorgt)
#define SA12_VPIN_STATUS 0x40 // high = Lichtpunkt des Kanals an
#define SA12_VPIN_SWITCH 0x50 // low = Taster gedrückt
#define SA12_VPIN_FUSE 0x60   // high = Vorsicherung des Kanals ausgelöst (Lichtpunkt rot)

#define SA12_LEDS 14          // 0 NETZ, 1 HAND, 2..13 Kanal 1..12
#define SA12_LED_LEVEL 20     // Helligkeit 0..255; die Front hängt am Bus
#define SA12_REFRESH_MS 80    // Registerbild und Wächterimpuls mindestens so oft

#define SA12_METER_BAUD 9600    // Messchip: SCLK_BPS an 3,3 V
#define SA12_METER_BREAK_US 4500 // MOSI so lange low setzt die Schnittstelle aller Messchips zurück (mehr als 32 Nullbits)
#define SA12_METER_GAP_US 1200   // danach Ruhe, bevor die Anfrage kommt
#define SA12_METER_TIMEOUT_US 42000 // 2 Byte hin, 23 Byte zurück dauern etwa 27 ms

// Phasenlage und Schalten im Nulldurchgang
#define SA12_CF1_DELAY_US 570       // Verspätung des Signals CF1 gegen das Netz (Datenblatt)
#define SA12_WAVE_DELAY_US 570      // Verspätung der Momentanwerte, solange nicht an Kanal 1 gemessen (Annahme: gleiche Filterkette)
#define SA12_WAVE_LATCH_US 2083     // vom Senden der Anfrage bis zu deren letztem Bit (20 Bit): dann entsteht der Momentanwert
#define SA12_WAVE_TIMEOUT_US 12000  // je Momentanwert (üblich 6,5 ms)
#define SA12_WAVE_WINDOW_MS 70      // so lange nach dem letzten Schieben, danach ist der Wächterimpuls fällig
#define SA12_MIN_VOLT 100           // darunter gilt ein Kanal als spannungslos
#define SA12_MIN_AMP 0.3f           // ab diesem Strom wird dessen Nulldurchgang bestimmt
#define SA12_FIRE_LEAD_US 1500      // Vorlauf zum Schieben der Register
#define SA12_OPEN_LEAD_US 500       // Kontakt so viel vor dem Strom-Nulldurchgang öffnen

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
    // Kennung der Grundplatine: bis zur Freigabe schiebt die Schicht nichts über X1 und gibt keine LATCH-Flanke –
    // der Wächter der Basis hält dann alle Ausgänge aus. Passt die Kennung nicht, bleibt es dabei (NETZ blinkt rot).
    bool baseReleased() const { return _kennung.freigegeben(); }
    const BasisKennung::Pruefung &kennung() const { return _kennung; }
    // neuer Messwert eines Kanals seit dem letzten Aufruf? (jeder Wert wird nur einmal geliefert)
    bool takeReading(uint8_t ch, Sa12::Reading &r);
    bool readingValid(uint8_t ch) const { return _validity.valid(ch); }
    bool baseAlive() const { return _validity.any(); }
    uint16_t keys() const { return _keys; }
    bool keysValid() const { return _keysValid; }

    // Phasenlage: Klasse 0/1/2 (untereinander je 120 Grad verspätet), -1 = unbekannt
    int8_t phaseClassOf(uint8_t ch) const;
    void phaseInfo(std::string &text) const;
    void phaseInfo(uint8_t ch, std::string &text) const;

    // Ansprechzeiten der Relais in 0,1 ms; 0 = nicht eingemessen, dann schaltet der Kanal ohne Bezug zum Netz
    uint16_t operateTime(uint8_t ch, bool on) const { return on ? _tSet[ch] : _tReset[ch]; }
    void operateTime(uint8_t ch, uint16_t on, uint16_t off) { _tSet[ch] = on; _tReset[ch] = off; }
    void hurry(bool on) { _hurry = on; } // Busspannungsausfall: nicht auf den Nulldurchgang warten

    float ampereOf(uint8_t ch) const { return live(ch) ? ampere(ch) : 0; }
    float temperature() const { return _temp.value(); }  // °C, NAN = kein Fühler
    void warn(bool on) { if (on != _warn) { _warn = on; _ledDirty = true; } } // Überlast/Übertemperatur: NETZ orange

    void onFire(); // aus dem Zeitgeber-Interrupt
    void onCf1();  // aus dem Pin-Interrupt

  private:
    void flush();             // 6 Byte schieben, LATCH-Flanke (übernimmt und triggert den Wächter)
    void shift();             // nur schieben
    bool armed();             // wartet eine vorbereitete Ausgabe auf ihren Zeitpunkt?
    uint16_t plan(uint16_t mask, uint32_t *fire); // Kanäle, die im Nulldurchgang schalten können
    void clockStep();
    void readKeys();
    void showLeds();
    void checkBaseId(uint32_t now);

    void meterInit();
    void meterStep();
    void meterAbort();
    void meterStart();
    void nextJob();
    void receive(uint8_t bytes);
    void request(uint8_t a, uint8_t b);
    void readingDone(bool ok);
    void waveDone();
    float volt(uint8_t ch) const { return _reading[ch].vRms / (float)OPENKNX_SWA_BL0942_UREF; }
    float ampere(uint8_t ch) const { return _reading[ch].iRms / (float)OPENKNX_SWA_BL0942_IREF; }
    bool live(uint8_t ch) const { return _validity.valid(ch) && volt(ch) > SA12_MIN_VOLT; }
    bool cf1Alive() const { return _cf1Seen && (uint32_t)(millis() - _cf1Ms) < 1000; }

    enum class Meter : uint8_t { Off, Idle, Break, Gap, Reply, Send };
    enum class Job : uint8_t { Values, VoltWave, CurrentWave, Config };
    Sa12::Coils _coils;
    Sa12::Validity _validity;
    Sa12::Reading _reading[SA12_CHANNELS];
    uint16_t _fresh = 0;
    Meter _meter = Meter::Off;
    uint32_t _meterSince = 0;  // us
    uint8_t _meterChannel = 0;
    uint8_t _reply[Sa12::REPLY_BYTES] = {};
    int _txSm = -1, _rxSm = -1, _dma = -1;
    unsigned _rxOffset = 0;
    bool _aliveShown = false;
    int8_t _selected = -1;
    bool _spiReady = false;
    uint32_t _lastFlush = 0, _lastKeys = 0;
    uint16_t _status = 0, _fuse = 0, _keys = 0;
    bool _keysValid = false, _ledDirty = true;
    int _sm = -1;

    Job _job = Job::Values;
    uint8_t _jobChannel = 0, _nextValues = 0, _nextWave = 0, _nextCurrent = 0, _wavesLeft = 0;
    bool _currentTurn = false;
    uint32_t _configMs = 0;
    uint8_t _config[3 * Sa12::WRITE_BYTES] = {}, _configPos = 0;
    uint32_t _sampleUs = 0;
    Sa12::WaveFit _fit;
    Sa12::MainsClock _clock;
    Sa12::EdgeFilter _edges;
    int8_t _ref = -1; // ohne CF1: Kanal, der die Netzuhr führt
    Sa12::Offset _vOff[SA12_CHANNELS], _iOff[SA12_CHANNELS];
    float _waveDelay = SA12_WAVE_DELAY_US;
    bool _waveDelayMeasured = false;
    volatile uint32_t _cf1Ring[8] = {};
    volatile uint8_t _cf1Head = 0;
    uint8_t _cf1Tail = 0;
    bool _cf1Seen = false;
    uint32_t _cf1Ms = 0;
    uint16_t _tSet[SA12_CHANNELS] = {}, _tReset[SA12_CHANNELS] = {};
    bool _hurry = false, _warn = false;
    BasisKennung::Pruefung _kennung{BasisKennung::Basis::Schaltaktor};
    uint32_t _kennungMs = 0;
    bool _blink = false;
    Sa12Temp _temp;
    bool _armed = false;
    volatile bool _fired = false;
    uint32_t _fireAt = 0;
    int32_t _alarm = 0;
};

// Eigenes kleines Modul: hält die Hardwareschicht am Laufen (Wächter, Spulenimpulse, Tasten, Lichtpunkte)
class Sa12HardwareModule : public OpenKNX::Module
{
  public:
    const std::string name() override { return "SA12-Hardware"; }
    const std::string version() override { return "0.2"; }
    void setup(bool configured) override;
    void loop() override;
    void savePower() override;
    bool restorePower() override;
    uint16_t flashSize() override;
    void writeFlash() override;
    void readFlash(const uint8_t *data, const uint16_t size) override;
    void showHelp() override;
    bool processCommand(const std::string cmd, bool diagnoseKo) override;

  private:
    bool _kennungFreiGemeldet = false;
    uint32_t _kennungFehlerMs = 0;
};

extern Sa12Driver sa12Driver;
extern Sa12HardwareModule openknxSa12HardwareModule;
