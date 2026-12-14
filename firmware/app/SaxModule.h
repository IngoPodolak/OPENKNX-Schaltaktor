#pragma once
// Kanalfunktionen des Schaltaktors 12-fach (Modul SAX, Kanalfunktionen.share.xml):
// Rollladen/Jalousie auf Kanalpaaren, Zweipunkt-Thermostat, Drehstrom-Folgekanäle,
// Drehstrom-Überwachung und Leistung je Phase.
// Die Relais dieser Kanäle schaltet dieses Modul direkt (SwitchActuatorChannel::driveRelay);
// über swaExternalControl() sperrt es dort Bus-Telegramme, Zeitfunktionen und Fronttaste des Schaltkanals.
#include "OpenKNX.h"
#include "SwitchActuatorModule.h"

enum SaxFunction : uint8_t
{
    SAX_SWITCH = 0,
    SAX_THERMO = 1,
    SAX_FOLLOW = 2,
    SAX_SHUTTER = 3,
    SAX_BLIND = 4,
    SAX_DOWN = 5,
    SAX_UNUSED = 7
};

class SaxModule : public OpenKNX::Module
{
  public:
    const std::string name() override { return "Kanalfunktionen"; }
    const std::string version() override { return "0.1"; }

    void setup(bool configured) override;
    void loop(bool configured) override;
    void processInputKo(GroupObject &ko) override;
    void processAfterStartupDelay() override;
    void savePower() override;

    uint16_t flashSize() override;
    void writeFlash() override;
    void readFlash(const uint8_t *data, const uint16_t size) override;

    void showHelp() override;
    bool processCommand(const std::string cmd, bool diagnoseKo) override;

    // für die Haken in OFM-SwitchActuator
    bool external(uint8_t ch);
    bool needsMeasure(uint8_t ch);

  private:
    static const uint8_t CH = 12;
    static const uint8_t BLINDS = CH / 2;

    // ---- Behang (Index p: Kanal 2p = Auf, 2p+1 = Ab) ----
    struct Blind
    {
        bool active = false;
        bool jalousie = false;
        // Lage: 0 % = oben/offen, 100 % = unten/zu (wie DPT 5.001 bei KNX-Jalousieaktoren)
        float pos = 0, slat = 0;
        bool known = false;
        int8_t dir = 0;            // -1 auf, +1 ab, 0 steht
        uint32_t moveStart = 0;    // millis beim Start der aktuellen Fahrt
        float startPos = 0, startSlat = 0;
        uint32_t moveDuration = 0; // geplante Dauer der aktuellen Fahrt in ms (0 = bis Endlage)
        bool toEnd = false;
        // nächste Fahrt nach der Umschaltpause
        int8_t nextDir = 0;
        uint32_t nextDuration = 0;
        bool nextToEnd = false;
        uint32_t pauseUntil = 0;
        // nach der Höhenfahrt die Lamelle stellen
        float slatAfter = -1;
        // Lernfahrt: 0 aus, 1 nach oben, 2 nach unten messen, 3 nach oben messen
        uint8_t learnStep = 0;
        float learnedUp = 0, learnedDown = 0; // s, 0 = nicht gemessen
        bool currentSeen = false;
        uint32_t lowSince = 0;
        bool lock = false;
        bool alarm = false;
        float sentPos = -1, sentSlat = -1;
        int8_t sentMoving = -1, sentTop = -1, sentBottom = -1;
        uint32_t keyUpTime = 0, keyDownTime = 0;
        bool startPosKnown = false;               // Fahrt begann in der Gegen-Endlage (für das Lernen)
        float pendingPos = -1, pendingSlat = -1; // Ziel, sobald die Lage nach einer Referenzfahrt bekannt ist
        uint32_t maxDuration = 0;                 // Fahrt in die Endlage: spätestens dann aus
    };
    Blind _blind[BLINDS];

    // ---- Thermostat ----
    struct Thermo
    {
        bool active = false;
        float actual = NAN;
        uint32_t actualTime = 0;
        float setpoint = 21;
        bool cooling = false;
        bool lock = false;
        bool demand = false;
        bool fault = false;
        bool first = true;
    };
    Thermo _thermo[CH];

    uint8_t _func[CH] = {0};
    bool _configured = false;
    bool _started = false;
    uint8_t _initStep = 0;
    uint32_t _initTimer = 0;
    bool _wind = false, _rain = false, _frost = false;
    int8_t _phaseFault[CH];
    float _sentPhasePower[3] = {-1, -1, -1};
    uint32_t _phasePowerTimer = 0;
    uint32_t _thermoTimer = 0;
    uint32_t _keyTimer = 0;
    bool _keyLast[CH] = {false};
    uint32_t _keyTime[CH] = {0};
    bool _loaded = false;
    void loadConfig();

    SwitchActuatorChannel *swa(uint8_t ch) { return openknxSwitchActuatorModule.getChannel(ch); }
    GroupObject &ko(uint8_t ch, uint8_t idx);
    void drive(uint8_t ch, bool on);

    // Behang
    float timeUp(uint8_t p);
    float timeDown(uint8_t p);
    float slatTime(uint8_t p);
    void blindCommand(uint8_t p, int8_t dir, uint32_t durationMs, bool toEnd, bool force = false);
    void blindStop(uint8_t p, bool sendStatus = true);
    void blindToPosition(uint8_t p, float pos, float slat);
    void blindToSlat(uint8_t p, float slat);
    void blindAction(uint8_t p, uint8_t action);
    void blindTrack(uint8_t p);
    void blindLoop(uint8_t p);
    void blindStatus(uint8_t p, bool force);
    bool blindBlocked(uint8_t p) { return _blind[p].lock || _blind[p].alarm; }
    void evaluateAlarms();
    void processBlindKo(uint8_t p, uint8_t idx, GroupObject &ko);
    void processKeys();

    // Thermostat
    void thermoLoop(uint8_t ch);
    void processThermoKo(uint8_t ch, uint8_t idx, GroupObject &ko);

    // Drehstrom und Phasen
    void followLoop();
    void phaseLoop();
};

extern SaxModule openknxSaxModule;
