"""Je Teilflaeche (Insel) einer Masseflaeche ein Via zur Flaeche der anderen Lage(n).
stitch_islands.py <board> <NETZ>"""
import sys, pcbnew
bp, netname = sys.argv[1], sys.argv[2]
b = pcbnew.LoadBoard(bp)
b.SynchronizeNetsAndNetClasses(True)
MM = pcbnew.FromMM
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
code = b.FindNet(netname).GetNetCode()
zones = [z for z in b.Zones() if z.GetNetCode() == code and not z.GetIsRuleArea()]
items = list(b.GetPads()) + list(b.GetTracks())
CU = (pcbnew.F_Cu, pcbnew.B_Cu, pcbnew.In1_Cu, pcbnew.In2_Cu)


def free(p):
    c = pcbnew.SHAPE_CIRCLE(p, MM(0.3))
    for it in items:
        if it.GetNetCode() == code:
            continue
        for L in CU:
            if it.IsOnLayer(L):
                clr = MM(3.3) if it.GetNetClassName() == "HV" else MM(0.25)
                if it.GetEffectiveShape(L).Collide(c, clr):
                    return False
    return True


added = 0
for z in zones:
    L = z.GetLayer()
    others = [o for o in zones if o.GetLayer() != L]
    polys = z.GetFilledPolysList(L)
    for i in range(polys.OutlineCount()):
        ol = polys.Outline(i)
        bb = ol.BBox()
        # schon ein Via dieses Netzes in der Insel?
        has = any(v.GetClass() == "PCB_VIA" and v.GetNetCode() == code and ol.PointInside(v.GetPosition())
                  for v in b.GetTracks())
        if has:
            continue
        done = False
        y = bb.GetY() + MM(0.4)
        while y < bb.GetBottom() and not done:
            x = bb.GetX() + MM(0.4)
            while x < bb.GetRight() and not done:
                p = pcbnew.VECTOR2I(int(x), int(y))
                if ol.PointInside(p) and polys.Collide(p, 0) and \
                        any(o.GetFilledPolysList(o.GetLayer()).Contains(p) for o in others) and free(p):
                    # Via muss mit Rand 0,35 in beiden Flaechen liegen
                    ring = [pcbnew.VECTOR2I(int(x + dx), int(y + dy)) for dx, dy in
                            ((MM(.35), 0), (-MM(.35), 0), (0, MM(.35)), (0, -MM(.35)))]
                    if all(ol.PointInside(q) for q in ring):
                        v = pcbnew.PCB_VIA(b)
                        v.SetPosition(p); v.SetWidth(MM(0.6)); v.SetDrill(MM(0.3)); v.SetNetCode(code)
                        b.Add(v); items.append(v); added += 1
                        done = True
                x += MM(0.5)
            y += MM(0.5)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(bp, b)
print("Inselvias:", added)
