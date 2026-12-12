"""Anbindung von SMD-Pads an Masseflaechen: setzt je Pad ein Via direkt daneben (mit kurzer Leiterbahn).
stitch.py <board> <NETZ> [<NETZ> ...]   - nur Pads ohne bestehende Verbindung zur Flaeche (laut Konnektivitaet)."""
import sys, math
import pcbnew

bp = sys.argv[1]
names = sys.argv[2:]
b = pcbnew.LoadBoard(bp)
b.SynchronizeNetsAndNetClasses(True)
MM = pcbnew.FromMM
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
b.BuildConnectivity()
conn = b.GetConnectivity()

VIA_D, VIA_DRILL, CLR, TW = 0.6, 0.3, 0.2, 0.3
cu = [pcbnew.F_Cu, pcbnew.B_Cu] + ([pcbnew.In1_Cu, pcbnew.In2_Cu] if b.GetCopperLayerCount() == 4 else [])
items = list(b.GetPads()) + list(b.GetTracks())
edge = b.GetBoardEdgesBoundingBox()


def free(net, x, y, r, layers, extra=None):
    if not edge.Contains(pcbnew.VECTOR2I(int(x), int(y))):
        return False
    c = pcbnew.SHAPE_CIRCLE(pcbnew.VECTOR2I(int(x), int(y)), int(r))
    for it in items + (extra or []):
        if it.GetNetCode() == net:
            continue
        for L in layers:
            if not it.IsOnLayer(L):
                continue
            clr = MM(3.3) if it.GetNetClassName() == "HV" else MM(CLR)
            if it.GetEffectiveShape(L).Collide(c, clr):
                return False
    # Abstand zu Platinenrand
    return True


def seg_free(net, p0, p1, lay):
    s = pcbnew.SHAPE_SEGMENT(p0, pcbnew.VECTOR2I(int(p1[0]), int(p1[1])), MM(TW))
    for it in items:
        if it.GetNetCode() == net or not it.IsOnLayer(lay):
            continue
        if it.GetEffectiveShape(lay).Collide(s, MM(3.3) if it.GetNetClassName() == "HV" else MM(CLR)):
            return False
    return True


added = 0
for netname in names:
    ni = b.FindNet(netname)
    if not ni:
        continue
    code = ni.GetNetCode()
    zones = [z for z in b.Zones() if z.GetNetCode() == code and not z.GetIsRuleArea()]
    import re
    want = set(re.findall(r'Pad (\S+) \[%s\] of (\S+)' % re.escape(netname), open("/tmp/drc_full.rpt").read()))
    cand = []
    for fp in b.GetFootprints():
        for p in fp.Pads():
            if p.GetNetCode() == code and p.GetAttribute() == pcbnew.PAD_ATTRIB_SMD and (p.GetNumber(), fp.GetReference()) in want:
                cand.append(p)
    for pad in cand:
        lay = pad.GetLayer()
        px, py = pad.GetPosition().x, pad.GetPosition().y
        best = None
        for dist in (0.9, 1.2, 1.6, 2.0, 2.6, 3.2, 3.8, 4.5, 5.2):
            for k in range(32):
                a = 2 * math.pi * k / 32
                x, y = px + MM(dist) * math.cos(a), py + MM(dist) * math.sin(a)
                if free(code, x, y, MM(VIA_D / 2), cu) and seg_free(code, pad.GetPosition(), (x, y), lay):
                    best = (x, y)
                    break
            if best:
                break
        if not best:
            continue
        v = pcbnew.PCB_VIA(b)
        v.SetPosition(pcbnew.VECTOR2I(int(best[0]), int(best[1])))
        v.SetWidth(MM(VIA_D)); v.SetDrill(MM(VIA_DRILL)); v.SetNetCode(code)
        b.Add(v)
        t = pcbnew.PCB_TRACK(b)
        t.SetStart(pad.GetPosition()); t.SetEnd(v.GetPosition())
        t.SetWidth(MM(TW)); t.SetLayer(lay); t.SetNetCode(code)
        b.Add(t)
        items.extend([v, t])
        added += 1
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(bp, b)
print("Vias gesetzt:", added)

# Rastervias zwischen den Flaechen (nur wo beide Lagen gefuellt sind)
if "--grid" in sys.argv or True:
    pass
