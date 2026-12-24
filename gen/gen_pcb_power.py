"""Grundplatine (Basis) 12-fach Schaltaktor, 12 TE, Designrichtlinie 4. Fassung.
Relais Hongfa HF163F-L16 (24 x 10) in 6 Spalten zu 26 mm, Kanalraster 13 mm.
Links SELV-Insel (KNX-Klemme unten, X1 im Buckel, ISO7762), rechts Netzteil und L L / N N.
Ausfuehren mit /usr/bin/python3 (pcbnew)."""
import sys, os, json
sys.path.insert(0, os.path.dirname(__file__))
import pcbnew
import design_power as dp

MM = pcbnew.FromMM
OUT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "leistung", "aktor_leistung.kicad_pcb"))
FPDIRS = ["/usr/share/kicad/footprints", os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "lib"))]

W, H = 206.0, 86.0
X0 = 20.0            # linke Kante Relaisspalte 0 (davor SELV-Insel bis x = 10 + 8 mm Abstand)
COLW = 26.0
NCOL = 6
ISL_E = 10.0         # rechte Kante SELV-Insel
TOP_PIN_Y = 13.7     # Ausgangsklemmen (gedreht 180): Stifte bei 13.7 und 5.5
BOT_PIN_Y = 72.3     # Eingangsklemmen: Stifte bei 72.3 und 80.5
ROW_A, ROW_B = 17.3, 33.3   # Oberkante Relaiskoerper
HALL_Y = 58.0
TW = float(os.environ.get("TW", 4.0))  # Lastbahn (2 oz Aussenlagen)
NW = float(os.environ.get("NW", 3.5))  # Lastbahn in Engstellen


def load_fp(fpid):
    lib, name = fpid.split(":")
    for d in FPDIRS:
        p = os.path.join(d, lib + ".pretty")
        if os.path.isdir(p) and os.path.exists(os.path.join(p, name + ".kicad_mod")):
            return pcbnew.FootprintLoad(p, name)
    raise FileNotFoundError(fpid)


board = pcbnew.BOARD()
board.SetCopperLayerCount(4)
board.GetDesignSettings().SetBoardThickness(MM(1.6))
nets = {}


def net(name):
    if name not in nets:
        n = pcbnew.NETINFO_ITEM(board, name)
        board.Add(n)
        nets[name] = n
    return nets[name]


dp.cnt.clear()
sheets = dp.build()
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
        comps[c.ref] = (c, fp, sh.fname)
        order.append(c.ref)


def place(ref, x, y, rot=0, bottom=False):
    c, fp, _ = comps[ref]
    if bottom and fp.GetLayer() == pcbnew.F_Cu:
        fp.Flip(fp.GetPosition(), False)
    fp.SetOrientationDegrees(rot)
    fp.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))


def padpos(ref, num):
    for p in comps[ref][1].Pads():
        if p.GetNumber() == num:
            v = p.GetPosition()
            return pcbnew.ToMM(v.x), pcbnew.ToMM(v.y)


chan = {}
for ref in order:
    c, fp, sheet = comps[ref]
    if not sheet.startswith("kanal_"):
        continue
    nn = [n for n in c.nets.values() if n and n[-3:-2] == "_" and n[-2:].isdigit()]
    if nn:
        chan.setdefault(int(nn[0][-2:]), []).append(ref)
hallcap = {}
for i, ref in enumerate(order):
    c = comps[ref][0]
    if c.lib_id == "aktor:CC6920BSO":
        hallcap[int(c.nets["1"][-2:])] = order[i + 1]


def find(ch, pred):
    return [r for r in chan[ch] if pred(comps[r][0])]


def col_x(j):
    return X0 + COLW * j


def T(ch):
    return X0 + 6.5 + 13.0 * (ch - 1)


power_rects = []   # (net, x0, y0, x1, y1)
slots = []


def R_(netname, x0, y0, x1, y1, lay="F"):
    power_rects.append((netname, min(x0, x1), min(y0, y1), max(x0, x1), max(y0, y1), lay))


def pad_rect(netname, p, r=1.4, lay="F"):
    R_(netname, p[0] - r, p[1] - r, p[0] + r, p[1] + r, lay)


def relay(ref, xj, top, rot):
    if rot == 0:
        place(ref, xj + 2.5, top + 8.75, 0)
    else:
        place(ref, xj + 23.5, top + 1.25, 180)
    return padpos(ref, "4"), padpos(ref, "5")


def set_contacts(kref, ch, in_pin, out_pin):
    c, fp, _ = comps[kref]
    c.nets[in_pin], c.nets[out_pin] = "LS_%02d" % ch, "LOUT_%02d" % ch
    for p in fp.Pads():
        if p.GetNumber() in (in_pin, out_pin):
            p.SetNet(net(c.nets[p.GetNumber()]))


def term_out(ch, x, lay="F"):
    n = "LOUT_%02d" % ch
    R_(n, x - TW / 2, 3.0, x + TW / 2, 14.6, lay)      # Klemmenstifte verbinden die Lagen


IL = "In1"          # lange Lastbahnen durch die Relaisreihen liegen auf der Innenlage (2 oz): dort gilt der
                    # 3-mm-Abstand fuer Durchkontaktierungen nur noch um die Stifte, nicht entlang der ganzen Bahn
hvvias = []         # Uebergang F.Cu -> In1 am oberen Ende der Kanalbahn (Kanaele mit Relais in Reihe A)


def transition(ch, t):
    n = "LS_%02d" % ch
    R_(n, t - TW / 2, 46.0, t + 4.0, 48.5)                 # F.Cu-Flaeche ueber den Vias
    for vx in (t + 0.95, t + 2.25, t + 3.55):
        for vy in (46.55, 47.95):
            hvvias.append((n, vx, vy))


