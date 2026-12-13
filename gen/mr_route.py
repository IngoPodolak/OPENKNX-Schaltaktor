"""Rasterrouter Schritt 2: verdrahtet die Kleinspannungsnetze der Basis auf B.Cu und In2.Cu.
   mr_route.py <geometrie.json> <ergebnis.json> [Netzmuster,...]
Raster 0,1 mm. Abstaende: 0,15 mm Signal, 3,0 mm zu Netzspannung, Durchkontaktierungen nur ausserhalb der
Sperrflaechen der Lastbahnen (F.Cu). SELV-Insel (x < 10) und Netzseite (x > 18) bleiben getrennt.
"""
import sys, json, ctypes, os, fnmatch, time
import numpy as np
from scipy import ndimage as ndi

G = 0.1
SRC = json.load(open(sys.argv[1]))
for _p in SRC["pads"]:          # KiCad liefert z. B. 130.699999: auf 0,1 um runden, sonst faellt eine Rasterzelle weg
    _p["bb"] = [round(v, 4) for v in _p["bb"]]; _p["c"] = [round(v, 4) for v in _p["c"]]
for _t in SRC["tracks"]:
    _t["p"] = [round(v, 4) for v in _t["p"]]
for _v in SRC["vias"]:
    _v["x"], _v["y"] = round(_v["x"], 4), round(_v["y"], 4)
PATS = sys.argv[3].split(",") if len(sys.argv) > 3 else ["*"]
W, H = int(round(SRC["W"] / G)) + 1, int(round(SRC["H"] / G)) + 1
LAY = {"B": 0, "I2": 1}
HVP = ("LIN_", "LS_", "LOUT_", "UA_", "UB_", "UC_")
HVN = ("L_SUP", "L_F", "L_NTC")
SELV = ("KNX+", "GND_K", "+3V3_F", "+5V_F", "1WIRE", "BASE_ID")
ishv = lambda n: n.startswith(HVP) or n in HVN
isselv = lambda n: n in SELV or n.startswith("F_")
TRK, CLR, VIA_D = 0.2, float(os.environ.get("CLR", "0.2")), 0.6   # 0,2 mm: Grenze von JLCPCB bei 2 oz Kupfer
R_TRK = CLR + TRK / 2 + 0.05          # Abstand Bahnmitte - fremdes Kupfer; Pads und Vias werden um G/2 vergroessert gerastert
R_VIA = CLR + VIA_D / 2 + 0.05
R_HV, R_HVV = 3.0 + TRK / 2 + 0.1, 3.0 + VIA_D / 2 + 0.1

lib = ctypes.CDLL(os.path.join(os.path.dirname(os.path.abspath(__file__)), "mr_core.so"))
u8p = np.ctypeslib.ndpointer(np.uint8, flags="C_CONTIGUOUS")
i32p = np.ctypeslib.ndpointer(np.int32, flags="C_CONTIGUOUS")
lib.route.argtypes = [ctypes.c_int, ctypes.c_int, u8p, u8p, u8p, u8p, i32p, ctypes.c_int, ctypes.c_int, i32p, u8p]
lib.route.restype = ctypes.c_int

ids = {}
def nid(n):
    if not n:
        return 30000
    return ids.setdefault(n, len(ids) + 1)

own = np.zeros((2, H, W), np.int16)       # Netz-Nr. des Kupfers je Lage
fany = np.zeros((H, W), bool)             # F.Cu: Kleinspannungskupfer
fhv = np.zeros((H, W), bool)              # F.Cu: Netzspannungskupfer ausserhalb der Sperrflaechen
fkeep = np.zeros((H, W), bool)            # F.Cu: Sperrflaechen der Lastbahnen (schon mit 3,05 mm Zuschlag)
smdB = np.zeros((H, W), bool)
items = {}                                # Netz -> Liste von (Lage, flache Indizes)
irefs = {}

def rect(x0, y0, x1, y1):
    ix0, ix1 = max(0, int(np.ceil(x0 / G - 1e-6))), min(W - 1, int(np.floor(x1 / G + 1e-6)))
    iy0, iy1 = max(0, int(np.ceil(y0 / G - 1e-6))), min(H - 1, int(np.floor(y1 / G + 1e-6)))
    if ix1 < ix0 or iy1 < iy0:
        ix0 = ix1 = min(W - 1, max(0, int(round((x0 + x1) / 2 / G))))
        iy0 = iy1 = min(H - 1, max(0, int(round((y0 + y1) / 2 / G))))
    yy, xx = np.mgrid[iy0:iy1 + 1, ix0:ix1 + 1]
    return (yy.ravel() * W + xx.ravel()).astype(np.int64)

