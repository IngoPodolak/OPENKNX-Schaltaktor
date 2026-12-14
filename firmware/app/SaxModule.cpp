#include "SaxModule.h"
#include <math.h>

SaxModule openknxSaxModule;

// Haken für OFM-SwitchActuator (dort als schwache Funktionen vorbelegt)
bool swaExternalControl(uint8_t channelIndex) { return openknxSaxModule.external(channelIndex); }
bool swaExternalMeasure(uint8_t channelIndex) { return openknxSaxModule.needsMeasure(channelIndex); }
bool swaSwitchFilter(uint8_t channelIndex, bool &value) { return openknxSaxModule.filterSwitch(channelIndex, value); }

// Parameter: alle Kanäle haben denselben Aufbau, Abstand SAX_BLOCK
#define SAX_BLOCK (SAX_Ch2TimeUp - SAX_Ch1TimeUp)
#define SAX_KOS (SAX_KoCh2Lock - SAX_KoCh1Lock)
#define PBYTE(n, ch) knx.paramByte(SAX_Ch1##n + (ch) * SAX_BLOCK)
#define PBITS(n, ch) ((PBYTE(n, ch) & SAX_Ch1##n##Mask) >> SAX_Ch1##n##Shift)
#define PWORD(n, ch) knx.paramWord(SAX_Ch1##n + (ch) * SAX_BLOCK)
#define PINT(n, ch) knx.paramInt(SAX_Ch1##n + (ch) * SAX_BLOCK)
#define PFLOAT(n, ch) knx.paramFloat(SAX_Ch1##n + (ch) * SAX_BLOCK, Float_Enc_IEEE754Single)

// KO-Index innerhalb eines Kanals (wie in gen_kanalfunktionen.py)
enum
{
    K_UPDOWN = 0, K_STOPSTEP = 1, K_POS = 2, K_SLATPOS = 3, K_POSSTATUS = 4, K_SLATSTATUS = 5, K_MOVING = 6,
    K_TOP = 7, K_BOTTOM = 8, K_LOCK = 9, K_LEARN = 10, K_ACTUAL = 11, K_SETPOINT = 12, K_SETPOINTSTATUS = 13,
    K_HEATCOOL = 14, K_OUTPUT = 15, K_FAULT = 16, K_PHASEFAULT = 17, K_FORCE = 18, K_LINK = 19, K_HOURS = 20,
    K_CYCLES = 21, K_RESET = 22, K_MAINT = 23, K_LOAD = 24, K_UNDER = 25, K_OVER = 26, K_RESTART = 27, K_RESTARTING = 28,
    K_WINOPEN = 29, K_WINTILT = 30, K_WINLOCK = 31, K_WINACTIVE = 32, K_DS_FIRST = 33 // 33..43: P L1-3, P gesamt, I L1-3, I gesamt, U L1-3
};
enum { A_NONE = 0, A_UP = 1, A_DOWN = 2, A_STOP = 3 };

static const uint32_t START_IGNORE_MS = 1500;  // Anlaufstrom und Messzyklus des BL0942 abwarten
static const uint32_t NO_CURRENT_MS = 3000;    // ohne Strom: Endschalter hatte schon abgeschaltet
static const uint32_t LOW_CURRENT_MS = 800;    // so lange unter der Schwelle = Endlage
static const uint32_t FLASH_VERSION = 3; // Speicheraufbau unverändert

GroupObject &SaxModule::ko(uint8_t ch, uint8_t idx) { return knx.getGroupObject(SAX_KoCh1UpDown + ch * SAX_KOS + idx); }

void SaxModule::loadConfig()
{
    if (_loaded || !knx.configured())
        return;
    // Der Reihe nach wie die Tabelle in der ETS: Behang belegt den nächsten Kanal mit, Drehstrom die zwei nächsten.
    // Die Auswahl in Kanälen, die zu einer Gruppe gehören, wird nicht beachtet (in der ETS ausgeblendet).
    uint8_t ch = 0;
    while (ch < CH)
    {
        uint8_t sel = PBITS(FunctionSel, ch);
        _head[ch] = ch;
        if ((sel == SAX_SHUTTER || sel == SAX_BLIND) && ch + 1 < CH)
        {
            _func[ch] = sel;
            _func[ch + 1] = SAX_DOWN;
            _head[ch + 1] = ch;
            ch += 2;
        }
        else if (sel == SAX_THREE && ch + 2 < CH)
        {
            _func[ch] = SAX_THREE;
            _func[ch + 1] = SAX_L2;
            _func[ch + 2] = SAX_L3;
            _head[ch + 1] = _head[ch + 2] = ch;
            ch += 3;
        }
        else
        {
            _func[ch] = (sel == SAX_SWITCH || sel == SAX_THERMO) ? sel : (sel == 6 ? SAX_MEASURE : SAX_UNUSED);
            ch++;
        }
    }
    _loaded = true;
}

bool SaxModule::measureOnly(uint8_t ch)
{
    return measureOnly(ch) || ((_func[ch] == SAX_SWITCH || _func[ch] == SAX_THREE) && PBITS(MeasureOnly, ch));
}

bool SaxModule::external(uint8_t ch)
{
    loadConfig();
    if (!_loaded || ch >= CH)
        return false;
    return (_func[ch] != SAX_SWITCH && _func[ch] != SAX_THREE) || measureOnly(ch);
}

bool SaxModule::needsMeasure(uint8_t ch)
{
    loadConfig();
    if (!_loaded || ch >= CH)
        return false;
    const uint8_t f = _func[ch];
    if (f == SAX_SHUTTER || f == SAX_BLIND || f == SAX_DOWN)
        return PBITS(RuntimeMode, _head[ch]);
    if ((f == SAX_THREE || f == SAX_L2 || f == SAX_L3) && (PBITS(PhaseMonitor, _head[ch]) || PBITS(DsSend, _head[ch])))
        return true;
    if (measureOnly(ch) || ((f == SAX_L2 || f == SAX_L3) && measureOnly(_head[ch])))
        return true;
    if ((f == SAX_SWITCH || f == SAX_THREE) && (PBITS(LoadOn, ch) || PBITS(UnderAlarm, ch) || PBITS(OverAlarm, ch)))
        return true;
    if (f != SAX_UNUSED && ParamSAX_PhasePowerSend && PBITS(Phase, ch) != 0)
        return true;
    return false;
}

void SaxModule::drive(uint8_t ch, bool on)
{
    SwitchActuatorChannel *c = swa(ch);
    if (c && c->isRelayActive() != on)
        c->driveRelay(on);
}

