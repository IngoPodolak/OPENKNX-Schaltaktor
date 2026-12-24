#include "Sa12Hardware.h"
#include "Sa12Uart.pio.h"
#include "Sa12Ws2812.pio.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "pico/time.h"
#include "SwitchActuatorChannel.h"
#include <SPI.h>

Sa12Driver sa12Driver;
Sa12HardwareModule openknxSa12HardwareModule;

// vom GPIO-Manager aufgerufen (Patch in OGM-Common: Erweiterungstyp OPENKNX_GPIO_T_CUSTOM)
OpenKNX::GPIO::Base *openknxCustomGpioDriver(uint8_t index)
{
    return &sa12Driver;
}

static int64_t sa12Alarm(alarm_id_t id, void *user)
{
    sa12Driver.onFire();
    return 0;
}

static void sa12Cf1Edge() { sa12Driver.onCf1(); }

void Sa12Driver::onFire()
{
    gpio_put(SA12_PIN_LATCH, 1); // vorab geschobene Register übernehmen
    busy_wait_us_32(5);
    gpio_put(SA12_PIN_LATCH, 0);
    _fired = true;
}

void Sa12Driver::onCf1()
{
    _cf1Ring[_cf1Head & 7] = time_us_32();
    _cf1Head = _cf1Head + 1;
}

int Sa12Driver::init()
{
    // Grundzustand vor allem anderen: LATCH low (keine Flanke -> Wächter hält die Register hochohmig)
    pinMode(SA12_PIN_CS_ADC, OUTPUT);
    digitalWrite(SA12_PIN_CS_ADC, LOW);
    pinMode(SA12_PIN_LATCH, OUTPUT);
    digitalWrite(SA12_PIN_LATCH, LOW);
    pinMode(SA12_PIN_IRQ, INPUT);
    ::attachInterrupt(digitalPinToInterrupt(SA12_PIN_IRQ), sa12Cf1Edge, FALLING); // fallend = Beginn der positiven Halbwelle

    pinMode(SA12_PIN_IN_CLK, OUTPUT);
    digitalWrite(SA12_PIN_IN_CLK, LOW);
    pinMode(SA12_PIN_IN_LOAD, OUTPUT);
    digitalWrite(SA12_PIN_IN_LOAD, HIGH);
    pinMode(SA12_PIN_IN_DATA, INPUT);

    // Lichtpunkte: WS2812-Kette über PIO 1 (PIO 0 bleibt für den Arduino-Kern frei)
    _sm = pio_claim_unused_sm(pio1, false);
    if (_sm >= 0)
    {
        uint offset = pio_add_program(pio1, &ws2812_program);
        pio_gpio_init(pio1, SA12_PIN_LED_DATA);
        pio_sm_set_consecutive_pindirs(pio1, _sm, SA12_PIN_LED_DATA, 1, true);
        pio_sm_config c = ws2812_program_get_default_config(offset);
        sm_config_set_sideset_pins(&c, SA12_PIN_LED_DATA);
        sm_config_set_out_shift(&c, false, true, 24);
        sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);
        sm_config_set_clkdiv(&c, (float)clock_get_hz(clk_sys) / (800000.0f * 10));
        pio_sm_init(pio1, _sm, offset, &c);
        pio_sm_set_enabled(pio1, _sm, true);
    }
    return 0;
}

void Sa12Driver::GPIOpinMode(uint8_t pin, int mode, bool preset, int status)
{
    if (preset && mode == OUTPUT)
        GPIOdigitalWrite(pin, status);
}

void Sa12Driver::GPIOdigitalWrite(uint8_t pin, int status)
{
    const uint8_t ch = pin & 0x0F;
    if (ch >= SA12_CHANNELS) return;
    switch (pin & 0xF0)
    {
        case SA12_VPIN_SET: // das Modul gibt den Impuls vor; Länge und Staffelung macht Sa12::Coils
            if (status) _coils.request(ch, true);
            break;
        case SA12_VPIN_RESET:
            if (status) _coils.request(ch, false);
            break;
        case SA12_VPIN_STATUS:
        case SA12_VPIN_FUSE:
        {
            uint16_t &v = (pin & 0xF0) == SA12_VPIN_STATUS ? _status : _fuse;
            const uint16_t m = 1u << ch;
            const uint16_t n = status ? (v | m) : (v & ~m);
            if (n != v) { v = n; _ledDirty = true; }
            break;
        }
        default:
            break;
    }
}