def seg(x0, y0, x1, y1, w):
    n = max(1, int(np.hypot(x1 - x0, y1 - y0) / (G / 2)))
    r = max(w / 2, G * 0.71)
    k = int(np.ceil(r / G))
    out = []
    for i in range(n + 1):
        px, py = x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n
        cx, cy = int(round(px / G)), int(round(py / G))
        for dy in range(-k, k + 1):
            for dx in range(-k, k + 1):
                x, y = cx + dx, cy + dy
                if 0 <= x < W and 0 <= y < H and (x * G - px) ** 2 + (y * G - py) ** 2 <= r * r + 1e-6:
                    out.append(y * W + x)
    return np.unique(np.array(out, np.int64))

def disk(x, y, r):
    return seg(x, y, x, y, 2 * r)

def put(net, lay, cells, routable=True):
    k = nid(net)
    own[lay].ravel()[cells] = k
    if routable:
        items.setdefault(net, []).append([(lay, cells)])

trk = np.zeros((2, H, W), np.int16)       # nur Bahnen und verlegte Vias (fuer die Abstandsberechnung per Distanzfeld)
PADS = [[], []]                           # je Lage: (Rechteck, Netz-Nr.) aller Pads und vorhandenen Vias -> exakter Abstand
for p in SRC["pads"]:
    bb = p["bb"]
    c = rect(*bb)
    ct = disk(p["c"][0], p["c"][1], max(p["r"] - 0.05, 0.1)) if p["th"] else c     # Anschlussflaeche: sicher im Kupfer
    k = nid(p["net"])
    parts = []
    for l in p["lay"]:
        if l in LAY:
            own[LAY[l]].ravel()[c] = k
            PADS[LAY[l]].append((bb, k))
            parts.append((LAY[l], ct))
        else:
            (fhv if ishv(p["net"]) else fany).ravel()[c] = True
    if not p["th"] and "B" in p["lay"]:
        smdB.ravel()[c] = True
    if parts and p["net"]:
        items.setdefault(p["net"], []).append(parts)
        irefs.setdefault(p["net"], {})[len(items[p["net"]]) - 1] = p["ref"] + "." + p["num"]
ownpad = own.copy()          # Belegung nur durch Pads (vor den Bahnen)
for t in SRC["tracks"]:
    c = seg(*t["p"], t["w"] + G)          # vorhandene Bahnen liegen nicht im Raster: eher zu breit rastern
    if t["lay"] in LAY:
        put(t["net"], LAY[t["lay"]], c)
        trk[LAY[t["lay"]]].ravel()[c] = nid(t["net"])
    elif t["lay"] == "F":
        (fhv if ishv(t["net"]) else fany).ravel()[c] = True
for v in SRC["vias"]:
    c = disk(v["x"], v["y"], v["d"] / 2)
    k = nid(v["net"])
    own[0].ravel()[c] = k; own[1].ravel()[c] = k
    r_ = v["d"] / 2
    for l in (0, 1):
        PADS[l].append(([v["x"] - r_, v["y"] - r_, v["x"] + r_, v["y"] + r_], k))
    (fhv if ishv(v["net"]) else fany).ravel()[c] = True
    items.setdefault(v["net"], []).append([(0, c), (1, c)])


def exact(margin):
    """Zellen, deren Mitte naeher als margin an einem Pad liegt: Netz-Nr. je Zelle und Merker 'mehrere Netze'"""
    oe = np.zeros((2, H, W), np.int16)
    mu = np.zeros((2, H, W), bool)
    for l in (0, 1):
        for (x0, y0, x1, y1), k in PADS[l]:
            ix0, ix1 = max(0, int((x0 - margin) / G)), min(W - 1, int((x1 + margin) / G) + 1)
            iy0, iy1 = max(0, int((y0 - margin) / G)), min(H - 1, int((y1 + margin) / G) + 1)
            X = np.arange(ix0, ix1 + 1) * G
            Y = np.arange(iy0, iy1 + 1) * G
            dx = np.maximum(np.maximum(x0 - X, X - x1), 0)[None, :]
            dy = np.maximum(np.maximum(y0 - Y, Y - y1), 0)[:, None]
            sel = np.hypot(dx, dy) < margin - 1e-4
            sub = oe[l, iy0:iy1 + 1, ix0:ix1 + 1]
            mu[l, iy0:iy1 + 1, ix0:ix1 + 1] |= sel & (sub != 0) & (sub != k)
            sub[sel & (sub == 0)] = k
    return oe, mu


