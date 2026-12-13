"""Controllerfront 12 TE (Koordinaten wie Grundplatine). Ausfuehren mit /usr/bin/python3 (pcbnew).
Oben: RGB-Lichtpunkt + Taster je Kanal ueber der Eingangsklemme, links Servicefeld, rechts NETZ/HAND.
Unten: X1-Buchse genau ueber der X1-Stiftleiste der Basis, NanoBCU, RP2040, Logik."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
import pcbnew
import design_front as df

MM = pcbnew.FromMM
FPDIRS = ["/usr/share/kicad/footprints", os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "lib"))]
OUT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "front", "aktor_front.kicad_pcb"))
W, Y0, Y1 = 206.0, 20.5, 65.5        # Buckel 45 mm
X1_PIN1 = (2.5, 40.0)                # wie Grundplatine
LED_Y, BTN_Y = 29.5, 38.5


def T(ch):
    return 26.5 + 13.0 * (ch - 1)


def load_fp(fpid):
    lib, name = fpid.split(":")
    for d in FPDIRS:
        p = os.path.join(d, lib + ".pretty")
        if os.path.exists(os.path.join(p, name + ".kicad_mod")):
            return pcbnew.FootprintLoad(p, name)
    raise FileNotFoundError(fpid)


board = pcbnew.BOARD()
board.SetCopperLayerCount(2)
nets = {}


def net(name):
    if name not in nets:
        n = pcbnew.NETINFO_ITEM(board, name)
        board.Add(n)
        nets[name] = n
    return nets[name]


sheets, _ = df.build()
comps, order = {}, []
for sh in sheets:
    for c in sh.comps:
        if c == "BR" or c.ref.startswith("#"):
            continue
        fp = load_fp(c.fp)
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


used = set()
# ---------- Kanaele ----------
for ch in range(1, 13):
    led = by(lambda c: c.value == "RGB K%d" % ch)[0]
    sw = by(lambda c: c.value == "Taster K%d" % ch)[0]
    place(led, T(ch), LED_Y, 0)
    place(sw, T(ch), BTN_Y, 0)
    i = order.index(led)
    cap = order[i + 1]
    place(cap, T(ch), LED_Y + 3.0, 0, bottom=True)
    pu = [r for r in by(lambda c: c.lib_id == "Device:R" and ("BTN_%02d" % ch) in c.nets.values())][0]
    place(pu, T(ch) + 3.6, BTN_Y, 90, bottom=True)
    used |= {led, sw, cap, pu}
# ---------- Geraetespalte rechts ----------
for nm, x in (("NETZ", 190.0), ("HAND", 199.0)):
    led = by(lambda c, nm=nm: c.value == "RGB " + nm)[0]
    place(led, x, LED_Y, 0)
    cap = order[order.index(led) + 1]
    place(cap, x, LED_Y + 3.0, 0, bottom=True)
    used |= {led, cap}
sw = by(lambda c: c.value == "Taster HAND")[0]
place(sw, 199.0, BTN_Y, 0)
pu = by(lambda c: c.lib_id == "Device:R" and "BTN_HAND" in c.nets.values())[0]
place(pu, 202.6, BTN_Y, 90, bottom=True)
used |= {sw, pu}
# ---------- Servicefeld links ----------
progled = by(lambda c: c.value == "rot PROG")[0]
place(progled, 8.0, 24.5, 0)
for v, x, y in (("PROG", 8.0, 29.5), ("BOOT", 9.4, 46.0), ("RESET", 9.4, 52.0)):
    r = by(lambda c, v=v: c.value == v)[0]
    place(r, x, y, 90)
    used.add(r)
usb = by(lambda c: c.lib_id.startswith("Connector:USB_C"))[0]
place(usb, 8.0, 59.6, 0)      # Shou Han TYPE-C 16P LTH8.8, stehend; USB-Netze und R2 (CC2, 8,9/64,2) sind von Hand verlegt, siehe docs/generator.md
used |= {progled, usb}
# USB-Beschaltung oben direkt neben der Buchse
usbn = {"CC1", "CC2", "USB_D+", "USB_D-", "VBUS_USB"}
up = [r for r in order if r not in used and set(comps[r][0].nets.values()) & usbn and comps[r][0].lib_id in ("Device:R", "Device:D_Schottky")]
for i, r in enumerate([r for r in up if comps[r][0].lib_id == "Device:R"]):
    place(r, 14.6 + 2.3 * i, 57.0, 90)
    used.add(r)
for r in [r for r in up if comps[r][0].lib_id == "Device:D_Schottky"]:
    place(r, 17.5, 62.3, 0)
    used.add(r)
# X1-Buchse auf der Unterseite, Pins deckungsgleich mit der Stiftleiste der Basis
x1 = by(lambda c: c.value == "X1 zur Basis")[0]
for rot in (0, 90, 180, 270):
    place(x1, X1_PIN1[0], X1_PIN1[1], rot, bottom=True)
    a, b2, c3 = padpos(x1, "1"), padpos(x1, "2"), padpos(x1, "3")
    if abs(a[0] - X1_PIN1[0]) < 0.01 and abs(b2[0] - (X1_PIN1[0] + 2.54)) < 0.01 and abs(c3[1] - (X1_PIN1[1] + 2.54)) < 0.01:
        break
else:
    # Pin 1 passend verschieben
    pass
p1, p2, p3 = padpos(x1, "1"), padpos(x1, "2"), padpos(x1, "3")
print("X1 Front: Pin1", p1, "Pin2", p2, "Pin3", p3)
used.add(x1)


# ---------- Unterseite packen ----------
def bbox_mm(ref):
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


BIG = {}


def pack(refs, reg, gap=0.6):
    x0, y0, x1_, y1 = reg
    cx, cy, rowh = x0, y0, 0
    over = []
    for ref in refs:
        place(ref, 0, 0, 0, bottom=True)
        bx0, by0, bx1, by1 = bbox_mm(ref)
        m = BIG.get(ref, 0.0)
        bx0 -= m; by0 -= m; bx1 += m; by1 += m
        w, h = bx1 - bx0, by1 - by0
        if cx + w > x1_:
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
b = bbox_mm(nano)
place(nano, 14.0 - b[0], 44.5 - b[1], 0, bottom=True)
print("NanoBCU:", [round(v, 1) for v in bbox_mm(nano)])
u2 = by(lambda c: c.lib_id.startswith("MCU"))[0]
rest.remove(u2)
nb = bbox_mm(nano)
place(u2, nb[2] + 9.5, 54.0, int(os.environ.get("U2ROT", "90")), bottom=True)
core = [r for r in rest if comps[r][0].lib_id in ("Memory_Flash:W25Q128JVS", "Device:Crystal_GND24")]
for r in core:
    BIG[r] = 1.0
srs = [r for r in rest if comps[r][0].lib_id in ("74xx:74HC165", "74xGxx:74AHCT1G125")]
for r in core + srs:
    rest.remove(r)
over = pack(core + rest, (nb[2] + 17.0, 44.0, 120.0, 64.8))
over = pack(srs + over, (122.0, 44.0, 180.0, 64.8))
if over:
    over = pack(over, (14.0, 22.0, 180.0, 26.5))
print("nicht platziert:", over)


# ---------- Umriss ----------
def seg(x0, y0, x1_, y1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetStart(pcbnew.VECTOR2I(MM(x0), MM(y0)))
    s.SetEnd(pcbnew.VECTOR2I(MM(x1_), MM(y1)))
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(MM(0.1))
    board.Add(s)


for a, b_ in [((0, Y0), (W, Y0)), ((W, Y0), (W, Y1)), ((W, Y1), (0, Y1)), ((0, Y1), (0, Y0))]:
    seg(a[0], a[1], b_[0], b_[1])

pcbnew.SaveBoard(OUT, board)
print("gespeichert", OUT, len(comps))
