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
PATS = sys.argv[3].split(",") if len(sys.argv) > 3 else ["*"]
W, H = int(round(SRC["W"] / G)) + 1, int(round(SRC["H"] / G)) + 1
LAY = {"B": 0, "I2": 1}
HVP = ("LIN_", "LS_", "LOUT_", "UA_", "UB_", "UC_")
HVN = ("L_SUP", "L_F", "L_NTC")
SELV = ("KNX+", "GND_K", "+3V3_F", "+5V_F", "1WIRE", "BASE_ID")
ishv = lambda n: n.startswith(HVP) or n in HVN
isselv = lambda n: n in SELV or n.startswith("F_")
TRK, CLR, VIA_D = 0.2, 0.15, 0.6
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
                if 0 <= x < W and 0 <= y < H and (x * G - px) ** 2 + (y * G - py) ** 2 <= r * r + 1e-9:
                    out.append(y * W + x)
    return np.unique(np.array(out, np.int64))

def disk(x, y, r):
    return seg(x, y, x, y, 2 * r)

def put(net, lay, cells, routable=True):
    k = nid(net)
    own[lay].ravel()[cells] = k
    if routable:
        items.setdefault(net, []).append([(lay, cells)])

for p in SRC["pads"]:
    bb = p["bb"]
    c = rect(bb[0] - G / 2, bb[1] - G / 2, bb[2] + G / 2, bb[3] + G / 2)     # Hindernis: eher zu gross
    ct = disk(p["c"][0], p["c"][1], max(p["r"] - 0.05, 0.1)) if p["th"] else rect(*bb)   # Anschlussflaeche: sicher im Kupfer
    k = nid(p["net"])
    parts = []
    for l in p["lay"]:
        if l in LAY:
            own[LAY[l]].ravel()[c] = k
            parts.append((LAY[l], ct))
        else:
            (fhv if ishv(p["net"]) else fany).ravel()[c] = True
    if not p["th"] and "B" in p["lay"]:
        smdB.ravel()[c] = True
    if parts and p["net"]:
        items.setdefault(p["net"], []).append(parts)
for t in SRC["tracks"]:
    c = seg(*t["p"], t["w"])
    if t["lay"] in LAY:
        put(t["net"], LAY[t["lay"]], c)
    elif t["lay"] == "F":
        (fhv if ishv(t["net"]) else fany).ravel()[c] = True
for v in SRC["vias"]:
    c = disk(v["x"], v["y"], v["d"] / 2 + G / 2)
    k = nid(v["net"])
    own[0].ravel()[c] = k; own[1].ravel()[c] = k
    fany.ravel()[c] = True
    items.setdefault(v["net"], []).append([(0, c), (1, c)])
for r in SRC["keepF"]:
    fkeep.ravel()[rect(*r)] = True

def dist(mask):
    return ndi.distance_transform_edt(~mask) * G

hvid = np.array([k for n, k in ids.items() if ishv(n)], np.int16)
hvd = [dist(np.isin(own[l], hvid)) for l in (0, 1)]
hv_trk = [d < R_HV for d in hvd]
via_static = (hvd[0] >= R_HVV) & (hvd[1] >= R_HVV) & (dist(fkeep) >= VIA_D / 2 + 0.05) & (dist(fhv) >= R_HVV) \
    & (dist(smdB) >= VIA_D / 2 + 0.15)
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

todo = [n for n in items if not ishv(n) and n != "GND_K" and len(items[n]) > 1
        and any(fnmatch.fnmatchcase(n, p) for p in PATS)]
