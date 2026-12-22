#pragma once
// Schutz vor Überlast und Übertemperatur des ganzen Geräts (reine Logik, läuft auch im Rechnertest).
// Einmal pro Sekunde aufrufen. Liegt der Summenstrom oder die Temperatur zu lange über der Grenze, nennt step() den
// Kanal mit dem größten Strom; er wird abgeworfen. Das wiederholt sich im Abstand STEP_MS, bis die Werte wieder passen.
// Freigabe erst, wenn RELEASE_MS lang alles unter den Warnschwellen lag.
// Der Schutz ersetzt weder die Vorsicherungen noch einen Motorschutz.
#include <math.h>
#include <stdint.h>

namespace Sa12
{
    class Guard
    {
      public:
        static constexpr float SUM_WARN = 100, SUM_MAX = 120;  // A, alle Kanäle zusammen
        static constexpr float TEMP_WARN = 65, TEMP_MAX = 75;  // °C am Fühler der Grundplatine
        enum : uint32_t { SUM_MS = 60000, TEMP_MS = 10000, STEP_MS = 30000, RELEASE_MS = 600000 };

        // amp: Ströme (0 = unbekannt), sheddable: Kanäle, die abgeworfen werden dürfen, temp: NAN = kein Fühler
        // Ergebnis: Kanal, der jetzt abzuwerfen ist, sonst -1
        int8_t step(uint32_t now, const float *amp, uint16_t sheddable, float temp)
        {
            sum = 0;
            for (uint8_t ch = 0; ch < 12; ch++) sum += amp[ch];
            const bool sumHigh = sum > SUM_MAX, tempHigh = !isnan(temp) && temp > TEMP_MAX;
            warning = sum > SUM_WARN || (!isnan(temp) && temp > TEMP_WARN);
            if (!_primed || !sumHigh) _sumSince = now;
            if (!_primed || !tempHigh) _tempSince = now;
            if (!_primed || warning) _calmSince = now;
            _primed = true;
            if (now - _calmSince >= RELEASE_MS) shed = 0;
            const bool due = now - _sumSince >= SUM_MS || now - _tempSince >= TEMP_MS;
            if (!due || (shed && now - _lastShed < STEP_MS)) return -1;
            int8_t best = -1;
            for (uint8_t ch = 0; ch < 12; ch++)
                if ((sheddable & (1u << ch)) && amp[ch] > 1 && (best < 0 || amp[ch] > amp[best])) best = ch;
            if (best < 0) return -1;
            overTemp = tempHigh && now - _tempSince >= TEMP_MS;
            _lastShed = _calmSince = now;
            shed |= 1u << best;
            return best;
        }
        bool isShed(uint8_t ch) const { return shed & (1u << ch); }

        uint16_t shed = 0;       // abgeworfene Kanäle (gesperrt bis zur Freigabe)
        float sum = 0;
        bool warning = false, overTemp = false;

      private:
        uint32_t _sumSince = 0, _tempSince = 0, _calmSince = 0, _lastShed = 0;
        bool _primed = false;
    };
}
