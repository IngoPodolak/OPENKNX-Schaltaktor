"""Erzeugt die Projektbibliothek lib/aktor.kicad_sym mit den Bauteilen, die KiCad nicht mitbringt."""
import os

F = '(effects (font (size 1.27 1.27)))'


def sym(name, ref, value, fp, left, right, top=(), bottom=(), w=10.16, desc=""):
    n = max(len(left), len(right), 1)
    h = (n + 1) * 2.54
    top_y = h / 2
    out = []
    out.append('  (symbol "%s" (in_bom yes) (on_board yes)' % name)
    out.append('    (property "Reference" "%s" (at 0 %.2f 0) %s)' % (ref, top_y + 3.81, F))
    out.append('    (property "Value" "%s" (at 0 %.2f 0) %s)' % (value, top_y + 1.27, F))
    out.append('    (property "Footprint" "%s" (at 0 0 0) (effects (font (size 1.27 1.27)) hide))' % fp)
    out.append('    (property "Datasheet" "" (at 0 0 0) (effects (font (size 1.27 1.27)) hide))')
    out.append('    (property "Description" "%s" (at 0 0 0) (effects (font (size 1.27 1.27)) hide))' % desc)
    out.append('    (symbol "%s_0_1" (rectangle (start %.2f %.2f) (end %.2f %.2f) (stroke (width 0.254) (type default)) (fill (type background))))'
               % (name, -w / 2, top_y, w / 2, -top_y))
    out.append('    (symbol "%s_1_1"' % name)

    def pin(num, nm, typ, x, y, ang):
        return '      (pin %s line (at %.2f %.2f %d) (length 2.54) (name "%s" %s) (number "%s" %s))' % (
            typ, x, y, ang, nm, F, num, F)

    for i, p in enumerate(left):
        if p is None:
            continue
        num, nm, typ = p
        out.append(pin(num, nm, typ, -w / 2 - 2.54, top_y - 2.54 * (i + 1), 0))
    for i, p in enumerate(right):
        if p is None:
            continue
        num, nm, typ = p
        out.append(pin(num, nm, typ, w / 2 + 2.54, top_y - 2.54 * (i + 1), 180))
    out.append('    )')
    out.append('  )')
    return "\n".join(out)


P = "passive"
I = "input"
O = "output"
PI = "power_in"
PO = "power_out"
B = "bidirectional"

syms = []

# Hongfa HF163F-L16, 1 Form A, Doppelspule (L2), 24 x 10 x 15,7 mm. Spulenpins 1/2/3 (2 = gemeinsam, VOR BESTELLUNG PRUEFEN)
syms.append(sym("HF163F_L16", "K", "HF163F-L16/12-HT-L2", "aktor:Relay_Hongfa_HF163F-L16",
                left=[("2", "COIL+", P), ("3", "SET", P), ("1", "RESET", P)],
                right=[("4", "K4", P), None, ("5", "K5", P)], w=12.7,
                desc="Bistabiles Relais 16 A (max. 20 A), 192 A/1,2 ms, 12 V Doppelspule"))

syms.append(sym("CC6920BSO", "U", "CC6920BSO-30A", "Package_SO:SOIC-8_3.9x4.9mm_P1.27mm",
                left=[("1", "IP+", P), ("2", "IP+", P), ("3", "IP-", P), ("4", "IP-", P)],
                right=[("8", "VCC", PI), ("7", "VOUT", O), ("6", "VZCR", O), ("5", "GND", PI)], w=12.7,
                desc="Hall-Stromsensor +-30 A, 3,3 V, Basisisolierung"))