bool Sa12Driver::GPIOdigitalRead(uint8_t pin)
{
    const uint8_t ch = pin & 0x0F;
    if ((pin & 0xF0) == SA12_VPIN_SWITCH && ch < SA12_CHANNELS)
        return !(_keysValid && (_keys & (1u << ch))); // low = gedrückt
    return true;
}

void Sa12Driver::shift()
{
    const Sa12::Image im = Sa12::build(_coils.setMask(), _coils.resetMask(), _selected);
    gpio_set_function(SA12_PIN_MOSI, GPIO_FUNC_SPI); // MOSI gehört hier dem Schieberegister, nicht dem Messchip-UART
    gpio_set_function(SA12_PIN_MISO, GPIO_FUNC_SPI);
    SPI.beginTransaction(SPISettings(100000, MSBFIRST, SPI_MODE0));
    for (int8_t i = 5; i >= 0; i--) // U16 zuerst, U6 zuletzt
        SPI.transfer(im.reg[i]);
    SPI.endTransaction();
}

void Sa12Driver::flush()
{
    shift();
    digitalWrite(SA12_PIN_LATCH, HIGH); // steigende Flanke: Ausgänge übernehmen, Wächter nachtriggern
    delayMicroseconds(5);
    digitalWrite(SA12_PIN_LATCH, LOW);
    _lastFlush = millis();
}

void Sa12Driver::readKeys()
{
    digitalWrite(SA12_PIN_IN_LOAD, LOW);
    delayMicroseconds(2);
    digitalWrite(SA12_PIN_IN_LOAD, HIGH);
    delayMicroseconds(2);
    uint16_t v = 0;
    for (uint8_t i = 0; i < 16; i++)
    {
        v = (uint16_t)(v << 1) | (digitalRead(SA12_PIN_IN_DATA) ? 1 : 0);
        digitalWrite(SA12_PIN_IN_CLK, HIGH);
        delayMicroseconds(2);
        digitalWrite(SA12_PIN_IN_CLK, LOW);
        delayMicroseconds(2);
    }
    _keys = Sa12::parseKeys(v, _keysValid);
}

void Sa12Driver::showLeds()
{
    if (_sm < 0 || !_ledDirty) return;
    const uint8_t L = SA12_LED_LEVEL;
    for (uint8_t i = 0; i < SA12_LEDS; i++)
    {
        uint32_t grb = 0;
        if (i == 0 && !_kennung.freigegeben())
            grb = _blink ? (uint32_t)L << 8 : 0;                              // NETZ: rot, schnell blinkend = falsche Grundplatine
        else if (i == 0)
            grb = !_aliveShown ? (uint32_t)L << 8                            // NETZ: rot, solange kein Messchip antwortet (Basis ohne L/N)
                  : _fuse || _warn ? ((uint32_t)(L / 2) << 16 | (uint32_t)L << 8)   //       orange, bei ausgelöster Vorsicherung, Überlast oder Übertemperatur
                          : (uint32_t)L << 16;                             //       sonst grün
        else if (i >= 2 && (_fuse & (1u << (i - 2))))
            grb = (uint32_t)L << 8;                        // Vorsicherung ausgelöst: rot (vor allem anderen)
        else if (i >= 2 && (_status & (1u << (i - 2))))
            grb = (uint32_t)L << 16;                       // Kanal ein: grün
        pio_sm_put_blocking(pio1, _sm, grb << 8);
    }
    _ledDirty = false;
}

