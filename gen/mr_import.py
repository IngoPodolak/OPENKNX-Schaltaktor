"""Rasterrouter Schritt 3 (pcbnew): Ergebnis in die Platine uebernehmen.  mr_import.py <board> <ergebnis.json> [F]   (F: zweite Lage ist die Oberseite)"""
import sys, json
import pcbnew

bp = sys.argv[1]
b = pcbnew.LoadBoard(bp)
r = json.load(open(sys.argv[2]))
MM = pcbnew.FromMM
L = {"B": pcbnew.B_Cu, "I2": pcbnew.F_Cu if len(sys.argv) > 3 and sys.argv[3] == "F" else pcbnew.In2_Cu}
for t in r["tracks"]:
    tr = pcbnew.PCB_TRACK(b)
    x0, y0, x1, y1 = t["p"]
    tr.SetStart(pcbnew.VECTOR2I(MM(x0), MM(y0))); tr.SetEnd(pcbnew.VECTOR2I(MM(x1), MM(y1)))
    tr.SetWidth(MM(t["w"])); tr.SetLayer(L[t["lay"]]); tr.SetNet(b.FindNet(t["net"]))
    b.Add(tr)
for v in r["vias"]:
    via = pcbnew.PCB_VIA(b)
    via.SetPosition(pcbnew.VECTOR2I(MM(v["x"]), MM(v["y"])))
    via.SetWidth(MM(0.6)); via.SetDrill(MM(0.2))      # Restring 0,2 mm (JLCPCB, 2 oz); via.SetNet(b.FindNet(v["net"]))
    b.Add(via)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(bp, b)
print("uebernommen:", len(r["tracks"]), "Bahnen,", len(r["vias"]), "Vias; offen:", r["fail"])