syms.append(sym("ADS131M08_TQFP", "U", "ADS131M08IPBSR", "Package_QFP:LQFP-32_5x5mm_P0.5mm",
                left=[("29", "AIN0P", I), ("30", "AIN0N", I), ("32", "AIN1P", I), ("31", "AIN1N", I),
                      ("1", "AIN2P", I), ("2", "AIN2N", I), ("4", "AIN3P", I), ("3", "AIN3N", I),
                      ("5", "AIN4P", I), ("6", "AIN4N", I), ("8", "AIN5P", I), ("7", "AIN5N", I),
                      ("9", "AIN6P", I), ("10", "AIN6N", I), ("12", "AIN7P", I), ("11", "AIN7N", I)],
                right=[("15", "AVDD", PI), ("26", "DVDD", PI), ("24", "CAP", P), ("14", "REFIN", I),
                       ("17", "~{CS}", I), ("19", "SCLK", I), ("21", "DIN", I), ("20", "DOUT", O),
                       ("18", "~{DRDY}", O), ("16", "~{SYNC}/~{RESET}", I), ("23", "XTAL1/CLKIN", I),
                       ("22", "XTAL2", O), ("27", "NC", P), ("13", "AGND", PI), ("28", "AGND", PI),
                       ("25", "DGND", PI)], w=20.32,
                desc="8-Kanal simultan 24 bit Delta-Sigma ADC"))

syms.append(sym("NanoBCU", "M", "NanoBCU", "aktor:NanoBCU",
                left=[("1", "KNX", P), ("2", "GND", PI)],
                right=[("6", "3V3", PO), ("3", "SAVE", O), ("4", "RX", I), ("5", "TX", O), ("7", "VCC2", PO)],
                w=10.16, desc="OpenKNX NanoBCU (Ing-Dom), Busankopplung UART"))

syms.append(sym("Klemme", "X", "WAGO 2604-1101", "aktor:WAGO_2604-1101", left=[("1", "1", P)], right=[], w=5.08,
                desc="WAGO Leiterplattenklemme 2604, 4 mm2, Hebel"))

syms.append(sym("KNX_Klemme", "X", "KNX", "aktor:KNX_Busklemme", left=[("1", "KNX+", P), ("2", "KNX-", P)], right=[],
                w=7.62, desc="KNX-Busklemme rot/schwarz"))

syms.append(sym("BL0942", "U", "BL0942 (TSSOP-14)", "Package_SO:TSSOP-14_4.4x5mm_P0.65mm",
                left=[("1", "VDD", PI), ("2", "IP", I), ("3", "IN", I), ("4", "VP", I), ("5", "GND", PI),
                      ("6", "A1", I), ("7", "A2_NCS", I)],
                right=[("14", "TX_SDO", O), ("13", "RX_SDI", I), ("12", "SCLK_BPS", I), ("11", "SEL", I),
                       ("10", "CF1", O), ("9", "ZX", O), ("8", "CF2", O)], w=15.24,
                desc="Energiemess-IC: Urms, Irms, Wirkleistung, Energie, Frequenz, Nulldurchgang; SPI <= 900 kHz"))
syms.append(sym("ISO7762", "U", "CA-IS3762LW (oder ISO7762FDWR)", "Package_SO:SOIC-16W_7.5x10.3mm_P1.27mm",
                left=[("1", "VCC1", PI), ("2", "INA", I), ("3", "INB", I), ("4", "INC", I), ("5", "IND", I),
                      ("6", "OUTE", O), ("7", "OUTF", O), ("8", "GND1", PI)],
                right=[("16", "VCC2", PI), ("15", "OUTA", O), ("14", "OUTB", O), ("13", "OUTC", O), ("12", "OUTD", O),
                       ("11", "INE", I), ("10", "INF", I), ("9", "GND2", PI)], w=15.24,
                desc="6-Kanal Digitalisolator verstaerkt, 4 hin / 2 zurueck, Ausgang Standard high"))

hdr = '(kicad_symbol_lib (version 20220914) (generator aktor_gen)\n'
os.makedirs(os.path.join(os.path.dirname(__file__), "..", "lib"), exist_ok=True)
with open(os.path.join(os.path.dirname(__file__), "..", "lib", "aktor.kicad_sym"), "w") as f:
    f.write(hdr + "\n".join(syms) + "\n)\n")
print("ok", len(syms))
