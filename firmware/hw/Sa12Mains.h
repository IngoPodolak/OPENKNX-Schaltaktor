#pragma once
// Reine Rechenlogik für Phasenlage und Nulldurchgang (ohne Hardwarezugriff, läuft auch im Rechnertest).
// Zeiten sind Mikrosekunden des RP2040 (32 Bit, laufen alle 71 min über; gerechnet wird nur mit Differenzen).
//
//  WaveFit    wenige Momentanwerte eines Messchips (Register V_WAVE/I_WAVE) -> steigender Nulldurchgang
//  MainsClock Netzuhr: Lage der steigenden Nulldurchgänge und Periodendauer, geführt von CF1 (Kanal 1) oder ersatzweise
//             von den berechneten Nulldurchgängen eines anderen Kanals
//  PhaseMap   Lage jedes Kanals gegen die Netzuhr, daraus L1/L2/L3 und der nächste Schaltzeitpunkt
#include <math.h>
#include <stdint.h>

namespace Sa12
{
    static const float PERIOD_US = 20000.0f;   // 50 Hz

    inline float wrapHalf(float d, float period) // auf -T/2 .. +T/2
    {
        return d - period * floorf(d / period + 0.5f);
    }

    // ---------------------------------------------------------------- UART-Rahmen des BL0942 für einzelne Register
    enum : uint8_t { REG_I_WAVE = 0x01, REG_V_WAVE = 0x02, REG_OT_FUNX = 0x18, REG_WRPROT = 0x1D,
                     CMD_READ = 0x58, CMD_WRITE = 0xA8, REG_REPLY_BYTES = 4, WRITE_BYTES = 6,
                     FUNX_CF1_ZX_V = 0x26, WRPROT_OPEN = 0x55 }; // CF1 = Spannungs-Nulldurchgang, CF2/ZX wie ab Werk

