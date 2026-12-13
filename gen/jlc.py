"""BOM und CPL im JLCPCB-Format aus Platine + Positionsdatei. jlc.py <board.kicad_pcb> <pos.csv> <ausgabe-praefix>"""
import sys, csv, re, collections
pcb, pos, out = sys.argv[1:4]
t = open(pcb).read()
# Referenz, Wert, Footprint, Seite, THT?
fps = {}
for m in re.finditer(r'\(footprint "([^"]+)"(.*?)\n  \)', t, re.S):
    body = m.group(2)
    ref = re.search(r'(?:fp_text reference|property "Reference") "([^"]+)"', body)
    val = re.search(r'(?:fp_text value|property "Value") "([^"]+)"', body)
    if not ref:
        continue
    tht = "thru_hole" in body and " smd " not in body
    fps[ref.group(1)] = (val.group(1) if val else "", m.group(1).split(":")[-1], tht)
LCSC = {  # nur gepruefte Nummern; alle anderen bei der Bestellung im JLCPCB-Assistenten zuordnen
    "RP2040": "C2040", "CC6920BSO-30A": "C2880434", "BL0942 (TSSOP-14)": "C2909509", "1N4148WS": "C2128", "TYPE-C 16P LTH8.8 (USB-C stehend)": "C5187469", "CA-IS3762LW (oder ISO7762FDWR)": "C528660",
}
bom = collections.OrderedDict()
with open(pos) as f:
    rows = list(csv.DictReader(f))
cpl = []
for r in rows:
    ref = r["Ref"]
    v, fp, tht = fps.get(ref, (r["Val"], r["Package"], False))
    if ref.startswith("#") or tht:
        continue
    key = (v, fp)
    bom.setdefault(key, []).append(ref)
    rot = float(r["Rot"])
    cpl.append([ref, r["PosX"], r["PosY"], "Top" if r["Side"] == "top" else "Bottom", "%.0f" % rot])
with open(out + "-bom.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["Comment", "Designator", "Footprint", "LCSC Part #"])
    for (v, fp), refs in bom.items():
        lc = LCSC.get(v.split(" ")[0], LCSC.get(v, ""))
        w.writerow([v, ",".join(sorted(refs, key=lambda s: (re.sub(r"\d", "", s), int(re.sub(r"\D", "", s) or 0)))), fp, lc])
with open(out + "-cpl.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["Designator", "Mid X", "Mid Y", "Layer", "Rotation"])
    w.writerows(cpl)
print(out, "BOM-Positionen", len(bom), "Bauteile", len(cpl))