// =====================================================================================================
void SaxModule::setup(bool configured)
{
    _configured = configured;
    if (!configured)
        return;
    loadConfig();
    for (uint8_t i = 0; i < CH; i++)
    {
        _phaseFault[i] = -1;
        for (uint8_t k = 0; k < 11; k++)
            _dsSent[i][k] = NAN;
    }
    for (uint8_t h = 0; h < CH; h++)
    {
        Blind &b = _blind[h];
        const uint8_t f = _func[h];
        b.active = (f == SAX_SHUTTER || f == SAX_BLIND);
        b.jalousie = (f == SAX_BLIND);
    }
    for (uint8_t ch = 0; ch < CH; ch++)
        _ext[ch].link = PBITS(LinkInit, ch);
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        Thermo &t = _thermo[ch];
        t.active = _func[ch] == SAX_THERMO;
        if (!t.active)
            continue;
        // readFlash() kommt danach und setzt gespeicherte Werte
        t.setpoint = PFLOAT(TSetpoint, ch);
        t.cooling = PBITS(TMode, ch);
    }
    logInfoP("Funktionen: %u %u %u %u %u %u %u %u %u %u %u %u", _func[0], _func[1], _func[2], _func[3], _func[4], _func[5],
             _func[6], _func[7], _func[8], _func[9], _func[10], _func[11]);
}

void SaxModule::processAfterStartupDelay()
{
    if (!_configured)
        return;
    _initStep = 0;
    _initTimer = millis();
}

void SaxModule::loop(bool configured)
{
    if (!configured)
        return;

    // Start: Relais unter eigener Steuerung definiert ausschalten, nacheinander (Spulenstrom),
    // dann die Aktion nach Busspannungswiederkehr
    if (!_started)
    {
        if (_initTimer == 0 || !delayCheck(_initTimer, 120))
            return;
        _initTimer = millis();
        if (_initStep < CH)
        {
            const uint8_t ch = _initStep++;
            const uint8_t f = _func[ch];
            if ((f == SAX_SHUTTER || f == SAX_BLIND || f == SAX_DOWN || f == SAX_UNUSED) && swa(ch))
                swa(ch)->driveRelay(false);
            if (measureOnly(ch) && swa(ch))
                swa(ch)->driveRelay(true); // nur messen: Relais dauerhaft ein (L2/L3 folgen)
            return;
        }
        _started = true;
        for (uint8_t h = 0; h < CH; h++)
            if (_blind[h].active)
            {
                blindAction(h, PBITS(BusReturnAction, h));
                blindStatus(h, true);
            }
        return;
    }

    for (uint8_t h = 0; h < CH; h++)
        if (_blind[h].active)
            blindLoop(h);

    followLoop();

    if (delayCheck(_thermoTimer, 1000))
    {
        _thermoTimer = millis();
        for (uint8_t ch = 0; ch < CH; ch++)
            if (_thermo[ch].active)
                thermoLoop(ch);
        phaseLoop();
    }

    if (delayCheck(_extTimer, 250))
    {
        const uint32_t dt = millis() - _extTimer;
        _extTimer = millis();
        for (uint8_t ch = 0; ch < CH; ch++)
            if (isSwitchLike(ch) || _func[ch] == SAX_MEASURE)
                extLoop(ch, dt > 1000 ? 250 : dt);
    }

    if (delayCheck(_keyTimer, 20))
    {
        _keyTimer = millis();
        processKeys();
    }
}

// =====================================================================================================
// Behang
float SaxModule::timeUp(uint8_t h)
{
    const uint8_t ch = h;
    if (PBITS(RuntimeMode, ch) && _blind[h].learnedUp > 0)
        return _blind[h].learnedUp;
    return PFLOAT(TimeUp, ch);
}
float SaxModule::timeDown(uint8_t h)
{
    const uint8_t ch = h;
    if (PBITS(RuntimeMode, ch) && _blind[h].learnedDown > 0)
        return _blind[h].learnedDown;
    return PFLOAT(TimeDown, ch);
}
float SaxModule::slatTime(uint8_t h) { return _blind[h].jalousie ? PFLOAT(SlatTime, h) : 0.0f; }

// Lage während der Fahrt aus der Zeit nachführen: erst dreht die Lamelle, dann bewegt sich der Behang
void SaxModule::blindTrack(uint8_t h)
{
    Blind &b = _blind[h];
    if (b.dir == 0)
        return;
    const float t = (millis() - b.moveStart) / 1000.0f;
    const float st = slatTime(h);
    if (b.dir > 0)
    {
        const float tSlat = st * (100.0f - b.startSlat) / 100.0f;
        if (t <= tSlat && st > 0)
        {
            b.slat = b.startSlat + t / st * 100.0f;
            b.pos = b.startPos;
        }
        else
        {
            b.slat = 100;
            b.pos = fminf(100.0f, b.startPos + (t - tSlat) / timeDown(h) * 100.0f);
        }
    }
    else
    {
        const float tSlat = st * b.startSlat / 100.0f;
        if (t <= tSlat && st > 0)
        {
            b.slat = b.startSlat - t / st * 100.0f;
            b.pos = b.startPos;
        }
        else
        {
            b.slat = 0;
            b.pos = fmaxf(0.0f, b.startPos - (t - tSlat) / timeUp(h) * 100.0f);
        }
    }
    if (!b.jalousie)
        b.slat = 0;
}

void SaxModule::blindCommand(uint8_t h, int8_t dir, uint32_t durationMs, bool toEnd, bool force)
{
    Blind &b = _blind[h];
    if (blindBlocked(h) && !force)
        return;
    if (dir == 0)
    {
        blindStop(h);
        return;
    }
    if (b.dir == dir && b.toEnd == toEnd && toEnd)
        return; // fährt schon dorthin
    if (b.dir == dir)
    {
        // gleiche Richtung, neues Ziel: ohne Halt weiterfahren, nur die Strecke neu rechnen
        blindTrack(h);
        b.moveStart = millis();
        b.startPos = b.pos;
        b.startSlat = b.slat;
        b.toEnd = toEnd;
        b.moveDuration = durationMs;
        if (toEnd)
        {
            const float run = dir > 0 ? timeDown(h) : timeUp(h);
            b.maxDuration = (uint32_t)((run * (1.0f + PBYTE(EndExtra, h) / 100.0f) + slatTime(h)) * 1000.0f);
        }
        return;
    }
    const uint32_t pause = PBYTE(PauseReverse, h) * 100;
    if (b.dir != 0)
    {
        // Richtungswechsel oder neue Strecke: anhalten, Umschaltpause, dann weiter
        const bool reverse = b.dir != dir;
        blindStop(h, false);
        if (reverse)
        {
            b.nextDir = dir;
            b.nextDuration = durationMs;
            b.nextToEnd = toEnd;
            b.pauseUntil = millis() + pause;
            return;
        }
    }
    if (b.pauseUntil && (int32_t)(b.pauseUntil - millis()) > 0)
    {
        b.nextDir = dir;
        b.nextDuration = durationMs;
        b.nextToEnd = toEnd;
        return;
    }
    const uint8_t up = h, down = h + 1;
    // Verriegelung: zuerst die Gegenrichtung sicher aus
    drive(dir > 0 ? up : down, false);
    drive(dir > 0 ? down : up, true);
    b.dir = dir;
    b.moveStart = millis();
    b.startPos = b.pos;
    b.startSlat = b.slat;
    b.toEnd = toEnd;
    b.moveDuration = durationMs;
    b.currentSeen = false;
    b.lowSince = 0;
    b.startPosKnown = b.known && ((dir > 0 && b.pos <= 0.5f) || (dir < 0 && b.pos >= 99.5f));
    if (toEnd)
    {
        const float run = dir > 0 ? timeDown(h) : timeUp(h);
        const float extra = PBYTE(EndExtra, h) / 100.0f;
        float maxRun = run * (1.0f + extra);
        if (PBITS(RuntimeMode, h))
            maxRun = fmaxf(maxRun, (dir > 0 ? PFLOAT(TimeDown, h) : PFLOAT(TimeUp, h)) * 1.3f);
        b.maxDuration = (uint32_t)((maxRun + slatTime(h)) * 1000.0f);
    }
    ko(up, K_MOVING).value(true, DPT_Switch);
    b.sentMoving = 1;
}

