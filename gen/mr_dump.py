"""Rasterrouter Schritt 1 (pcbnew): Geometrie der Platine als JSON ausgeben.  mr_dump.py <board> <json>"""
import sys, json
import pcbnew

b = pcbnew.LoadBoard(sys.argv[1])
MM = pcbnew.ToMM
LN = {pcbnew.F_Cu: "F", pcbnew.B_Cu: "B", pcbnew.In2_Cu: "I2", pcbnew.In1_Cu: "I1"}
out = {"pads": [], "tracks": [], "vias": [], "keepF": []}
bb = b.GetBoardEdgesBoundingBox()
out["W"], out["H"] = round(MM(bb.GetWidth()), 2), round(MM(bb.GetHeight()), 2)
for f in b.GetFootprints():
    for p in f.Pads():
        r = p.GetBoundingBox()
        th = p.GetAttribute() in (pcbnew.PAD_ATTRIB_PTH, pcbnew.PAD_ATTRIB_NPTH)
        lay = ["F", "B", "I2"] if th else (["B"] if p.IsOnLayer(pcbnew.B_Cu) else ["F"])
        c_, sz = p.GetPosition(), p.GetSize()
        out["pads"].append({"net": p.GetNetname(), "ref": f.GetReference(), "num": p.GetNumber(), "lay": lay, "th": th,
                            "c": [MM(c_.x), MM(c_.y)], "r": MM(min(sz.x, sz.y)) / 2,
                            "bb": [MM(r.GetX()), MM(r.GetY()), MM(r.GetRight()), MM(r.GetBottom())]})
for f in b.GetFootprints():        # Netzbruecke (NetTie): das Kupfer zwischen den beiden Pads ist fuer alle Netze gesperrt
    if f.GetReference().startswith("NT"):
        ps = sorted((MM(p.GetPosition().x), MM(p.GetPosition().y)) for p in f.Pads())
        (xa, ya), (xb, yb) = ps[0], ps[-1]
        out["pads"].append({"net": "", "ref": f.GetReference(), "num": "x", "lay": ["B" if f.IsFlipped() else "F"], "th": False,
                            "c": [(xa + xb) / 2, ya], "r": 0.2, "bb": [xa + 0.25, ya - 0.25, xb - 0.25, ya + 0.25]})
for t in b.GetTracks():
    if t.GetClass() == "PCB_VIA":
        v = t.GetPosition()
        out["vias"].append({"net": t.GetNetname(), "x": MM(v.x), "y": MM(v.y), "d": MM(t.GetWidth())})
    elif t.GetLayer() in LN:
        s, e = t.GetStart(), t.GetEnd()
        out["tracks"].append({"net": t.GetNetname(), "lay": LN[t.GetLayer()], "w": MM(t.GetWidth()),
                              "p": [MM(s.x), MM(s.y), MM(e.x), MM(e.y)]})
out["keepF"] = json.load(open(sys.argv[1] + ".map.json"))["keep"]     # vom Generator: Via-Sperrflaechen der Lastbahnen
json.dump(out, open(sys.argv[2], "w"))
print("Pads", len(out["pads"]), "Bahnen", len(out["tracks"]), "Vias", len(out["vias"]))
