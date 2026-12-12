"""Frontplatine: Platzierung (Koordinaten wie Leistungsplatine), Trennstelle, Regeln."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
import pcbnew
import design_front as df
MM = pcbnew.FromMM
FPDIRS = ["/usr/share/kicad/footprints", os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "lib"))]


def load_fp(fpid):
    lib, name = fpid.split(":")
    for d in FPDIRS:
        p = os.path.join(d, lib + ".pretty")
        if os.path.exists(os.path.join(p, name + ".kicad_mod")):
            return pcbnew.FootprintLoad(p, name)
    raise FileNotFoundError(fpid)


def col_x(j):          # gleiche Spaltengeometrie wie Leistungsplatine
    return 2.5 + 29.5 * j

OUT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "front", "aktor_front.kicad_pcb"))
W, Y0, Y1 = 206.0, 15.0, 65.0
board = pcbnew.BOARD()
board.SetCopperLayerCount(2)
nets = {}


def net(name):
    if name not in nets:
        n = pcbnew.NETINFO_ITEM(board, name)
        board.Add(n)
        nets[name] = n
    return nets[name]


sheets, outs = df.build()
comps, order = {}, []
for sh in sheets:
    for c in sh.comps:
        if c == "BR" or c.ref.startswith("#"):
            continue
        fpid = c.fp
        if fpid.endswith("USB_C_Receptacle_HRO_TYPE-C-31-M-12"):
            fpid = "Connector_USB:USB_C_Receptacle_Palconn_UTC16-G"
        if fpid.endswith("PinHeader_1x04_P1.27mm_Vertical"):
            fpid = "Connector_PinHeader_1.27mm:PinHeader_1x04_P1.27mm_Vertical_SMD_Pin1Left"
        fp = load_fp(fpid)
        fp.SetReference(c.ref)
        fp.SetValue(c.value)
        for p in fp.Pads():
            n = c.nets.get(p.GetNumber())
            if n:
                p.SetNet(net(n))
        board.Add(fp)
        comps[c.ref] = (c, fp)
        order.append(c.ref)


def place(ref, x, y, rot=0, bottom=False):
    fp = comps[ref][1]
    if bottom and fp.GetLayer() == pcbnew.F_Cu:
        fp.Flip(fp.GetPosition(), True)
    fp.SetOrientationDegrees(rot)
    fp.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))


def padpos(ref, num):
    for p in comps[ref][1].Pads():
        if p.GetNumber() == num:
            v = p.GetPosition()
            return pcbnew.ToMM(v.x), pcbnew.ToMM(v.y)


def by(pred):
    return [r for r in order if pred(comps[r][0])]


def bbox(ref):
    fp = comps[ref][1]
    xs, ys = [], []
    for pd in fp.Pads():
        bb = pd.GetBoundingBox()
        xs += [pcbnew.ToMM(bb.GetX()), pcbnew.ToMM(bb.GetRight())]
        ys += [pcbnew.ToMM(bb.GetY()), pcbnew.ToMM(bb.GetBottom())]
    cy = fp.GetCourtyard(pcbnew.B_CrtYd if fp.IsFlipped() else pcbnew.F_CrtYd)
    if cy.OutlineCount():
        bb = cy.BBox()
        xs += [pcbnew.ToMM(bb.GetX()), pcbnew.ToMM(bb.GetRight())]
        ys += [pcbnew.ToMM(bb.GetY()), pcbnew.ToMM(bb.GetBottom())]
    return min(xs), min(ys), max(xs), max(ys)



# Kanalspalten wie Klemmen der Leistungsplatine
chx = {}
for j in range(6):
    chx[2 * j + 1] = col_x(j) + 7.375
    chx[2 * j + 2] = col_x(j) + 22.125

used = set()
for ch in range(1, 13):
    g = by(lambda c: c.value == "gruen K%d" % ch)[0]
    r = by(lambda c: c.value == "rot K%d" % ch)[0]
    sw = by(lambda c: c.value == "Taster K%d" % ch)[0]
    place(g, chx[ch], 30.0, 270)
    place(r, chx[ch], 33.5, 270)
    place(sw, chx[ch], 40.5, 0)
    used |= {g, r, sw}
    # Vorwiderstaende und Pull-up unten direkt dahinter
    rg = by(lambda c: c.lib_id == "Device:R" and "LGA_%02d" % ch in c.nets.values())[0]
    rr = by(lambda c: c.lib_id == "Device:R" and "LRA_%02d" % ch in c.nets.values())[0]
    rp = by(lambda c: c.lib_id == "Device:R" and "BTN_%02d" % ch in c.nets.values())[0]
    place(rg, chx[ch] - 2.2, 30.0, 90, bottom=True)
    place(rr, chx[ch] - 2.2, 33.5, 90, bottom=True)
    place(rp, chx[ch] + 2.6, 43.8, 90, bottom=True)
    used |= {rg, rr, rp}

# untere Leiste links (OpenKNX-Regel: KNX + USB-C auf der Seite der Einspeisung = unten); NETZ/HAND oben
knx = by(lambda c: c.lib_id == "aktor:KNX_Klemme")[0]
place(knx, 5.0, 59.0, 0)
prog = by(lambda c: c.value == "PROG")[0]
place(prog, 15.0, 60.5, 0)
progled = by(lambda c: c.value == "rot PROG")[0]
place(progled, 15.0, 56.5, 0)
boot = by(lambda c: c.value == "BOOT")[0]
place(boot, 25.0, 60.5, 0)
usb = by(lambda c: c.lib_id.startswith("Connector:USB_C"))[0]
place(usb, 37.0, 59.5, 180)
netz = by(lambda c: c.value == "gruen NETZ")[0]
hand = by(lambda c: c.value == "gelb HAND")[0]
place(netz, 50.0, 20.0, 0)
place(hand, 56.0, 20.0, 0)
used |= {knx, prog, progled, boot, usb, netz, hand}

# Trennstelle rechts: Isolator ueber dem Schlitz, Netzseite rechts davon
iso = by(lambda c: c.value == "ISO7741DWR")[0]
place(iso, 180.0, 55.0, 0)
jm = by(lambda c: c.value.startswith("zur Leistungsplatine"))[0]
ok = False
for rot in (90, 270, 0, 180):
    place(jm, 0, 0, rot, bottom=True)
    q1, q8 = padpos(jm, "1"), padpos(jm, "8")
    if abs((q8[0] - q1[0]) - 17.78) < 0.05 and abs(q8[1] - q1[1]) < 0.05:
        place(jm, 185.5 - q1[0], 19.2 - q1[1], rot, bottom=True)
        ok = True
        break
assert ok
print("Stecker Pin1/Pin8:", padpos(jm, "1"), padpos(jm, "8"))
mcaps = by(lambda c: c.lib_id == "Device:C" and "+3V3_M" in c.nets.values())
for i, r in enumerate(mcaps):
    place(r, 188.5 + 2.2 * i, 55.0, 90, bottom=True)
kcaps = by(lambda c: c.lib_id == "Device:C" and c.nets.get("1") == "+3V3_K" and c.nets.get("2") == "GND_K"
           and order.index(c.ref) > order.index(iso) and order.index(c.ref) < order.index(iso) + 3)
for i, r in enumerate(kcaps):
    place(r, 171.0 - 2.2 * i, 55.0, 90, bottom=True)
used |= {iso, jm} | set(mcaps) | set(kcaps)

# Rest SELV auf der Unterseite packen
BIG = set()
def pack(refs, reg, gap=1.0):
    x0, y0, x1, y1 = reg
    cx, cy, rowh = x0, y0, 0
    over = []
    for ref in refs:
        place(ref, 0, 0, 0, bottom=True)
        bx0, by0, bx1, by1 = bbox(ref)
        m = (4.5 if comps[ref][0].lib_id.startswith('MCU') else 3.0) if ref in BIG else 0.0
        bx0 -= m; by0 -= m; bx1 += m; by1 += m
        w, h = bx1 - bx0, by1 - by0
        if cx + w > x1:
            cx, cy, rowh = x0, cy + rowh + gap, 0
        if cy + h > y1:
            over.append(ref)
            continue
        place(ref, cx - bx0, cy - by0, 0, bottom=True)
        cx += w + gap
        rowh = max(rowh, h)
    return over

rest = [r for r in order if r not in used]
nano = by(lambda c: c.lib_id == "aktor:NanoBCU")[0]
rest.remove(nano)
place(nano, 0, 0, 0, bottom=True)
_b = bbox(nano)
place(nano, 71.5 - _b[0], 45.5 - _b[1], 0, bottom=True)
print("NanoBCU Box:", [round(v, 1) for v in bbox(nano)])
def netset(r):
    return set(comps[r][0].nets.values())
lid = lambda r: comps[r][0].lib_id
u2 = [r for r in rest if lid(r).startswith("MCU")][0]
rest.remove(u2)
place(u2, 11.5, 22.0, 180, bottom=True)
srs = [r for r in rest if lid(r) in ("74xx:74HC595", "74xx:74HC165")]
for r in srs:
    rest.remove(r)
# Abblockkondensatoren der Schieberegister bleiben bei den Schieberegistern
srcaps = [r for r in rest if lid(r) == "Device:C" and netset(r) == {"+3V3_K", "GND_K"}
          and order.index(r) > min(order.index(s) for s in srs) - 1]
usb_n = {"VBUS_USB", "3V3_USB", "CC1", "CC2", "USB_D+", "USB_D-"}
usb = [r for r in rest if netset(r) & usb_n]
k_dec = [r for r in rest if lid(r) == "Device:C" and r not in srcaps and netset(r) & {"K_DVDD", "+3V3_K"}]
for grp in (srcaps, usb, k_dec):
    for r in grp:
        if r in rest:
            rest.remove(r)
# Abblock-Cs links und unter dem RP2040 (kurze Wege)
ring = [(4.0, 16.8 + 1.9 * i, 0) for i in range(6)] + [(19.6, 16.8 + 1.9 * i, 0) for i in range(6)]
print('Abblock-Cs:', k_dec, 'SR-Cs:', srcaps)
for r, (x, y, rot) in zip(k_dec, ring):
    place(r, x, y, rot, bottom=True)
over = k_dec[len(ring):]
over = pack([r for r in rest if lid(r) == "Memory_Flash:W25Q128JVS"] + [r for r in rest if lid(r) != "Memory_Flash:W25Q128JVS"] + over,
            (23.0, 15.8, 70.0, 28.3), gap=0.8)
over = pack(usb + over, (28.0, 46.0, 52.0, 54.6), gap=0.8)
over = pack(srs + srcaps + over, (111.0, 46.0, 166.0, 64.0))
if over:
    over = pack(over, (72.0, 16.0, 168.0, 27.0))
print("nicht platziert:", over)


# Umriss + Schlitz unter dem Isolator
def seg(x0, y0, x1, y1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetStart(pcbnew.VECTOR2I(MM(x0), MM(y0)))
    s.SetEnd(pcbnew.VECTOR2I(MM(x1), MM(y1)))
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(MM(0.1))
    board.Add(s)
for a, b in [((0, Y0), (W, Y0)), ((W, Y0), (W, Y1)), ((W, Y1), (0, Y1)), ((0, Y1), (0, Y0))]:
    seg(a[0], a[1], b[0], b[1])
s = pcbnew.PCB_SHAPE(board)
s.SetShape(pcbnew.SHAPE_T_RECT)
s.SetStart(pcbnew.VECTOR2I(MM(179.5), MM(49.0)))
s.SetEnd(pcbnew.VECTOR2I(MM(180.5), MM(61.0)))
s.SetLayer(pcbnew.Edge_Cuts)
s.SetWidth(MM(0.1))
board.Add(s)

pcbnew.SaveBoard(OUT, board)
print("gespeichert", OUT, len(comps))