# ---------- Klemmen, Relais, Lastbahnen ----------
for j in range(NCOL):
    xj = col_x(j)
    odd, even = 2 * j + 1, 2 * j + 2
    for ch in (odd, even):
        xin = find(ch, lambda c: c.lib_id == "aktor:Klemme" and "Eingang" in c.value)[0]
        xout = find(ch, lambda c: c.lib_id == "aktor:Klemme" and "Ausgang" in c.value)[0]
        place(xout, T(ch), TOP_PIN_Y, 180)
        place(xin, T(ch), BOT_PIN_Y, 0)
    ko = find(odd, lambda c: c.lib_id == "aktor:HF163F_L16")[0]
    ke = find(even, lambda c: c.lib_id == "aktor:HF163F_L16")[0]
    to, te = T(odd), T(even)
    if j % 2 == 0:
        # A rot180 (Kontakte links) -> ungerader Kanal; B rot0 (Kontakte rechts) -> gerader Kanal
        p4, p5 = relay(ko, xj, ROW_A, 180)      # p5 (xj+2.5, 18.25) Ausgang, p4 (xj+6, 25.75) Eingang
        set_contacts(ko, odd, "4", "5")
        n = "LOUT_%02d" % odd
        pad_rect(n, p5); R_(n, p5[0] - 1.4, 16.0, to + TW / 2, p5[1] + 1.4); R_(n, to - TW / 2, 14.0, to + TW / 2, 16.5); term_out(odd, to)
        n = "LS_%02d" % odd
        cl = xj + 9.6
        pad_rect(n, p4, lay=IL); R_(n, p4[0] - 1.4, p4[1] - 1.4, cl + NW / 2, p4[1] + 1.4, IL)
        R_(n, cl - NW / 2, p4[1] - 1.4, cl + NW / 2, 48.5, IL)
        R_(n, to - TW / 2, 46.0, max(cl + NW / 2, to + 4.85), 48.5, IL)
        transition(odd, to)
        q4, q5 = relay(ke, xj, ROW_B, 0)        # q4 (xj+20, 34.25) Ausgang, q5 (xj+23.5, 41.75) Eingang
        set_contacts(ke, even, "5", "4")
        n = "LOUT_%02d" % even
        cr = xj + 17.6
        pad_rect(n, q4, lay=IL); R_(n, cr - NW / 2, q4[1] - 1.4, q4[0] + 1.4, q4[1] + 1.4, IL)
        R_(n, cr - NW / 2, 14.0, cr + NW / 2, q4[1] + 1.4, IL); term_out(even, te, IL)
        n = "LS_%02d" % even
        pad_rect(n, q5); R_(n, te - TW / 2, q5[1] - 1.4, q5[0] + 1.4, 48.5)
    else:
        # A rot0 (Kontakte rechts) -> gerader Kanal; B rot180 (Kontakte links) -> ungerader Kanal
        q4, q5 = relay(ke, xj, ROW_A, 0)        # q4 (xj+20, 18.25) Ausgang, q5 (xj+23.5, 25.75) Eingang
        set_contacts(ke, even, "5", "4")
        n = "LOUT_%02d" % even
        pad_rect(n, q4); R_(n, te - TW / 2, 14.0, q4[0] + 1.4, q4[1]); term_out(even, te)
        n = "LS_%02d" % even
        cr = xj + 17.6
        pad_rect(n, q5, lay=IL); R_(n, cr - NW / 2, q5[1] - 1.4, q5[0] + 1.4, q5[1] + 1.4, IL)
        R_(n, cr - NW / 2, q5[1] - 1.4, cr + NW / 2, 48.5, IL)
        R_(n, cr - NW / 2, 46.0, te + 4.85, 48.5, IL)
        transition(even, te)
        p4, p5 = relay(ko, xj, ROW_B, 180)      # p5 (xj+2.5, 34.25) Ausgang, p4 (xj+6, 41.75) Eingang
        set_contacts(ko, odd, "4", "5")
        n = "LOUT_%02d" % odd
        cl = xj + 8.4
        pad_rect(n, p5, lay=IL); R_(n, p5[0] - 1.4, p5[1] - 1.4, cl + NW / 2, p5[1] + 1.4, IL)
        R_(n, cl - NW / 2, 14.0, cl + NW / 2, p5[1] + 1.4, IL); term_out(odd, to, IL)
        n = "LS_%02d" % odd
        pad_rect(n, p4); R_(n, to - TW / 2, p4[1] - 1.4, to + TW / 2, 48.5)

