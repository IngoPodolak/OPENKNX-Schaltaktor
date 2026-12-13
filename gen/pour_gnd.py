"""Masseflaechen GND_M auf B.Cu und In2.Cu der Grundplatine (nach dem Verdrahten).  pour_gnd.py <board>"""
import sys
import pcbnew

bp = sys.argv[1]
b = pcbnew.LoadBoard(bp)
MM = pcbnew.FromMM
bb = b.GetBoardEdgesBoundingBox()
W, H = pcbnew.ToMM(bb.GetWidth()), pcbnew.ToMM(bb.GetHeight())
for z in list(b.Zones()):
    if z.GetZoneName() in ("GND_M_B", "GND_M_In2", "Netzbruecke frei"):
        b.Delete(z)
pcbnew.SaveBoard(bp, b)
b = pcbnew.LoadBoard(bp)
for lay, nm in ((pcbnew.B_Cu, "GND_M_B"), (pcbnew.In2_Cu, "GND_M_In2")):
    z = pcbnew.ZONE(b)
    z.SetLayer(lay); z.SetNet(b.FindNet("GND_M")); z.SetZoneName(nm)
    ol = z.Outline(); ol.NewOutline()
    for x, y in ((18.0, 0.5), (W - 0.5, 0.5), (W - 0.5, H - 0.5), (18.0, H - 0.5)):
        ol.Append(MM(x), MM(y))
    z.SetLocalClearance(MM(0.2)); z.SetMinThickness(MM(0.2)); z.SetPadConnection(pcbnew.ZONE_CONNECTION_FULL)
    z.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_ALWAYS)
    b.Add(z)
# Netzbruecke N - GND_M: die Flaeche darf das Brueckenkupfer nicht beruehren (die Verbindung macht die Bruecke selbst)
for f in b.GetFootprints():
    if "NetTie" in f.GetFPID().GetUniStringLibItemName():
        e = f.GetBoundingBox(False, False)
        k = pcbnew.ZONE(b)
        k.SetIsRuleArea(True); k.SetDoNotAllowCopperPour(True)
        k.SetDoNotAllowTracks(False); k.SetDoNotAllowVias(False); k.SetDoNotAllowPads(False); k.SetDoNotAllowFootprints(False)
        k.SetLayer(f.GetLayer()); k.SetZoneName("Netzbruecke frei")
        ol = k.Outline(); ol.NewOutline()
        m = MM(0.3)
        for x, y in ((e.GetLeft() - m, e.GetTop() - m), (e.GetRight() + m, e.GetTop() - m),
                     (e.GetRight() + m, e.GetBottom() + m), (e.GetLeft() - m, e.GetBottom() + m)):
            ol.Append(x, y)
        b.Add(k)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(bp, b)
print("Masseflaechen gefuellt")