// ------------------------------------------------------------------ Messchips (UART über MOSI/MISO, zwei PIO-Automaten)
void Sa12Driver::meterInit()
{
    _txSm = pio_claim_unused_sm(pio1, false);
    _rxSm = pio_claim_unused_sm(pio1, false);
    _dma = dma_claim_unused_channel(false);
    if (_txSm < 0 || _rxSm < 0 || _dma < 0 || !pio_can_add_program(pio1, &sa12_tx_program)) return; // bleibt "Off"

    const float div = (float)clock_get_hz(clk_sys) / (8.0f * SA12_METER_BAUD);
    const uint tx = pio_add_program(pio1, &sa12_tx_program);
    if (!pio_can_add_program(pio1, &sa12_rx_program)) return;
    _rxOffset = pio_add_program(pio1, &sa12_rx_program);

    pio_sm_set_pins_with_mask(pio1, _txSm, 1u << SA12_PIN_MOSI, 1u << SA12_PIN_MOSI); // Ruhepegel high
    pio_sm_set_pindirs_with_mask(pio1, _txSm, 1u << SA12_PIN_MOSI, 1u << SA12_PIN_MOSI);
    pio_sm_config c = pio_get_default_sm_config();
    sm_config_set_wrap(&c, tx, tx + 3);
    sm_config_set_sideset(&c, 2, true, false);
    sm_config_set_out_pins(&c, SA12_PIN_MOSI, 1);
    sm_config_set_sideset_pins(&c, SA12_PIN_MOSI);
    sm_config_set_out_shift(&c, true, false, 32);
    sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);
    sm_config_set_clkdiv(&c, div);
    pio_sm_init(pio1, _txSm, tx, &c);
    pio_sm_set_enabled(pio1, _txSm, true);

    pio_sm_set_consecutive_pindirs(pio1, _rxSm, SA12_PIN_MISO, 1, false);
    pio_sm_config r = pio_get_default_sm_config();
    sm_config_set_wrap(&r, _rxOffset, _rxOffset + 3);
    sm_config_set_in_pins(&r, SA12_PIN_MISO);
    sm_config_set_in_shift(&r, true, true, 8);
    sm_config_set_fifo_join(&r, PIO_FIFO_JOIN_RX);
    sm_config_set_clkdiv(&r, div);
    pio_sm_init(pio1, _rxSm, _rxOffset, &r); // läuft nur, solange eine Antwort erwartet wird
    _meter = Meter::Idle;
}

void Sa12Driver::meterStart()
{
    _selected = _job == Job::Config ? -1 : _jobChannel;
    flush(); // Auswahlleitung low: die Antwort dieses Chips liegt auf MISO
    // MOSI lange low: alle Messchips verwerfen, was sie vom Schieben der Register mitgelesen haben
    gpio_init(SA12_PIN_MOSI);
    gpio_put(SA12_PIN_MOSI, 0);
    gpio_set_dir(SA12_PIN_MOSI, GPIO_OUT);
    _meterSince = micros();
    _meter = Meter::Break;
}

void Sa12Driver::meterAbort()
{
    if (_meter == Meter::Reply)
    {
        pio_sm_set_enabled(pio1, _rxSm, false);
        dma_channel_abort(_dma);
    }
    if (_meter == Meter::Send)
        pio_sm_clear_fifos(pio1, _txSm); // der angefangene Schreibbefehl scheitert an seiner Prüfsumme
    _selected = -1;
    _meter = Meter::Idle;
}

// Reihenfolge: Messwerte Kanal 1..12, danach ein bis zwei Messungen der Phasenlage (je 75 ms)
void Sa12Driver::nextJob()
{
    if (_nextValues < SA12_CHANNELS)
    {
        _job = Job::Values;
        _jobChannel = _nextValues;
        return;
    }
    const uint32_t now = millis();
    if (live(0) && !cf1Alive() && (_configMs == 0 || (uint32_t)(now - _configMs) > 5000))
    {
        // CF1 auf Spannungs-Nulldurchgang stellen (ab Werk und nach jedem Neustart des Messchips: Energieimpulse).
        // Alle Messchips hören mit; bei den anderen ist CF1 nicht angeschlossen.
        _configMs = now ? now : 1;
        Sa12::writeFrame(Sa12::REG_WRPROT, Sa12::WRPROT_OPEN, _config);
        Sa12::writeFrame(Sa12::REG_OT_FUNX, Sa12::FUNX_CF1_ZX_V, _config + Sa12::WRITE_BYTES);
        Sa12::writeFrame(Sa12::REG_WRPROT, 0, _config + 2 * Sa12::WRITE_BYTES);
        _job = Job::Config;
        return;
    }
    if (_wavesLeft == 2)
    {
        _wavesLeft = 1;
        if (!cf1Alive()) // Ersatz für CF1: denselben Kanal in jeder Runde messen, er führt die Netzuhr
        {
            if (_ref < 0 || !live(_ref)) // möglichst einer mit bekannter Lage, dann läuft die Uhr ohne Sprung weiter
            {
                _ref = -1;
                for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++)
                    if (live(ch) && (_ref < 0 || (_vOff[ch].known() && !_vOff[_ref].known()))) _ref = ch;
            }
            if (_ref >= 0)
            {
                _job = Job::VoltWave;
                _jobChannel = _ref;
                return;
            }
        }
    }
    if (_wavesLeft == 1)
    {
        _wavesLeft = 0;
        for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++) // unbekannte Lagen zuerst
        {
            const uint8_t c = (ch + _nextWave) % SA12_CHANNELS;
            if (live(c) && !_vOff[c].known())
            {
                _nextWave = (c + 1) % SA12_CHANNELS;
                _job = Job::VoltWave;
                _jobChannel = c;
                return;
            }
        }
        _currentTurn = !_currentTurn;
        for (uint8_t i = 0; i < SA12_CHANNELS && _currentTurn; i++) // jede zweite Runde: unbekannte Lage des Stroms
        {
            _nextCurrent = (_nextCurrent + 1) % SA12_CHANNELS;
            if (!live(_nextCurrent) || ampere(_nextCurrent) < SA12_MIN_AMP || _iOff[_nextCurrent].known()) continue;
            _job = Job::CurrentWave;
            _jobChannel = _nextCurrent;
            return;
        }
        for (uint8_t i = 0; i < 2 * SA12_CHANNELS; i++)
        {
            const uint8_t k = _nextWave;
            _nextWave = (k + 1) % (2 * SA12_CHANNELS);
            const uint8_t c = k % SA12_CHANNELS;
            const bool current = k >= SA12_CHANNELS;
            if (!live(c) || (current && ampere(c) < SA12_MIN_AMP)) continue;
            _job = current ? Job::CurrentWave : Job::VoltWave;
            _jobChannel = c;
            return;
        }
    }
    _wavesLeft = 2;
    _nextValues = 0;
    _job = Job::Values;
    _jobChannel = 0;
}

