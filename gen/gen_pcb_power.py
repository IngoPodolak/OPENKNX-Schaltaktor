"""Leistungsplatine: Platzierung, Netze, Leistungskupfer (Zonen), Schlitze, Regeln.
Ausfuehren mit /usr/bin/python3 (pcbnew)."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
import pcbnew
import design_power as dp

MM = pcbnew.FromMM
OUT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "leistung", "aktor_leistung.kicad_pcb"))
FPDIRS = ["/usr/share/kicad/footprints", os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "lib"))]

W, H = 206.0, 86.0
COLW = 29.5
X0 = 2.5
NCOL = 6
TOP_PIN_Y = 13.7     # Ausgangsklemmen (gedreht 180): Stifte bei 13.7 und 5.5
BOT_PIN_Y = 72.3     # Eingangsklemmen: Stifte bei 72.3 und 80.5
ROW_A = 18.0         # Oberkante Relaiskoerper Reihe A
ROW_B = 37.0         # Oberkante Relaiskoerper Reihe B
HALL_Y = 63.5
TW = 5.5             # Breite Lastbahn


def load_fp(fpid):
    lib, name = fpid.split(":")
    for d in FPDIRS:
        p = os.path.join(d, lib + ".pretty")
        if os.path.isdir(p) and os.path.exists(os.path.join(p, name + ".kicad_mod")):
            return pcbnew.FootprintLoad(p, name)
    raise FileNotFoundError(fpid)


board = pcbnew.BOARD()
board.SetCopperLayerCount(4)
ds = board.GetDesignSettings()
ds.SetBoardThickness(MM(1.6))
nets = {}


def net(name):
    if name not in nets:
        n = pcbnew.NETINFO_ITEM(board, name)
        board.Add(n)
        nets[name] = n
    return nets[name]


# ---------- Bauteile aus dem Schaltplan-Generator ----------
dp.cnt.clear()
sheets = dp.build()
comps = {}
order = []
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
        comps[c.ref] = (c, fp, sh.fname)
        order.append(c.ref)


def place(ref, x, y, rot=0, bottom=False):
    c, fp, _ = comps[ref]
    if bottom and fp.GetLayer() == pcbnew.F_Cu:
        fp.Flip(fp.GetPosition(), False)
    fp.SetOrientationDegrees(rot)
    fp.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))


def pin_net(ref, pin):
    return comps[ref][0].nets.get(pin)


# Kanal-Bauteile je Kanalnummer sammeln (Reihenfolge wie im Generator)
chan = {}
for ref in order:
    c, fp, sheet = comps[ref]
    if not sheet.startswith("kanal_"):
        continue
    nn = [n for n in c.nets.values() if n and n[-3:-2] == "_" and n[-2:].isdigit()]
    if not nn:
        continue  # z. B. 100n am Hall-Sensor -> unten zugeordnet
    ch = int(nn[0][-2:])
    chan.setdefault(ch, []).append(ref)
# 100n-Kondensatoren der Hall-Sensoren: folgen im Generator direkt auf den Sensor
hallcap = {}
for i, ref in enumerate(order):
    c = comps[ref][0]
    if c.lib_id == "aktor:CC6920BSO":
        ch = int(c.nets["1"][-2:])
        hallcap[ch] = order[i + 1]


def find(ch, pred):
    return [r for r in chan[ch] if pred(comps[r][0])]


# ---------- Spalten-Geometrie ----------
def col_x(j):
    return X0 + COLW * j


power_polys = []   # (netname, [(x,y)...], layer)
chan_cx = {}
slots = []


def rect(x0, y0, x1, y1):
    return [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]


for j in range(NCOL):
    xj = col_x(j)
    odd, even = 2 * j + 1, 2 * j + 2
    xo, xe = xj + 7.375, xj + 22.125
    # Klemmen
    for ch, x in ((odd, xo), (even, xe)):
        xin = find(ch, lambda c: c.lib_id == "aktor:Klemme" and "Eingang" in c.value)[0]
        xout = find(ch, lambda c: c.lib_id == "aktor:Klemme" and "Ausgang" in c.value)[0]
        place(xout, x, TOP_PIN_Y, 180)
        place(xin, x, BOT_PIN_Y, 0)
    kodd = find(odd, lambda c: c.lib_id == "aktor:HFE20_2C")[0]
    keven = find(even, lambda c: c.lib_id == "aktor:HFE20_2C")[0]
    if j % 2 == 0:
        # A: rot0 (Kontakte links) -> ungerader Kanal; B: rot180 (Kontakte rechts) -> gerader Kanal
        place(kodd, xj + 27.1, ROW_A + 2.75, 0)
        place(keven, xj + 2.4, ROW_B + 9.95, 180)
    else:
        # A: rot180 (Kontakte rechts) -> gerader Kanal; B: rot0 (Kontakte links) -> ungerader Kanal
        place(keven, xj + 2.4, ROW_A + 9.95, 180)
        place(kodd, xj + 27.1, ROW_B + 2.75, 0)

pcbnew.Refresh() if hasattr(pcbnew, "Refresh") else None


def padpos(ref, num):
    fp = comps[ref][1]
    for p in fp.Pads():
        if p.GetNumber() == num:
            v = p.GetPosition()
            return pcbnew.ToMM(v.x), pcbnew.ToMM(v.y)


# Relaiskontakte: welcher Pin ist Eingang (LS) / Ausgang (LOUT)? Kontakte sind vertauschbar -> Netze passend setzen
def set_contacts(kref, ch, in_pin, out_pin):
    c, fp, _ = comps[kref]
    c.nets[in_pin] = "LS_%02d" % ch
    c.nets[out_pin] = "LOUT_%02d" % ch
    for p in fp.Pads():
        if p.GetNumber() in (in_pin, out_pin):
            p.SetNet(net(c.nets[p.GetNumber()]))


def hall_place(href, term_x):
    """Hall-Sensor: IP-Pads (1-4) rechts in der Lastbahn, Pin 1/2 unten; Kleinspannung links."""
    ipx = term_x - TW / 2 + 1.0
    for rot in (180, 0):
        place(href, ipx - 2.475 if rot == 180 else ipx + 2.475, HALL_Y, rot)
        p1, p5, p4 = padpos(href, "1"), padpos(href, "5"), padpos(href, "4")
        if p1[0] > p5[0] and p1[1] > p4[1]:
            return
    raise RuntimeError("Hall-Lage")


def ls_zone(ch, term_x, cx, pin, ytop_corr):
    """Lastbahn Hall -> Relais-Eingangspin: Hallspalte, Verschwenkung (y 51..56.5), Korridor."""
    n = "LS_%02d" % ch
    h = TW / 2
    power_polys.append((n, rect(term_x - h, 51.0, term_x + h, HALL_Y - 0.6), "F.Cu"))
    power_polys.append((n, rect(min(term_x, cx) - h, 51.0, max(term_x, cx) + h, 56.5), "F.Cu"))
    power_polys.append((n, rect(cx - h, ytop_corr, cx + h, 56.5), "F.Cu"))
    power_polys.append((n, rect(pin[0] - 1.8, pin[1] - 1.8, pin[0] + 1.8, pin[1] + 1.8), "F.Cu"))


for j in range(NCOL):
    xj = col_x(j)
    odd, even = 2 * j + 1, 2 * j + 2
    xo, xe = xj + 7.375, xj + 22.125
    kodd = find(odd, lambda c: c.lib_id == "aktor:HFE20_2C")[0]
    keven = find(even, lambda c: c.lib_id == "aktor:HFE20_2C")[0]
    hodd = find(odd, lambda c: c.lib_id == "aktor:CC6920BSO")[0]
    heven = find(even, lambda c: c.lib_id == "aktor:CC6920BSO")[0]
    h = TW / 2
    hall_place(hodd, xo)
    hall_place(heven, xe)
    chan_cx[odd], chan_cx[even] = xo, xe
    for ch, tx in ((odd, xo), (even, xe)):
        power_polys.append(("LIN_%02d" % ch, rect(tx - h, HALL_Y + 0.6, tx + h, 83.5), "F.Cu"))
    if j % 2 == 0:
        set_contacts(kodd, odd, "3", "4")      # A rot0: Pin3 (6.8,28.25) Eingang, Pin4 (1.8,20.75) Ausgang
        set_contacts(keven, even, "4", "3")    # B rot180: Pin4 (27.7,46.95) Eingang, Pin3 (22.7,39.45) Ausgang
        p3 = padpos(kodd, "3"); p4 = padpos(kodd, "4")
        power_polys.append(("LOUT_%02d" % odd, [(p4[0] - 1.8, p4[1] + 1.8), (p4[0] - 1.8, 3.0), (xo + 2.5, 3.0),
                                                 (xo + 2.5, p4[1] + 1.8)], "F.Cu"))
        ls_zone(odd, xo, xj + 9.15, p3, p3[1] - 1.8)
        q3 = padpos(keven, "3"); q4 = padpos(keven, "4")
        n = "LS_%02d" % even
        power_polys.append((n, rect(xe - h, 51.0, xe + h, HALL_Y - 0.6), "F.Cu"))
        power_polys.append((n, [(xe - h, 51.0), (xe - h, 49.0), (q4[0] - 1.8, q4[1] - 1.8), (q4[0] + 1.8, q4[1] - 1.8),
                                (q4[0] + 1.8, 52.5), (xe + h, 56.5), (xe - h, 56.5)], "F.Cu"))
        ox = xj + 20.3
        power_polys.append(("LOUT_%02d" % even, [(q3[0] + 1.8, q3[1] + 1.8), (ox - h, q3[1] + 1.8), (ox - h, 3.0),
                                                  (xe + 2.5, 3.0), (ox + h, 17.0), (ox + h, q3[1] - 1.8),
                                                  (q3[0] + 1.8, q3[1] - 1.8)], "F.Cu"))
    else:
        set_contacts(keven, even, "4", "3")    # A rot180: Pin3 (22.7,20.45) Ausgang, Pin4 (27.7,27.95) Eingang
        set_contacts(kodd, odd, "3", "4")      # B rot0: Pin3 (6.8,47.25) Eingang, Pin4 (1.8,39.75) Ausgang
        q3 = padpos(keven, "3"); q4 = padpos(keven, "4")
        power_polys.append(("LOUT_%02d" % even, [(q3[0] - 1.8, q3[1] + 1.8), (q3[0] - 1.8, 3.0), (xe + 2.5, 3.0),
                                                  (xe + 2.5, q3[1] + 1.8)], "F.Cu"))
        jy = 33.0
        cx = xj + 19.25
        ls_zone(even, xe, cx, q4, jy - 2.2)
        power_polys.append(("LS_%02d" % even, rect(cx - h, jy - 2.2, q4[0] + 1.8, jy + 2.2), "F.Cu"))
        power_polys.append(("LS_%02d" % even, rect(q4[0] - 1.8, q4[1] - 1.8, q4[0] + 1.8, jy + 2.2), "F.Cu"))
        p3 = padpos(kodd, "3"); p4 = padpos(kodd, "4")
        ls_zone(odd, xo, xj + 8.5, p3, p3[1] - 1.8)
        ox = xj + 9.75
        power_polys.append(("LOUT_%02d" % odd, [(p4[0] - 1.8, p4[1] + 1.8), (p4[0] - 1.8, p4[1] - 4.5),
                                                 (ox - h, p4[1] - 4.5), (ox - h, 3.0), (xo + 2.5, 3.0),
                                                 (ox + h, 17.0), (ox + h, p4[1] - 4.5 + TW),
                                                 (p4[0] + 1.8, p4[1] - 4.5 + TW), (p4[0] + 1.8, p4[1] + 1.8)], "F.Cu"))
    # Fraesschlitze an K|K-Grenzen: kurz, zwischen den diagonal versetzten Kontaktpins
    if j < NCOL - 1:
        xb = col_x(j + 1)
        if j % 2 == 0:   # Reihe B: links Pin4 bei y 46.95, rechts Pin4 bei y 39.75
            slots.append((xb, ROW_B + 4.85, xb, ROW_B + 7.85))
        else:            # Reihe A: links Pin4 bei y 27.95, rechts Pin4 bei y 20.75
            slots.append((xb, ROW_A + 4.85, xb, ROW_A + 7.85))

# ---------- Rechte Spalte: Versorgung ----------
xr = col_x(NCOL)          # 178
sup = [r for r in order if comps[r][2] == "netzteil.kicad_sch"]
ctl = [r for r in order if comps[r][2] == "controller.kicad_sch"]
adc = [r for r in order if comps[r][2] == "adc.kicad_sch"]
def sref(lst, pred):
    return [r for r in lst if pred(comps[r][0])]
xl = sref(sup, lambda c: c.value == "L ein/weiter")[0]
xn = sref(sup, lambda c: c.value == "N ein/weiter")[0]
place(xl, xr + 2.8, BOT_PIN_Y, 0)          # L-Pole bei 182.3 / 187.3
place(xn, xr + 16.0, BOT_PIN_Y, 0)         # N-Pole bei 195.5 / 200.5
ps = sref(sup, lambda c: c.lib_id.startswith("Converter_ACDC"))[0]
place(ps, 189.8, 58.6, 90)          # Netz-Pins (189.8 L, 195.8 N) unten, Ausgang (183.8 GND, 201.8 +12V) oben
fuse = sref(sup, lambda c: c.lib_id == "Device:Fuse")[0]
rv = sref(sup, lambda c: c.lib_id == "Device:Varistor")[0]
ntc = sref(sup, lambda c: c.lib_id == "Device:Thermistor_NTC" and "Einschalt" in c.value)[0]
place(fuse, 182.2, 66.6, 0)
place(ntc, 187.6, 65.4, 0)
place(rv, 196.8, 64.5, 0)
hv_tracks = [
    ("L_SUP", [(182.3, 72.3), (179.45, 66.6)], 1.5),
    ("L_F", [(184.95, 66.6), (187.6, 65.4)], 1.2),
    ("L_NTC", [(192.6, 66.7), (189.8, 58.6)], 1.2),
    ("L_NTC", [(192.6, 66.7), (196.8, 64.5)], 1.0),
    ("N", [(200.5, 72.3), (201.8, 65.8), (201.8, 60.5), (195.8, 58.6)], 1.5),
]
# Durchschleifbruecken zwischen den beiden Polen (16 A), oben und unten
for nm, xa, xb_ in (("L_SUP", 182.3, 187.3), ("N", 195.5, 200.5)):
    for yy in (BOT_PIN_Y, BOT_PIN_Y + 8.2):
        for lay in ("F.Cu", "B.Cu"):
            pretracks_pre = None
bridges = [(nm, [(xa, yy), (xb_, yy)], 3.0, lay) for nm, xa, xb_ in (("L_SUP", 182.3, 187.3), ("N", 195.5, 200.5))
           for yy in (BOT_PIN_Y, BOT_PIN_Y + 8.2) for lay in ("F.Cu", "B.Cu")]
# ---------- Bloecke auf der Unterseite (Bereiche unter den Relaiskoerpern) ----------
def region(j, row):
    xj = col_x(j)
    if row == "A":
        return (xj + 12.6, 18.4, xj + 25.9, 30.4) if j % 2 == 0 else (xj + 3.7, 18.4, xj + 17.9, 30.4)
    return (xj + 4.0, 37.4, xj + 17.9, 49.8) if j % 2 == 0 else (xj + 11.6, 37.4, xj + 26.0, 49.8)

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

def pack(refs, reg, gap=0.25, label=""):
    x0, y0, x1, y1 = reg
    cx, cy, rowh = x0, y0, 0
    over = []
    for ref in refs:
        c, fp, _ = comps[ref]
        rot = 0
        place(ref, 0, 0, rot, bottom=True)
        bx0, by0, bx1, by1 = bbox_mm(ref)
        w, h = bx1 - bx0, by1 - by0
        if cx + w > x1 + 0.01:
            cx = x0
            cy += rowh + gap
            rowh = 0
        if cy + h > y1 + 0.01:
            over.append(ref)
            continue
        place(ref, cx - bx0, cy - by0, rot, bottom=True)
        cx += w + gap
        rowh = max(rowh, h)
    if over:
        print("Bereich voll:", label, len(over), "Teile uebrig")
    return over

def take(lst, pred, n=1):
    out = []
    for r in list(lst):
        if len(out) < n and pred(comps[r][0]):
            out.append(r)
            lst.remove(r)
    return out

rest_ctl = list(ctl)
rest_adc = list(adc)
rest_sup = [r for r in sup if r not in (xl, xn, ps, fuse, rv, ntc)]
# ADCs
for k, j in enumerate((0, 2, 4)):
    u = take(rest_adc, lambda c: c.lib_id == "aktor:ADS131M08_TQFP")
    caps = take(rest_adc, lambda c: c.lib_id == "Device:C", 6)
    pack(u + caps, region(j, "A"), label="ADC%d" % k)
# Relaistreiber
srs = [r for r in rest_ctl if comps[r][0].lib_id == "74xx:74HC595"]
ulns = [r for r in rest_ctl if comps[r][0].lib_id == "Transistor_Array:ULN2803A"]
def cap_after(ref):
    i = order.index(ref)
    return order[i + 1]
for r in srs + ulns:
    rest_ctl.remove(r)
for r in srs:
    rest_ctl.remove(cap_after(r))
for k, j in enumerate((0, 2, 4)):
    pack([ulns[k]], region(j, "B"), label="ULN%d" % k)
rp = take(rest_ctl, lambda c: c.lib_id == "MCU_RaspberryPi:RP2040")
fl = take(rest_ctl, lambda c: c.lib_id == "Memory_Flash:W25Q128JVS")
flc = [cap_after(fl[0])]
rest_ctl.remove(flc[0])
roe = take(rest_ctl, lambda c: c.lib_id == "Device:R" and c.nets.get("1") == "SR_OE")
pack(fl + flc + [srs[0], cap_after(srs[0])] + roe, region(1, "A"), label="Flash+595_0")
jsw = take(rest_ctl, lambda c: c.lib_id == "Connector_Generic:Conn_01x04")
jfr = take(rest_ctl, lambda c: c.lib_id == "Connector_Generic:Conn_02x04_Odd_Even")
over_rp = pack(rp + rest_ctl, region(1, "B"), label="RP2040")
tmp = take(rest_sup, lambda c: c.lib_id == "Device:Thermistor_NTC")
tmp += take(rest_sup, lambda c: c.value == "10k 1%")
tmp += take(rest_sup, lambda c: c.lib_id == "Device:C" and c.nets.get("1") == "NTC_M")
pack([srs[1], cap_after(srs[1])] + tmp, region(3, "A"), label="595_1")
left = pack([srs[2], cap_after(srs[2])] + jsw + over_rp, region(3, "B"), label="595_2+SWD+RP-Rest")
reg = take(rest_sup, lambda c: c.lib_id.startswith("Regulator_Switching"))
regp = [r for r in rest_sup if comps[r][0].lib_id in ("Device:C", "Device:L", "Device:FerriteBead_Small") and
        comps[r][0].lib_id != "Device:C_Polarized"]
for r in regp:
    rest_sup.remove(r)
pack(reg + regp, region(5, "A"), label="Regler")
rest5b = rest_sup
pack(rest5b + left, region(5, "B"), label="Elko+NetTie+Rest")
# Steckverbinder zur Frontplatine (oben, einreihig)
place(jfr[0], 185.5, 19.2, 90)

# ---------- Kanal-Messteile (Unterseite, Band unter den Hall-Sensoren) ----------
pretracks = []   # (net, [(x,y)...], width, layer)
vias = []        # (net, x, y, drill, size)
for ch, cx in sorted(chan_cx.items()):
    rs = chan[ch]
    chain = [r for r in rs if comps[r][0].value.startswith("560k")]
    chain.sort(key=lambda r: ["LIN", "UA_", "UB_", "UC_"].index(comps[r][0].nets["1"][:3]))
    for i, r in enumerate(chain):
        if i < 3:
            place(r, cx, 66.4 - 4.7 * i, 90, bottom=True)
        else:
            place(r, cx - 1.5, 53.3, 180, bottom=True)
    lv = [r for r in rs if comps[r][0].lib_id in ("Device:R", "Device:C") and r not in chain]
    lv.append(hallcap[ch])
    for i, r in enumerate(lv):
        col, row = i % 2, i // 2
        place(r, cx - 4.6 - 2.0 * col, 52.6 + 3.0 * row, 90, bottom=True)
    for a_, b_ in zip(chain, chain[1:]):
        pa = padpos(a_, "2"); pb = padpos(b_, "1")
        pretracks.append((comps[a_][0].nets["2"], [pa, pb], 0.5, "B.Cu"))
    p1 = padpos(chain[0], "1")
    vias.append(("LIN_%02d" % ch, cx, 69.8, 0.4, 0.8))
    pretracks.append(("LIN_%02d" % ch, [p1, (cx, 69.8)], 0.5, "B.Cu"))
    # Hall-Kleinspannungspins: zwei Gassen links der Pads, Vias ober-/unterhalb
    hall = [r for r in rs if comps[r][0].lib_id == "aktor:CC6920BSO"][0]
    left = cx - TW / 2
    lanes = {"5": (left - 5.25, HALL_Y - 3.6), "6": (left - 5.95, HALL_Y - 4.8),
             "8": (left - 5.25, HALL_Y + 3.6), "7": (left - 5.95, HALL_Y + 4.8)}
    for pin, (lx, vy) in lanes.items():
        px, py = padpos(hall, pin)
        nm = comps[hall][0].nets[pin]
        vias.append((nm, lx, vy, 0.3, 0.55))
        pretracks.append((nm, [(px, py), (lx, py), (lx, vy)], 0.25, "F.Cu"))

# ---------- Zonen anlegen ----------
for name, pts, layer in power_polys:
    z = pcbnew.ZONE(board)
    z.SetLayer(getattr(pcbnew, layer.replace(".", "_")))
    z.SetNet(net(name))
    ol = z.Outline()
    ol.NewOutline()
    for x, y in pts:
        ol.Append(MM(x), MM(y))
    z.SetLocalClearance(MM(0.3))
    z.SetMinThickness(MM(0.5))
    z.SetPadConnection(pcbnew.ZONE_CONNECTION_FULL)
    z.SetAssignedPriority(10)
    board.Add(z)

for nm, pts, w in hv_tracks:
    pretracks.append((nm, pts, w, "F.Cu"))
pretracks.extend(bridges)
for nm, pts, w, layer in pretracks:
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        t = pcbnew.PCB_TRACK(board)
        t.SetStart(pcbnew.VECTOR2I(MM(x0), MM(y0)))
        t.SetEnd(pcbnew.VECTOR2I(MM(x1), MM(y1)))
        t.SetWidth(MM(w))
        t.SetLayer(getattr(pcbnew, layer.replace(".", "_")))
        t.SetNet(net(nm))
        t.SetLocked(True)
        board.Add(t)
for nm, x, y, drill, size in vias:
    v = pcbnew.PCB_VIA(board)
    v.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))
    v.SetDrill(MM(drill))
    v.SetWidth(MM(size))
    v.SetNet(net(nm))
    v.SetLocked(True)
    board.Add(v)

for name, pts, layer in power_polys:
    if layer != "F.Cu":
        continue
    xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
    ka = pcbnew.ZONE(board)
    ka.SetIsRuleArea(True)
    ka.SetDoNotAllowTracks(True)
    ka.SetDoNotAllowVias(True)
    ka.SetDoNotAllowCopperPour(False)
    ka.SetDoNotAllowPads(False)
    ka.SetDoNotAllowFootprints(False)
    ka.SetLayer(pcbnew.F_Cu)
    ka.SetZoneName("HV-Sperre")
    o = ka.Outline(); o.NewOutline()
    e = 3.3
    for x, y in [(min(xs) - e, min(ys) - e), (max(xs) + e, min(ys) - e), (max(xs) + e, max(ys) + e), (min(xs) - e, max(ys) + e)]:
        o.Append(MM(x), MM(y))
    board.Add(ka)

# ---------- Umriss und Schlitze ----------
def edge(x0, y0, x1, y1, w=0.1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetStart(pcbnew.VECTOR2I(MM(x0), MM(y0)))
    s.SetEnd(pcbnew.VECTOR2I(MM(x1), MM(y1)))
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(MM(w))
    board.Add(s)

for a, b in [((0, 0), (W, 0)), ((W, 0), (W, H)), ((W, H), (0, H)), ((0, H), (0, 0))]:
    edge(a[0], a[1], b[0], b[1])
for (x0, y0, x1, y1) in slots:   # 1,2 mm breite Schlitze als Langloch-Kontur
    r = 0.6
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_RECT)
    s.SetStart(pcbnew.VECTOR2I(MM(x0 - r), MM(y0)))
    s.SetEnd(pcbnew.VECTOR2I(MM(x1 + r), MM(y1)))
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(MM(0.1))
    board.Add(s)

# ---------- 4 Lagen: In1 = GND_M-Flaeche (Netzpotential-Bezug), In2 + B = Signale ----------
gz = pcbnew.ZONE(board)
gz.SetLayer(pcbnew.In1_Cu)
gz.SetNet(board.FindNet("GND_M"))
gz.SetZoneName("GND_M_In1")
o = gz.Outline(); o.NewOutline()
for x, y in [(0.3, 0.3), (W - 0.3, 0.3), (W - 0.3, H - 0.3), (0.3, H - 0.3)]:
    o.Append(MM(x), MM(y))
gz.SetLocalClearance(MM(0.3))
gz.SetMinThickness(MM(0.25))
gz.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
gz.SetThermalReliefGap(MM(0.3))
gz.SetThermalReliefSpokeWidth(MM(0.4))
gz.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_ALWAYS)
board.Add(gz)

pcbnew.SaveBoard(OUT, board)
import json
json.dump({"chan": chan, "hallcap": hallcap}, open(OUT + ".map.json", "w"))
print("gespeichert", OUT, len(comps), "Bauteile")
