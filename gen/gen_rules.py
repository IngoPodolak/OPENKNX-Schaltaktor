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
open(sys.argv[1], "w").write("\n".join(r) + "\n")
print("Regeln:", len(r) - 1)