void Sa12Driver::receive(uint8_t bytes)
{
    pio_sm_set_enabled(pio1, _rxSm, false);
    pio_sm_clear_fifos(pio1, _rxSm);
    pio_sm_restart(pio1, _rxSm);
    pio_sm_exec(pio1, _rxSm, pio_encode_jmp(_rxOffset));
    dma_channel_config d = dma_channel_get_default_config(_dma);
    channel_config_set_transfer_data_size(&d, DMA_SIZE_8);
    channel_config_set_read_increment(&d, false);
    channel_config_set_write_increment(&d, true);
    channel_config_set_dreq(&d, pio_get_dreq(pio1, _rxSm, false));
    dma_channel_configure(_dma, &d, _reply, (io_rw_8 *)&pio1->rxf[_rxSm] + 3, bytes, true);
    pio_sm_set_enabled(pio1, _rxSm, true);
}

void Sa12Driver::request(uint8_t a, uint8_t b)
{
    _meterSince = micros();
    pio_sm_put_blocking(pio1, _txSm, a);
    pio_sm_put_blocking(pio1, _txSm, b);
    _sampleUs = _meterSince + SA12_WAVE_LATCH_US;
}

void Sa12Driver::readingDone(bool ok)
{
    const uint8_t ch = _jobChannel;
    meterAbort(); // Empfang aus, Kanal abgewählt (wirksam mit dem nächsten Schieben)
    Sa12::Reading r;
    if (ok && Sa12::parseReply(_reply, r))
    {
        _reading[ch] = r;
        _fresh |= 1u << ch;
        _validity.good(ch);
    }
    else
        _validity.bad(ch);
    if (!live(ch)) _vOff[ch].reset(); // spannungslos: Lage danach neu bestimmen
    if (!live(ch) || ampere(ch) < SA12_MIN_AMP) _iOff[ch].reset();
    _nextValues = ch + 1;
    if (_validity.any() != _aliveShown)
    {
        _aliveShown = _validity.any();
        _ledDirty = true;
    }
}

void Sa12Driver::waveDone()
{
    const uint8_t ch = _jobChannel;
    const bool current = _job == Job::CurrentWave;
    meterAbort();
    uint32_t zero;
    float amplitude, quality;
    if (!_fit.solve(_clock.period(), zero, amplitude, quality) || quality > (current ? 0.6f : 0.2f)) return;

    if (!current && !cf1Alive() && ch == _ref)
    {
        // Kein CF1: Dieser Kanal führt die Netzuhr. Ist seine Lage noch nicht bekannt, gilt er als Bezug (0 Grad).
        const float lag = _vOff[ch].known() ? _vOff[ch].value() : _waveDelay;
        if (_clock.update(zero - (int32_t)lroundf(lag)))
            for (uint8_t c = 0; c < SA12_CHANNELS; c++) { _vOff[c].reset(); _iOff[c].reset(); }
    }
    if (!_clock.valid(time_us_32())) return;
    const float off = _clock.offsetOf(zero);
    (current ? _iOff : _vOff)[ch].add(off, _clock.period());

    // Kanal 1 kennt beides, CF1 und Momentanwerte: daraus die Verspätung der Momentanwerte
    if (!current && ch == 0 && cf1Alive() && _vOff[0].known())
    {
        const float d = Sa12::wrapHalf(_vOff[0].value(), _clock.period());
        _waveDelayMeasured = fabsf(d) < 2500;
        if (_waveDelayMeasured) _waveDelay = d;
    }
}