# ---------- Hall-Sensor, LIN, Messteile je Kanal ----------
pretracks, vias = [], []
blchan = {}
BL_Y = 53.6
for ch in range(1, 13):
    t = T(ch)
    rs = chan[ch]
    hall = [r for r in rs if comps[r][0].lib_id == "aktor:CC6920BSO"][0]
    ok = False
    for rot in (0, 90, 180, 270):
        place(hall, t - 2.475, HALL_Y, rot)
        p1, p3, p5 = padpos(hall, "1"), padpos(hall, "3"), padpos(hall, "5")
        if abs(p1[0] - t) < 0.2 and p1[1] > p3[1] and p5[0] < t - 3:
            ok = True
            break
    assert ok, "Hall-Lage %d" % ch
    ls, li = "LS_%02d" % ch, "LIN_%02d" % ch
    R_(ls, t - TW / 2, 46.0, t + TW / 2, HALL_Y - 4.9)
    R_(ls, t - 1.15, HALL_Y - 5.0, t + TW / 2, HALL_Y - 0.25)
    R_(li, t - 1.15, HALL_Y + 0.25, t + TW / 2, HALL_Y + 5.0)
    R_(li, t - TW / 2, HALL_Y + 4.9, t + TW / 2, 83.5)
    # Hall-Kleinspannungspins: Masse (5) und Versorgung (8) per Via bei x = T - 5,8; der Ausgang (7) laeuft auf der
    # Oberseite in der Gasse nach oben und wechselt erst bei y 52,6 die Lage (unten ist die Gasse sonst zu eng)
    for pin in ("5", "7", "8"):
        px, py = padpos(hall, pin)
        nm = comps[hall][0].nets.get(pin)
        if not nm:
            continue
        if pin == "7":
            vias.append((nm, t - 6.7, 52.6, 0.2, 0.6))
            pretracks.append((nm, [(px, py), (t - 6.7, py), (t - 6.7, 52.6)], 0.25, "F.Cu"))
            pretracks.append((nm, [(t - 6.7, 52.6), (t - 6.2, 52.1), (t - 5.3, 51.93)], 0.2, "B.Cu"))
        else:
            vias.append((nm, t - 5.8, py, 0.2, 0.6))
            pretracks.append((nm, [(px, py), (t - 5.8, py)], 0.3, "F.Cu"))
    hall_vcc_y = padpos(hall, "8")[1]
    # Teilerkette als 2x2-Block unten (Unterseite): links R1, R2 aufwaerts, rechts R3, R4 aufwaerts, U oben rechts.
    # So bleibt darueber (y 47..57) die ganze Kanalbreite frei von Netzspannung fuer Messchip und Kleinteile.
    chain = [r for r in rs if comps[r][0].value.startswith("560k")]
    chain.sort(key=lambda r: ["LIN", "UA_", "UB_", "UC_"].index(comps[r][0].nets["1"][:3]))
    XL, XR = t - 1.6, t + 1.5
    for r, (cx_, cy_) in zip(chain, ((XL, 67.4), (XL, 62.6), (XR, 67.4), (XR, 62.6))):
        place(r, cx_, cy_, 90, bottom=True)
    pretracks.append((comps[chain[0]][0].nets["2"], [padpos(chain[0], "2"), padpos(chain[1], "1")], 0.5, "B.Cu"))
    pretracks.append((comps[chain[2]][0].nets["2"], [padpos(chain[2], "2"), padpos(chain[3], "1")], 0.5, "B.Cu"))
    ub0, ub1 = padpos(chain[1], "2"), padpos(chain[2], "1")
    xm = (XL + XR) / 2
    pretracks.append((comps[chain[1]][0].nets["2"], [ub0, (xm, ub0[1]), (xm, ub1[1]), ub1], 0.25, "B.Cu"))
    p1 = padpos(chain[0], "1")
    pretracks.append((li, [p1, (XL, BOT_PIN_Y - 1.3), (t, BOT_PIN_Y)], 0.6, "B.Cu"))
    # Messchip des Kanals ueber dem Teiler (Unterseite), Kleinteile links und rechts davon
    blc = [r for r in order if comps[r][0].lib_id == "aktor:BL0942" and comps[r][0].nets.get("4") == "U_%02d" % ch][0]
    blcap = None
    for rot in (0, 180):        # Pins 1-7 (Messeingaenge) links, Pins 8-14 (Bus) rechts zur Via-Gasse
        place(blc, t + 1.3, BL_Y, rot, bottom=True)
        if padpos(blc, "1")[0] < padpos(blc, "14")[0]:
            break
    blchan[ch] = (blc, blcap)
    # U_xx von Hand: Teilerende -> unter dem Messchip -> VP (Pin 4)
    ux, uy = padpos(chain[3], "2")
    vx, vy = padpos(blc, "4")
    pretracks.append(("U_%02d" % ch, [(ux, uy), (ux, 58.2), (t + 0.2, 58.2), (t + 0.2, vy), (vx, vy)], 0.2, "B.Cu"))
    # Kleinteile links vom Messchip, geordnet wie dessen Pins (von oben: NCS, Masse, Masse, U, Masse, IP, +3,3 V)
    lv = {comps[r][0].value.split()[0] + ("U" if comps[r][0].value.startswith("33n") and ("U_%02d" % ch) in comps[r][0].nets.values() else ""): r
          for r in rs if comps[r][0].lib_id in ("Device:R", "Device:C") and r not in chain}
    hc = hallcap[ch]

    def put2(r, x, y, netbottom, rots=(90, 270)):
        """Bauteil so drehen, dass das Pad des Netzes netbottom unten bzw. rechts liegt; gibt (Pad dieses Netzes, anderes Pad)"""
        pn = [n_ for n_, v_ in comps[r][0].nets.items() if v_ == netbottom][0]
        po = [n_ for n_ in comps[r][0].nets if n_ != pn][0]
        for rot in rots:
            place(r, x, y, rot, bottom=True)
            a_, b_ = padpos(r, pn), padpos(r, po)
            if (a_[1] - b_[1]) + (a_[0] - b_[0]) > 0:
                break
        return a_, b_

    # Linke Spalte: 10u (IC oben, IOUT unten zur Durchkontaktierung), darunter der 33n (Masse oben, IP unten).
    # Rechte Spalte: 33k (IC oben, IP unten), darunter der 1k (Masse oben, IP unten). Damit liegen IC, Masse und IP
    # je in einer Reihe nebeneinander, und die Auswahlleitung (NCS) laeuft bei y = 51,15 unter 10u und 33k hindurch.
    c10, c10o = put2(lv["10u"], t - 5.3, 51.15, "IOUT_%02d" % ch)
    k33, k33c = put2(lv["33k"], t - 3.6, 51.15, "IP_%02d" % ch)
    n33, n33g = put2(lv["33n"], t - 5.3, 53.9, "IP_%02d" % ch)
    pretracks.append(("IC_%02d" % ch, [k33c, c10o], 0.2, "B.Cu"))
    b7 = padpos(blc, "7")
    if comps[blc][0].nets.get("9"):      # Meldeleitung (nur Kanal 1): gleich neben dem Pin in die Gasse und auf die Innenlage
        b9 = padpos(blc, "9")
        pretracks.append((comps[blc][0].nets["9"], [b9, (t + 5.45, b9[1])], 0.2, "B.Cu"))
        vias.append((comps[blc][0].nets["9"], t + 5.45, b9[1], 0.2, 0.6))
    pretracks.append(("NCS_%02d" % ch, [b7, (t - 2.45, b7[1]), (t - 2.8, 51.15), (t - 6.1, 51.15)], 0.2, "B.Cu"))
    _, kg = put2(lv["1k"], t - 3.6, 54.3, "IP_%02d" % ch)           # IP unten (zu Pin 2), Masse oben (zu Pin 3)
    h3, hcg = put2(hc, t - 5.45, 57.8, "+3V3_M")                    # 100n unter der Masseleitung: Masse oben, +3,3 V unten
    hg = n33g                                                       # Masse des 33n: hier sitzt die Durchkontaktierung
    pretracks.append(("IP_%02d" % ch, [n33, padpos(lv["1k"], [n_ for n_, v_ in comps[lv["1k"]][0].nets.items() if v_ == "IP_%02d" % ch][0])], 0.2, "B.Cu"))
    ru, rg = put2(lv["510R"], t - 0.4, 57.1, "U_%02d" % ch, rots=(0, 180))
    # Filterkondensator am Spannungseingang direkt neben dem 510R (U-Pad links, Masse rechts zur Gasse)
    cg, cu = put2(lv["33nU"], t + 2.6, 57.15, "GND_M", rots=(0, 180))
    pretracks.append(("U_%02d" % ch, [ru, (cu[0] - 0.6, ru[1]), cu], 0.2, "B.Cu"))
    b1, b3 = padpos(blc, "1"), padpos(blc, "3")
    # Masse: 1k, Kondensator und Pin 3 des Messchips haengen zusammen an einem eigenen Via in der Gasse;
    # Pin 3 geht ausserdem unter dem Gehaeuse an den 510R
    pretracks.append(("GND_M", [kg, hg], 0.25, "B.Cu"))
    pretracks.append(("GND_M", [hg, (t - 5.95, hg[1])], 0.25, "B.Cu"))
    vias.append(("GND_M", t - 5.95, hg[1], 0.2, 0.6))
    # Gasse rechts vom Messchip, fest verlegt fuer 0,2 mm Abstand: je Leitung eine Durchkontaktierung in einer
    # Spalte (x = T + 5,45) genau auf ihrer Schiene (In2): Takt 54,3 / MOSI 55,3 / MISO 56,7; Masse des
    # Filterkondensators bei 57,7. Pin 11 (SEL = +3,3 V) haengt an der +3,3-V-Leitung des rechten Nachbarn.
    b12, b13, b14, b11 = [padpos(blc, n_) for n_ in ("12", "13", "14", "11")]
    VX = t + 5.45
    pretracks.append(("BL_SCK", [b12, (t + 5.0, b12[1]), (VX, 54.3)], 0.2, "B.Cu")); vias.append(("BL_SCK", VX, 54.3, 0.2, 0.6))
    pretracks.append(("MOSI_M", [b13, (t + 4.95, b13[1]), (t + 5.1, 55.1), (VX, 55.3)], 0.2, "B.Cu")); vias.append(("MOSI_M", VX, 55.3, 0.2, 0.6))
    pretracks.append(("MISO_M", [b14, (t + 4.4, b14[1]), (t + 4.85, 56.0), (VX, 56.6), (VX, 56.7)], 0.2, "B.Cu")); vias.append(("MISO_M", VX, 56.7, 0.2, 0.6))
    pretracks.append(("GND_M", [cg, (t + 4.9, cg[1]), (VX, 57.7)], 0.2, "B.Cu")); vias.append(("GND_M", VX, 57.7, 0.2, 0.6))
    if ch < 12:
        pretracks.append(("+3V3_M", [b11, (t + 5.95, b11[1]), (t + 6.1, b11[1] + 0.15), (t + 6.1, 55.15), (t + 6.55, 55.6)], 0.2, "B.Cu"))
    # Der Stromeingang (IP) laeuft links an den Pins des Messchips entlang nach unten zu Pin 2. Die Massepins
    # liegen damit rechts davon und bekommen ihre Masse von zwei Seiten: Pin 3 und der 510R von der Masse-
    # Durchkontaktierung des Hall-Sensors (unter der +3,3-V-Leitung durch), Pins 5/6 unter dem Gehaeuse hindurch
    # hindurch ueber den Filterkondensator von dessen Durchkontaktierung in der rechten Gasse.
    b2_, b5, b6 = padpos(blc, "2"), padpos(blc, "5"), padpos(blc, "6")
    pretracks.append(("IP_%02d" % ch, [k33, (t - 3.0, k33[1]), (t - 2.8, k33[1] + 0.23), (t - 2.8, 54.6), (t - 2.5, 54.9), b2_], 0.2, "B.Cu"))
    hgv = padpos(hall, "5")[1]
    pretracks.append(("GND_M", [(t - 5.8, hgv), hcg], 0.25, "B.Cu"))
    pretracks.append(("+3V3_M", [h3, (h3[0], 59.3), (t - 5.8, hall_vcc_y)], 0.25, "B.Cu"))
    pretracks.append(("GND_M", [(t - 5.8, hgv), (t - 5.45, 56.45), (t - 1.9, 56.45), (t - 1.5, 56.85), rg], 0.25, "B.Cu"))
    pretracks.append(("GND_M", [b6, b5, (t + 2.6, b5[1]), (t + 2.9, b5[1] + 0.3), (t + 2.9, 56.3), (t + 3.25, 56.75), cg], 0.2, "B.Cu"))
    pretracks.append(("GND_M", [b3, (t - 0.45, b3[1]), (t - 0.45, 56.2), rg], 0.2, "B.Cu"))
    # +3,3 V: Hall-Via -> links an den Vias vorbei nach oben -> Kondensator und Messchip Pin 1
    pretracks.append(("+3V3_M", [(t - 5.8, hall_vcc_y), (t - 6.45, hall_vcc_y - 0.65), (t - 6.45, 56.9)], 0.25, "B.Cu"))
    pretracks.append(("+3V3_M", [(t - 6.45, 56.9), (t - 6.45, 55.6), (t - 6.3, 55.45), (t - 5.45, 55.45), (t - 5.0, 55.9),
                                 (t - 2.75, 55.9), (b1[0] - 0.75, b1[1]), b1], 0.2, "B.Cu"))
    # IP: Pin 2 geradeaus an den 1k
    b2 = padpos(blc, "2")
    kip = padpos(lv["1k"], [n_ for n_, v_ in comps[lv["1k"]][0].nets.items() if v_ == "IP_%02d" % ch][0])
    pretracks.append(("IP_%02d" % ch, [b2, kip], 0.2, "B.Cu"))

