"""Erzeugt die DRC-Zusatzregeln (Isolationskoordination) fuer die Leistungsplatine."""
import sys
NCH = 12
HV = ["LIN_*", "LS_*", "LOUT_*", "UA_*", "UB_*", "UC_*", "L_SUP", "L_F", "L_NTC"]
def anyof(side, pats):
    return "(" + " || ".join("%s.NetName == '%s'" % (side, p) for p in pats) + ")"
r = ["(version 1)"]
r.append('(rule "Netz zu Kleinspannung (Basisisolierung)"\n  (constraint clearance (min 3.0mm))\n  (condition "%s"))' % anyof("A", HV))
for c in range(1, NCH + 1):
    cc = "%02d" % c
    own = ["LIN_" + cc, "LS_" + cc, "LOUT_" + cc, "UA_" + cc, "UB_" + cc, "UC_" + cc]
    r.append('(rule "Kanal %s zu fremder Phase (400 V)"\n  (constraint clearance (min 4.0mm))\n  (condition "%s && %s && !%s"))'
             % (cc, anyof("A", own), anyof("B", HV), anyof("B", own)))
    r.append('(rule "Kanal %s offener Kontakt"\n  (constraint clearance (min 3.0mm))\n  (condition "A.NetName == \'LOUT_%s\' && %s"))'
             % (cc, cc, anyof("B", ["LS_" + cc, "LIN_" + cc])))
    r.append('(rule "Kanal %s gleiches Potenzial"\n  (constraint clearance (min 0.25mm))\n  (condition "%s && %s"))'
             % (cc, anyof("A", ["LIN_" + cc, "LS_" + cc]), anyof("B", ["LIN_" + cc, "LS_" + cc])))
    div = ["LIN_" + cc, "UA_" + cc, "UB_" + cc, "UC_" + cc, "U_" + cc]
    r.append('(rule "Kanal %s Spannungsteiler"\n  (constraint clearance (min 0.4mm))\n  (condition "%s && %s"))'
             % (cc, anyof("A", div), anyof("B", div)))
r.append('(rule "Versorgung L intern"\n  (constraint clearance (min 0.4mm))\n  (condition "%s && %s"))'
         % (anyof("A", ["L_SUP", "L_F", "L_NTC"]), anyof("B", ["L_SUP", "L_F", "L_NTC"])))
import re, os
pcb = sys.argv[1].replace(".kicad_dru", ".kicad_pcb")
iso = "U?"
if os.path.exists(pcb):
    t = open(pcb).read()
    m = re.search(r'fp_text reference "(U\d+)"[^\n]*\n(?:[^\n]*\n){0,6}?[^\n]*fp_text value "(?:ISO7762|CA-IS3762)[^"]*"', t)
    if m:
        iso = m.group(1)
SELV = ["KNX+", "GND_K", "+3V3_F", "+5V_F", "F_*", "1WIRE", "BASE_ID"]
r.append('(rule "SELV-Insel zu Netzseite (verstaerkt 8 mm)"\n  (constraint clearance (min 8.0mm))\n  (condition "%s && !%s && !A.insideCourtyard(\'%s\') && !B.insideCourtyard(\'%s\')"))'
         % (anyof("A", SELV), anyof("B", SELV), iso, iso))
r.append('(rule "Isolator intern"\n  (constraint clearance (min 0.2mm))\n  (condition "A.insideCourtyard(\'%s\') && B.insideCourtyard(\'%s\')"))' % (iso, iso))
# Innenlage In1: fremde Durchkontaktierungen duerfen bis 1,0 mm an die Lastbahnen (Abstand in der Ebene, im FR4).
# Ohne diese Regel zieht der Zonenfueller das Lastkupfer 3 mm von jeder Via zurueck und trennt die Bahn auf.
hvn = "(B.NetName == 'LS_*' || B.NetName == 'LOUT_*' || B.NetName == 'LIN_*')"
nothv = "!(A.NetName == 'LS_*' || A.NetName == 'LOUT_*' || A.NetName == 'LIN_*' || A.NetName == 'UA_*' || A.NetName == 'UB_*' || A.NetName == 'UC_*' || A.NetName == 'L_*')"
r.append('(rule "Innenlage: Via zu Lastbahn"\n  (layer "In1.Cu")\n  (constraint clearance (min 1.0mm))\n  (condition "A.Type == \'Via\' && %s && %s"))' % (nothv, hvn))
r.append('(rule "MISO-Abzweige Kanal 6 und 10 (JLCPCB 2 oz, 4 Lagen: 0,15 mm)"\n  (constraint track_width (min 0.15mm))\n  (condition "A.NetName == \'MISO_M\'"))')
print("Isolator:", iso)
open(sys.argv[1], "w").write("\n".join(r) + "\n")
print("Regeln:", len(r) - 1)