FIRST = set(os.environ.get("FIRST", "").split(","))
todo.sort(key=lambda n: (0 if n in FIRST else 1, prio(n), span(n)))
path = np.zeros(400000, np.int32)
N = W * H
t0 = time.time()
ST = np.array([0, 1, -1, W, -W], np.int64)
own_static = own.copy()
fany_static = fany.copy()
routed = {}          # Netz -> {"cells": [(Lage, Zellen)], "tracks": [...], "vias": [...], "fcells": [...]}
ZERO = np.zeros(2 * N, np.uint8)
LC = np.array([0, 2], np.int32)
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
        if soft:        # fest: Pads, Vorgaben und verlegte Versorgungsnetze (die werden nie verdraengt)
            o = ((own_static[l] != 0) | (PEN_LUT[own[l]] == 140)) & (own[l] != k) & (own[l] != 0)
        else:
            o = (own[l] != 0) & (own[l] != k)
        d = dist(o)
        dd.append(d)
        bl = (d < R_TRK) | hv_trk[l] | zone
        bl &= ~(own[l] == k)
        blocked[l] = bl
        if soft:
            ro = (own[l] != 0) & (own[l] != k) & (own_static[l] != own[l])
            cls = PEN_LUT[own[l]]
            for pv in (25, 70):            # lokale Netze billig, Busse teurer zu verdraengen
                m = ro & (cls == pv)
                if m.any():
                    pen[l] = np.maximum(pen[l], (dist(m) < R_TRK) * np.uint8(pv))
    fa = fany_static if soft else fany
    viaok = (via_static & (dd[0] >= R_VIA) & (dd[1] >= R_VIA) & (dist(fa) >= R_VIA) & ~zone).astype(np.uint8)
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
        for i, it in enumerate(its):
            if len(it) > 1 or it[0][0] == 1:
                add(i)
        vb = viaok.astype(bool)
        for i, it in enumerate(its):
            if intree[i]:
                continue
            if any(tree[l].ravel()[c].any() for l, c in it):
                add(i); continue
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
                continue
            mark(*emit(net, k, n, tree, blocked))
            add(i)
    else:
        add(max(range(len(its)), key=lambda i: sum(len(c) for _, c in its[i])))
        while True:
            ch = True
            while ch:
                ch = False
                for i, it in enumerate(its):
                    if not intree[i] and any(tree[l].ravel()[c].any() for l, c in it):
                        add(i); ch = True
            rest = [i for i in range(len(its)) if not intree[i]]
            if not rest:
                break
            dst = np.zeros((2, H, W), np.uint8)
            for i in rest:
                for l, c in its[i]:
                    dst[l].ravel()[c] = 1
            n = lib.route(W, H, blocked.reshape(-1), viaok.reshape(-1), tree.reshape(-1), dst.reshape(-1), path,
                          len(path), 300, LC, pen.reshape(-1))
            if n < 0:
                nfail = len(rest)
                break
            mark(*emit(net, k, n, tree, blocked))
    victims = set()
    if soft:
        rt = int(np.ceil(R_TRK / G)); rv = int(np.ceil(R_VIA / G))
        for l in (0, 1):
            m = ndi.binary_dilation(used[l], iterations=rt + 1) | ndi.binary_dilation(usedv, iterations=rv + 2)
            ro = m & (own[l] != 0) & (own[l] != k) & (own_static[l] != own[l]) & (PEN_LUT[own[l]] != 140)
            for v in np.unique(own[l][ro]):
                victims.add(int(v))
    return nfail, victims


names = {v: n for n, v in ids.items()}
PEN_LUT = np.zeros(32768, np.uint8)
for n_, v_ in ids.items():
    if n_ in items:
        PEN_LUT[v_] = 140 if (n_.startswith("+") or n_ in ("GND_M", "N")) else (70 if len(items[n_]) > 6 else 25)
queue = list(todo)
rips = {}
fail = {}
MAXRIP = int(os.environ.get("MAXRIP", "6"))
step = 0
while queue:
    net = queue.pop(0)
    step += 1
    unroute(net)
    nf, _ = route_net(net)
    if nf and rips.get(net, 0) < MAXRIP:
        unroute(net)
        rips[net] = rips.get(net, 0) + 1
        nf, vic = route_net(net, soft=True)
        vn = [names[v] for v in vic if v in names and names[v] in routed]
        for v in vn:
            unroute(v)
            fail.pop(v, None)
            queue.insert(0, v) if prio(v) < 2 else queue.append(v)
        if vn or nf:
            print("%4d %-9s offen %d, verdraengt %s  %.0fs" % (step, net, nf, vn[:6], time.time() - t0), flush=True)
    if nf:
        fail[net] = nf
    else:
        fail.pop(net, None)
    if step > 12 * len(todo):
        print("Abbruch: zu viele Schritte"); break
res = {"tracks": [t for r in routed.values() for t in r["tracks"]], "vias": [v for r in routed.values() for v in r["vias"]],
       "fail": fail}
json.dump(res, open(sys.argv[2], "w"))
print("Bahnen", len(res["tracks"]), "Vias", len(res["vias"]), "offen", sum(fail.values()), fail)