    inline bool parseWave(uint8_t reg, const uint8_t *p, int32_t &v) // 20 Bit mit Vorzeichen, obere Bits 0
    {
        if ((uint8_t)~(uint8_t)(CMD_READ + reg + p[0] + p[1] + p[2]) != p[3]) return false;
        const uint32_t u = (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16;
        v = (u & 0x80000) ? (int32_t)(u | 0xFFF00000u) : (int32_t)(u & 0xFFFFF);
        return true;
    }

    inline void writeFrame(uint8_t reg, uint32_t value, uint8_t *p)
    {
        p[0] = CMD_WRITE;
        p[1] = reg;
        p[2] = (uint8_t)value;
        p[3] = (uint8_t)(value >> 8);
        p[4] = (uint8_t)(value >> 16);
        p[5] = (uint8_t)~(uint8_t)(p[0] + p[1] + p[2] + p[3] + p[4]);
    }

    // ---------------------------------------------------------------- Ausgleichsrechnung
    class WaveFit
    {
      public:
        enum : uint8_t { MAX = 12, MIN = 7 };
        void reset() { _n = 0; }
        uint8_t count() const { return _n; }
        void add(uint32_t us, int32_t value)
        {
            if (_n >= MAX) return;
            _t[_n] = us;
            _v[_n++] = (float)value;
        }
        // Ausgleich v = a sin + b cos + c. zero: steigender Nulldurchgang nahe dem ersten Messpunkt.
        // quality: Reststreuung im Verhältnis zur Amplitude (0 = perfekter Sinus)
        bool solve(float period, uint32_t &zero, float &amplitude, float &quality) const
        {
            if (_n < MIN) return false;
            double m[3][4] = {};
            const float w = 2.0f * (float)M_PI / period;
            for (uint8_t i = 0; i < _n; i++)
            {
                const float x = w * (float)(int32_t)(_t[i] - _t[0]);
                const double f[3] = {sinf(x), cosf(x), 1.0};
                for (uint8_t r = 0; r < 3; r++)
                {
                    for (uint8_t c = 0; c < 3; c++) m[r][c] += f[r] * f[c];
                    m[r][3] += f[r] * _v[i];
                }
            }
            for (uint8_t k = 0; k < 3; k++)
            {
                uint8_t p = k;
                for (uint8_t r = k + 1; r < 3; r++) if (fabs(m[r][k]) > fabs(m[p][k])) p = r;
                if (fabs(m[p][k]) < 0.05 * _n) return false; // Messpunkte liegen ungünstig (alle auf derselben Stelle der Welle)
                for (uint8_t c = 0; c < 4; c++) { const double t = m[k][c]; m[k][c] = m[p][c]; m[p][c] = t; }
                for (uint8_t r = 0; r < 3; r++)
                    if (r != k)
                    {
                        const double q = m[r][k] / m[k][k];
                        for (uint8_t c = k; c < 4; c++) m[r][c] -= q * m[k][c];
                    }
            }
            const float a = (float)(m[0][3] / m[0][0]), b = (float)(m[1][3] / m[1][1]), c = (float)(m[2][3] / m[2][2]);
            amplitude = sqrtf(a * a + b * b);
            if (amplitude < 1) return false;
            float sum = 0;
            for (uint8_t i = 0; i < _n; i++)
            {
                const float x = w * (float)(int32_t)(_t[i] - _t[0]);
                const float d = _v[i] - a * sinf(x) - b * cosf(x) - c;
                sum += d * d;
            }
            quality = sqrtf(sum / (_n - 3)) / amplitude;
            zero = _t[0] + (int32_t)lroundf(-atan2f(b, a) / w);
            return true;
        }

      private:
        uint32_t _t[MAX];
        float _v[MAX];
        uint8_t _n = 0;
    };

    // ---------------------------------------------------------------- Netzuhr
    class MainsClock
    {
      public:
        void reset() { _count = 0; _bad = 0; _period = PERIOD_US; }
        // steigender Nulldurchgang gemessen; true = Uhr wurde neu gestartet (alle Lagen sind neu zu bestimmen)
        bool update(uint32_t us)
        {
            if (_count == 0 || (int32_t)(us - _last) > MAX_GAP_US)
            {
                start(us);
                return true;
            }
            const float d = (float)(int32_t)(us - _zero) - _frac;
            const float n = floorf(d / _period + 0.5f);
            const float err = d - n * _period;
            if (n < 1) return false;                // derselbe Nulldurchgang noch einmal (Störimpuls)
            if (fabsf(err) > (_count < 8 ? 2000.0f : 800.0f))
            {
                if (++_bad < 6) return false;       // einzelner Ausreißer
                start(us);
                return true;
            }
            _bad = 0;
            const bool sparse = n > 4;              // seltene, berechnete Nulldurchgänge: stärker nachführen
            const float step = n * _period + err * (sparse || _count < 8 ? 0.5f : 0.15f) + _frac;
            const int32_t whole = (int32_t)floorf(step);
            _zero += whole;
            _frac = step - whole;
            _period += err / n * (sparse || _count < 8 ? 0.3f : 0.02f);
            if (_period < 19600) _period = 19600;   // 51 Hz
            if (_period > 20400) _period = 20400;   // 49 Hz
            _last = us;
            if (_count < 255) _count++;
            return false;
        }
        bool valid(uint32_t now) const { return _count >= 5 && (uint32_t)(now - _last) < 3000000u; }
        float period() const { return _period; }
        // Lage eines Zeitpunkts gegen den steigenden Nulldurchgang der Uhr, 0 .. T
        float offsetOf(uint32_t us) const
        {
            const float d = (float)(int32_t)(us - _zero) - _frac;
            return d - _period * floorf(d / _period);
        }
        // erster Nulldurchgang (steigend oder fallend) mit der Lage offset, der nicht vor "earliest" liegt
        uint32_t nextZero(float offset, uint32_t earliest) const
        {
            const float half = _period / 2;
            const float d = (float)(int32_t)(earliest - _zero) - _frac - offset;
            return earliest + (uint32_t)lroundf(ceilf(d / half) * half - d);
        }

      private:
        static const int32_t MAX_GAP_US = 3000000;
        void start(uint32_t us) { _zero = _last = us; _frac = 0; _count = 1; _bad = 0; }
        uint32_t _zero = 0, _last = 0;
        float _frac = 0, _period = PERIOD_US;
        uint8_t _count = 0, _bad = 0;
    };

    // Prüft die Flanken von CF1: Erst eine Reihe im Netztakt gilt als Nulldurchgang. (Vor der Umstellung des Messchips
    // gibt CF1 Energieimpulse aus, die dürfen die Netzuhr nicht führen.)
    class EdgeFilter
    {
      public:
        bool good(uint32_t us)
        {
            const uint32_t d = us - _last;
            _last = us;
            if (d < 19000 || d > 21000) _run = 0;
            else if (_run < 10) _run++;
            return _run >= 10;
        }

      private:
        uint32_t _last = 0;
        uint8_t _run = 0;
    };

    // ---------------------------------------------------------------- geglättete Lage eines Signals gegen die Netzuhr
    class Offset
    {
      public:
        void reset() { _hits = 0; }
        void add(float v, float period)
        {
            if (_hits && fabsf(wrapHalf(v - _v, period)) > 700.0f)
            {
                if (++_miss < 2) return;            // einmal daneben: abwarten, zweimal: neue Lage
                _hits = 0;
            }
            _miss = 0;
            _v = _hits ? _v + 0.3f * wrapHalf(v - _v, period) : v;
            _v -= period * floorf(_v / period);
            if (_hits < 255) _hits++;
        }
        bool known() const { return _hits >= 2; }   // zwei übereinstimmende Messungen
        float value() const { return _v; }

      private:
        float _v = 0;
        uint8_t _hits = 0, _miss = 0;
    };

    // Kanäle, die (fast) zum selben Zeitpunkt schalten sollen: die früheste Gruppe, höchstens "limit" Kanäle
    inline uint16_t firstGroup(uint16_t mask, const uint32_t *fire, uint32_t now, uint8_t limit, uint32_t &at)
    {
        uint32_t best = UINT32_MAX;
        for (uint8_t ch = 0; ch < 16; ch++)
            if ((mask & (1u << ch)) && (uint32_t)(fire[ch] - now) < best) best = fire[ch] - now;
        uint16_t g = 0;
        for (uint8_t ch = 0; ch < 16 && limit; ch++)
            if ((mask & (1u << ch)) && (uint32_t)(fire[ch] - now) <= best + 250)
            {
                g |= 1u << ch;
                limit--;
            }
        at = now + best;
        return g;
    }

    // Außenleiter 0/1/2 aus der Verspätung gegen den Bezug (120 Grad = eine Phase weiter), -1 = passt zu keiner (+-30 Grad)
    inline int8_t phaseClass(float lag, float period)
    {
        lag -= period * floorf(lag / period);
        const int k = (int)lroundf(lag * 3 / period);
        return fabsf(lag - k * period / 3) > period / 12 ? -1 : (int8_t)(k % 3);
    }

    // Außenleiter 1..3 je Kanal (0 = unbekannt). fixed: in der ETS fest eingestellt (1..3) oder 0 = automatisch.
    // Die gemessenen Klassen gelten nur untereinander; ein fest eingestellter Kanal legt fest, was L1 ist,
    // sonst gilt die zuletzt festgelegte Zuordnung (anfangs: erster Kanal mit Spannung = L1).
    // shift: Merker zwischen den Aufrufen, anfangs -1
    inline void assignPhases(const int8_t *cls, const uint8_t *fixed, uint8_t n, int8_t &shift, uint8_t *out)
    {
        for (uint8_t i = 0; i < n; i++)
            if (fixed[i] && cls[i] >= 0) { shift = (int8_t)((fixed[i] - 1 - cls[i] + 3) % 3); goto done; }
        if (shift < 0)
            for (uint8_t i = 0; i < n; i++)
                if (cls[i] >= 0) { shift = (int8_t)((3 - cls[i]) % 3); break; }
    done:
        for (uint8_t i = 0; i < n; i++)
            out[i] = fixed[i] ? fixed[i] : (cls[i] >= 0 && shift >= 0 ? (uint8_t)((cls[i] + shift) % 3 + 1) : 0);
    }
}