# ---------- SELV-Insel links ----------
isl = [r for r in order if comps[r][2] == "schnittstelle.kicad_sch"]
def sref(lst, pred):
    return [r for r in lst if pred(comps[r][0])]
knx = sref(isl, lambda c: c.lib_id == "aktor:KNX_Klemme")[0]
x1 = sref(isl, lambda c: c.value.startswith("X1"))[0]
iso = sref(isl, lambda c: c.lib_id == "aktor:ISO7762")[0]
ds = sref(isl, lambda c: c.lib_id.startswith("Sensor_Temperature"))[0]
rid = sref(isl, lambda c: c.value.startswith("0R"))[0]
place(knx, 6.45, 78.25, 90)    # Pole nebeneinander (+ rechts), Leitung von unten
place(x1, 2.5, 40.0, 0)
place(ds, 7.6, 62.0, 90)
# ISO7762 auf der Unterseite: Seite 1 (Pins 1-8) links in der Insel, Seite 2 rechts
for rot in (0, 180, 90, 270):
    place(iso, 13.7, 36.0, rot, bottom=True)
    a, b = padpos(iso, "1"), padpos(iso, "16")
    if a[0] < b[0] - 5 and abs(a[1] - b[1]) < 0.1:
        break
isocaps = [r for r in isl if comps[r][0].lib_id == "Device:C" and order.index(r) > order.index(iso)][:4]
place(isocaps[0], 6.0, 28.4, 0, bottom=True)
place(isocaps[1], 6.0, 26.4, 0, bottom=True)
place(isocaps[2], 19.6, 28.4, 0, bottom=True)
place(isocaps[3], 19.6, 26.4, 0, bottom=True)
place(rid, 7.6, 57.0, 90, bottom=True)
slots.append((13.7, 31.3, 13.7, 40.7))

