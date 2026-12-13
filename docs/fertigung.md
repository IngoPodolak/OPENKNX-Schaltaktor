# Fertigung (JLCPCB)

## Leiterplatten

| Platine | Lagen | Größe | Kupfer | Besonderheiten |
|---|---|---|---|---|
| Grundplatine | 4 | 206 × 86 mm, 1,6 mm | außen 2 oz, **innen 2 oz** (Lastbahnen auf In1) | Frässchlitz unter dem Isolator; kleinste Bohrung 0,2 mm; Leiterbahnbreite, -abstand und Restring mindestens 0,2 mm (Grenzwerte von JLCPCB bei 2 oz) |
| Front | 2 | 206 × 45 mm, **1,0 mm** | 1 oz | Controllerfront, nur SELV; 1,0 mm wegen der Haltelaschen der USB-C-Buchse |

Gemeinsame Bestelloptionen:

- FR4 TG155
- **Lötstopp schwarz, Bestückungsdruck weiß**
- Oberfläche HASL bleifrei, alternativ ENIG
- „Remove Order Number“: Specify a location (Feld auf der Unterseite)

## Bestückung

- **SMD:** JLCPCB, einseitig (Leistung: Unterseite; Front: Ober- und Unterseite).
- **THT selbst löten:**
  - Relais,
  - WAGO-Klemmen,
  - HLK-5M12,
  - Stiftleiste/Buchsenleiste,
  - KNX-Klemme,
  - NanoBCU.

## Ausgabe

Die Fertigungsdaten werden in `fertigung/` erzeugt:

- `*-gerber.zip`: Gerber und Bohrdaten
- `*-bom.csv`: Comment, Designator, Footprint, LCSC
- `*-cpl.csv`: Designator, Mid X, Mid Y, Layer, Rotation

## Inbetriebnahme

Siehe [sicherheit.md](sicherheit.md). Prüfschritte:

1. KNX- und Frontseite zuerst ohne Netz in Betrieb nehmen.
2. Danach das Netz über einen Trenntrafo zuschalten.