# Fluchtweg: Pins von Bausteinen, deren Netz in diesem Durchgang NICHT verlegt wird, bekommen nach aussen einen
# reservierten Streifen - sonst bauen die zuerst verlegten lokalen Netze die Bus- und Versorgungspins zu
ESC = float(os.environ.get("ESC", "0"))
ESCX = os.environ["ESCX"].split(",") if os.environ.get("ESCX") else PATS      # Netze ohne Fluchtweg
if ESC > 0:
    cen = {}
    for p in SRC["pads"]:
        cen.setdefault(p["ref"], []).append(p["c"])
    npad = {r: len(v) for r, v in cen.items()}
    cen = {r: (sum(c[0] for c in v) / len(v), sum(c[1] for c in v) / len(v)) for r, v in cen.items()}
    for p in SRC["pads"]:
        if npad[p["ref"]] != 16:          # nur Register und Spulentreiber (16 Pins) - dort ist es eng
            continue
        if p["th"] or not p["ref"].startswith("U") or not p["net"] or ishv(p["net"]) or "B" not in p["lay"]:
            continue
        if any(fnmatch.fnmatchcase(p["net"], q) for q in ESCX):
            continue
        x0, y0, x1, y1 = p["bb"]
        cx, cy = cen[p["ref"]]
        if (x1 - x0) >= (y1 - y0):
            bb = [x1, y0, x1 + ESC, y1] if p["c"][0] > cx else [x0 - ESC, y0, x0, y1]
        else:
            bb = [x0, y1, x1, y1 + ESC] if p["c"][1] > cy else [x0, y0 - ESC, x1, y0]
        PADS[0].append((bb, nid(p["net"])))
PE_T, PM_T = exact(CLR + TRK / 2)         # Bahnmitte zu Pad
PE_V, PM_V = exact(CLR + VIA_D / 2)       # Via-Mitte zu Pad
for r in SRC["keepF"]:
    fkeep.ravel()[rect(*r)] = True

def dist(mask):
    return ndi.distance_transform_edt(~mask) * G

hvid = np.array([k for n, k in ids.items() if ishv(n)], np.int16)
hvd = [dist(np.isin(own[l], hvid)) for l in (0, 1)]
hv_trk = [d < R_HV for d in hvd]
via_static = (hvd[0] >= R_HVV) & (hvd[1] >= R_HVV) & (dist(fkeep) >= VIA_D / 2 + 0.05) & (dist(fhv) >= R_HVV) \
    & (dist(smdB) >= VIA_D / 2 + CLR)
xs = np.arange(W) * G
ys = np.arange(H) * G
edge = np.zeros((H, W), bool)
edge[:, xs < 0.6] = True; edge[:, xs > SRC["W"] - 0.6] = True
edge[ys < 0.6, :] = True; edge[ys > SRC["H"] - 0.6, :] = True
zone_m = edge | (xs < 18.0)[None, :]
zone_k = edge | (xs > 10.0)[None, :]

PRIO = [int(v) for v in os.environ.get("PRIO", "0,2,1,1,1").split(",")]   # Bus, lokal, +12V, +3V3, GND


def prio(n):
    its = items[n]
    if n in ("GND_M", "N"):
        return PRIO[4]
    if n == "+3V3_M":
        return PRIO[3]
    if n == "+12V_M":
        return PRIO[2]
    return PRIO[0] if len(its) > 6 else PRIO[1]