void SaxModule::blindStop(uint8_t h, bool sendStatus)
{
    Blind &b = _blind[h];
    blindTrack(h);
    drive(h, false);
    drive(h + 1, false);
    if (b.dir != 0)
        b.pauseUntil = millis() + PBYTE(PauseReverse, h) * 100;
    b.dir = 0;
    b.nextDir = 0;
    if (sendStatus)
        blindStatus(h, false);
}

void SaxModule::blindToPosition(uint8_t h, float pos, float slat)
{
    Blind &b = _blind[h];
    if (blindBlocked(h))
        return;
    pos = constrain(pos, 0.0f, 100.0f);
    if (!b.known)
    {
        // Lage unbekannt: erst nach oben referenzieren
        b.pendingPos = pos;
        b.pendingSlat = slat;
        blindCommand(h, -1, 0, true);
        return;
    }
    if (pos <= 0.0f || pos >= 100.0f)
    {
        b.slatAfter = (b.jalousie && slat >= 0 && pos >= 100.0f) ? slat : -1;
        blindCommand(h, pos >= 100.0f ? 1 : -1, 0, true);
        return;
    }
    blindTrack(h);
    const float cur = b.pos;
    if (fabsf(pos - cur) < 0.5f)
    {
        if (b.jalousie && slat >= 0)
            blindToSlat(h, slat);
        return;
    }
    const int8_t dir = pos > cur ? 1 : -1;
    const float st = slatTime(h);
    const float tSlat = dir > 0 ? st * (100.0f - b.slat) / 100.0f : st * b.slat / 100.0f;
    const float run = dir > 0 ? timeDown(h) : timeUp(h);
    const uint32_t ms = (uint32_t)((tSlat + fabsf(pos - cur) / 100.0f * run) * 1000.0f);
    b.slatAfter = b.jalousie ? (slat >= 0 ? slat : b.slat) : -1;
    blindCommand(h, dir, ms, false);
}

void SaxModule::blindToSlat(uint8_t h, float slat)
{
    Blind &b = _blind[h];
    if (!b.jalousie || blindBlocked(h))
        return;
    slat = constrain(slat, 0.0f, 100.0f);
    blindTrack(h);
    if (fabsf(slat - b.slat) < 1.0f)
        return;
    const int8_t dir = slat > b.slat ? 1 : -1;
    const uint32_t ms = (uint32_t)(fabsf(slat - b.slat) / 100.0f * slatTime(h) * 1000.0f);
    b.slatAfter = -1;
    blindCommand(h, dir, ms, false);
}

void SaxModule::blindAction(uint8_t h, uint8_t action)
{
    switch (action)
    {
        case A_UP: blindCommand(h, -1, 0, true, true); break;
        case A_DOWN: blindCommand(h, 1, 0, true, true); break;
        case A_STOP: blindStop(h); break;
        default: break;
    }
}

// ---- Fensterkontakt ----
float SaxModule::winPosLimit(uint8_t h)
{
    const Blind &b = _blind[h];
    float lim = -1;
    if (b.winMode == 2)
    {
        if (PBITS(WinOpenPosCtl, h))
            lim = PBYTE(WinOpenPos, h);
        if (PBITS(WinLockOutOn, h))
            lim = lim < 0 ? PBYTE(WinLockOut, h) : fminf(lim, PBYTE(WinLockOut, h));
    }
    else if (b.winMode == 1 && PBITS(WinTiltPosCtl, h))
        lim = PBYTE(WinTiltPos, h);
    return lim;
}

float SaxModule::winSlatLimit(uint8_t h)
{
    const Blind &b = _blind[h];
    if (!b.jalousie)
        return -1;
    if (b.winMode == 2 && PBITS(WinOpenSlatCtl, h))
        return PBYTE(WinOpenSlat, h);
    if (b.winMode == 1 && PBITS(WinTiltSlatCtl, h))
        return PBYTE(WinTiltSlat, h);
    return -1;
}

void SaxModule::winEvaluate(uint8_t h)
{
    Blind &b = _blind[h];
    if (!PBITS(WinOn, h) || b.winPendingSince == 0)
        return;
    if (b.winPendingSince != 1 && millis() - b.winPendingSince < (uint32_t)PBYTE(WinWait, h) * 1000)
        return;
    b.winPendingSince = 0;
    uint8_t mode = 0;
    if (!b.winLock)
    {
        if (b.winOpenRaw)
            mode = 2; // offen hat Vorrang vor gekippt
        else if (PBITS(WinTiltOn, h) && b.winTiltRaw)
            mode = 1;
    }
    if (mode == b.winMode)
        return;
    const uint8_t old = b.winMode;
    b.winMode = mode;
    logInfoP("Behang %u/%u: Fenster %s", h + 1, h + 2, mode == 2 ? "offen" : mode == 1 ? "gekippt" : "zu");
    if (mode == 0)
        winEnd(h);
    else
    {
        if (old == 0)
        {
            blindTrack(h);
            b.winBeforePos = b.known ? b.pos : -1;
            b.winBeforeSlat = b.slat;
            b.winWantPos = b.winWantSlat = -1;
        }
        winStart(h);
    }
    const int8_t active = mode != 0;
    if (active != b.sentWinActive)
    {
        ko(h, K_WINACTIVE).value((bool)active, DPT_Switch);
        b.sentWinActive = active;
    }
}

// Fenster geöffnet/gekippt: Position anfahren (immer) bzw. nur hochfahren, Aussperrschutz
void SaxModule::winStart(uint8_t h)
{
    Blind &b = _blind[h];
    if (blindBlocked(h))
        return;
    blindTrack(h);
    const uint8_t pc = b.winMode == 2 ? PBITS(WinOpenPosCtl, h) : PBITS(WinTiltPosCtl, h);
    const uint8_t sc = b.winMode == 2 ? PBITS(WinOpenSlatCtl, h) : PBITS(WinTiltSlatCtl, h);
    const float pl = winPosLimit(h), sl = winSlatLimit(h);
    float pos = -1, slat = -1;
    if (pl >= 0 && (pc == 2 || !b.known || b.pos > pl + 0.5f))
        pos = pl;
    if (sl >= 0 && (sc == 2 || b.slat > sl + 0.5f))
        slat = sl;
    if (pos >= 0)
        blindToPosition(h, pos, slat);
    else if (slat >= 0)
        blindToSlat(h, slat);
}

