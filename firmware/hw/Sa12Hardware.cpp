#include "Sa12Hardware.h"
#include "Sa12Uart.pio.h"
#include "Sa12Ws2812.pio.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "SwitchActuatorChannel.h"
#include <SPI.h>

Sa12Driver sa12Driver;
Sa12HardwareModule openknxSa12HardwareModule;

// vom GPIO-Manager aufgerufen (Patch in OGM-Common: Erweiterungstyp OPENKNX_GPIO_T_CUSTOM)
OpenKNX::GPIO::Base *openknxCustomGpioDriver(uint8_t index)
{
    return &sa12Driver;
}

int Sa12Driver::init()
{
    // Grundzustand vor allem anderen: LATCH low (keine Flanke -> Wächter hält die Register hochohmig)
    pinMode(SA12_PIN_CS_ADC, OUTPUT);
    digitalWrite(SA12_PIN_CS_ADC, LOW);
    pinMode(SA12_PIN_LATCH, OUTPUT);
    digitalWrite(SA12_PIN_LATCH, LOW);
    pinMode(SA12_PIN_IRQ, INPUT);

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

void Sa12Driver::flush()
{
    const Sa12::Image im = Sa12::build(_coils.setMask(), _coils.resetMask(), _selected);
    gpio_set_function(SA12_PIN_MOSI, GPIO_FUNC_SPI); // MOSI gehört hier dem Schieberegister, nicht dem Messchip-UART
    gpio_set_function(SA12_PIN_MISO, GPIO_FUNC_SPI);
    SPI.beginTransaction(SPISettings(100000, MSBFIRST, SPI_MODE0));
    for (int8_t i = 5; i >= 0; i--) // U16 zuerst, U6 zuletzt
        SPI.transfer(im.reg[i]);
    SPI.endTransaction();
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
        if (i == 0)
            grb = !_aliveShown ? (uint32_t)L << 8                            // NETZ: rot, solange kein Messchip antwortet (Basis ohne L/N)
                  : _fuse ? ((uint32_t)(L / 2) << 16 | (uint32_t)L << 8)   //       orange, wenn eine Vorsicherung ausgelöst hat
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

void Sa12Driver::meterStart(uint8_t ch)
{
    _meterChannel = ch;
    _selected = ch;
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
    _selected = -1;
    _meter = Meter::Idle;
}

void Sa12Driver::meterStep()
{
    const uint32_t elapsed = micros() - _meterSince;
    switch (_meter)
    {
        case Meter::Idle:
            meterStart(_meterChannel);
            break;
        case Meter::Break:
            if (elapsed < SA12_METER_BREAK_US) break;
            pio_gpio_init(pio1, SA12_PIN_MOSI); // Ruhepegel high
            _meterSince = micros();
            _meter = Meter::Gap;
            break;
        case Meter::Gap:
        {
            if (elapsed < SA12_METER_GAP_US) break;
            pio_sm_clear_fifos(pio1, _rxSm);
            pio_sm_restart(pio1, _rxSm);
            pio_sm_exec(pio1, _rxSm, pio_encode_jmp(_rxOffset));
            dma_channel_config d = dma_channel_get_default_config(_dma);
            channel_config_set_transfer_data_size(&d, DMA_SIZE_8);
            channel_config_set_read_increment(&d, false);
            channel_config_set_write_increment(&d, true);
            channel_config_set_dreq(&d, pio_get_dreq(pio1, _rxSm, false));
            dma_channel_configure(_dma, &d, _reply, (io_rw_8 *)&pio1->rxf[_rxSm] + 3, Sa12::REPLY_BYTES, true);
            pio_sm_set_enabled(pio1, _rxSm, true);
            pio_sm_put_blocking(pio1, _txSm, Sa12::REQUEST_READ);
            pio_sm_put_blocking(pio1, _txSm, Sa12::REQUEST_PACKET);
            _meterSince = micros();
            _meter = Meter::Reply;
            break;
        }
        case Meter::Reply:
        {
            const bool complete = !dma_channel_is_busy(_dma);
            if (!complete && elapsed < SA12_METER_TIMEOUT_US) break;
            const uint8_t ch = _meterChannel;
            meterAbort(); // Empfang aus, Kanal abgewählt (wirksam mit dem nächsten Schieben)
            Sa12::Reading r;
            if (complete && Sa12::parseReply(_reply, r))
            {
                _reading[ch] = r;
                _fresh |= 1u << ch;
                _validity.good(ch);
            }
            else
                _validity.bad(ch);
            _meterChannel = (ch + 1) % SA12_CHANNELS;
            if (_validity.any() != _aliveShown)
            {
                _aliveShown = _validity.any();
                _ledDirty = true;
            }
            break;
        }
        default:
            break;
    }
}

bool Sa12Driver::takeReading(uint8_t ch, Sa12::Reading &r)
{
    if (ch >= SA12_CHANNELS || !(_fresh & (1u << ch))) return false;
    _fresh &= ~(1u << ch);
    r = _reading[ch];
    return true;
}

void Sa12Driver::service()
{
    const uint32_t now = millis();
    if (!_spiReady)
    {
        _spiReady = true; // ab jetzt hat das Schaltaktor-Modul SPI eingerichtet (setup ist durch)
        meterInit();
    }

    // Relais gehen vor: Ändert sich das Spulenbild, wird eine laufende Messabfrage verworfen und danach wiederholt
    const bool changed = _coils.tick(now);
    if (changed || (uint32_t)(now - _lastFlush) >= SA12_REFRESH_MS)
    {
        if (_meter != Meter::Off) meterAbort();
        flush();
    }
    else
        meterStep();

    if ((uint32_t)(now - _lastKeys) >= 5)
    {
        _lastKeys = now;
        readKeys();
    }
    showLeds();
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
    const float id = sa12Driver.baseIdVolt();
    if (id > 0.3f)
        logErrorP("Basis-Kennung %.2f V: das ist keine Schaltaktor-Basis (erwartet 0 V)", id);
    else
        logInfoP("Schaltaktor-Basis erkannt (Kennung %.2f V)", id);
}

void Sa12HardwareModule::loop()
{
    sa12Driver.service();
}

void Sa12HardwareModule::showHelp()
{
    openknx.console.printHelpLine("sa12", "Zustand der Hardwareschicht (Tasten, Basis-Kennung)");
}

bool Sa12HardwareModule::processCommand(const std::string cmd, bool diagnoseKo)
{
    if (cmd != "sa12") return false;
    logInfoP("Tasten 0x%04X (%s), Basis-Kennung %.2f V", sa12Driver.keys(), sa12Driver.keysValid() ? "gueltig" : "Kette antwortet nicht", sa12Driver.baseIdVolt());
    logInfoP("Grundplatine: %s", sa12Driver.baseAlive() ? "Messchips antworten" : "kein Messchip antwortet (L/N der Grundplatine?)");
    for (uint8_t i = 0; i < SA12_CHANNELS; i++)
        if (!sa12Driver.readingValid(i)) logInfoP("Kanal %u: keine Messwerte", i + 1);
    return true;
}
