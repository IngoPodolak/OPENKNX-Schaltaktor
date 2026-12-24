"""Erzeugt die Projekt-Footprints lib/aktor.pretty aus Datenblattmaßen."""
import os, shutil

OUT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "lib", "aktor.pretty"))
os.makedirs(OUT, exist_ok=True)
OKNX = os.environ.get("OPENKNX_KICAD_LIB", os.path.join(os.path.dirname(__file__), "..", "..", "OpenKNX-KiCad-Lib")) + "/OpenKNX.pretty"  # git clone https://github.com/OpenKNX/OpenKNX-KiCad-Lib


def rect(x0, y0, x1, y1, layer, w=0.12):
    return '  (fp_rect (start %.3f %.3f) (end %.3f %.3f) (stroke (width %.2f) (type solid)) (fill none) (layer "%s"))\n' % (
        x0, y0, x1, y1, w, layer)


def pad(num, x, y, size, drill, shape="circle"):
    return '  (pad "%s" thru_hole %s (at %.3f %.3f) (size %.2f %.2f) (drill %.2f) (layers "*.Cu" "*.Mask"))\n' % (
        num, shape, x, y, size[0], size[1], drill)


def fp(name, descr, body):
    s = '(footprint "%s" (version 20221018) (generator aktor_gen) (layer "F.Cu")\n' % name
    s += '  (descr "%s")\n  (attr through_hole)\n' % descr
    s += '  (fp_text reference "REF**" (at 0 -4) (layer "F.SilkS") (effects (font (size 1 1) (thickness 0.15))))\n'
    s += '  (fp_text value "%s" (at 0 -5.5) (layer "F.Fab") (effects (font (size 1 1) (thickness 0.15))))\n' % name
    s += body + ")\n"
    with open(os.path.join(OUT, name + ".kicad_mod"), "w") as f:
        f.write(s)


# Hongfa HF163F-L16 (24 x 10 x 15,7), geprueft gegen die Herstellerzeichnung (Datenblatt 2021 Rev. 1.00, PCB Layout):
# Spule x=0 bei 0 / -3,75 (nur Doppelspule) / -7,5; Kontakte (17,5 / -7,5) und (21 / 0); Bohrungen 5 x 1,2 mm
# (Standardanschluss "-HT-"; die Breitstift-Ausfuehrung "-H1A-" braeuchte 5 x 1,5 mm und passt hier nicht).
# Pin 3 = Setzspule (-), Pin 2 = gemeinsam (+), Pin 1 = Ruecksetzspule (-). Kontaktbohrungen 1,4 mm.
b = ""
b += pad("1", 0, 0, (1.8, 1.8), 1.2)
b += pad("2", 0, -3.75, (1.8, 1.8), 1.2)
b += pad("3", 0, -7.5, (1.8, 1.8), 1.2)
b += pad("4", 17.5, -7.5, (2.8, 2.8), 1.4)
b += pad("5", 21.0, 0, (2.8, 2.8), 1.4)
b += rect(-1.5, -8.75, 22.5, 1.25, "F.SilkS")
b += rect(-1.5, -8.75, 22.5, 1.25, "F.Fab", 0.1)
b += rect(-1.75, -9.0, 22.75, 1.5, "F.CrtYd", 0.05)
fp("Relay_Hongfa_HF163F-L16", "Hongfa HF163F-L16 1 Form A Doppelspule, Spule 1/2/3, Kontakte 4/5", b)

# WAGO 2604-1101: 1-polig, 2 Loetstifte im Abstand 8.2; 2.7 von Seite, 2.9 von hinten, 5.2 von vorn; 7.4 x 16.3
# Bohrung: Stift 0,8 x 1,0 mm (Diagonale 1,28 mm), WAGO 1,3 (+0,1) mm, JLCPCB bohrt +0,13/-0,08 mm
# -> 1,4 mm, damit auch die kleinste Bohrung (1,32 mm) den Stift aufnimmt. Restring (2,4 - 1,4) / 2 = 0,5 mm.
WAGO2604_DRILL = 1.4
b = ""
b += pad("1", 0, 0, (2.4, 2.4), WAGO2604_DRILL)
b += pad("1", 0, 8.2, (2.4, 2.4), WAGO2604_DRILL)
b += rect(-2.7, -2.9, 4.7, 13.4, "F.SilkS")
b += rect(-2.7, -2.9, 4.7, 13.4, "F.Fab", 0.1)
b += rect(-2.95, -3.15, 4.95, 16.55, "F.CrtYd", 0.05)  # vorn Hebel offen bis 19.2
fp("WAGO_2604-1101", "WAGO 2604-1101 Leiterplattenklemme 4 mm2 Hebel, 1-polig, Pin 2 = Leitereinfuehrung vorn", b)

# WAGO 2604-1102: 2-polig, Rastermass 5 mm, beide Pole gleiche Klemme (L ein/weiter bzw. N ein/weiter)
b = ""
for x in (0.0, 5.0):
    b += pad("1", x, 0, (2.4, 2.4), WAGO2604_DRILL)
    b += pad("1", x, 8.2, (2.4, 2.4), WAGO2604_DRILL)
b += rect(-2.7, -2.9, 9.7, 13.4, "F.SilkS")
b += rect(-2.7, -2.9, 9.7, 13.4, "F.Fab", 0.1)
b += rect(-2.95, -3.15, 9.95, 16.55, "F.CrtYd", 0.05)
fp("WAGO_2604-1102", "WAGO 2604-1102 Leiterplattenklemme 4 mm2 Hebel, 2-polig RM 5, beide Pole verbunden (Durchschleifen)", b)

# SMD-Feinsicherung 2410 (Littelfuse 443, 250 VAC, traege)
b = ""
for num, x in (("1", -2.75), ("2", 2.75)):
    b += '  (pad "%s" smd rect (at %.3f 0) (size 1.8 2.8) (layers "F.Cu" "F.Paste" "F.Mask"))\n' % (num, x)
b += rect(-3.05, -1.25, 3.05, 1.25, "F.Fab", 0.1)
b += rect(-3.9, -1.65, 3.9, 1.65, "F.CrtYd", 0.05)
s = open(os.path.join(OUT, "x"), "w") if False else None
fp("Fuse_2410_Littelfuse_443", "SMD-Sicherung 2410 (6,1 x 2,5 mm), Littelfuse 443 T 1A 250VAC", b.replace("(attr through_hole)", ""))

# Duo-LED: KiCad-Standardfootprint referenziert (Kingbright AAA3528ESGCT)
for src, dst in [("NanoBCU_Soldered.kicad_mod", "NanoBCU.kicad_mod"),
                 ("Wago243_212_Connector.kicad_mod", "KNX_Busklemme.kicad_mod")]:
    t = open(os.path.join(OKNX, src)).read()
    t = t.replace('(footprint "%s"' % src[:-10], '(footprint "%s"' % dst[:-10], 1)
    t = t.replace('(module %s' % src[:-10], '(module %s' % dst[:-10], 1)
    open(os.path.join(OUT, dst), "w").write(t)
print("ok", os.listdir(OUT))
