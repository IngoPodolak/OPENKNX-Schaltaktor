# Fertigung (JLCPCB)

## Leiterplatten

| Platine | Lagen | Größe | Kupfer | Besonderheiten |
|---|---|---|---|---|
| Grundplatine | 4 | 206 × 86 mm, 1,6 mm | außen 2 oz, **innen 2 oz** (Lastbahnen auf In1) | Frässchlitz unter dem Isolator; kleinste Bohrung 0,2 mm; Abstand und Restring mindestens 0,2 mm, Leiterbahnen 0,2 mm, zwei kurze Stücke 0,15 mm (Grenze von JLCPCB bei 2 oz und 4 Lagen: 0,15 mm) |
| Front | 4 | 101 × 36 mm, 1,6 mm (siehe Hinweis) | 1 oz | Universal-Controllerfront der Familie, nur SELV. Daten nicht hier, sondern in `common/controllerfront/kicad/front/fertigung/` |

> **Grundplatine: von Hand einstellen – 4 Lagen, Kupfer 2 oz außen UND 2 oz innen.** JLCPCB stellt bei 4 Lagen für die Innenlagen **0,5 oz** vor; das muss im Bestelldialog ausdrücklich auf 2 oz geändert werden („Inner Copper Weight“). Ohne 2 oz innen die Platine **nicht** bestellen: Die Lastbahnen auf In1 brauchen das Kupfer.

Gemeinsame Bestelloptionen:

- FR4 TG155
- **Lötstopp schwarz, Bestückungsdruck weiß**
- Oberfläche HASL bleifrei, alternativ ENIG
- „Remove Order Number“: Specify a location (Feld auf der Unterseite)

## Bestückung

- **SMD:** JLCPCB (Grundplatine: nur Unterseite; Front: beidseitig, siehe `common/controllerfront/kicad/README.md`).
- **Hinweis Front, Platinendicke:** Die Haltelaschen der USB-C-Buchse (GT-USB-7051A) sind 1,2 mm lang. Bei 1,6 mm ragen sie nicht durch, die Buchse hält dann nur am Lot. Seitlich stützt sie der Rand der Mulde in der Frontkappe ab (0,45 mm Luft); Stecker gerade ziehen.
- **THT selbst löten:**
  - Relais,
  - WAGO-Klemmen,
  - HLK-5M12,
  - Stiftleiste/Buchsenleiste,
  - KNX-Klemme,
  - NanoBCU.
- **NanoBCU nur in der 5-V-Ausführung** (VCC2 = 5 V, auf dem Modul **R4 = 33 kΩ**). Vor dem Einlöten das Modul an den KNX-Bus legen und **Pin 7 (Vcc2) gegen GND messen: 5 V**. Zeigt er etwa 3,3 V, ist es die falsche Ausführung – nicht einlöten.
- **KNX-Stecker:** Das Stiftmaß des Busklemmen-Steckers ist noch **nicht am Datenblatt gegen die Bohrung geprüft** (Lötbild: Bohrung 1,1 mm). Vor der Bestellung mit einem echten Stecker vergleichen.
- **NanoBCU über K2:** Ihre Stifte liegen über dem Relais K2. Nach dem Einlöten auf der Modulseite **bündig kürzen**.
- **K10:** Stift 1 liegt nur **0,40 mm** neben U59. Vorsichtig und mit wenig Lot löten, danach auf Brücken prüfen.

## Ausgabe

Die Fertigungsdaten werden in `fertigung/` erzeugt:

- `*-gerber.zip`: Gerber und Bohrdaten
- `*-bom.csv`: Comment, Designator, Footprint, LCSC
- `*-cpl.csv`: Designator, Mid X, Mid Y, Layer, Rotation. Drehung und Lage kommen aus der Bauteil-Bibliothek von JLCPCB (`common/werkzeuge/cpl_pruefen.py` läuft bei `gen/fab.sh` mit). Beim Bestellen trotzdem **„Confirm Parts Placement“** wählen und die Vorschau ansehen

## Inbetriebnahme

Siehe [sicherheit.md](sicherheit.md). Prüfschritte:

1. KNX- und Frontseite zuerst ohne Netz in Betrieb nehmen.
2. Danach das Netz über einen Trenntrafo zuschalten.
