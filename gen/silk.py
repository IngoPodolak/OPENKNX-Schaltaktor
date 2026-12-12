"""Beschriftung (weisser Bestueckungsdruck) fuer die Controllerfront und Grundplatine.
silk.py front|basis <board>"""
import sys, pcbnew
MM = pcbnew.FromMM
kind, bp = sys.argv[1], sys.argv[2]
b = pcbnew.LoadBoard(bp)
for d in [d for d in b.GetDrawings() if d.GetClass() == "PCB_TEXT" and d.GetLayer() in (pcbnew.F_SilkS, pcbnew.B_SilkS)]:
    b.Delete(d)


def txt(s, x, y, size=1.2, layer=pcbnew.F_SilkS, bold=True):
    t = pcbnew.PCB_TEXT(b)
    t.SetText(s)
    t.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))
    t.SetTextSize(pcbnew.VECTOR2I(MM(size), MM(size)))
    t.SetTextThickness(MM(size * 0.15))
    t.SetBold(bold)
    t.SetLayer(layer)
    if layer == pcbnew.B_SilkS:
        t.SetMirrored(True)
    b.Add(t)


T = lambda ch: 26.5 + 13.0 * (ch - 1)
if kind == "front":
    for ch in range(1, 13):
        txt(str(ch), T(ch), 25.0, 1.6)
    txt("NETZ", 190.0, 25.0, 1.0)
    txt("HAND", 199.0, 25.0, 1.0)
    txt("PROG", 8.0, 22.3, 0.9)
    txt("BOOT", 12.4, 46.0, 0.8)
    txt("RST", 12.4, 52.0, 0.8)
    txt("USB-C", 8.0, 55.0, 0.8)
    txt("OpenKNX Schaltaktor 12-fach  16 A", 100.0, 62.8, 1.2)
    txt("OpenKNX Controllerfront  Schaltaktor  v0.2", 100.0, 62.8, 1.0, pcbnew.B_SilkS, False)
else:
    for ch in range(1, 13):
        txt(str(ch), T(ch), 1.6, 1.2)            # Abgaenge oben
        txt("E%d" % ch, T(ch), 84.6, 1.0)        # Eingaenge unten
    txt("KNX", 5.0, 70.5, 1.0)
    txt("L   L", 180.5, 84.6, 1.0)
    txt("N   N", 193.5, 84.6, 1.0)
    txt("SELV", 5.0, 14.0, 1.0)
    txt("!230/400V!", 100.0, 46.0, 1.0)
    txt("OpenKNX Schaltaktor 12-fach  Grundplatine v0.2", 100.0, 84.6, 1.0, pcbnew.B_SilkS, False)
pcbnew.SaveBoard(bp, b)
print("Beschriftung", kind)
