"""Rastervias zwischen Masseflaechen: stitch_grid.py <board> <NETZ> <Raster_mm>"""
import sys, pcbnew
bp, netname, step = sys.argv[1], sys.argv[2], float(sys.argv[3])
b = pcbnew.LoadBoard(bp)
b.SynchronizeNetsAndNetClasses(True)
MM = pcbnew.FromMM
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
code = b.FindNet(netname).GetNetCode()
zones = [z for z in b.Zones() if z.GetNetCode() == code and not z.GetIsRuleArea()]
layers = sorted(set(z.GetLayer() for z in zones))
items = list(b.GetPads()) + list(b.GetTracks())
bb = b.GetBoardEdgesBoundingBox()
r = MM(0.6)  # Viaradius 0.3 + Abstand 0.3 zur Flaechenkante
added = 0
y = bb.GetY() + MM(step / 2)
while y < bb.GetBottom():
    x = bb.GetX() + MM(step / 2)
    while x < bb.GetRight():
        p = pcbnew.VECTOR2I(int(x), int(y))
        ok = all(any(z.IsOnLayer(L) and z.GetFilledPolysList(L).Collide(p, int(r)) and
                     z.GetFilledPolysList(L).Contains(p) for z in zones) for L in layers)
        if ok:
            c = pcbnew.SHAPE_CIRCLE(p, MM(0.3))
            for it in items:
                if it.GetNetCode() == code:
                    continue
                if any(it.IsOnLayer(L) and it.GetEffectiveShape(L).Collide(c, MM(0.3)) for L in
                       (pcbnew.F_Cu, pcbnew.B_Cu, pcbnew.In1_Cu, pcbnew.In2_Cu)):
                    ok = False
                    break
        if ok:
            v = pcbnew.PCB_VIA(b)
            v.SetPosition(p); v.SetWidth(MM(0.6)); v.SetDrill(MM(0.3)); v.SetNetCode(code)
            b.Add(v); items.append(v); added += 1
        x += MM(step)
    y += MM(step)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(bp, b)
print("Rastervias:", added)
