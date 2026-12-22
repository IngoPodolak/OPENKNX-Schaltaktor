#pragma once
// Gerätetemperatur: ein DS18B20 auf der Grundplatine am DS2484 (I2C, Adresse 0x18) der Controllerfront.
// Weil nur ein Fühler am Bus hängt, entfällt die Suche. Kleine Schritte: kein Aufruf blockiert länger als rund 5 ms.
#include <Wire.h>
#include <math.h>

class Sa12Temp
{
  public:
    float value() const { return _temp; } // NAN = kein gültiger Wert
    void loop(uint32_t now)
    {
        switch (_step)
        {
            case 0: // alle 10 s messen
                if (_begun && now - _since < 10000) return;
                _since = now;
                if (!_begun)
                {
                    _begun = true;
                    Wire.setTimeout(20);
                    const uint8_t rst = 0xF0;
                    if (!cmd(&rst, 1)) return fail();
                    return;
                }
                {
                    const uint8_t cfg[2] = {0xD2, 0xE1}; // aktiver Pull-up ein
                    if (!cmd(cfg, 2) || !reset() || !write(0xCC) || !write(0x44)) return fail(); // alle Fühler: messen
                }
                _step = 1;
                return;
            case 1:
                if (now - _since < 800) return;
                if (!reset() || !write(0xCC) || !write(0xBE)) return fail();
                _step = 2;
                return;
            default: // je Aufruf ein Byte
                if (!read(_pad[_step - 2])) return fail();
                if (++_step < 11) return;
                _step = 0;
                if (crc8(_pad, 8) != _pad[8]) return fail();
                {
                    const int16_t raw = (int16_t)(_pad[1] << 8 | _pad[0]);
                    const float t = raw / 16.0f;
                    if (t < -55 || t > 125 || (raw == 0x0550 && _pad[6] == 0x0C)) return fail(); // 85 °C = Einschaltwert
                    _temp = t;
                    _fails = 0;
                }
        }
    }

  private:
    void fail()
    {
        _step = 0;
        if (_fails < 3 && ++_fails == 3) _temp = NAN; // dreimal in Folge nicht lesbar
    }
    bool cmd(const uint8_t *d, uint8_t n)
    {
        Wire.beginTransmission(0x18);
        Wire.write(d, n);
        return Wire.endTransmission() == 0;
    }
    bool idle(uint8_t &st)
    {
        for (uint8_t i = 0; i < 25; i++)
        {
            if (Wire.requestFrom(0x18, 1) != 1) return false;
            st = Wire.read();
            if (!(st & 0x01)) return true;
            delayMicroseconds(200);
        }
        return false;
    }
    bool reset()
    {
        const uint8_t c = 0xB4;
        uint8_t st;
        return cmd(&c, 1) && idle(st) && (st & 0x02); // Bit 1: ein Fühler hat geantwortet
    }
    bool write(uint8_t v)
    {
        const uint8_t c[2] = {0xA5, v};
        uint8_t st;
        return cmd(c, 2) && idle(st);
    }
    bool read(uint8_t &v)
    {
        const uint8_t c = 0x96, p[2] = {0xE1, 0xE1}, s[2] = {0xE1, 0xF0}; // Lesezeiger auf Daten, danach zurück auf Status
        uint8_t st;
        if (!cmd(&c, 1) || !idle(st) || !cmd(p, 2) || Wire.requestFrom(0x18, 1) != 1) return false;
        v = Wire.read();
        return cmd(s, 2);
    }
    static uint8_t crc8(const uint8_t *d, uint8_t n)
    {
        uint8_t crc = 0;
        while (n--)
        {
            uint8_t b = *d++;
            for (uint8_t i = 0; i < 8; i++, b >>= 1)
                crc = ((crc ^ b) & 1) ? (crc >> 1) ^ 0x8C : crc >> 1;
        }
        return crc;
    }
    float _temp = NAN;
    uint32_t _since = 0;
    uint8_t _step = 0, _fails = 0, _pad[9] = {};
    bool _begun = false;
};