# ---------- Rechte Spalte: Versorgung ----------
sup = [r for r in order if comps[r][2] == "netzteil.kicad_sch"]
xl = sref(sup, lambda c: c.value == "L ein/weiter")[0]
xn = sref(sup, lambda c: c.value == "N ein/weiter")[0]
place(xl, 178.0, BOT_PIN_Y, 0)          # L bei 178 / 183
place(xn, 191.0, BOT_PIN_Y, 0)          # N bei 191 / 196
ps = sref(sup, lambda c: c.lib_id.startswith("Converter_ACDC"))[0]
place(ps, 189.8, 52.6, 90)
fuse = sref(sup, lambda c: c.lib_id == "Device:Fuse")[0]
rv = sref(sup, lambda c: c.lib_id == "Device:Varistor")[0]
ntc = sref(sup, lambda c: c.lib_id == "Device:Thermistor_NTC")[0]
place(fuse, 182.2, 64.0, 0)
place(ntc, 187.6, 63.0, 0)
place(rv, 196.8, 62.6, 0)
hv_tracks = [
    ("L_SUP", [(178.0, BOT_PIN_Y), (179.45, 64.0)], 1.5),
    ("L_F", [(184.95, 64.0), (187.6, 63.0)], 1.2),
    ("L_NTC", [(192.6, 63.0), (189.8, 52.6)], 1.2),
    ("L_NTC", [(192.6, 63.0), (196.8, 62.6)], 1.0),
    ("N", [(196.0, BOT_PIN_Y), (201.8, 66.0), (201.8, 54.5), (195.8, 52.6)], 1.5),
    ("L_SUP", [(183.0, BOT_PIN_Y), (183.0, BOT_PIN_Y + 8.2)], 3.0),      # beide Stiftreihen der Klemmen verbinden
    ("N", [(191.0, BOT_PIN_Y), (191.0, BOT_PIN_Y + 8.2)], 3.0),
]
bridges = [(nm, [(xa, yy), (xb, yy)], 3.0, lay) for nm, xa, xb in (("L_SUP", 178.0, 183.0), ("N", 191.0, 196.0))
           for yy in (BOT_PIN_Y, BOT_PIN_Y + 8.2) for lay in ("F.Cu", "B.Cu")]


# ---------- SMD-Bloecke auf der Unterseite ----------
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


ROT = {}


def pack(refs, reg, gap=0.3, label=""):
    x0, y0, x1, y1 = reg
    cx, cy, rowh = x0, y0, 0
    over = []
    for ref in refs:
        rot = ROT.get(ref, 0)
        place(ref, 0, 0, rot, bottom=True)
        bx0, by0, bx1, by1 = bbox_mm(ref)
        w, h = bx1 - bx0, by1 - by0
        if cx + w > x1 + 0.01:
            cx, cy, rowh = x0, cy + rowh + gap, 0
        if cy + h > y1 + 0.01:
            over.append(ref)
            continue
        place(ref, cx - bx0, cy - by0, rot, bottom=True)
        cx += w + gap
        rowh = max(rowh, h)
    return over


def regions(j):
    """freie Unterseitenflaechen je Spalte (3 mm Abstand zu Netzpins)"""
    xj = col_x(j)
    if j % 2 == 0:
        return [(xj + 10.4, 18.0, xj + 22.4, 29.6), (xj + 3.6, 30.4, xj + 15.6, 44.6)]
    return [(xj + 3.6, 18.0, xj + 15.6, 29.8), (xj + 10.4, 30.4, xj + 22.4, 44.6)]


used = set([knx, x1, iso, ds, rid] + isocaps + [xl, xn, ps, fuse, rv, ntc])
for ch in chan:
    used |= set(chan[ch])
used |= set(hallcap.values())
for _b in blchan.values():
    used.add(_b[0])
rest = [r for r in order if r not in used]
adc = [r for r in rest if comps[r][2] == "adc.kicad_sch"]
blocks = []
for a in [r for r in adc if comps[r][0].lib_id == "aktor:ADS131M08_TQFP"]:
    i = order.index(a)
    blocks.append([a] + [r for r in order[i + 1:i + 7] if r in adc])
other = [r for r in rest if r not in sum(blocks, [])]
groups = []
cur = []
for r in other:
    lid = comps[r][0].lib_id
    if lid not in ("Device:C", "Device:R", "power:PWR_FLAG") and cur:
        groups.append(cur)
        cur = []
    cur.append(r)
if cur:
    groups.append(cur)
regs = []
for j in range(NCOL):
    regs += regions(j)
regs.append((178.0, 18.0, 191.0, 38.0))      # oberer Teil der Netzteilspalte, links
regs.append((191.6, 21.5, 205.0, 38.0))      # rechts
for bl in blocks:
    for r in bl[1:]:
        ROT[r] = 90
grp_of = {}
for gr in list(blocks) + groups:
    grp_of[gr[0]] = gr
