"""Sammelschienen (Trunks) fuer die langen Digital-/Versorgungsnetze auf In2.Cu legen.
Die Basis hat zwischen y 48 und 64 freie waagrechte Gassen (nur Hall-Vias/THT dazwischen).
Freerouting verbindet die Pads danach nur noch kurz mit der naechsten Schiene.
Aufruf: trunks.py <board>   (entfernt vorher alle Nicht-F.Cu-Spuren dieser Netze)
"""
import sys
import pcbnew

TRUNKS = [  # Netz, y, Breite
    ("+12V_M", 60.75, 0.5), ("+3V3_M", 61.3, 0.3), ("+3V3A_M", 61.7, 0.2),
    ("SCK_M", 62.1, 0.2), ("MOSI_M", 62.5, 0.2), ("MISO_M", 62.9, 0.2), ("LATCH_M", 63.3, 0.2),
    ("CS_ADC_M", 53.5, 0.2), ("SR_OE", 53.9, 0.2), ("ADC_SYNC", 54.3, 0.2),
    ("SEL_A", 54.7, 0.2), ("ADC_CLK", 55.1, 0.2), ("SEL_C", 55.5, 0.2),
    ("SEL_B", 48.5, 0.2), ("IRQ_M", 48.9, 0.2), ("SR_D1", 49.3, 0.2), ("SR_D2", 49.7, 0.2),
    ("SR_D3", 50.1, 0.2),
]
NAMES = {t[0] for t in TRUNKS}

if __name__ == "__main__":
    bp = sys.argv[1]
    b = pcbnew.LoadBoard(bp)
    for t in list(b.GetTracks()):
        if t.GetNetname() in NAMES and not (t.GetClass() != "PCB_VIA" and t.GetLayer() == pcbnew.F_Cu):
            b.Delete(t)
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