// Fenster zu: stehen bleiben oder vorherige / zwischenzeitlich gewünschte Lage anfahren
void SaxModule::winEnd(uint8_t h)
{
    Blind &b = _blind[h];
    if (PBITS(WinAfter, h) == 0 || blindBlocked(h))
        return;
    const float pos = b.winWantPos >= 0 ? b.winWantPos : b.winBeforePos;
    const float slat = b.winWantSlat >= 0 ? b.winWantSlat : b.winBeforeSlat;
    b.winWantPos = b.winWantSlat = -1;
    if (pos >= 0)
        blindToPosition(h, pos, b.jalousie ? slat : -1);
    else if (slat >= 0 && b.jalousie)
        blindToSlat(h, slat);
}

void SaxModule::userMove(uint8_t h, int8_t dir)
{
    Blind &b = _blind[h];
    b.learnStep = 0;
    b.pendingPos = -1;
    b.slatAfter = -1;
    const float pl = winPosLimit(h);
    if (b.winMode && dir > 0 && pl >= 0)
    {
        b.winWantPos = 100;
        b.winWantSlat = b.jalousie ? 100 : -1;
        const float sl = winSlatLimit(h);
        blindToPosition(h, pl, sl >= 0 ? sl : (b.jalousie ? 100 : -1));
        return;
    }
    if (b.winMode)
    {
        b.winWantPos = dir > 0 ? 100 : 0;
        b.winWantSlat = dir > 0 ? 100 : 0;
    }
    blindCommand(h, dir, 0, true);
}

void SaxModule::userPosition(uint8_t h, float pos, float slat)
{
    Blind &b = _blind[h];
    if (b.winMode)
    {
        if (pos >= 0)
            b.winWantPos = pos;
        if (slat >= 0)
            b.winWantSlat = slat;
        const float pl = winPosLimit(h), sl = winSlatLimit(h);
        if (pos >= 0 && pl >= 0)
            pos = fminf(pos, pl);
        if (slat >= 0 && sl >= 0)
            slat = fminf(slat, sl);
    }
    if (pos >= 0)
        blindToPosition(h, pos, slat);
    else if (slat >= 0)
        blindToSlat(h, slat);
}

void SaxModule::blindLoop(uint8_t h)
{
    Blind &b = _blind[h];
    winEvaluate(h);
    const uint8_t up = h;

    // nach der Umschaltpause die gemerkte Fahrt starten
    if (b.dir == 0 && b.nextDir != 0 && (int32_t)(b.pauseUntil - millis()) <= 0)
    {
        const int8_t d = b.nextDir;
        b.nextDir = 0;
        b.pauseUntil = 0;
        blindCommand(h, d, b.nextDuration, b.nextToEnd, true);
        return;
    }
    if (b.dir == 0)
        return;

    blindTrack(h);
    const uint32_t elapsed = millis() - b.moveStart;
    bool endReached = false;

    // Fehlerfall: Strom auf beiden Kanälen des Paars (verschweißtes Relais, Fehlverdrahtung) -> alles aus
    if (elapsed > START_IGNORE_MS && swa(up) && swa(up + 1) && swa(up)->measureReady() && swa(up + 1)->measureReady())
    {
        const float thr = PBYTE(CurrentThreshold, up) * 0.01f;
        if (swa(up)->getCurrent() >= thr && swa(up + 1)->getCurrent() >= thr)
        {
            logErrorP("Behang %u/%u: Strom auf beiden Richtungen, Notabschaltung", up + 1, up + 2);
            b.learnStep = 0;
            b.pendingPos = -1;
            b.slatAfter = -1;
            b.known = false;
            blindStop(h);
            return;
        }
    }

    if (b.toEnd)
    {
        // Endlage über den Motorstrom erkennen (Fahrzeit automatisch)
        SwitchActuatorChannel *m = swa(b.dir > 0 ? up + 1 : up);
        if (PBITS(RuntimeMode, up) && m && m->measureReady() && elapsed > START_IGNORE_MS)
        {
            const float thr = PBYTE(CurrentThreshold, up) * 0.01f;
            const float cur = m->getCurrent();
            if (cur >= thr)
            {
                b.currentSeen = true;
                b.lowSince = 0;
            }
            else if (b.currentSeen)
            {
                if (b.lowSince == 0)
                    b.lowSince = millis();
                else if (millis() - b.lowSince >= LOW_CURRENT_MS)
                {
                    endReached = true;
                    // Fahrzeit lernen, wenn die Fahrt in der Gegen-Endlage begann
                    if (b.startPosKnown)
                    {
                        const float t = (b.lowSince - b.moveStart) / 1000.0f - slatTime(h);
                        if (t > 1.0f && t < 600.0f)
                        {
                            if (b.dir > 0)
                                b.learnedDown = t;
                            else
                                b.learnedUp = t;
                            logInfoP("Behang %u/%u: Fahrzeit %s %.1f s gemessen", up + 1, up + 2, b.dir > 0 ? "ab" : "auf", t);
                        }
                    }
                }
            }
            else if (elapsed > NO_CURRENT_MS)
                endReached = true; // kein Strom: steht schon in der Endlage
        }
        if (elapsed >= b.maxDuration)
            endReached = true;
        if (endReached)
        {
            b.pos = b.dir > 0 ? 100 : 0;
            b.slat = b.dir > 0 ? 100 : 0;
            b.known = true;
        }
    }
    else if (elapsed >= b.moveDuration)
        endReached = true;

    if (!endReached)
        return;

    const int8_t lastDir = b.dir;
    blindStop(h, false);
    if (!b.jalousie)
        b.slat = 0;

    // Lernfahrt weiterführen
    if (b.learnStep)
    {
        b.learnStep++;
        if (b.learnStep == 2)
        {
            blindCommand(h, 1, 0, true, true);
            return;
        }
        if (b.learnStep == 3)
        {
            blindCommand(h, -1, 0, true, true);
            return;
        }
        b.learnStep = 0;
        logInfoP("Behang %u/%u: Lernfahrt fertig, auf %.1f s, ab %.1f s", up + 1, up + 2, b.learnedUp, b.learnedDown);
    }

    // nach Referenzfahrt das eigentliche Ziel anfahren
    if (b.pendingPos >= 0)
    {
        const float pp = b.pendingPos, ps = b.pendingSlat;
        b.pendingPos = -1;
        b.pendingSlat = -1;
        blindStatus(h, false);
        blindToPosition(h, pp, ps);
        return;
    }
    // Lamelle nach der Höhenfahrt stellen
    if (b.slatAfter >= 0 && lastDir != 0)
    {
        const float s = b.slatAfter;
        b.slatAfter = -1;
        blindStatus(h, false);
        // Umschaltpause abwarten: die Fahrt wird über nextDir gestartet
        blindTrack(h);
        if (fabsf(s - b.slat) >= 1.0f)
        {
            const int8_t dir = s > b.slat ? 1 : -1;
            b.nextDir = dir;
            b.nextDuration = (uint32_t)(fabsf(s - b.slat) / 100.0f * slatTime(h) * 1000.0f);
            b.nextToEnd = false;
            if (dir == lastDir)
                b.pauseUntil = millis();
        }
        return;
    }
    blindStatus(h, false);
}