lid = lambda r: comps[r][0].lib_id
ics = [r for r in grp_of]
sr = [r for r in ics if lid(r) == "74xx:74HC595"]
uln = [r for r in ics if lid(r).startswith("Transistor_Array")]
# Register (595) und Spulentreiber (ULN) je Relaispaar: uebereinander am Rand des Fensters der Reihe B, die Busseite
# (Pins 9-16) zeigt zum Via-Feld bei den Spulenpins. Gerade Spalten: Via-Feld links, ungerade: rechts (um 180 Grad gedreht).
plan = []
done = set()
for j in range(NCOL):
    xj = col_x(j)
    even = j % 2 == 0
    cx = xj + 10.0 if even else xj + 16.0
    side = -1 if even else 1                      # Richtung zu den Spulenpins
    for rot in (0, 180):
        place(sr[j], cx, 39.4, rot, bottom=True)
        if (padpos(sr[j], "16")[0] - cx) * side > 0:
            break
    place(uln[j], cx, 33.4, rot, bottom=True)
    px = cx - side * 4.85
    rest_ = grp_of[sr[j]][1:] + grp_of[uln[j]][1:]
    # Kleinteile auf der Q-Seite, von oben: Kondensator 12 V, Kondensator 3,3 V, Pull-up NCS a, Pull-up NCS b.
    # Reihenfolge und Drehung so, dass Masse, +3,3 V und die NCS-Leitungen ohne Kreuzung fest verlegt werden koennen;
    # die einzige Durchkontaktierung, die auf dieser Seite Platz hat (Luecke zwischen den Lastbahnen auf In1), bekommt Masse.
    s_ = -side
    X_ = lambda u: cx + s_ * u
    Y_ = lambda v: 36.4 + v
    nets_ = lambda r: set(comps[r][0].nets.values())

    def top(r, y, nettop):
        pn = [n_ for n_, v_ in comps[r][0].nets.items() if v_ == nettop][0]
        po = [n_ for n_ in comps[r][0].nets if n_ != pn][0]
        for rot in (90, 270):
            place(r, px, y, rot, bottom=True)
            if padpos(r, pn)[1] < padpos(r, po)[1]:
                break
        return padpos(r, pn), padpos(r, po)

    c12 = [r for r in rest_ if "+12V_M" in nets_(r)][0]
    c33 = [r for r in rest_ if "GND_M" in nets_(r) and r != c12][0]
    na = comps[sr[j]][0].nets["5" if even else "3"]
    nb = comps[sr[j]][0].nets["6" if even else "2"]
    ra = [r for r in rest_ if na in nets_(r)][0]
    rb = [r for r in rest_ if nb in nets_(r)][0]
    _, g12 = top(c12, 31.6, "+12V_M")
    g33, v33 = top(c33, 34.6, "GND_M")
    va, pa = top(ra, 37.6, "+3V3_M")
    if even:
        pb, vb = top(rb, 40.6, nb)
    else:
        vb, pb = top(rb, 40.6, "+3V3_M")
    pretracks.append(("GND_M", [g12, g33, (X_(4.0), g33[1]), (X_(4.0), Y_(-0.3)), (X_(3.55), Y_(0)), (X_(3.3), Y_(0))], 0.25, "B.Cu"))
    gp = padpos(uln[j], "8") if even else padpos(sr[j], "8")
    pretracks.append(("GND_M", [gp, (X_(3.3), gp[1]), (X_(3.3), Y_(0))], 0.25, "B.Cu"))
    vias.append(("GND_M", X_(3.3), Y_(0), 0.2, 0.6))
    pretracks.append(("+3V3_M", [v33, va], 0.25, "B.Cu"))
    qa = padpos(sr[j], "5" if even else "3")
    qb = padpos(sr[j], "6" if even else "2")
    pretracks.append((na, [qa, (X_(4.0), qa[1]), (X_(4.0), Y_(2.3)), (X_(4.5), pa[1]), pa], 0.2, "B.Cu"))
    pretracks.append((nb, [qb, (X_(4.0), qb[1]), (X_(4.4), Y_(3.6) if even else pb[1]), pb], 0.2, "B.Cu"))
    # Busseite: jeder Anschluss bekommt fest eine kurze Stichleitung zu einer eigenen Durchkontaktierung im schmalen
    # Via-Feld neben den Spulenpins (zwei versetzte Spalten). Der Router verbindet die Vias dann frei auf In2.
    fan = [(padpos(sr[j], n_), comps[sr[j]][0].nets[n_]) for n_ in ("9", "11", "12", "13", "14", "16")
           if comps[sr[j]][0].nets.get(n_)]
    fan.append((padpos(uln[j], "9"), "+12V_M"))
    fan.sort(key=lambda f_: f_[0][1])
    for i_, ((fx, fy), fn) in enumerate(fan):
        vx_ = X_(-4.5 if i_ % 2 == 0 else -5.3)
        pretracks.append((fn, [(fx, fy), (vx_, fy)], 0.2, "B.Cu"))
        vias.append((fn, vx_, fy, 0.2, 0.6))
    # +3,3 V der beiden Pins 16 und 10 des Registers unter dem Baustein verbinden (spart eine Durchkontaktierung)
    p16, p10 = padpos(sr[j], "16"), padpos(sr[j], "10")
    pretracks.append(("+3V3_M", [p16, (X_(-1.5), p16[1]), (X_(-1.5), p10[1]), p10], 0.2, "B.Cu"))
    done |= {sr[j], uln[j]}
    regs[2 * j + 1] = (0, 0, 0, 0)

left = []
for ri, lst in plan:
    if len(lst) > 1:   # mehrere ICs: erst beide ICs nebeneinander, dann die Kondensatoren
        todo = [[grp_of[ic][0] for ic in lst] + [x for ic in lst for x in grp_of[ic][1:]]]
    else:
        todo = [grp_of[ic] for ic in lst]
    for g_ in todo:
        ic = g_[0]
        if pack(g_, regs[ri]):
            print("passt nicht", ic, regs[ri], [tuple(round(v,1) for v in bbox_mm(r)) for r in g_[:2]])
            left += g_
        else:
            bb = [bbox_mm(r) for r in g_]
            regs[ri] = (regs[ri][0], max(b[3] for b in bb) + 0.4, regs[ri][2], regs[ri][3])
    for ic in lst:
        done.add(ic)
queue = [grp_of[ic] for ic in ics if ic not in done]
queue = [regs and q for q in queue]
order_regs = [12, 13] + list(range(12))
for g_ in queue + ([left] if left else []):
    left = []
    for ri in order_regs:
        if not pack(g_, regs[ri], label=""):
            bb = [bbox_mm(r) for r in g_]
            regs[ri] = (regs[ri][0], max(b[3] for b in bb) + 0.4, regs[ri][2], regs[ri][3])
            break
    else:
        for r1 in g_:      # Gruppe passt nirgends am Stueck: Teile einzeln unterbringen
            for ri in order_regs:
                if regs[ri][0] < regs[ri][2] and not pack([r1], regs[ri]):
                    b1 = bbox_mm(r1)
                    if b1[2] <= regs[ri][2] + 0.01 and b1[3] <= regs[ri][3] + 0.01:
                        regs[ri] = (b1[2] + 0.3, regs[ri][1], regs[ri][2], regs[ri][3])
                        break
            else:
                left.append(r1)
# Watchdog (74LVC1G123): Zeitglied direkt an die Pins 6/7 setzen und fest verbinden
wd = [r for r in order if "1G123" in comps[r][0].lib_id or "1G123" in comps[r][0].value]
if wd:
    wd = wd[0]
    w6, w7 = padpos(wd, "6"), padpos(wd, "7")
    cwd = [r for r in order if set(comps[r][0].nets.values()) == {"WD_C", "WD_RC"}][0]
    rwd = [r for r in order if set(comps[r][0].nets.values()) == {"WD_RC", "+3V3_M"}][0]
    ym = (w6[1] + w7[1]) / 2

    def top2(r, x, y, nettop):
        pn = [n_ for n_, v_ in comps[r][0].nets.items() if v_ == nettop][0]
        po = [n_ for n_ in comps[r][0].nets if n_ != pn][0]
        for rot in (90, 270):
            place(r, x, y, rot, bottom=True)
            if padpos(r, pn)[1] < padpos(r, po)[1]:
                break
        return padpos(r, pn), padpos(r, po)

    ct, cb = top2(cwd, w6[0] + 2.3, ym, "WD_C")
    rt, rb = top2(rwd, w6[0] + 4.0, ym, "+3V3_M")
    pretracks.append(("WD_C", [w6, (w6[0] + 1.1, w6[1]), (w6[0] + 1.6, ct[1]), ct], 0.2, "B.Cu"))
    pretracks.append(("WD_RC", [w7, (w7[0] + 1.1, w7[1]), (w7[0] + 1.6, cb[1]), cb, rb], 0.2, "B.Cu"))
