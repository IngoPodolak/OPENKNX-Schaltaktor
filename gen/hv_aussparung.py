"""Innenlage In1 (GND_M = N) unter den Netzleitungen des Netzteils aussparen.

Zwischen F.Cu und In1 liegen nur etwa 0,2 mm Prepreg. Unter L-Kupfer (L_SUP, L_F, L_NTC) auf der Oberseite darf deshalb
keine N-bezogene Fläche liegen (docs/sicherheit.md, "Innenlage unter Lastkupfer"): je Bahn und je Pad dieser Netze eine
Sperrfläche "N-Aussparung Netzteil" auf In1, Kupfer zuzüglich 1 mm, wie bei den Lastbahnen.

Aufruf: aus gen/gen_pcb_power.py (nach dem Anlegen der Bahnen), oder für eine fertige Platine:
    python3 gen/hv_aussparung.py leistung/aktor_leistung.kicad_pcb
Bereits vorhandene Flächen dieses Namens werden ersetzt; Bahnen und Durchkontaktierungen bleiben unberührt.
"""
import math
import sys
import pcbnew

NETZE = ("L_SUP", "L_F", "L_NTC")
RAND = 1.0            # mm über das Kupfer hinaus
NAME = "N-Aussparung Netzteil"


def _flaeche(board, pts):
    kn = pcbnew.ZONE(board)
    kn.SetIsRuleArea(True)
    kn.SetDoNotAllowCopperPour(True)
    kn.SetDoNotAllowTracks(False); kn.SetDoNotAllowVias(False)
    kn.SetDoNotAllowPads(False); kn.SetDoNotAllowFootprints(False)
    kn.SetLayer(pcbnew.In1_Cu)
    kn.SetZoneName(NAME)
    o = kn.Outline(); o.NewOutline()
    for x, y in pts:
        o.Append(pcbnew.FromMM(x), pcbnew.FromMM(y))
    board.Add(kn)


def _bahn(xa, ya, xb, yb, halb):
    """Rechteck um die Bahn, an den Enden um 'halb' verlängert (deckt die runden Enden ab)."""
    dx, dy = xb - xa, yb - ya
    l = math.hypot(dx, dy) or 1e-9
    ux, uy = dx / l, dy / l           # Richtung
    nx, ny = -uy, ux                  # quer dazu
    a = (xa - ux * halb, ya - uy * halb)
    b = (xb + ux * halb, yb + uy * halb)
    return [(a[0] + nx * halb, a[1] + ny * halb), (b[0] + nx * halb, b[1] + ny * halb),
            (b[0] - nx * halb, b[1] - ny * halb), (a[0] - nx * halb, a[1] - ny * halb)]


def anwenden(board, netze=NETZE, rand=RAND):
    for z in list(board.Zones()):
        if z.GetIsRuleArea() and z.GetZoneName() == NAME:
            board.Remove(z)
    n = 0
    for t in board.GetTracks():
        if t.GetNetname() in netze and t.GetLayer() == pcbnew.F_Cu and t.GetClass() == "PCB_TRACK":
            s, e = t.GetStart(), t.GetEnd()
            _flaeche(board, _bahn(pcbnew.ToMM(s.x), pcbnew.ToMM(s.y), pcbnew.ToMM(e.x), pcbnew.ToMM(e.y),
                                  pcbnew.ToMM(t.GetWidth()) / 2 + rand))
            n += 1
    for f in board.GetFootprints():
        for p in f.Pads():
            # nur Kupfer der Oberseite: Bohrungen dieser Netze hält die In1-Fläche ohnehin mit 3 mm Abstand frei
            if p.GetNetname() in netze and p.IsOnLayer(pcbnew.F_Cu) and p.GetAttribute() == pcbnew.PAD_ATTRIB_SMD:
                bb = p.GetBoundingBox()
                x0, y0 = pcbnew.ToMM(bb.GetX()) - rand, pcbnew.ToMM(bb.GetY()) - rand
                x1, y1 = pcbnew.ToMM(bb.GetRight()) + rand, pcbnew.ToMM(bb.GetBottom()) + rand
                _flaeche(board, [(x0, y0), (x1, y0), (x1, y1), (x0, y1)])
                n += 1
    return n


if __name__ == "__main__":
    b = pcbnew.LoadBoard(sys.argv[1])
    print("Sperrflächen:", anwenden(b))
    pcbnew.ZONE_FILLER(b).Fill(b.Zones())
    pcbnew.SaveBoard(sys.argv[1], b)