void SaxModule::blindStatus(uint8_t h, bool force)
{
    Blind &b = _blind[h];
    const uint8_t up = h;
    const int8_t moving = b.dir != 0 || b.nextDir != 0;
    if (force || moving != b.sentMoving)
    {
        ko(up, K_MOVING).value((bool)moving, DPT_Switch);
        b.sentMoving = moving;
    }
    if (moving && !force)
        return;
    if (b.known)
    {
        const float pos = roundf(b.pos);
        if (force || fabsf(pos - b.sentPos) >= 1.0f)
        {
            ko(up, K_POSSTATUS).value(pos, DPT_Scaling);
            b.sentPos = pos;
        }
        if (b.jalousie)
        {
            const float s = roundf(b.slat);
            if (force || fabsf(s - b.sentSlat) >= 1.0f)
            {
                ko(up, K_SLATSTATUS).value(s, DPT_Scaling);
                b.sentSlat = s;
            }
        }
        const int8_t top = b.pos <= 0.5f, bottom = b.pos >= 99.5f;
        if (force || top != b.sentTop)
        {
            ko(up, K_TOP).value((bool)top, DPT_Bool);
            b.sentTop = top;
        }
        if (force || bottom != b.sentBottom)
        {
            ko(up, K_BOTTOM).value((bool)bottom, DPT_Bool);
            b.sentBottom = bottom;
        }
    }
}

void SaxModule::evaluateAlarms()
{
    for (uint8_t h = 0; h < CH; h++)
    {
        Blind &b = _blind[h];
        if (!b.active)
            continue;
        const uint8_t ch = h;
        const bool a = (_wind && PBITS(AlarmWind, ch)) || (_rain && PBITS(AlarmRain, ch)) || (_frost && PBITS(AlarmFrost, ch));
        if (a == b.alarm)
            continue;
        b.alarm = a;
        logInfoP("Behang %u/%u: Wetteralarm %s", ch + 1, ch + 2, a ? "ein" : "aus");
        if (a)
            blindAction(h, PBITS(AlarmAction, ch));
    }
}

void SaxModule::processBlindKo(uint8_t h, uint8_t idx, GroupObject &k)
{
    Blind &b = _blind[h];
    switch (idx)
    {
        case K_UPDOWN:
            b.learnStep = 0;
            b.pendingPos = -1;
            b.slatAfter = -1;
            userMove(h, (bool)k.value(DPT_UpDown) ? 1 : -1);
            break;
        case K_STOPSTEP:
            if (blindBlocked(h))
                break;
            b.learnStep = 0;
            if (b.dir != 0 || b.nextDir != 0)
                blindStop(h);
            else if (b.jalousie)
                blindCommand(h, (bool)k.value(DPT_Step) ? 1 : -1, PBYTE(SlatStep, h) * 10, false);
            break;
        case K_POS:
            b.learnStep = 0;
            userPosition(h, (float)k.value(DPT_Scaling), -1);
            break;
        case K_SLATPOS:
            b.learnStep = 0;
            userPosition(h, -1, (float)k.value(DPT_Scaling));
            break;
        case K_WINOPEN:
            b.winOpenRaw = (bool)k.value(DPT_OpenClose) != (bool)PBITS(WinOpenInvert, h);
            b.winPendingSince = millis() | 1;
            break;
        case K_WINTILT:
            b.winTiltRaw = (bool)k.value(DPT_OpenClose) != (bool)PBITS(WinTiltInvert, h);
            b.winPendingSince = millis() | 1;
            break;
        case K_WINLOCK:
            b.winLock = k.value(DPT_Enable);
            b.winPendingSince = 1; // sofort auswerten
            break;
        case K_LOCK:
        {
            const bool l = k.value(DPT_Enable);
            if (l == b.lock)
                break;
            b.lock = l;
            if (l)
                blindAction(h, PBITS(LockAction, h));
            break;
        }
        case K_LEARN:
            if ((bool)k.value(DPT_Trigger) && !blindBlocked(h) && PBITS(RuntimeMode, h))
            {
                logInfoP("Behang %u/%u: Lernfahrt", h + 1, h + 2);
                b.learnStep = 1;
                b.pendingPos = -1;
                blindCommand(h, -1, 0, true);
            }
            break;
        default:
            break;
    }
}

// Fronttasten: Taste des Auf-Kanals fährt auf, Taste des Ab-Kanals fährt ab, während der Fahrt hält jede Taste an
void SaxModule::processKeys()
{
#ifdef OPENKNX_SWA_SWITCH_PINS
    if (!ParamSWA_FrontControlInput)
        return;
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        const uint8_t f = _func[ch];
        if (f != SAX_SHUTTER && f != SAX_BLIND && f != SAX_DOWN)
            continue;
        const bool pressed = openknx.gpio.digitalRead(RELAY_SWITCH_PINS[ch]) == OPENKNX_SWA_SWITCH_ACTIVE_ON;
        if (pressed && !_keyLast[ch] && delayCheck(_keyTime[ch], SWITCH_DEBOUNCE))
        {
            _keyTime[ch] = millis();
            const uint8_t h = _head[ch];
            Blind &b = _blind[h];
            if (blindBlocked(h))
                continue; // Sperre oder Wetteralarm: auch die Fronttaste wirkt nicht
            b.learnStep = 0;
            b.pendingPos = -1;
            if (b.dir != 0 || b.nextDir != 0)
                blindStop(h);
            else
                userMove(h, f == SAX_DOWN ? 1 : -1);
        }
        _keyLast[ch] = pressed;
    }
#endif
}

// =====================================================================================================
// Thermostat (Zweipunktregler)
void SaxModule::thermoLoop(uint8_t ch)
{
    Thermo &t = _thermo[ch];
    if (t.first)
    {
        t.first = false;
        t.actualTime = millis();
        ko(ch, K_SETPOINTSTATUS).value(t.setpoint, DPT_Value_Temp);
    }
    const float hyst = PFLOAT(THysteresis, ch) / 2.0f;
    const uint8_t monitor = PBYTE(TMonitor, ch);
    const bool stale = monitor > 0 && (millis() - t.actualTime) > (uint32_t)monitor * 60000UL;
    bool demand = t.demand;

    if (stale || isnan(t.actual))
    {
        if (!t.fault && monitor > 0 && stale)
        {
            t.fault = true;
            ko(ch, K_FAULT).value(true, DPT_Alarm);
            logInfoP("Thermostat %u: keine Ist-Temperatur, Notbetrieb", ch + 1);
        }
        if (t.fault)
        {
            switch (PBITS(TEmergency, ch))
            {
                case 0: demand = false; break;
                case 1: demand = true; break;
                default:
                {
                    const uint32_t cycle = (uint32_t)PBYTE(TPwmCycle, ch) * 60000UL;
                    const uint32_t on = cycle / 100 * PBYTE(TEmergencyPwm, ch);
                    demand = cycle > 0 && (millis() % cycle) < on;
                }
            }
        }
        else
            demand = false; // noch kein Wert
    }
    else
    {
        if (t.fault)
        {
            t.fault = false;
            ko(ch, K_FAULT).value(false, DPT_Alarm);
        }
        if (!t.cooling)
        {
            if (t.actual < t.setpoint - hyst)
                demand = true;
            else if (t.actual > t.setpoint + hyst)
                demand = false;
        }
        else
        {
            if (t.actual > t.setpoint + hyst)
                demand = true;
            else if (t.actual < t.setpoint - hyst)
                demand = false;
        }
    }
    if (t.lock)
        demand = false;
    // Fensterkontakt: nach der Verzögerung Ausgang aus bzw. nur noch Frostschutz
    if (PBITS(TWinOn, ch))
    {
        const bool open = t.winRaw && (millis() - t.winSince) >= (uint32_t)PBYTE(TWinDelay, ch) * 1000;
        if (open != t.winOpen)
        {
            t.winOpen = open;
            ko(ch, K_WINACTIVE).value(open, DPT_Switch);
            logInfoP("Thermostat %u: Fenster %s", ch + 1, open ? "offen" : "zu");
        }
        if (open)
            demand = false; // Frostschutz folgt unten (nur bei "Frostschutz", sonst bleibt der Ausgang aus)
    }
    // Frostschutz (nur Heizen) gilt auch bei Sperre
    if (!t.cooling && !isnan(t.actual) && !stale && t.actual < PBYTE(TFrost, ch) && !(t.winOpen && PBITS(TWinAction, ch) == 0))
        demand = true;

    if (demand != t.demand)
    {
        t.demand = demand;
        ko(ch, K_OUTPUT).value(demand, DPT_Switch);
    }
    // stromlos offen: Relais an = Ventil zu
    drive(ch, PBITS(TContact, ch) ? !demand : demand);
}