void Sa12Driver::meterStep()
{
    const uint32_t elapsed = micros() - _meterSince;
    switch (_meter)
    {
        case Meter::Idle:
            nextJob();
            meterStart();
            break;
        case Meter::Break:
            if (elapsed < SA12_METER_BREAK_US) break;
            pio_gpio_init(pio1, SA12_PIN_MOSI); // Ruhepegel high
            _meterSince = micros();
            _meter = Meter::Gap;
            break;
        case Meter::Gap:
            if (elapsed < SA12_METER_GAP_US) break;
            if (_job == Job::Config)
            {
                _configPos = 0;
                _meter = Meter::Send;
                break;
            }
            receive(_job == Job::Values ? (uint8_t)Sa12::REPLY_BYTES : (uint8_t)Sa12::REG_REPLY_BYTES);
            _fit.reset();
            if (_job == Job::Values) request(Sa12::REQUEST_READ, Sa12::REQUEST_PACKET);
            else request(Sa12::CMD_READ, _job == Job::VoltWave ? Sa12::REG_V_WAVE : Sa12::REG_I_WAVE);
            _meter = Meter::Reply;
            break;
        case Meter::Reply:
        {
            const bool complete = !dma_channel_is_busy(_dma);
            if (_job == Job::Values)
            {
                if (complete || elapsed >= SA12_METER_TIMEOUT_US) readingDone(complete);
                break;
            }
            if (!complete && elapsed < SA12_WAVE_TIMEOUT_US) break;
            const uint8_t reg = _job == Job::VoltWave ? Sa12::REG_V_WAVE : Sa12::REG_I_WAVE;
            int32_t v;
            if (complete && Sa12::parseWave(reg, _reply, v)) _fit.add(_sampleUs, v);
            if (!complete || _fit.count() >= Sa12::WaveFit::MAX || (uint32_t)(millis() - _lastFlush) >= SA12_WAVE_WINDOW_MS)
            {
                waveDone();
                break;
            }
            receive(Sa12::REG_REPLY_BYTES);
            request(Sa12::CMD_READ, reg);
            break;
        }
        case Meter::Send:
            while (_configPos < sizeof(_config) && !pio_sm_is_tx_fifo_full(pio1, _txSm))
            {
                pio_sm_put(pio1, _txSm, _config[_configPos++]);
                _meterSince = micros();
            }
            if (_configPos == sizeof(_config) && pio_sm_is_tx_fifo_empty(pio1, _txSm) && elapsed > 12000) // letzte Bytes sind draußen
                meterAbort();
            break;
        default:
            break;
    }
}

// ------------------------------------------------------------------ Netzuhr und Schalten im Nulldurchgang
void Sa12Driver::clockStep()
{
    const uint8_t head = _cf1Head;
    if ((uint8_t)(head - _cf1Tail) > 8) _cf1Tail = head - 8; // Hauptschleife stand lange: nur die letzten Flanken
    while (_cf1Tail != head)
    {
        const uint32_t t = _cf1Ring[_cf1Tail & 7];
        _cf1Tail++;
        if (!_edges.good(t)) continue;
        if (_clock.update(t - SA12_CF1_DELAY_US))
            for (uint8_t c = 0; c < SA12_CHANNELS; c++) { _vOff[c].reset(); _iOff[c].reset(); }
        _cf1Seen = true;
        _cf1Ms = millis();
    }
}

int8_t Sa12Driver::phaseClassOf(uint8_t ch) const
{
    if (ch >= SA12_CHANNELS || !live(ch) || !_vOff[ch].known()) return -1;
    return Sa12::phaseClass(_vOff[ch].value() - _waveDelay, _clock.period());
}

