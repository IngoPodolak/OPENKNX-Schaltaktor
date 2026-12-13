"""Netzklassen + Regeln in das von pcbnew gespeicherte Projekt eintragen."""
import json, sys
p = sys.argv[1]
d = json.load(open(p))
d["board"]["design_settings"]["rules"]["min_copper_edge_clearance"] = 0.4
base = d["net_settings"]["classes"][0]
def cls(name, clr, tw, vd, vdr):
    c = dict(base); c.update({"name": name, "clearance": clr, "track_width": tw, "via_diameter": vd, "via_drill": vdr})
    return c
if "front" in p:
    d["net_settings"]["classes"] = [cls("Default", 0.15, 0.2, 0.6, 0.3), cls("PWR", 0.2, 0.4, 0.6, 0.3)]
    d["net_settings"]["netclass_patterns"] = [{"netclass": "PWR", "pattern": x} for x in ["KNX", "KNX+"]]
    json.dump(d, open(p, "w"), indent=2); print("ok front"); sys.exit()
r_ = d["board"]["design_settings"]["rules"]
r_["min_through_hole_diameter"] = 0.2; r_["min_via_annular_width"] = 0.2; r_["min_track_width"] = 0.2; r_["min_clearance"] = 0.15
# Grundplatine mit 2 oz Kupfer: JLCPCB verlangt 0,2 mm Leiterbahnbreite/-abstand und 0,2 mm Restring
d["net_settings"]["classes"] = [cls("Default", 0.15, 0.2, 0.6, 0.2), cls("HV", 3.2, 1.0, 0.8, 0.4), cls("PWR", 0.15, 0.5, 0.8, 0.4)]   # Abstand 0,15: fuer 2 oz bei JLCPCB zu knapp (0,2 verlangt), siehe CHANGELOG
pats = [{"netclass": "HV", "pattern": x} for x in ["LIN_*", "LS_*", "LOUT_*", "UA_*", "UB_*", "UC_*", "L_SUP", "L_F", "L_NTC"]]
pats += [{"netclass": "PWR", "pattern": x} for x in ["+12V_M", "GND_M", "N", "SET_*", "RST_*"]]
d["net_settings"]["netclass_patterns"] = pats
json.dump(d, open(p, "w"), indent=2)
print("ok")