void SaxModule::processThermoKo(uint8_t ch, uint8_t idx, GroupObject &k)
{
    Thermo &t = _thermo[ch];
    switch (idx)
    {
        case K_ACTUAL:
            t.actual = (float)k.value(DPT_Value_Temp);
            t.actualTime = millis();
            break;
        case K_SETPOINT:
        {
            const float s = constrain((float)k.value(DPT_Value_Temp), 5.0f, 35.0f);
            t.setpoint = s;
            ko(ch, K_SETPOINTSTATUS).value(s, DPT_Value_Temp);
            break;
        }
        case K_HEATCOOL:
            if (PBITS(TModeByKo, ch))
                t.cooling = !(bool)k.value(DPT_Heat_Cool); // DPT 1.100: 1 = Heizen
            break;
        case K_LOCK:
            t.lock = k.value(DPT_Enable);
            break;
        case K_WINOPEN:
        {
            const bool raw = (bool)k.value(DPT_OpenClose) != (bool)PBITS(TWinInvert, ch);
            if (raw != t.winRaw)
                t.winSince = millis();
            t.winRaw = raw;
            break;
        }
        default:
            return;
    }
    thermoLoop(ch);
}

// =====================================================================================================
// Drehstrom: L2 und L3 schalten mit dem Leitkanal (L1); Überwachung der drei Außenleiter
void SaxModule::followLoop()
{
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        if (_func[ch] != SAX_L2 && _func[ch] != SAX_L3)
            continue;
        const uint8_t head = _head[ch];
        if (head < CH && head != ch && swa(head))
            drive(ch, swa(head)->isRelayActive());
    }
}

// Drehstrom-Messwerte: Leistung, Strom, Spannung je Phase und gesamt
void SaxModule::threePhaseLoop(uint8_t h)
{
    float v[11];
    for (uint8_t i = 0; i < 3; i++)
    {
        SwitchActuatorChannel *s = swa(h + i);
        if (!s || !s->measureReady())
            return; // erst senden, wenn alle drei Messchips laufen
        v[i] = s->getPower();
        v[4 + i] = s->getCurrent();
        v[8 + i] = s->getVoltage();
    }
    v[3] = v[0] + v[1] + v[2];
    v[7] = v[4] + v[5] + v[6];
    const uint16_t cyc = PWORD(DsCyclic, h);
    const bool cyclic = cyc > 0 && delayCheck(_dsCyclic[h], (uint32_t)cyc * 1000);
    if (cyclic)
        _dsCyclic[h] = millis();
    const float pct = PBYTE(DsChangePct, h) / 100.0f;
    static const float minAbs[3] = {1.0f, 0.01f, 1.0f}; // W, A, V: kleinere Änderungen nie senden
    for (uint8_t k = 0; k < 11; k++)
    {
        const uint8_t kind = k < 4 ? 0 : (k < 8 ? 1 : 2);
        const float d = fabsf(v[k] - _dsSent[h][k]);
        if (isnan(_dsSent[h][k]) || cyclic || (d >= minAbs[kind] && d >= pct * fabsf(_dsSent[h][k])))
        {
            const Dpt &dpt = kind == 0 ? DPT_Value_Power : (kind == 1 ? DPT_Value_Electric_Current : DPT_Value_Electric_Potential);
            ko(h, K_DS_FIRST + k).value(v[k], dpt);
            _dsSent[h][k] = v[k];
        }
    }
}

void SaxModule::phaseLoop()
{
    for (uint8_t h = 0; h + 2 < CH; h++)
        if (_func[h] == SAX_THREE && PBITS(DsSend, h))
            threePhaseLoop(h);

    // Phasenausfall je Drehstrom-Gruppe: Vorsicherung eines der drei Kanäle ausgelöst
    for (uint8_t ch = 0; ch + 2 < CH; ch++)
    {
        if (_func[ch] != SAX_THREE || !PBITS(PhaseMonitor, ch))
            continue;
        bool fault = false;
        for (uint8_t i = 0; i < 3; i++)
            if (swa(ch + i) && swa(ch + i)->fuseState() == 1)
                fault = true;
        if (_phaseFault[ch] != (int8_t)fault)
        {
            _phaseFault[ch] = fault;
            ko(ch, K_PHASEFAULT).value(fault, DPT_Alarm);
            if (fault)
                logInfoP("Kanal %u-%u: Phasenausfall der Drehstrom-Gruppe", ch + 1, ch + 3);
        }
    }

    // Leistung je Außenleiter: Summe der Kanäle mit fest zugeordneter Phase
    if (!ParamSAX_PhasePowerSend)
        return;
    float sum[3] = {0, 0, 0};
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        const uint8_t ph = PBITS(Phase, ch);
        if (ph == 0 || _func[ch] == SAX_UNUSED || !swa(ch) || !swa(ch)->measureReady())
            continue;
        sum[ph - 1] += swa(ch)->getPower();
    }
    const bool cyclic = delayCheck(_phasePowerTimer, 300000);
    for (uint8_t i = 0; i < 3; i++)
    {
        const float d = fabsf(sum[i] - _sentPhasePower[i]);
        if (_sentPhasePower[i] < 0 || cyclic || (d >= 10.0f && d >= 0.05f * fabsf(_sentPhasePower[i])))
        {
            knx.getGroupObject(SAX_KoPowerL1 + i).value(sum[i], DPT_Value_Power);
            _sentPhasePower[i] = sum[i];
        }
    }
    if (cyclic)
        _phasePowerTimer = millis();
}

