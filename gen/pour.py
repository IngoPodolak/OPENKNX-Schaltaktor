"""GND-Flaechen einfuegen: pour.py <board> NET:x0,y0,x1,y1 [...]"""
import sys, pcbnew
bp = sys.argv[1]
b = pcbnew.LoadBoard(bp)
b.SynchronizeNetsAndNetClasses(True)
old = [z for z in b.Zones() if z.GetZoneName().startswith("POUR_")]
if old:
    for z in old:
        b.Delete(z)
    pcbnew.SaveBoard(bp, b)
    b = pcbnew.LoadBoard(bp)
    b.SynchronizeNetsAndNetClasses(True)
for spec in sys.argv[2:]:
    net, box = spec.split(":")
    x0, y0, x1, y1 = map(float, box.split(","))
    for lay in (pcbnew.F_Cu, pcbnew.B_Cu):
        z = pcbnew.ZONE(b)
        z.SetLayer(lay)
        z.SetNet(b.FindNet(net))
        z.SetZoneName("POUR_" + net)
        ol = z.Outline(); ol.NewOutline()
        for x, y in ((x0, y0), (x1, y0), (x1, y1), (x0, y1)):
            ol.Append(pcbnew.FromMM(x), pcbnew.FromMM(y))
        z.SetLocalClearance(pcbnew.FromMM(0.2))
        z.SetMinThickness(pcbnew.FromMM(0.2))
        z.SetThermalReliefGap(pcbnew.FromMM(0.25))
        z.SetThermalReliefSpokeWidth(pcbnew.FromMM(0.4))
        z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
        z.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_ALWAYS)
        z.SetAssignedPriority(0)
        b.Add(z)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(bp, b)
print("Flaechen:", len([z for z in b.Zones() if z.GetZoneName().startswith("POUR_")]))