// Kanäle aus mask, die im Nulldurchgang schalten können, mit dem Zeitpunkt der LATCH-Flanke.
// Einschalten: Kontakt schließt im Nulldurchgang der Spannung. Ausschalten: Kontakt öffnet kurz vor dem Nulldurchgang
// des Stroms (ist der zu klein oder unbekannt, vor dem der Spannung).
uint16_t Sa12Driver::plan(uint16_t mask, uint32_t *fire)
{
    const uint32_t now = time_us_32();
    if (_hurry || !_clock.valid(now) || (cf1Alive() && !_waveDelayMeasured)) return 0;
    uint16_t ok = 0;
    for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++)
    {
        const uint16_t m = 1u << ch;
        if (!(mask & m) || !live(ch) || !_vOff[ch].known()) continue;
        const bool on = _coils.wantSet() & m;
        const uint32_t operate = operateTime(ch, on) * 100u + (on ? 0 : SA12_OPEN_LEAD_US);
        if (operateTime(ch, on) == 0) continue;
        const float off = (!on && _iOff[ch].known() ? _iOff[ch].value() : _vOff[ch].value()) - _waveDelay;
        fire[ch] = _clock.nextZero(off, now + SA12_FIRE_LEAD_US + operate) - operate;
        ok |= m;
    }
    return ok;
}

bool Sa12Driver::armed()
{
    if (!_armed) return false;
    if (!_fired)
    {
        if ((int32_t)(time_us_32() - _fireAt) < 3000) return true;
        cancel_alarm(_alarm); // darf nicht vorkommen: Zeitgeber ist ausgeblieben
        if (!_fired) onFire();
    }
    _armed = false;
    _lastFlush = millis(); // die Flanke hat auch den Wächter nachgetriggert
    return false;
}

bool Sa12Driver::takeReading(uint8_t ch, Sa12::Reading &r)
{
    if (ch >= SA12_CHANNELS || !(_fresh & (1u << ch))) return false;
    _fresh &= ~(1u << ch);
    r = _reading[ch];
    return true;
}

void Sa12Driver::checkBaseId(uint32_t now)
{
    // erste Runden alle 20 ms; steht eine falsche oder unklare Kennung fest, jede Sekunde neu
    if (_kennung.runden() && (uint32_t)(now - _kennungMs) < (_kennung.fehler() ? 1000u : 20u)) return;
    _kennungMs = now;
    analogReadResolution(12);
    float v[BasisKennung::Pruefung::MESSUNGEN];
    for (float &x : v) x = analogRead(SA12_PIN_BASE_ID) * 3.3f / 4095.0f;
    _kennung.runde(v, BasisKennung::Pruefung::MESSUNGEN);
}

void Sa12Driver::service()
{
    const uint32_t now = millis();
    if (!_kennung.freigegeben())
    {
        // bis die Kennung der Grundplatine stimmt: kein Schieben, keine LATCH-Flanke, keine Messchip-Abfrage
        checkBaseId(now);
        if (!_kennung.freigegeben())
        {
            if ((uint32_t)(now - _lastKeys) >= 5)
            {
                _lastKeys = now;
                readKeys();
            }
            const bool b = _kennung.fehler() && ((now / 100) & 1);
            if (b != _blink) { _blink = b; _ledDirty = true; }
            showLeds();
            return;
        }
        _ledDirty = true;
        _lastFlush = now - SA12_REFRESH_MS; // gleich das erste Registerbild schieben
    }
    if (!_spiReady)
    {
        _spiReady = true; // ab jetzt hat das Schaltaktor-Modul SPI eingerichtet (setup ist durch)
        meterInit();
    }

    clockStep();
    if (!armed()) // solange eine Ausgabe vorbereitet ist, darf nichts geschoben werden (höchstens rund 12 ms)
    {
        // Relais gehen vor: Ändert sich das Spulenbild, wird eine laufende Messabfrage verworfen und danach wiederholt
        uint32_t fire[SA12_CHANNELS];
        const uint16_t timed = plan(_coils.startable(), fire);
        const bool changed = _coils.tick(now, ~timed & 0x0FFF);
        const uint8_t freeCoils = SA12_MAX_COILS - _coils.active();
        if (changed || (uint32_t)(now - _lastFlush) >= SA12_REFRESH_MS)
        {
            if (_meter != Meter::Off) meterAbort();
            flush();
        }
        else if (timed && freeCoils)
        {
            if (_meter != Meter::Off) meterAbort();
            uint32_t at;
            const uint16_t group = Sa12::firstGroup(timed, fire, time_us_32(), freeCoils, at);
            _coils.start(group, now + (at - time_us_32()) / 1000 + 2); // aufgerundet, der Impuls soll nie zu kurz sein
            shift();
            _fired = false;
            _fireAt = at;
            _armed = true;
            _alarm = add_alarm_in_us(max((int32_t)(at - time_us_32()), (int32_t)1), sa12Alarm, nullptr, true);
            if (_alarm < 0) onFire(); // kein Zeitgeber frei: sofort schalten
        }
        else
            meterStep();
    }

    if ((uint32_t)(now - _lastKeys) >= 5)
    {
        _lastKeys = now;
        readKeys();
    }
    showLeds();
    _temp.loop(now);
}