// =====================================================================================================
// Zusatzfunktionen Schaltkanal
bool SaxModule::linkResult(uint8_t ch, bool bus)
{
    const bool l = _ext[ch].link;
    switch (PBITS(LinkMode, ch))
    {
        case 1: return bus && l;
        case 2: return bus || l;
        case 3: return bus != l;
        default: return bus;
    }
}

// vom Schaltkanal vor jedem Schaltbefehl gefragt (Objekt Schalten, Zentral)
bool SaxModule::filterSwitch(uint8_t ch, bool &value)
{
    loadConfig();
    if (!_loaded || ch >= CH || !isSwitchLike(ch) || measureOnly(ch))
        return true;
    Extra &e = _ext[ch];
    e.bus = value;
    if (e.forced)
        return false; // Zwangsführung hat Vorrang, Wert wird für "nachgeführt" gemerkt
    const uint8_t mode = PBITS(LinkMode, ch);
    if (mode == 4)
        return e.link; // Tor
    value = linkResult(ch, value);
    return true;
}

void SaxModule::processExtraKo(uint8_t ch, uint8_t idx, GroupObject &k)
{
    Extra &e = _ext[ch];
    SwitchActuatorChannel *s = swa(ch);
    if (!s)
        return;
    switch (idx)
    {
        case K_FORCE:
        {
            if (measureOnly(ch) || !PBITS(ForceActive, ch))
                break;
            const uint8_t raw = *k.valueRef() & 0x03; // DPT 2.001: Bit 1 Steuerung, Bit 0 Wert
            if (raw & 0x02)
            {
                if (!e.forced)
                    e.beforeForce = s->isRelayActive();
                e.forced = (raw & 0x01) ? 1 : 2;
                logInfoP("Kanal %u: Zwangsführung %s", ch + 1, e.forced == 1 ? "ein" : "aus");
                s->switchDirect(e.forced == 1);
            }
            else if (e.forced)
            {
                e.forced = 0;
                bool v;
                switch (PBITS(ForceEnd, ch))
                {
                    case 0: v = e.beforeForce; break;
                    case 1: v = false; break;
                    case 2: v = true; break;
                    default: v = PBITS(LinkMode, ch) == 4 ? e.bus : linkResult(ch, e.bus); break;
                }
                logInfoP("Kanal %u: Zwangsführung beendet -> %u", ch + 1, v);
                s->switchDirect(v);
            }
            break;
        }
        case K_LINK:
        {
            if (measureOnly(ch))
                break;
            e.link = k.value(DPT_Switch);
            const uint8_t mode = PBITS(LinkMode, ch);
            if (!e.forced && mode >= 1 && mode <= 3)
                s->applySwitch(linkResult(ch, e.bus));
            break;
        }
        case K_RESTART:
            if (measureOnly(ch) || !PBITS(RestartKo, ch) || !(bool)k.value(DPT_Trigger) || e.forced || s->isLocked())
                break;
            logInfoP("Kanal %u: Neustart (%u s aus)", ch + 1, PWORD(RestartTime, ch));
            if (s->isRelayActive())
            {
                e.restartRequested = true; // Wiedereinschalten startet, sobald der Kanal aus ist
                s->applySwitch(false);
            }
            else
                e.restartAt = millis() | 1;
            break;
        case K_RESET:
            if ((bool)k.value(DPT_Reset) && PBITS(CountersOn, ch))
            {
                e.onSeconds = 0;
                e.onMsRest = 0;
                e.cycles = 0;
                e.sentHours = 0xFFFF;
                e.sentCycles = 0xFFFFFFFF;
                logInfoP("Kanal %u: Zähler zurückgesetzt", ch + 1);
            }
            break;
        default:
            break;
    }
}

void SaxModule::extLoop(uint8_t ch, uint32_t dt)
{
    Extra &e = _ext[ch];
    SwitchActuatorChannel *s = swa(ch);
    if (!s)
        return;
    const bool relay = s->isRelayActive();

    // Zwangsführung gegen Sperr- und Zeitfunktionen des Schaltkanals durchsetzen
    if (e.forced && relay != (e.forced == 1))
        s->switchDirect(e.forced == 1);

    // Betriebsstunden und Schaltspiele
    if (PBITS(CountersOn, ch))
    {
        if (e.primed && relay && !e.lastRelay)
            e.cycles++;
        if (relay)
        {
            e.onMsRest += dt;
            while (e.onMsRest >= 1000)
            {
                e.onMsRest -= 1000;
                e.onSeconds++;
            }
        }
        const uint16_t hours = (uint16_t)min<uint32_t>(e.onSeconds / 3600, 65535);
        if (hours != e.sentHours)
        {
            ko(ch, K_HOURS).value(hours, DPT_TimePeriodHrs);
            e.sentHours = hours;
        }
        if (e.cycles != e.sentCycles && (e.sentCycles == 0xFFFFFFFF || delayCheck(e.cyclesTimer, 10000)))
        {
            ko(ch, K_CYCLES).value(e.cycles, DPT_Value_4_Ucount);
            e.sentCycles = e.cycles;
            e.cyclesTimer = millis();
        }
        const uint16_t limH = PWORD(HoursLimit, ch);
        const uint32_t limC = PINT(CyclesLimit, ch);
        const int8_t maint = (limH && hours >= limH) || (limC && e.cycles >= limC);
        if (maint != e.maint)
        {
            ko(ch, K_MAINT).value((bool)maint, DPT_Alarm);
            e.maint = maint;
        }
    }
    // Wiedereinschalten nach Ausschalten (Reset-Funktion)
    if (!measureOnly(ch) && (PBITS(AutoOn, ch) || PBITS(RestartKo, ch)))
    {
        if (e.primed && e.lastRelay && !relay && !e.forced && (PBITS(AutoOn, ch) || e.restartRequested))
        {
            e.restartAt = millis() | 1;
            e.restartRequested = false;
        }
        if (relay && !e.lastRelay)
            e.restartAt = 0; // zwischendurch von Hand eingeschaltet
        if (e.restartAt && millis() - e.restartAt >= (uint32_t)PWORD(RestartTime, ch) * 1000)
        {
            e.restartAt = 0;
            if (!relay && !e.forced && !s->isLocked())
            {
                logInfoP("Kanal %u: wieder eingeschaltet", ch + 1);
                s->applySwitch(true);
            }
        }
        const int8_t running = e.restartAt != 0 || e.restartRequested;
        if (running != e.sentRestarting)
        {
            ko(ch, K_RESTARTING).value((bool)running, DPT_Switch);
            e.sentRestarting = running;
        }
    }

    e.lastRelay = relay;
    e.primed = true;

    // Laststrom
    if (!s->measureReady())
        return;
    const float mA = s->getCurrent() * 1000.0f;
    const uint32_t delayMs = (uint32_t)PBYTE(AlarmDelay, ch) * 1000;
    if (PBITS(LoadOn, ch))
    {
        const int8_t load = mA >= PBYTE(LoadThreshold, ch) * 10.0f;
        if (load != e.load)
        {
            ko(ch, K_LOAD).value((bool)load, DPT_Bool);
            e.load = load;
        }
    }
    if (PBITS(UnderAlarm, ch))
    {
        const bool cond = relay && mA < PWORD(UnderThreshold, ch);
        int8_t a = e.under < 0 ? 0 : e.under;
        if (!cond)
        {
            e.underSince = 0;
            a = 0;
        }
        else if (e.underSince == 0)
            e.underSince = millis() | 1;
        else if (millis() - e.underSince >= delayMs)
            a = 1;
        if (a != e.under)
        {
            ko(ch, K_UNDER).value((bool)a, DPT_Alarm);
            e.under = a;
        }
    }
    if (PBITS(OverAlarm, ch))
    {
        const bool cond = mA > PWORD(OverThreshold, ch);
        int8_t a = e.over < 0 ? 0 : e.over;
        if (cond)
        {
            if (e.overSince == 0)
                e.overSince = millis() | 1;
            else if (millis() - e.overSince >= delayMs)
                a = 1;
        }
        else
        {
            e.overSince = 0;
            // nach Abschaltung bleibt die Meldung, bis der Kanal wieder eingeschaltet wird
            if (!(e.over == 1 && PBITS(OverOff, ch) && !relay))
                a = 0;
        }
        if (a != e.over)
        {
            ko(ch, K_OVER).value((bool)a, DPT_Alarm);
            e.over = a;
            if (a && PBITS(OverOff, ch) && !measureOnly(ch))
            {
                logErrorP("Kanal %u: Überstrom %.0f mA, ausgeschaltet", ch + 1, mA);
                s->switchDirect(false);
            }
        }
    }
}

