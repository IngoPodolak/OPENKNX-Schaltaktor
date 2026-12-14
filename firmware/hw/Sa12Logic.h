#pragma once
// Reine Logik der Schaltaktor-Basis (ohne Hardwarezugriff, läuft auch im Rechnertest):
// Belegung der 6 Schieberegister und Zeitsteuerung der Spulenimpulse.
#include <stdint.h>

#define SA12_CHANNELS 12
#define SA12_PULSE_MS 75      // Länge eines Spulenimpulses (HF163F-L16, bistabil mit zwei Spulen)
#define SA12_MAX_COILS 4      // höchstens so viele Spulen gleichzeitig (12-V-Netzteil 5 W)

namespace Sa12
{
    // Registerbild: reg[0] = Baustein U6 (Kanäle 1+2) ... reg[5] = U16 (Kanäle 11+12). Bit 0 = QA ... Bit 7 = QH.
    // gerades Register:   QB RST a, QC SET a, QD RST b, QE SET b, QF /CS a, QG /CS b
    // ungerades Register: QH RST a, QG SET a, QF RST b, QE SET b, QD /CS a, QC /CS b
    struct Image
    {
        uint8_t reg[6];
    };

    inline uint8_t posSet(uint8_t ch) { return (ch / 2) % 2 == 0 ? (ch % 2 == 0 ? 2 : 4) : (ch % 2 == 0 ? 6 : 4); }
    inline uint8_t posReset(uint8_t ch) { return (ch / 2) % 2 == 0 ? (ch % 2 == 0 ? 1 : 3) : (ch % 2 == 0 ? 7 : 5); }
    inline uint8_t posCs(uint8_t ch) { return (ch / 2) % 2 == 0 ? (ch % 2 == 0 ? 5 : 6) : (ch % 2 == 0 ? 3 : 2); }

    // setMask/resetMask: Spulen, die gerade bestromt werden; selected: Messchip mit /CS low (0..11) oder -1
    inline Image build(uint16_t setMask, uint16_t resetMask, int8_t selected)
    {
        Image im = {{0, 0, 0, 0, 0, 0}};
        for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++)
        {
            uint8_t &r = im.reg[ch / 2];
            if (setMask & (1u << ch)) r |= 1u << posSet(ch);
            if (resetMask & (1u << ch)) r |= 1u << posReset(ch);
            if (selected != (int8_t)ch) r |= 1u << posCs(ch); // /CS high = abgewählt
        }
        return im;
    }

    // Spulenimpulse: Eine Anforderung (SET oder RESET je Kanal) wird gemerkt und als Impuls fester Länge ausgegeben.
    // Nie beide Spulen eines Relais zugleich, nie mehr als SA12_MAX_COILS Spulen zugleich.
    class Coils
    {
      public:
        void request(uint8_t ch, bool set)
        {
            if (ch >= SA12_CHANNELS) return;
            const uint16_t m = 1u << ch;
            if (set) { _wantSet |= m; _wantReset &= ~m; }
            else { _wantReset |= m; _wantSet &= ~m; }
        }

        // regelmäßig aufrufen; true = Ausgangsbild hat sich geändert
        bool tick(uint32_t nowMs)
        {
            bool changed = false;
            for (uint8_t ch = 0; ch < SA12_CHANNELS; ch++)
            {
                const uint16_t m = 1u << ch;
                if ((_set | _reset) & m)
                {
                    if ((uint32_t)(nowMs - _start[ch]) >= SA12_PULSE_MS)
                    {
                        _set &= ~m;
                        _reset &= ~m;
                        changed = true;
                    }
                }
            }
            for (uint8_t ch = 0; ch < SA12_CHANNELS && active() < SA12_MAX_COILS; ch++)
            {
                const uint16_t m = 1u << ch;
                if (((_wantSet | _wantReset) & m) && !((_set | _reset) & m))
                {
                    if (_wantSet & m) _set |= m; else _reset |= m;
                    _wantSet &= ~m;
                    _wantReset &= ~m;
                    _start[ch] = nowMs;
                    changed = true;
                }
            }
            return changed;
        }

        uint16_t setMask() const { return _set; }
        uint16_t resetMask() const { return _reset; }
        bool idle() const { return !(_set | _reset | _wantSet | _wantReset); }
        uint8_t active() const
        {
            uint8_t n = 0;
            for (uint16_t v = _set | _reset; v; v &= v - 1) n++;
            return n;
        }

      private:
        uint16_t _wantSet = 0, _wantReset = 0, _set = 0, _reset = 0;
        uint32_t _start[SA12_CHANNELS] = {};
    };

    // 16 Bit der Tasterkette der Front (erstes gelesenes Bit = MSB): K7..K1, HAND, 1, 1, 1, K12..K8; gedrückt = 0
    // Ergebnis: Bit 0..11 = Kanal 1..12 gedrückt, Bit 15 = HAND gedrückt; valid = die drei festen Bits stimmen
    inline uint16_t parseKeys(uint16_t raw, bool &valid)
    {
        valid = (raw & 0x00E0) == 0x00E0;
        const uint16_t in = (uint16_t)((raw >> 8) | ((raw & 0x1F) << 8)); // Bit 0 HAND, 1..12 Kanal
        const uint16_t pressed = (uint16_t)(~in) & 0x1FFF;
        return (uint16_t)((pressed >> 1) | ((pressed & 1) ? 0x8000 : 0));
    }
}