# Schaltregler 3,3 V von Hand: Eingangskondensator hochkant rechts neben dem Regler (Masse oben an Pin 4, +12 V unten
# und unter dem Gehaeuse hindurch an die Pins 2/3), Schaltknoten und Bootstrap laufen zwischen dessen Pads nach
# rechts, der Bootstrap-Kondensator sitzt direkt dahinter, der Schaltknoten geht breit weiter zur Drossel.
reg_ = [r for r in order if "AP63203" in comps[r][0].value]
if reg_:
    u1 = reg_[0]
    pr = {n_: padpos(u1, n_) for n_ in "123456"}
    c2 = [r for r in order if comps[r][0].value.startswith("10u 25V")][0]
    c3 = [r for r in order if set(comps[r][0].nets.values()) == {"BST_33", "SW_33"}][0]
    l1 = [r for r in order if set(comps[r][0].nets.values()) == {"SW_33", "+3V3_M"}][0]
    ux, uy = (pr["2"][0] + pr["5"][0]) / 2, pr["5"][1]
    c2g, c2p = top2(c2, ux + 3.55, uy - 0.225, "GND_M")
    c3s, c3b = top2(c3, ux + 5.45, uy - 0.075, "SW_33")
    lsw = padpos(l1, [n_ for n_, v_ in comps[l1][0].nets.items() if v_ == "SW_33"][0])
    X = lambda dx: ux + dx
    Y = lambda dy: uy + dy
    pretracks.append(("GND_M", [pr["4"], (X(1.85), pr["4"][1]), (X(2.45), c2g[1] + 0.2), c2g], 0.4, "B.Cu"))
    vias.append(("GND_M", c2g[0], c2g[1] - 0.85, 0.3, 0.7))
    pretracks.append(("SW_33", [pr["5"], (X(1.9), Y(0)), (X(2.45), Y(-0.55)), (X(8.55), Y(-0.55)), (X(10.85), Y(-2.85)),
                                (lsw[0] - 0.7, lsw[1] + 1.7), lsw], 0.4, "B.Cu"))
    pretracks.append(("BST_33", [pr["6"], (X(1.95), pr["6"][1]), (X(2.22), Y(0.68)), (X(2.22), Y(0.4)), (X(2.47), Y(0.15)),
                                 (X(4.55), Y(0.15)), (X(4.95), Y(0.55)), c3b], 0.2, "B.Cu"))
    pretracks.append(("+12V_M", [c2p, (X(2.55), Y(1.65)), (X(0.3), Y(1.65)), (X(0), Y(1.35)), (X(0), pr["3"][1]), pr["3"]], 0.3, "B.Cu"))
    pretracks.append(("+12V_M", [(X(0), pr["2"][1]), pr["2"]], 0.3, "B.Cu"))
    if wd:
        w5 = padpos(wd, "5")
        pretracks.append(("WD_Q", [w5, (X(2.7), Y(2.35))], 0.2, "B.Cu"))
        vias.append(("WD_Q", X(2.7), Y(2.35), 0.2, 0.6))
# Watchdog-Ruecksetzeingang: 10k so drehen, dass sein WD_CLR-Pad neben dem des 1u liegt, und fest verbinden
if wd:
    r3 = [r for r in order if set(comps[r][0].nets.values()) == {"WD_CLR", "+3V3_M"}]
    c11 = [r for r in order if set(comps[r][0].nets.values()) == {"WD_CLR", "GND_M"}]
    if r3 and c11:
        r3, c11 = r3[0], c11[0]
        pw = lambda r: padpos(r, [n_ for n_, v_ in comps[r][0].nets.items() if v_ == "WD_CLR"][0])
        cw = pw(c11)
        fp3 = comps[r3][1]
        x3, y3 = pcbnew.ToMM(fp3.GetPosition().x), pcbnew.ToMM(fp3.GetPosition().y)
        best = min((0, 180, 90, 270), key=lambda rot: (place(r3, x3, y3, rot, bottom=True), abs(pw(r3)[0] - cw[0]) + abs(pw(r3)[1] - cw[1]))[1])
        place(r3, x3, y3, best, bottom=True)
        rw, w3 = pw(r3), padpos(wd, "3")
        pretracks.append(("WD_CLR", [rw, cw], 0.2, "B.Cu"))
        dx = rw[0] - (w3[0] + 0.8)
        pretracks.append(("WD_CLR", [w3, (w3[0] + 0.8, w3[1]), (rw[0], w3[1] + abs(dx)), rw], 0.2, "B.Cu"))
# Netzbruecke N - GND_M: Masse-Pad fest an eine Durchkontaktierung; Stuetzkondensator des Watchdogs ebenso
for r in order:
    if "NetTie" in comps[r][0].lib_id:
        g = padpos(r, [n_ for n_, v_ in comps[r][0].nets.items() if v_ == "GND_M"][0])
        pretracks.append(("GND_M", [g, (g[0] + 0.75, g[1] - 0.25)], 0.2, "B.Cu"))
        vias.append(("GND_M", g[0] + 0.75, g[1] - 0.25, 0.2, 0.6))
if wd:
    w8 = padpos(wd, "8")
    cs_ = [r for r in order if set(comps[r][0].nets.values()) == {"+3V3_M", "GND_M"} and comps[r][0].lib_id == "Device:C"]
    cw_ = min(cs_, key=lambda r: abs(padpos(r, "1")[0] - w8[0]) + abs(padpos(r, "1")[1] - w8[1]))
    g = padpos(cw_, [n_ for n_, v_ in comps[cw_][0].nets.items() if v_ == "GND_M"][0])
    pretracks.append(("GND_M", [g, (g[0], g[1] + 1.0)], 0.2, "B.Cu"))
    vias.append(("GND_M", g[0], g[1] + 1.0, 0.2, 0.6))
print("nicht platziert:", left, [tuple(round(v,1) for v in r) for r in regs])