def span(n):
    cs = np.concatenate([c for it in items[n] for _, c in it])
    return (cs % W).max() - (cs % W).min() + (cs // W).max() - (cs // W).min()

todo = [n for n in items if not ishv(n) and len(items[n]) > 1
        and any(fnmatch.fnmatchcase(n, p) for p in PATS)]
FIRST = set(os.environ.get("FIRST", "").split(","))
todo.sort(key=lambda n: (0 if n in FIRST else 1, prio(n), span(n)))
path = np.zeros(400000, np.int32)
N = W * H
t0 = time.time()
ST = np.array([0, 1, -1, W, -W], np.int64)
own_static = own.copy()
trk_static = trk.copy()
fany_static = fany.copy()
routed = {}          # Netz -> {"cells": [(Lage, Zellen)], "tracks": [...], "vias": [...], "fcells": [...]}
ZERO = np.zeros(2 * N, np.uint8)
LC = np.array([0, 2], np.int32)
LCALL = np.array([int(v) for v in os.environ["LCALL"].split(",")], np.int32) if os.environ.get("LCALL") else None   # Lagenkosten fuer alle Netze
LCB = np.array([3, 0], np.int32)        # lange Busnetze bevorzugt auf In2, damit B.Cu zwischen den Bausteinen frei bleibt
DISK3 = ndi.generate_binary_structure(2, 1)


def unroute(net):
    r = routed.pop(net, None)
    if not r:
        return
    k = nid(net)
    for l, c in r["cells"]:
        o = own[l].ravel()
        sel = c[(o[c] == k) & (own_static[l].ravel()[c] != k)]
        o[sel] = 0
        tq = trk[l].ravel()
        sel = c[(tq[c] == k) & (trk_static[l].ravel()[c] != k)]
        tq[sel] = 0
    for c in r["fcells"]:
        fany.ravel()[c] = fany_static.ravel()[c]


def emit(net, k, n, tree, blocked):
    """Pfad (path[:n]) als Bahnen/Vias ablegen und in Belegung und Baum eintragen"""
    r = routed.setdefault(net, {"cells": [], "tracks": [], "vias": [], "fcells": []})
    nodes = path[:n][::-1].copy()
    lay, cell = nodes // N, nodes % N
    for l in (0, 1):
        c = cell[lay == l]
        if len(c):
            cc = np.unique((c[:, None] + ST[None, :]).ravel())
            cc = cc[(cc >= 0) & (cc < N)]
            free = cc[(own[l].ravel()[cc] == 0) | (own[l].ravel()[cc] == k)]
            own[l].ravel()[free] = k
            trk[l].ravel()[free] = k
            r["cells"].append((l, free))
            tree[l].ravel()[c] = 1
            blocked[l].ravel()[free] = 0
    pts = [(int(c % W) * G, int(c // W) * G, int(l)) for l, c in zip(lay, cell)]
    i = 0
    while i < len(pts) - 1:
        x0, y0, l0 = pts[i]
        x1, y1, l1 = pts[i + 1]
        if l1 != l0:
            r["vias"].append({"net": net, "x": round(x0, 3), "y": round(y0, 3)})
            vc = disk(x0, y0, VIA_D / 2 + G / 2)
            for l in (0, 1):
                own[l].ravel()[vc] = k
                trk[l].ravel()[vc] = k
                r["cells"].append((l, vc))
            fany.ravel()[vc] = True
            r["fcells"].append(vc)
            i += 1
            continue
        dxy = (round(x1 - x0, 3), round(y1 - y0, 3))
        j = i + 1
        while j < len(pts) - 1 and pts[j + 1][2] == l0 and \
                (round(pts[j + 1][0] - pts[j][0], 3), round(pts[j + 1][1] - pts[j][1], 3)) == dxy:
            j += 1
        r["tracks"].append({"net": net, "lay": "B" if l0 == 0 else "I2",
                            "p": [round(x0, 3), round(y0, 3), round(pts[j][0], 3), round(pts[j][1], 3)], "w": TRK})
        i = j
    return lay, cell


def route_net(net, soft=False):
    """Netz verlegen. soft: fremde verlegte Bahnen duerfen (teuer) durchquert werden -> Rueckgabe der Opfer-Netze"""
    k = nid(net)
    its = items[net]
    zone = zone_k if isselv(net) else zone_m
    blocked = np.zeros((2, H, W), np.uint8)
    pen = np.zeros((2, H, W), np.uint8)
    dd = []
    for l in (0, 1):
        if soft:        # fest: Vorgaben und verlegte Versorgungsnetze (die werden nie verdraengt)
            o = ((trk_static[l] != 0) | (PEN_LUT[trk[l]] == 140)) & (trk[l] != k) & (trk[l] != 0)
        else:
            o = (trk[l] != 0) & (trk[l] != k)
        d = dist(o)
        dd.append(d)
        padblk = ((PE_T[l] != 0) & (PE_T[l] != k)) | PM_T[l]
        bl = (d < R_TRK) | hv_trk[l] | zone
        bl &= ~(own[l] == k)
        bl |= padblk & ~(ownpad[l] == k)
        blocked[l] = bl
        if soft:
            ro = (trk[l] != 0) & (trk[l] != k) & (trk_static[l] != trk[l])
            cls = PEN_LUT[trk[l]]
            for pv in (25, 70):            # lokale Netze billig, Busse teurer zu verdraengen
                m = ro & (cls == pv)
                if m.any():
                    pen[l] = np.maximum(pen[l], (dist(m) < R_TRK) * np.uint8(pv))
    fa = fany_static if soft else fany
    padv = ~(((PE_V[0] != 0) & (PE_V[0] != k)) | PM_V[0] | ((PE_V[1] != 0) & (PE_V[1] != k)) | PM_V[1])
    viaok = (via_static & padv & (dd[0] >= R_VIA) & (dd[1] >= R_VIA) & (dist(fa) >= R_VIA) & ~zone).astype(np.uint8)
    tree = np.zeros((2, H, W), np.uint8)
    intree = [False] * len(its)
    used = [np.zeros((H, W), bool), np.zeros((H, W), bool)]
    usedv = np.zeros((H, W), bool)

    def add(i):
        intree[i] = True
        for l, c in its[i]:
            tree[l].ravel()[c] = 1

    def mark(lay, cell):
        for l in (0, 1):
            used[l].ravel()[cell[lay == l]] = True
        ch = np.nonzero(lay[1:] != lay[:-1])[0]
        usedv.ravel()[cell[ch]] = True

    nfail = 0
    if net == "GND_M":      # jedes SMD-Pad braucht nur den Weg zur naechsten Durchkontaktierung (In1 = Masseflaeche)
        del gndfail[:]
        for i, it in enumerate(its):
            if len(it) > 1 or it[0][0] == 1:
                add(i)
        vb = viaok.astype(bool)
        for i, it in enumerate(its):
            if intree[i]:
                continue
            ch = True
            while ch:                   # alles, was ueber vorhandene Bahnen schon an einer Durchkontaktierung haengt
                ch = False
                for i2, it2 in enumerate(its):
                    if not intree[i2] and any(tree[l].ravel()[c].any() for l, c in it2):
                        add(i2); ch = True
            if intree[i]:
                continue
            srcm = np.zeros((2, H, W), np.uint8)
            for l, c in it:
                srcm[l].ravel()[c] = 1
            dst = tree.copy()
            dst[1] |= vb
            dst[0] &= ~srcm[0]
            n = lib.route(W, H, blocked.reshape(-1), viaok.reshape(-1), srcm.reshape(-1), dst.reshape(-1), path,
                          len(path), 60, LC, pen.reshape(-1))
            if n < 0:
                nfail += 1
                gndfail.append(irefs.get(net, {}).get(i, "?"))
                continue
            mark(*emit(net, k, n, tree, blocked))
            add(i)
    else:
        start_i = max(range(len(its)), key=lambda i: sum(len(c) for _, c in its[i]))
        add(start_i)
        tree_n, restarts, iso_start = 1, 0, []
        while True:
            ch = True
            while ch:
                ch = False
                for i, it in enumerate(its):
                    if not intree[i] and any(tree[l].ravel()[c].any() for l, c in it):
                        if net in DBG:
                            print("DBG", net, "Teil", i, [(l, len(c), int(c[0]) % W * G, int(c[0]) // W * G) for l, c in it],
                                  "beruehrt Baum; Baumzellen", int(tree.sum()), "Start", start_i, flush=True)
                        add(i); ch = True
            rest = [i for i in range(len(its)) if not intree[i]]
            if not rest:
                if iso_start:           # ein eingeschlossener Startpunkt bleibt offen - nicht als fertig melden
                    nfail = len(iso_start)
                    failrefs[net] = iso_start[:8]
                break
            dst = np.zeros((2, H, W), np.uint8)
            for i in rest:
                for l, c in its[i]:
                    dst[l].ravel()[c] = 1
            n = lib.route(W, H, blocked.reshape(-1), viaok.reshape(-1), tree.reshape(-1), dst.reshape(-1), path,
                          len(path), 300, LCALL if LCALL is not None else (LCB if len(its) > 6 else LC), pen.reshape(-1))
            if n < 0:
                if tree_n == 1 and len(rest) > 1 and restarts < 3:
                    # der Startpunkt ist eingeschlossen: als offen zaehlen und von einem anderen Teil aus weitermachen
                    restarts += 1
                    iso_start.append(irefs.get(net, {}).get(start_i, "Bahn/Via"))
                    tree[:] = 0
                    start_i = max(rest, key=lambda i: sum(len(c) for _, c in its[i]))
                    add(start_i)
                    continue
                nfail = len(rest) + len(iso_start) - (1 if iso_start else 0)
                failrefs[net] = ([irefs.get(net, {}).get(i, "Bahn/Via") for i in rest] + iso_start)[:8]
                break
            tree_n += 1
            mark(*emit(net, k, n, tree, blocked))
    if net in DBG:
        print("DBG", net, "soft", soft, "items", len(its), "nfail", nfail, "tracks", len(routed.get(net, {}).get("tracks", [])), flush=True)
    victims = set()
    if soft:
        rt = int(np.ceil(R_TRK / G)); rv = int(np.ceil(R_VIA / G))
        for l in (0, 1):
            m = ndi.binary_dilation(used[l], iterations=rt + 1) | ndi.binary_dilation(usedv, iterations=rv + 2)
            ro = m & (trk[l] != 0) & (trk[l] != k) & (trk_static[l] != trk[l]) & (PEN_LUT[trk[l]] != 140)
            for v in np.unique(trk[l][ro]):
                victims.add(int(v))
    return nfail, victims


gndfail = []
DBG = set(os.environ.get("DBG", "").split(","))
failrefs = {}
names = {v: n for n, v in ids.items()}
PEN_LUT = np.zeros(32768, np.uint8)
for n_, v_ in ids.items():
    if n_ in items:
        PEN_LUT[v_] = 140 if (n_.startswith("+") or n_ in ("GND_M", "N")) else (70 if len(items[n_]) > 6 else 25)
queue = list(todo)
rips = {}
fail = {}
MAXRIP = int(os.environ.get("MAXRIP", "14"))
step = 0
while queue:
    net = queue.pop(0)
    step += 1
    if net in DBG:
        print("DBG start", net, "step", step, flush=True)
    unroute(net)
    nf, _ = route_net(net)
    if nf and rips.get(net, 0) < MAXRIP:
        unroute(net)
        rips[net] = rips.get(net, 0) + 1
        nf, vic = route_net(net, soft=True)
        vn = [names[v] for v in vic if v in names and names[v] in routed]
        for v in vn:
            if v in DBG:
                print("DBG verdraengt", v, "durch", net, flush=True)
            unroute(v)
            fail.pop(v, None)
            queue.insert(0, v) if prio(v) < 2 else queue.append(v)
        if vn or nf:
            print("%4d %-9s offen %d, verdraengt %s  %.0fs" % (step, net, nf, vn[:6], time.time() - t0), flush=True)
    if nf:
        fail[net] = nf
    else:
        fail.pop(net, None)
        failrefs.pop(net, None)
    if step > 25 * len(todo):
        print("Abbruch: zu viele Schritte"); break
# Selbstpruefung: Mittellinien aller verlegten Bahnen gegen fremdes Kupfer
bad = {}
for net, r in routed.items():
    k = nid(net)
    for l in (0, 1):
        cs = [c for ll, c in r["cells"] if ll == l]
        if not cs:
            continue
        cs = np.unique(np.concatenate(cs))
        d = dist((trk[l] != 0) & (trk[l] != k)).ravel()[cs]
        if d.min() < CLR + 0.04:
            bad[net] = round(float(d.min()), 2)
if bad:
    print("ABSTAND zu klein:", bad)
res = {"tracks": [t for r in routed.values() for t in r["tracks"]], "vias": [v for r in routed.values() for v in r["vias"]],
       "fail": fail}
json.dump(res, open(sys.argv[2], "w"))
print("GND offen an:", sorted(gndfail))
print("offen an:", {n: failrefs.get(n) for n in fail if n != "GND_M"})
print("Bahnen", len(res["tracks"]), "Vias", len(res["vias"]), "offen", sum(fail.values()), fail)
