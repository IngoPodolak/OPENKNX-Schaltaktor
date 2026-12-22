#pragma once
// Kanalfunktionen des Schaltaktors 12-fach (Modul SAX, Kanalfunktionen.share.xml):
// Rollladen/Jalousie auf Kanalpaaren, Zweipunkt-Thermostat, Drehstrom auf drei nebeneinanderliegenden Kanälen,
// Drehstrom-Überwachung und Leistung je Phase.
// Die Relais dieser Kanäle schaltet dieses Modul direkt (SwitchActuatorChannel::driveRelay);
// über swaExternalControl() sperrt es dort Bus-Telegramme, Zeitfunktionen und Fronttaste des Schaltkanals.
#include "OpenKNX.h"
#include "SwitchActuatorModule.h"
#include "Sa12Guard.h"
#include "knxprod.h"

enum SaxFunction : uint8_t
{
    SAX_SWITCH = 0,
    SAX_THERMO = 1,
    SAX_THREE = 2,   // Drehstrom: dieser Kanal = L1 und Leitkanal, die zwei folgenden = L2, L3
    SAX_SHUTTER = 3,
    SAX_BLIND = 4,
    SAX_DOWN = 5,
    SAX_L2 = 6,
    SAX_UNUSED = 7,
    SAX_L3 = 8,
    SAX_MEASURE = 9, // nur messen: Relais dauerhaft ein, keine Schaltbefehle
    // weitere Antriebsarten in der Auswahl; wirken wie Rollladen (ohne Lamelle) bzw. Jalousie (mit Lamelle)
    SAX_RAFFSTORE = 10,
    SAX_AWNING = 11,
    SAX_CURTAIN = 12,
    SAX_SCREEN = 13,
    SAX_WINDOW = 14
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
    bool filterSwitch(uint8_t ch, bool &value);

  private:
    static const uint8_t CH = 12;

    // ---- Behang (Index = Auf-Kanal h, Ab-Kanal h+1) ----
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
        // Fensterkontakt (wie OFM-ShutterControllerModule): 0 zu, 1 gekippt, 2 offen
        bool winOpenRaw = false, winTiltRaw = false, winLock = false;
        uint8_t winMode = 0, winPending = 0;
        uint32_t winPendingSince = 0;
        float winBeforePos = -1, winBeforeSlat = -1; // Lage vor dem Öffnen
        float winWantPos = -1, winWantSlat = -1;     // während des Öffnens gewünscht (nach dem Schließen anfahren)
        int8_t sentWinActive = -1;
    };
    Blind _blind[CH];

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
        bool winRaw = false, winOpen = false;
        uint32_t winSince = 0;
    };
    Thermo _thermo[CH];

    // ---- Zusatzfunktionen Schaltkanal (Zwangsführung, Verknüpfung, Zähler, Laststrom) ----
    struct Extra
    {
        bool bus = false;        // letzter Wert vom Objekt Schalten
        bool link = false;       // Objekt Verknüpfung
        uint8_t forced = 0;      // 0 keine Zwangsführung, 1 ein, 2 aus
        bool beforeForce = false;
        uint32_t onSeconds = 0;  // Betriebsdauer (Relais ein)
        uint16_t onMsRest = 0;
        uint32_t cycles = 0;     // Schaltspiele (Einschaltungen)
        bool lastRelay = false;
        bool primed = false;
        uint16_t sentHours = 0xFFFF;
        uint32_t sentCycles = 0xFFFFFFFF;
        uint32_t cyclesTimer = 0;
        int8_t maint = -1, load = -1, under = -1, over = -1;
        uint32_t underSince = 0, overSince = 0;
        uint32_t restartAt = 0;        // Wiedereinschalten läuft seit (0 = nein)
        bool restartRequested = false; // Objekt Neustart: Ausschalten abwarten
        int8_t sentRestarting = -1;
    };
    Extra _ext[CH];
    uint32_t _extTimer = 0;
    bool isSwitchLike(uint8_t ch) const { return _func[ch] == SAX_SWITCH || _func[ch] == SAX_THREE; }
    bool linkResult(uint8_t ch, bool bus);
    void extLoop(uint8_t ch, uint32_t dt);
    void processExtraKo(uint8_t ch, uint8_t idx, GroupObject &ko);

    uint8_t _func[CH] = {0};
    uint8_t _head[CH] = {0}; // erster Kanal der Gruppe (Behang, Drehstrom), sonst der Kanal selbst
    bool _configured = false;
    bool _started = false;
    uint8_t _initStep = 0;
    uint32_t _initTimer = 0;
    bool _wind = false, _rain = false, _frost = false;
    int8_t _phaseFault[CH];
    float _sentPhasePower[3] = {-1, -1, -1};
    uint32_t _phasePowerTimer = 0;
    uint8_t _phase[CH] = {};      // 1..3 = L1..L3, 0 = (noch) unbekannt; fest eingestellt oder erkannt
    int8_t _phaseShift = -1;
    int8_t _rotation[CH];         // Drehstrom: 1 Rechtsfeld, 2 Linksfeld, 0 gleiche Phase, -1 unbekannt
    uint32_t _phaseTimer = 0;
    Sa12::Guard _guard;           // Lastabwurf bei Überlast oder Übertemperatur
    uint32_t _guardTimer = 0;
    void guardLoop();
    void detectPhases();
    uint32_t _thermoTimer = 0;
    float _dsSent[CH][11];        // Drehstrom-Messwerte: zuletzt gesendet
    uint32_t _dsCyclic[CH] = {0};
    void threePhaseLoop(uint8_t h);
    uint32_t _keyTimer = 0;
    bool _keyLast[CH] = {false};
    uint32_t _keyTime[CH] = {0};
    bool _loaded = false;
    void loadConfig();

    SwitchActuatorChannel *swa(uint8_t ch) { return openknxSwitchActuatorModule.getChannel(ch); }
    GroupObject &ko(uint8_t ch, uint8_t idx);
    void drive(uint8_t ch, bool on);

    // Behang
    float timeUp(uint8_t h);
    float timeDown(uint8_t h);
    float slatTime(uint8_t h);
    void blindCommand(uint8_t h, int8_t dir, uint32_t durationMs, bool toEnd, bool force = false);
    void blindStop(uint8_t h, bool sendStatus = true);
    void blindToPosition(uint8_t h, float pos, float slat);
    void blindToSlat(uint8_t h, float slat);
    void blindAction(uint8_t h, uint8_t action);
    void blindTrack(uint8_t h);
    void blindLoop(uint8_t h);
    void blindStatus(uint8_t h, bool force);
    bool blindBlocked(uint8_t h) { return _blind[h].lock || _blind[h].alarm; }
    // Beschattungscontroller
    bool processShcOutput(GroupObject &k);
    void shcFeedback(uint8_t h);
    void userMove(uint8_t h, int8_t dir);            // Auf/Ab von Bus oder Fronttaste
    void userPosition(uint8_t h, float pos, float slat);
    bool measureOnly(uint8_t ch);
    void evaluateAlarms();
    void processBlindKo(uint8_t h, uint8_t idx, GroupObject &ko);
    void processKeys();

    // Thermostat
    void thermoLoop(uint8_t ch);
    void processThermoKo(uint8_t ch, uint8_t idx, GroupObject &ko);

    // Drehstrom und Phasen
    void followLoop();
    void phaseLoop();
};

extern SaxModule openknxSaxModule;