# ---------- Zonen ----------
trans_nets = {n for n, _, _ in hvvias}
keep_top = []        # nur Oberseite
keep = []           # Sperrflaechen nur fuer den Rasterrouter (Durchkontaktierungen), nicht in der Platine gespeichert
for name, x0, y0, x1, y1, lay in power_rects:
    L_ = pcbnew.F_Cu if lay == "F" else pcbnew.In1_Cu
    z = pcbnew.ZONE(board)
    z.SetLayer(L_)
    z.SetNet(net(name))
    ol = z.Outline(); ol.NewOutline()
    for x, y in ((x0, y0), (x1, y0), (x1, y1), (x0, y1)):
        ol.Append(MM(x), MM(y))
    z.SetLocalClearance(MM(0.3))
    z.SetMinThickness(MM(0.5))
    z.SetPadConnection(pcbnew.ZONE_CONNECTION_FULL)
    z.SetAssignedPriority(10)
    board.Add(z)
    # Via-Kupfer: >= 3,05 mm zu Lastkupfer auf der Oberseite, >= 1,0 mm (in der Ebene) zu Lastkupfer auf In1
    e = 3.05 if lay == "F" else 1.0
    keep.append([x0 - e, y0 - e, x1 + e, y1 + e])
    if lay == "F":
        keep_top.append([x0 - e, y0 - e, x1 + e, y1 + e])
    # Masse nie direkt ueber/unter Lastkupfer der Nachbarlage: zwischen F.Cu und In1 liegen nur ca. 0,2 mm Prepreg
    e = 1.0
    cy0, cy1 = y0 - e, y1 + e
    if name in trans_nets:      # am Uebergang F.Cu/In1 liegen beide Lagen desselben Netzes uebereinander:
        if lay == "F":          # dort keine Aussparung (Masse haelt ohnehin 3 mm Abstand in der Lage)
            cy0 = max(cy0, 50.0)
        else:
            cy1 = min(cy1, 45.0)
    if cy1 - cy0 < 0.5:
        continue
    kn = pcbnew.ZONE(board)
    kn.SetIsRuleArea(True)
    kn.SetDoNotAllowCopperPour(True)
    kn.SetDoNotAllowTracks(lay != "F"); kn.SetDoNotAllowVias(False); kn.SetDoNotAllowPads(False); kn.SetDoNotAllowFootprints(False)
    kn.SetLayer(pcbnew.In1_Cu if lay == "F" else pcbnew.F_Cu)
    kn.SetZoneName("N-Aussparung")
    o = kn.Outline(); o.NewOutline()
    for x, y in ((x0 - e, cy0), (x1 + e, cy0), (x1 + e, cy1), (x0 - e, cy1)):
        o.Append(MM(x), MM(y))
    board.Add(kn)
for nm, vx, vy in hvvias:
    via = pcbnew.PCB_VIA(board)
    via.SetPosition(pcbnew.VECTOR2I(MM(vx), MM(vy)))
    via.SetWidth(MM(0.9)); via.SetDrill(MM(0.5)); via.SetNet(net(nm))
    board.Add(via)

for nm, pts, w in hv_tracks:
    pretracks.append((nm, pts, w, "F.Cu"))
pretracks.extend(bridges)
for nm, pts, w, layer in pretracks:
    for (xa, ya), (xb, yb) in zip(pts, pts[1:]):
        t_ = pcbnew.PCB_TRACK(board)
        t_.SetStart(pcbnew.VECTOR2I(MM(xa), MM(ya)))
        t_.SetEnd(pcbnew.VECTOR2I(MM(xb), MM(yb)))
        t_.SetWidth(MM(w))
        t_.SetLayer(getattr(pcbnew, layer.replace(".", "_")))
        t_.SetNet(net(nm))
        t_.SetLocked(True)
        board.Add(t_)
# DS18B20 (TO-92): Bohrung 0,65 mm, damit der Restring 0,2 mm betraegt (JLCPCB, 2 oz)
for f_ in board.GetFootprints():
    if "TO-92" in f_.GetFPID().GetUniStringLibItemName():
        for p_ in f_.Pads():
            p_.SetDrillSize(pcbnew.VECTOR2I(MM(0.65), MM(0.65)))
for nm, x, y, drill, size in vias:
    v = pcbnew.PCB_VIA(board)
    v.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))
    v.SetDrill(MM(drill)); v.SetWidth(MM(size))
    v.SetNet(net(nm)); v.SetLocked(True)
    board.Add(v)


def edge(x0, y0, x1, y1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetStart(pcbnew.VECTOR2I(MM(x0), MM(y0)))
    s.SetEnd(pcbnew.VECTOR2I(MM(x1), MM(y1)))
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(MM(0.1))
    board.Add(s)


for a, b in [((0, 0), (W, 0)), ((W, 0), (W, H)), ((W, H), (0, H)), ((0, H), (0, 0))]:
    edge(a[0], a[1], b[0], b[1])
for (x0, y0, x1, y1) in slots:
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_RECT)
    s.SetStart(pcbnew.VECTOR2I(MM(x0 - 0.5), MM(y0)))
    s.SetEnd(pcbnew.VECTOR2I(MM(x1 + 0.5), MM(y1)))
    s.SetLayer(pcbnew.Edge_Cuts)
    s.SetWidth(MM(0.1))
    board.Add(s)


def zone(netname, layer, pts, name, prio=0, clr=0.3):
    z = pcbnew.ZONE(board)
    z.SetLayer(layer)
    z.SetNet(net(netname))
    z.SetZoneName(name)
    o = z.Outline(); o.NewOutline()
    for x, y in pts:
        o.Append(MM(x), MM(y))
    z.SetLocalClearance(MM(clr))
    z.SetMinThickness(MM(0.25))
    z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
    z.SetThermalReliefGap(MM(0.3))
    z.SetThermalReliefSpokeWidth(MM(0.4))
    z.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_ALWAYS)
    z.SetAssignedPriority(prio)
    board.Add(z)


# In1: GND_M (Netzseite) erst ab 8 mm hinter der Insel; GND_K auf der Insel (In1 + B.Cu)
zone("GND_M", pcbnew.In1_Cu, [(18.0, 0.3), (W - 0.3, 0.3), (W - 0.3, H - 0.3), (18.0, H - 0.3)], "GND_M_In1")
zone("GND_M", pcbnew.F_Cu, [(18.0, 0.3), (W - 0.3, 0.3), (W - 0.3, H - 0.3), (18.0, H - 0.3)], "GND_M_F")
for lay in (pcbnew.In1_Cu, pcbnew.B_Cu):
    zone("GND_K", lay, [(0.3, 2.0), (ISL_E, 2.0), (ISL_E, H - 0.3), (0.3, H - 0.3)], "GND_K_Insel", prio=1)

# In1 (GND_M = N) unter den Netzleitungen des Netzteils (L_SUP, L_F, L_NTC) aussparen, siehe docs/sicherheit.md
import hv_aussparung
hv_aussparung.anwenden(board)
pcbnew.SaveBoard(OUT, board)
json.dump({"keep": keep, "keep_top": keep_top, "chan": chan, "hallcap": hallcap, "island": [r for r in isl]}, open(OUT + ".map.json", "w"))
print("gespeichert", OUT, len(comps), "Bauteile")
