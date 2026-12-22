#include "SaxModule.h"
#include "Sa12Mains.h"

// Hardwareschicht (Sa12Hardware.cpp)
int8_t sa12PhaseClass(uint8_t ch);
float sa12Ampere(uint8_t ch);
float sa12Temperature();
void sa12Warn(bool on);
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
        const bool slat = (sel == SAX_BLIND || sel == SAX_RAFFSTORE);
        const bool drive = slat || sel == SAX_SHUTTER || (sel >= SAX_AWNING && sel <= SAX_WINDOW);
        if (drive && ch + 1 < CH)
        {
            _func[ch] = slat ? SAX_BLIND : SAX_SHUTTER;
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
    return _func[ch] == SAX_MEASURE || ((_func[ch] == SAX_SWITCH || _func[ch] == SAX_THREE) && PBITS(MeasureOnly, ch));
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
    if (f != SAX_UNUSED && ParamSAX_PhasePowerSend)
        return true;
    return false;
}

void SaxModule::drive(uint8_t ch, bool on)
{
    SwitchActuatorChannel *c = swa(ch);
    if (_guard.isShed(ch)) on = false;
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
        _rotation[i] = -1;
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
        t.first = true;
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

    if (delayCheck(_guardTimer, 1000))
    {
        _guardTimer = millis();
        guardLoop();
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
    // "Relais tauschen": Motor andersherum angeschlossen, Kanal n fährt ab, Kanal n+1 auf
    const bool sw = PBITS(SwapRelays, h);
    const uint8_t up = sw ? h + 1 : h, down = sw ? h : h + 1;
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

// ---- Bedienung und Kopplung an den Beschattungscontroller (OFM-ShutterControllerModule) ----
void SaxModule::userMove(uint8_t h, int8_t dir)
{
    Blind &b = _blind[h];
    b.learnStep = 0;
    b.pendingPos = -1;
    b.slatAfter = -1;
    blindCommand(h, dir, 0, true);
}

void SaxModule::userPosition(uint8_t h, float pos, float slat)
{
    if (pos >= 0)
        blindToPosition(h, pos, slat);
    else if (slat >= 0)
        blindToSlat(h, slat);
}

// Ausgänge des Beschattungskanals: sie kommen beim lokalen Schreiben über processInputKo hier an
bool SaxModule::processShcOutput(GroupObject &k)
{
    const uint16_t asap = k.asap();
    if (asap < SHC_KoBlockOffset || asap >= SHC_KoBlockOffset + SHC_ChannelCount * SHC_KoBlockSize)
        return false;
    const uint8_t shc = (asap - SHC_KoBlockOffset) / SHC_KoBlockSize + 1;
    const uint8_t idx = (asap - SHC_KoBlockOffset) % SHC_KoBlockSize;
    for (uint8_t h = 0; h < CH; h++)
    {
        if (!_blind[h].active || PBITS(ShcChannel, h) != shc)
            continue;
        Blind &b = _blind[h];
        b.learnStep = 0;
        switch (idx)
        {
            case SHC_KoCShutterPercentOutput: userPosition(h, (float)k.value(DPT_Scaling), -1); break;
            case SHC_KoCShutterSlatOutput: userPosition(h, -1, (float)k.value(DPT_Scaling)); break;
            case SHC_KoCShutterUpDownOutput: userMove(h, (bool)k.value(DPT_UpDown) ? 1 : -1); break;
            case SHC_KoCShutterStopStepOutput:
                if (b.dir != 0 || b.nextDir != 0)
                    blindStop(h);
                else if (b.jalousie)
                    blindCommand(h, (bool)k.value(DPT_Step) ? 1 : -1, PBYTE(SlatStep, h) * 10, false);
                break;
            default: break;
        }
    }
    return true;
}

// Lage an die Eingänge des Beschattungskanals melden
void SaxModule::shcFeedback(uint8_t h)
{
    const uint8_t shc = PBITS(ShcChannel, h);
    if (!shc || shc > SHC_ChannelCount || !_blind[h].known)
        return;
    const uint16_t base = SHC_KoBlockOffset + (shc - 1) * SHC_KoBlockSize;
    knx.getGroupObject(base + SHC_KoCShutterPercentInput).value(roundf(_blind[h].pos), DPT_Scaling);
    if (_blind[h].jalousie)
        knx.getGroupObject(base + SHC_KoCShutterSlatInput).value(roundf(_blind[h].slat), DPT_Scaling);
}

void SaxModule::blindLoop(uint8_t h)
{
    Blind &b = _blind[h];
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
            logErrorP("Antrieb %u/%u: Strom auf beiden Richtungen, Notabschaltung", up + 1, up + 2);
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
        SwitchActuatorChannel *m = swa((b.dir > 0) != (bool)PBITS(SwapRelays, up) ? up + 1 : up);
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
                            logInfoP("Antrieb %u/%u: Fahrzeit %s %.1f s gemessen", up + 1, up + 2, b.dir > 0 ? "ab" : "auf", t);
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
        logInfoP("Antrieb %u/%u: Lernfahrt fertig, auf %.1f s, ab %.1f s", up + 1, up + 2, b.learnedUp, b.learnedDown);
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
    shcFeedback(h);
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
        logInfoP("Antrieb %u/%u: Wetteralarm %s", ch + 1, ch + 2, a ? "ein" : "aus");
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
            userMove(h, ((bool)k.value(DPT_UpDown) != (bool)PBITS(InvertUpDown, h)) ? 1 : -1);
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
                logInfoP("Antrieb %u/%u: Lernfahrt", h + 1, h + 2);
                b.pendingPos = -1;
                b.slatAfter = -1;
                b.learnStep = 1;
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
    // Relais folgt dem PWM-Ausgang des gewählten Raums/Systems der Raumtemperaturregelung
    Thermo &t = _thermo[ch];
    const uint8_t room = PBITS(TRoom, ch);
    if (room < 1 || room > CLI_ChannelCount)
        return;
    const uint16_t koNum = CLI_KoBlockOffset + (room - 1) * CLI_KoBlockSize + (PBITS(TSystem, ch) ? CLI_KoCDev2PWM : CLI_KoCDev1PWM);
    const bool demand = knx.getGroupObject(koNum).value(DPT_Switch);
    if (demand != t.demand || t.first)
    {
        t.demand = demand;
        t.first = false;
        ko(ch, K_OUTPUT).value(demand, DPT_Switch);
    }
    // stromlos offen: Relais an = Ventil zu
    drive(ch, PBITS(TContact, ch) ? !demand : demand);
}

void SaxModule::processThermoKo(uint8_t ch, uint8_t idx, GroupObject &k) {}

// =====================================================================================================
// Drehstrom: L2 und L3 schalten mit dem Leitkanal (L1); Überwachung der drei Außenleiter
// Überlast und Übertemperatur des Geräts: Kanäle mit dem größten Strom nacheinander abwerfen (siehe Sa12Guard.h).
// Antriebe bleiben außen vor. Drehstrom-Gruppen werden immer als Ganzes abgeworfen.
void SaxModule::guardLoop()
{
    float amp[CH];
    uint16_t may = 0;
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        amp[ch] = sa12Ampere(ch);
        const uint8_t f = _func[ch];
        if (f != SAX_SHUTTER && f != SAX_BLIND && f != SAX_DOWN && !_guard.isShed(ch)) may |= 1u << ch;
    }
    const uint16_t before = _guard.shed;
    const int8_t hit = _guard.step(millis(), amp, may, sa12Temperature());
    sa12Warn(_guard.warning || _guard.shed);
    if (hit >= 0)
    {
        const uint8_t h = _head[hit];
        if (_func[h] == SAX_THREE) _guard.shed |= 7u << h;
        logErrorP("%s: Kanal %u abgeworfen (Summe %.0f A, Gerät %.0f Grad)", _guard.overTemp ? "Übertemperatur" : "Überlast", h + 1, _guard.sum, sa12Temperature());
    }
    else if (before && !_guard.shed)
    {
        logInfoP("Lastabwurf aufgehoben");
        for (uint8_t ch = 0; ch < CH; ch++)
            if ((before & (1u << ch)) && measureOnly(ch)) drive(ch, true); // "nur messen": Relais gehört dauerhaft ein
    }
    for (uint8_t ch = 0; ch < CH; ch++)
        if (_guard.isShed(ch) && swa(ch) && swa(ch)->contactClosed())
            swa(ch)->openContact();
}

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

// Außenleiter je Kanal: fest eingestellt oder aus der Phasenlage der Spannung (Hardwareschicht); Drehfeld der Drehstromkanäle
void SaxModule::detectPhases()
{
    int8_t cls[CH];
    uint8_t fixed[CH], now[CH];
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        cls[ch] = ParamSAX_PhaseAuto ? sa12PhaseClass(ch) : -1;
        fixed[ch] = PBITS(Phase, ch);
    }
    Sa12::assignPhases(cls, fixed, CH, _phaseShift, now);
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        if (now[ch] == 0 || now[ch] == _phase[ch]) continue; // spannungslos: letzte Zuordnung behalten
        _phase[ch] = now[ch];
        if (!fixed[ch]) logInfoP("Kanal %u: Phase L%u erkannt", ch + 1, now[ch]);
    }
    for (uint8_t h = 0; h + 2 < CH; h++)
    {
        if (_func[h] != SAX_THREE || cls[h] < 0 || cls[h + 1] < 0 || cls[h + 2] < 0) continue;
        const int8_t a = (cls[h + 1] - cls[h] + 3) % 3, b = (cls[h + 2] - cls[h + 1] + 3) % 3;
        const int8_t r = a == b ? a : 0;
        if (r == _rotation[h]) continue;
        _rotation[h] = r;
        if (r == 1) logInfoP("Kanal %u-%u: Drehfeld rechts", h + 1, h + 3);
        else if (r == 2) logErrorP("Kanal %u-%u: Drehfeld links (zwei Zuleitungen vertauscht)", h + 1, h + 3);
        else logErrorP("Kanal %u-%u: zwei Zuleitungen liegen auf derselben Phase", h + 1, h + 3);
    }
}