// von OFM-SwitchActuator aufgerufen (Patch: OPENKNX_SWA_BL0942_EXTERN)
int8_t swaReadMeasure(uint8_t ch, bl0942::SensorData &data)
{
    if (!sa12Driver.readingValid(ch)) return -1;
    Sa12::Reading r;
    if (!sa12Driver.takeReading(ch, r)) return 0;
    data.voltage = r.vRms / OPENKNX_SWA_BL0942_UREF;
    data.current = r.iRms / OPENKNX_SWA_BL0942_IREF;
    data.watt = r.watt / OPENKNX_SWA_BL0942_PREF;
    data.energy = r.pulses / OPENKNX_SWA_BL0942_EREF;
    data.frequency = r.period ? 1000000.0f / r.period : 0;
    return 1;
}

float Sa12Driver::baseIdVolt()
{
    analogReadResolution(12);
    return analogRead(SA12_PIN_BASE_ID) * 3.3f / 4095.0f;
}

void Sa12HardwareModule::setup(bool configured)
{
    logInfoP("Basis-Kennung %.2f V, Ausgaenge bleiben bis zur Pruefung gesperrt", sa12Driver.baseIdVolt());
}

void Sa12HardwareModule::loop()
{
    sa12Driver.service();
    // Ergebnis der Kennungsprüfung melden: Freigabe einmal, Fehler sofort und danach jede Minute
    const BasisKennung::Pruefung &k = sa12Driver.kennung();
    if (k.freigegeben())
    {
        if (!_kennungFreiGemeldet)
        {
            _kennungFreiGemeldet = true;
            logInfoP("Schaltaktor-Basis erkannt (Kennung %.2f V), Ausgaenge freigegeben", k.volt());
        }
    }
    else if (k.fehler() && (!_kennungFehlerMs || millis() - _kennungFehlerMs >= 60000))
    {
        _kennungFehlerMs = millis() | 1;
        logErrorP("Falsche Grundplatine: Kennung %.2f V = %s, erwartet %s. Alle Ausgaenge gesperrt (NETZ blinkt rot)",
                  k.volt(), BasisKennung::name(k.erkannt()), BasisKennung::name(k.soll()));
    }
}

void Sa12Driver::phaseInfo(std::string &text) const
{
    char b[160];
    const uint32_t now = time_us_32();
    snprintf(b, sizeof(b), "Netzuhr: %s, Bezug %s, Periode %.1f us, Verspaetung Momentanwerte %.0f us (%s)",
             _clock.valid(now) ? "laeuft" : "steht", cf1Alive() ? "CF1 Kanal 1" : "berechnet", _clock.period(), _waveDelay,
             _waveDelayMeasured ? "gemessen" : "angenommen");
    text = b;
}

void Sa12Driver::phaseInfo(uint8_t ch, std::string &text) const
{
    char b[160], v[24] = "unbekannt", i[24] = "-";
    const float p = _clock.period();
    auto deg = [&](const Sa12::Offset &o) { const float d = o.value() - _waveDelay; return (d - p * floorf(d / p)) * 360 / p; };
    if (_vOff[ch].known()) snprintf(v, sizeof(v), "%.0f Grad", deg(_vOff[ch]));
    if (_iOff[ch].known()) snprintf(i, sizeof(i), "%.0f Grad", deg(_iOff[ch]));
    snprintf(b, sizeof(b), "Spannung %s, Strom %s, Klasse %d, Ansprechzeit ein %.1f / aus %.1f ms%s", v, i, phaseClassOf(ch),
             _tSet[ch] / 10.0f, _tReset[ch] / 10.0f, _tSet[ch] || _tReset[ch] ? "" : " (nicht eingemessen)");
    text = b;
}

void Sa12HardwareModule::savePower() { sa12Driver.hurry(true); }