// =====================================================================================================
void SaxModule::processInputKo(GroupObject &k)
{
    if (!_configured)
        return;
    const uint16_t asap = k.asap();
    if (asap == SAX_KoWind || asap == SAX_KoRain || asap == SAX_KoFrost)
    {
        const bool v = k.value(DPT_Alarm);
        if (asap == SAX_KoWind) _wind = v;
        if (asap == SAX_KoRain) _rain = v;
        if (asap == SAX_KoFrost) _frost = v;
        evaluateAlarms();
        return;
    }
    if (asap < SAX_KoCh1UpDown || asap >= SAX_KoCh1UpDown + CH * SAX_KOS)
        return;
    const uint8_t ch = (asap - SAX_KoCh1UpDown) / SAX_KOS;
    const uint8_t idx = (asap - SAX_KoCh1UpDown) % SAX_KOS;
    if (!_started)
        return;
    if ((_func[ch] == SAX_SHUTTER || _func[ch] == SAX_BLIND) && (idx <= K_LEARN || (idx >= K_WINOPEN && idx <= K_WINLOCK)))
        processBlindKo(ch, idx, k);
    else if (_func[ch] == SAX_THERMO)
        processThermoKo(ch, idx, k);
    else if ((isSwitchLike(ch) || _func[ch] == SAX_MEASURE) && idx >= K_FORCE)
        processExtraKo(ch, idx, k);
}

void SaxModule::savePower()
{
    // Busspannungsausfall: fahrende Behänge anhalten (bistabile Relais bleiben sonst an)
    for (uint8_t h = 0; h < CH; h++)
        if (_blind[h].active && (_blind[h].dir != 0 || _blind[h].nextDir != 0))
            blindStop(h, false);
    followLoop();
}

// Flash: Lage und gelernte Fahrzeiten der Behänge, Sollwert und Betriebsart der Thermostate
uint16_t SaxModule::flashSize() { return 1 + CH * 7 + CH * 5 + CH * 8; }

void SaxModule::writeFlash()
{
    openknx.flash.writeByte(FLASH_VERSION);
    for (uint8_t h = 0; h < CH; h++)
    {
        Blind &b = _blind[h];
        blindTrack(h);
        openknx.flash.writeByte((uint8_t)roundf(b.pos));
        openknx.flash.writeByte((uint8_t)roundf(b.slat));
        openknx.flash.writeByte(b.known && b.dir == 0);
        openknx.flash.writeWord((uint16_t)(b.learnedUp * 10));
        openknx.flash.writeWord((uint16_t)(b.learnedDown * 10));
    }
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        openknx.flash.writeFloat(_thermo[ch].setpoint);
        openknx.flash.writeByte(_thermo[ch].cooling);
    }
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        openknx.flash.writeInt(_ext[ch].onSeconds);
        openknx.flash.writeInt(_ext[ch].cycles);
    }
}

void SaxModule::readFlash(const uint8_t *data, const uint16_t size)
{
    if (size < flashSize() || openknx.flash.readByte() != FLASH_VERSION)
        return;
    for (uint8_t h = 0; h < CH; h++)
    {
        Blind &b = _blind[h];
        b.pos = constrain(openknx.flash.readByte(), 0, 100);
        b.slat = constrain(openknx.flash.readByte(), 0, 100);
        b.known = openknx.flash.readByte() == 1;
        b.learnedUp = openknx.flash.readWord() / 10.0f;
        b.learnedDown = openknx.flash.readWord() / 10.0f;
        if (b.learnedUp > 600) b.learnedUp = 0;
        if (b.learnedDown > 600) b.learnedDown = 0;
    }
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        const float s = openknx.flash.readFloat();
        const uint8_t c = openknx.flash.readByte();
        if (!isnan(s) && s >= 5 && s <= 35)
        {
            _thermo[ch].setpoint = s;
            _thermo[ch].cooling = c == 1;
        }
    }
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        _ext[ch].onSeconds = openknx.flash.readInt();
        _ext[ch].cycles = openknx.flash.readInt();
    }
}

void SaxModule::showHelp()
{
    openknx.console.printHelpLine("sax", "Kanalfunktionen: Funktion, Behang-Lage, Thermostat");
}

bool SaxModule::processCommand(const std::string cmd, bool diagnoseKo)
{
    if (cmd != "sax")
        return false;
    static const char *names[] = {"Schalten", "Thermostat", "Drehstrom L1", "Rollladen", "Jalousie", "Ab", "Drehstrom L2", "nicht benutzt", "Drehstrom L3"};
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        const uint8_t f = _func[ch];
        if ((f == SAX_SHUTTER || f == SAX_BLIND))
        {
            Blind &b = _blind[ch];
            blindTrack(ch);
            logInfoP("K%u/%u %s: %s Lage %.0f %% Lamelle %.0f %% %s auf %.1f s ab %.1f s%s%s", ch + 1, ch + 2, names[f],
                     b.known ? "" : "(unbekannt)", b.pos, b.slat, b.dir > 0 ? "fährt ab" : b.dir < 0 ? "fährt auf" : "steht",
                     timeUp(ch), timeDown(ch), b.lock ? " gesperrt" : "", b.alarm ? " Alarm" : "");
        }
        else if (f == SAX_THERMO)
        {
            Thermo &t = _thermo[ch];
            logInfoP("K%u Thermostat: ist %.1f soll %.1f %s Ausgang %u%s", ch + 1, t.actual, t.setpoint, t.cooling ? "Kühlen" : "Heizen",
                     t.demand, t.fault ? " Notbetrieb" : "");
        }
        else if (f != SAX_DOWN)
            logInfoP("K%u %s, Phase %u", ch + 1, names[f], PBITS(Phase, ch));
    }
    return true;
}