void SaxModule::phaseLoop()
{
    if (delayCheck(_phaseTimer, 500))
    {
        _phaseTimer = millis();
        detectPhases();
    }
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

    // Leistung je Außenleiter: Summe der Kanäle mit bekannter Phase (eingestellt oder erkannt)
    if (!ParamSAX_PhasePowerSend)
        return;
    float sum[3] = {0, 0, 0};
    for (uint8_t ch = 0; ch < CH; ch++)
    {
        const uint8_t ph = _phase[ch];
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
    if (_guard.isShed(ch))
        return false; // Lastabwurf: bis zur Freigabe keine Schaltbefehle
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
                e.restartAt = millis() ? millis() : 1;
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
    if (e.forced && !_guard.isShed(ch) && relay != (e.forced == 1))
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
            e.restartAt = millis() ? millis() : 1;
            e.restartRequested = false;
        }
        if (relay && !e.lastRelay)
            e.restartAt = 0; // zwischendurch von Hand eingeschaltet
        if (e.restartAt && millis() - e.restartAt >= (uint32_t)PWORD(RestartTime, ch) * 1000)
        {
            e.restartAt = 0;
            if (!relay && !e.forced && !s->isLocked() && !_guard.isShed(ch))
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

}

// =====================================================================================================
void SaxModule::processInputKo(GroupObject &k)
{
    if (!_configured)
        return;
    const uint16_t asap = k.asap();
    if (_started && processShcOutput(k))
        return;
    if (_started && asap >= CLI_KoBlockOffset && asap < CLI_KoBlockOffset + CLI_ChannelCount * CLI_KoBlockSize)
    {
        for (uint8_t ch = 0; ch < CH; ch++)
            if (_thermo[ch].active)
                thermoLoop(ch); // PWM-Flanke sofort übernehmen
        return;
    }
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
    if (idx >= 44) // Objektblock je Kanal ist 100 groß (n00-n09 Schaltkanal, n10-n53 hier, Rest frei)
        return;
    if (!_started)
        return;
    if ((_func[ch] == SAX_SHUTTER || _func[ch] == SAX_BLIND) && idx <= K_LEARN)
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
        const uint8_t pos = openknx.flash.readByte(), slat = openknx.flash.readByte(); // constrain ist ein Makro: nicht darin lesen
        b.pos = min<uint8_t>(pos, 100);
        b.slat = min<uint8_t>(slat, 100);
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
    logInfoP("Summenstrom %.1f A, abgeworfene Kanäle 0x%03X%s", _guard.sum, _guard.shed, _guard.warning ? ", Warnung" : "");
    static const char *names[] = {"Schalten", "Thermostat", "Drehstrom L1", "Rollladen", "Jalousie", "Ab", "Drehstrom L2", "nicht benutzt", "Drehstrom L3", "nur messen"};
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
            logInfoP("K%u Heizen/Kühlen: Raum %u System %u, Ausgang %u", ch + 1, PBITS(TRoom, ch), PBITS(TSystem, ch) + 1, t.demand);
        }
        else if (f != SAX_DOWN)
            logInfoP("K%u %s, Phase L%u%s", ch + 1, names[f], _phase[ch], PBITS(Phase, ch) ? " (fest)" : (_phase[ch] ? " (erkannt)" : " (unbekannt)"));
    }
    return true;
}
