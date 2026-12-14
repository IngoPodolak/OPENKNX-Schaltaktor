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
LCSC = {  # geprueft am 14.12.2026 gegen LCSC/JLCPCB: Nummer, Hinweis
    '220u 25V': ('C131124', 'Elko 220 µF 25 V, 8 × 10,2 mm (Ersatz C82007)'),
    '10u 25V': ('C13585', '10 µF 50 V X5R 1206'),
    '100n': ('C14663', '100 nF 50 V X7R 0603'),
    '22u': ('C12891', '22 µF 25 V X5R 1206'),
    '1u': ('C15849', '1 µF 0603'),
    '470n': ('C1623', '470 nF 25 V X7R 0603'),
    '10u X5R': ('C19702', '10 µF X5R 0603'),
    '33n C0G': ('C106856', '33 nF 50 V X7R 0603 – C0G ist in 0603 nicht lieferbar; Filter liegt bei 4,8 kHz, Dielektrikum ohne Einfluss auf die Messung'),
    '6.8u 2A': ('C341033', 'YJYCOIN YNR5040-6R8M 6,8 µH 2,5 A, 5 × 5 mm'),
    '0R (Kennung Schaltaktor)': ('C21189', '0 Ω 0603'),
    '470k': ('C23178', '470 kΩ 1 % 0603'),
    '10k': ('C25804', '10 kΩ 1 % 0603'),
    '4.7k': ('C23162', '4,7 kΩ 1 % 0603'),
    '560k 1%': ('C23203', '560 kΩ 1 % 0603'),
    '510R 0.1%': ('C666888', 'FH TD03G5110BT 511 Ω 0,1 % 25 ppm – 510 Ω gibt es in 0,1 % nicht; die Firmware rechnet mit 511 Ω'),
    '33k 0.1%': ('C327457', 'FH TD03G3302BT 33 kΩ 0,1 %'),
    '1k 0.1%': ('C666921', 'FH TD03G1001BT 1 kΩ 0,1 %'),
    'AP63203WU-7': ('C780769', 'Diodes AP63203WU-7'),
    'CA-IS3762LW (oder ISO7762FDWR)': ('C528660', 'Chipanalog CA-IS3762LW (Ersatz TI ISO7762FDWR C5216457)'),
    '74LVC1G123DCUR': ('C352969', 'TI SN74LVC1G123DCUR (Ersatz Nexperia 74LVC1G123DC,125 C77273, gleiches Gehäuse)'),
    '74LVC1G04GW': ('C10237', 'Nexperia 74LVC1G04GW,125'),
    '74HC595PW': ('C5948', 'Nexperia 74HC595PW,118'),
    'ULN2003APWR': ('C126289', 'TI ULN2003APWR'),
    '74LVC1G08GW': ('C12512', 'Nexperia 74LVC1G08GW,125'),
    'BL0942 (TSSOP-14)': ('C2909509', 'Shanghai Belling BL0942, TSSOP-14'),
    'T 1A 250V (Littelfuse 0443001)': ('C95352', 'Littelfuse 0443001.DR, 1 A träge 250 V'),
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