bool Sa12HardwareModule::restorePower()
{
    sa12Driver.hurry(false);
    return true;
}

#define SA12_FLASH_VERSION 1
uint16_t Sa12HardwareModule::flashSize() { return 1 + SA12_CHANNELS * 4; }

void Sa12HardwareModule::writeFlash()
{
    openknx.flash.writeByte(SA12_FLASH_VERSION);
    for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++)
    {
        openknx.flash.writeWord(sa12Driver.operateTime(ch, true));
        openknx.flash.writeWord(sa12Driver.operateTime(ch, false));
    }
}

void Sa12HardwareModule::readFlash(const uint8_t *data, const uint16_t size)
{
    if (size < flashSize() || openknx.flash.readByte() != SA12_FLASH_VERSION) return;
    for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++)
    {
        const uint16_t on = openknx.flash.readWord(), off = openknx.flash.readWord();
        sa12Driver.operateTime(ch, on <= 300 ? on : 0, off <= 300 ? off : 0);
    }
}

void Sa12HardwareModule::showHelp()
{
    openknx.console.printHelpLine("sa12", "Zustand der Hardwareschicht (Tasten, Basis-Kennung)");
    openknx.console.printHelpLine("sa12 netz", "Phasenlage und Ansprechzeiten je Kanal");
    openknx.console.printHelpLine("sa12 zeit K E A", "Relais Kanal K (oder alle): Ansprechzeit Ein/Aus in ms, 0 = nicht im Nulldurchgang");
}

bool Sa12HardwareModule::processCommand(const std::string cmd, bool diagnoseKo)
{
    if (cmd == "sa12 netz")
    {
        std::string t;
        sa12Driver.phaseInfo(t);
        logInfoP("%s", t.c_str());
        for (uint8_t i = 0; i < SA12_CHANNELS; i++)
        {
            sa12Driver.phaseInfo(i, t);
            logInfoP("Kanal %u: %s", i + 1, t.c_str());
        }
        return true;
    }
    if (cmd.rfind("sa12 zeit ", 0) == 0)
    {
        char who[8] = "";
        float on = -1, off = -1;
        const int n = sscanf(cmd.c_str() + 10, "%7s %f %f", who, &on, &off);
        const bool all = std::string(who) == "alle";
        const int ch = all ? 1 : atoi(who);
        if (n != 3 || ch < 1 || ch > SA12_CHANNELS || !(on >= 0 && on <= 30 && off >= 0 && off <= 30))
        {
            logErrorP("Aufruf: sa12 zeit <1-12|alle> <Ein ms> <Aus ms>, je 0 bis 30, z. B. sa12 zeit 3 9.5 7.2");
            return true;
        }
        for (uint8_t i = 0; i < SA12_CHANNELS; i++)
            if (all || i == ch - 1) sa12Driver.operateTime(i, (uint16_t)lroundf(on * 10), (uint16_t)lroundf(off * 10));
        openknx.flash.save();
        logInfoP("Ansprechzeit gespeichert");
        return true;
    }
    if (cmd != "sa12") return false;
    logInfoP("Tasten 0x%04X (%s), Basis-Kennung %.2f V", sa12Driver.keys(), sa12Driver.keysValid() ? "gueltig" : "Kette antwortet nicht", sa12Driver.baseIdVolt());
    logInfoP("Grundplatine laut Kennung: %s, Ausgaenge %s", BasisKennung::name(sa12Driver.kennung().erkannt()),
             sa12Driver.baseReleased() ? "freigegeben" : "GESPERRT");
    logInfoP("Temperatur der Grundplatine: %.1f Grad", sa12Driver.temperature());
    logInfoP("Grundplatine: %s", sa12Driver.baseAlive() ? "Messchips antworten" : "kein Messchip antwortet (L/N der Grundplatine?)");
    for (uint8_t i = 0; i < SA12_CHANNELS; i++)
        if (!sa12Driver.readingValid(i)) logInfoP("Kanal %u: keine Messwerte", i + 1);
    return true;
}

// für die Kanalfunktionen (SaxModule): Phasenlage 0/1/2 je Kanal, -1 = unbekannt
int8_t sa12PhaseClass(uint8_t ch) { return sa12Driver.phaseClassOf(ch); }
float sa12Ampere(uint8_t ch) { return sa12Driver.ampereOf(ch); }
float sa12Temperature() { return sa12Driver.temperature(); }
void sa12Warn(bool on) { sa12Driver.warn(on); }
