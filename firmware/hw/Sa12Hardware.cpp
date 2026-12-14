#include "Sa12Hardware.h"
#include "Sa12Ws2812.pio.h"
#include "hardware/clocks.h"
#include "hardware/pio.h"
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
    // Grundzustand vor allem anderen: kein Messtakt, LATCH low (keine Flanke -> Wächter hält die Register hochohmig)
    pinMode(SA12_PIN_MEN, OUTPUT);
    digitalWrite(SA12_PIN_MEN, LOW);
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
        case SA12_VPIN_CS:
            if (!_spiReady) break;
            if (!status)
            {
                _selected = ch;
                flush();                          // /CS low übernehmen ...
                digitalWrite(SA12_PIN_MEN, HIGH); // ... dann erst den Messtakt durchschalten
            }
            else if (_selected == (int8_t)ch)
            {
                digitalWrite(SA12_PIN_MEN, LOW);
                _selected = -1;
                flush();                          // Register nach der Abfrage neu schreiben, /CS high
            }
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
    digitalWrite(SA12_PIN_MEN, LOW); // die Messchips dürfen diese Takte nicht sehen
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
            grb = _fuse ? ((uint32_t)(L / 2) << 16 | (uint32_t)L << 8)   // NETZ: orange, wenn eine Vorsicherung ausgelöst hat
                        : (uint32_t)L << 16;                             //       sonst grün, sobald die Front läuft
        else if (i >= 2 && (_fuse & (1u << (i - 2))))
            grb = (uint32_t)L << 8;                        // Vorsicherung ausgelöst: rot (vor allem anderen)
        else if (i >= 2 && (_status & (1u << (i - 2))))
            grb = (uint32_t)L << 16;                       // Kanal ein: grün
        pio_sm_put_blocking(pio1, _sm, grb << 8);
    }
    _ledDirty = false;
}

void Sa12Driver::service()
{
    const uint32_t now = millis();
    _spiReady = true; // ab jetzt hat das Schaltaktor-Modul SPI eingerichtet (setup ist durch)

    const bool changed = _coils.tick(now);
    // während einer Messabfrage (/CS low, Messtakt an) nichts schieben
    if (_selected < 0 && (changed || (uint32_t)(now - _lastFlush) >= SA12_REFRESH_MS))
        flush();

    if ((uint32_t)(now - _lastKeys) >= 5)
    {
        _lastKeys = now;
        readKeys();
    }
    showLeds();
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
    return true;
}
