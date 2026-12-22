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
LCSC = {  # geprueft am 22.12.2026 gegen LCSC/JLCPCB: Nummer, Hinweis
    '220u 25V': ('C2895286', 'Elko 220 µF 25 V, 8 × 10,2 mm'),
    '10u 25V': ('C13585', '10 µF 50 V X5R 1206'),
    '100n': ('C14663', '100 nF 50 V X7R 0603'),
    '22u': ('C12891', '22 µF 25 V X5R 1206'),
    '1u': ('C15849', '1 µF 0603'),
    '470n': ('C1623', '470 nF 25 V X7R 0603'),
    '10u X5R': ('C19702', '10 µF X5R 0603'),
    '33n X7R': ('C106856', '33 nF 50 V X7R 0603'),
    '6.8u 2A': ('C341033', 'YJYCOIN YNR5040-6R8M 6,8 µH 2,5 A, 5 × 5 mm'),
    '0R (Kennung Schaltaktor)': ('C21189', '0 Ω 0603'),
    '470k': ('C23178', '470 kΩ 1 % 0603'),
    '10k': ('C25804', '10 kΩ 1 % 0603'),
    '4.7k': ('C23162', '4,7 kΩ 1 % 0603'),
    '560k 1%': ('C137254', 'Yageo RC1206FR-07560KL 560 kΩ 1 % 1206, 200 V je Widerstand (0603 hält nur 75 V aus und passt nicht)'),
    '511R 0.1%': ('C861455', 'Yageo RT0603BRD07511RL 511 Ω 0,1 % 25 ppm (Ersatz C2989251)'),
    '33k 0.1%': ('C327457', 'FH TD03G3302BT 33 kΩ 0,1 %'),
    '1k 0.1%': ('C666921', 'FH TD03G1001BT 1 kΩ 0,1 %'),
    'AP63200WU-7': ('C2071868', 'Diodes AP63200WU-7, einstellbar (AP63203WU-7 nicht lieferbar)'),
    '31.6k 1% 0402': ('C11463', '31,6 kΩ 1 % 0402'),
    '10k 0402': ('C25744', '10 kΩ 1 % 0402'),
    'CA-IS3762LW (oder ISO7762FDWR)': ('C528660', 'Chipanalog CA-IS3762LW (Ersatz TI ISO7762FDWR C5216457)'),
    '74LVC1G123DCUR': ('C352969', 'TI SN74LVC1G123DCUR (Ersatz Nexperia 74LVC1G123DC,125 C77273, gleiches Gehäuse)'),
    '74LVC1G04GW': ('C10237', 'Nexperia 74LVC1G04GW,125'),
    '74HC595PW': ('C5948', 'Nexperia 74HC595PW,118'),
    'ULN2003APWR': ('C126289', 'TI ULN2003APWR'),
    '74LVC1G125GW': ('C52140430', '74LVC1G125GW, SOT-353'),
    'BL0942 (SSOP-10)': ('C2837510', 'Shanghai Belling BL0942, SSOP-10'),
    'T 1A 250V (JFC2410-1100TS)': ('C136380', 'JDT JFC2410-1100TS, 1 A träge 250 V, 2410 (6,1 × 2,5 mm)'),
    'CC6920BSO-30A': ('C2880434', 'Cross Chip CC6920BSO-30A'),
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
    w.writerow(["Comment", "Designator", "Footprint", "LCSC Part #", "Hinweis"])
    for (v, fp), refs in bom.items():
        lc, note = LCSC.get(v, ("", "ohne Nummer - im JLCPCB-Assistenten zuordnen"))
        w.writerow([v, ",".join(sorted(refs, key=lambda s: (re.sub(r"\d", "", s), int(re.sub(r"\D", "", s) or 0)))), fp, lc, note])
with open(out + "-cpl.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["Designator", "Mid X", "Mid Y", "Layer", "Rotation"])
    w.writerows(cpl)
print(out, "BOM-Positionen", len(bom), "Bauteile", len(cpl))
