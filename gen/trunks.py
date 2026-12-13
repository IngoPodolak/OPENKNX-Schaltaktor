"""Sammelschienen (Trunks) fuer die langen Digital-/Versorgungsnetze auf In2.Cu legen.
Die Basis hat zwischen y 48 und 64 freie waagrechte Gassen (nur Hall-Vias/THT dazwischen).
Freerouting verbindet die Pads danach nur noch kurz mit der naechsten Schiene.
Aufruf: trunks.py <board>   (entfernt vorher alle Nicht-F.Cu-Spuren dieser Netze)
"""
import sys
import pcbnew

# Schienen auf In2 mit mindestens 1,3 mm Abstand: auf jeder passt eine Durchkontaktierung (0,6 mm) in der Gasse
# zwischen zwei Kanaelen (x = T - 7,1). Die Lagen weichen den Vias der Hall-Sensoren (x = T - 6,2) aus;
# die +3,3-V-Schiene laeuft genau durch deren Versorgungs-Via (Pin 8, y = 59,905).
TRUNKS = [("BL_SCK", 54.3, 0.2), ("MOSI_M", 55.3, 0.2), ("MISO_M", 56.7, 0.2), ("+3V3_M", 59.905, 0.3)]
# Nur die Leitungen der Messchips laufen als Schienen: Reihenfolge wie deren Pins 12 / 13 / 14, je eine Via in der
# Gasse. Gemieden: Hall-Masse-Via (y 56,1), Hall-Ausgangs-Via (y 53,65). Die +3,3-V-Schiene laeuft durch das
# Versorgungs-Via jedes Hall-Sensors. Takt, Uebernahme, Freigabe und +12 V der Register/Treiber verlegt der Router
# frei von Fenster zu Fenster (In2 ist oberhalb der Schienen fast leer).
NAMES = {t[0] for t in TRUNKS}

if __name__ == "__main__":
    bp = sys.argv[1]
    b = pcbnew.LoadBoard(bp)
    for t in list(b.GetTracks()):
        if t.GetNetname() in NAMES and t.GetClass() != "PCB_VIA" and t.GetLayer() == pcbnew.In2_Cu:
            b.Delete(t)          # nur alte Schienen; Vorgaben auf B.Cu/F.Cu und die Hall-Vias bleiben
    pcbnew.SaveBoard(bp, b)
    b = pcbnew.LoadBoard(bp)
    xs = {}
    for f in b.GetFootprints():
        for p in f.Pads():
            n = p.GetNetname()
            if n in NAMES:
                x = pcbnew.ToMM(p.GetPosition())[0]
                lo, hi = xs.get(n, (999, -999))
                xs[n] = (min(lo, x), max(hi, x))
    for n, y, w in TRUNKS:
        x0, x1 = xs[n]
        x0, x1 = max(x0, 19.0), min(x1, 177.0)  # nicht in die SELV-Insel / das Netzteil
        tr = pcbnew.PCB_TRACK(b)
        tr.SetStart(pcbnew.VECTOR2I(pcbnew.FromMM(x0), pcbnew.FromMM(y)))
        tr.SetEnd(pcbnew.VECTOR2I(pcbnew.FromMM(x1), pcbnew.FromMM(y)))
        tr.SetWidth(pcbnew.FromMM(w)); tr.SetLayer(pcbnew.In2_Cu)
        tr.SetNet(b.FindNet(n)); tr.SetLocked(True)
        b.Add(tr)
        print(n, round(x0, 1), round(x1, 1), y)
    pcbnew.SaveBoard(bp, b)
