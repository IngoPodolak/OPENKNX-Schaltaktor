#include "SaxModule.h"
#include <math.h>

SaxModule openknxSaxModule;

// Haken für OFM-SwitchActuator (dort als schwache Funktionen vorbelegt)
bool swaExternalControl(uint8_t channelIndex) { return openknxSaxModule.external(channelIndex); }
bool swaExternalMeasure(uint8_t channelIndex) { return openknxSaxModule.needsMeasure(channelIndex); }

// Parameter: alle Kanäle haben denselben Aufbau, Abstand SAX_BLOCK
#define SAX_BLOCK (SAX_Ch2TimeUp - SAX_Ch1TimeUp)
#define SAX_KOS (SAX_KoCh2Lock - SAX_KoCh1Lock)
#define PBYTE(n, ch) knx.paramByte(SAX_Ch1##n + (ch) * SAX_BLOCK)
#define PBITS(n, ch) ((PBYTE(n, ch) & SAX_Ch1##n##Mask) >> SAX_Ch1##n##Shift)
#define PFLOAT(n, ch) knx.paramFloat(SAX_Ch1##n + (ch) * SAX_BLOCK, Float_Enc_IEEE754Single)

// KO-Index innerhalb eines Kanals (wie in gen_kanalfunktionen.py)
enum
{
    K_UPDOWN = 0, K_STOPSTEP = 1, K_POS = 2, K_SLATPOS = 3, K_POSSTATUS = 4, K_SLATSTATUS = 5, K_MOVING = 6,
    K_TOP = 7, K_BOTTOM = 8, K_LOCK = 9, K_LEARN = 10, K_ACTUAL = 11, K_SETPOINT = 12, K_SETPOINTSTATUS = 13,
    K_HEATCOOL = 14, K_OUTPUT = 15, K_FAULT = 16, K_PHASEFAULT = 17
};
enum { A_NONE = 0, A_UP = 1, A_DOWN = 2, A_STOP = 3 };

static const uint32_t START_IGNORE_MS = 1500;  // Anlaufstrom und Messzyklus des BL0942 abwarten
static const uint32_t NO_CURRENT_MS = 3000;    // ohne Strom: Endschalter hatte schon abgeschaltet
static const uint32_t LOW_CURRENT_MS = 800;    // so lange unter der Schwelle = Endlage
static const uint32_t FLASH_VERSION = 2;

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
            _func[ch] = (sel == SAX_SWITCH || sel == SAX_THERMO) ? sel : SAX_UNUSED;
            ch++;
        }
    }
    _loaded = true;
}

bool SaxModule::external(uint8_t ch)
{
    loadConfig();
    return _loaded && ch < CH && _func[ch] != SAX_SWITCH && _func[ch] != SAX_THREE;
}

bool SaxModule::needsMeasure(uint8_t ch)
{
    loadConfig();
    if (!_loaded || ch >= CH)
        return false;
    const uint8_t f = _func[ch];
    if (f == SAX_SHUTTER || f == SAX_BLIND || f == SAX_DOWN)
        return PBITS(RuntimeMode, _head[ch]);
    if ((f == SAX_THREE || f == SAX_L2 || f == SAX_L3) && PBITS(PhaseMonitor, _head[ch]))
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
        _phaseFault[i] = -1;
    for (uint8_t h = 0; h < CH; h++)
    {
        Blind &b = _blind[h];
        const uint8_t f = _func[h];
        b.active = (f == SAX_SHUTTER || f == SAX_BLIND);
        b.jalousie = (f == SAX_BLIND);
    }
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
            blindCommand(h, (bool)k.value(DPT_UpDown) ? 1 : -1, 0, true);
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
            blindToPosition(h, (float)k.value(DPT_Scaling), -1);
            break;
        case K_SLATPOS:
            b.learnStep = 0;
            blindToSlat(h, (float)k.value(DPT_Scaling));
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
                blindCommand(h, f == SAX_DOWN ? 1 : -1, 0, true);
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
    // Frostschutz (nur Heizen) gilt auch bei Sperre
    if (!t.cooling && !isnan(t.actual) && !stale && t.actual < PBYTE(TFrost, ch))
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

void SaxModule::phaseLoop()
{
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
    if ((_func[ch] == SAX_SHUTTER || _func[ch] == SAX_BLIND) && idx <= K_LEARN)
        processBlindKo(ch, idx, k);
    else if (_func[ch] == SAX_THERMO)
        processThermoKo(ch, idx, k);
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
uint16_t SaxModule::flashSize() { return 1 + CH * 7 + CH * 5; }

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
