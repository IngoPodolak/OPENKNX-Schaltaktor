# Fertigung (JLCPCB)

## Leiterplatten

| Platine | Lagen | Größe | Kupfer | Besonderheiten |
|---|---|---|---|---|
| Grundplatine | 4 | 206 × 86 mm, 1,6 mm | außen 2 oz, **innen 2 oz** (Lastbahnen auf In1) | Frässchlitz unter dem Isolator; kleinste Bohrung 0,2 mm; Leiterbahnbreite, -abstand und Restring mindestens 0,2 mm (Grenzwerte von JLCPCB bei 2 oz) |
| Front | 4 | 101 × 36 mm, 1,6 mm (siehe Hinweis) | 1 oz | Universal-Controllerfront der Familie, nur SELV. Daten nicht hier, sondern in `common/controllerfront/kicad/front/fertigung/` |

Gemeinsame Bestelloptionen:

- FR4 TG155
- **Lötstopp schwarz, Bestückungsdruck weiß**
- Oberfläche HASL bleifrei, alternativ ENIG
- „Remove Order Number“: Specify a location (Feld auf der Unterseite)

## Bestückung

- **SMD:** JLCPCB (Grundplatine: nur Unterseite; Front: beidseitig, siehe `common/controllerfront/kicad/README.md`).
- **Hinweis Front, Platinendicke:** Die Haltelaschen der USB-C-Buchse sind 0,95 mm lang (Hersteller empfiehlt 0,8 mm Platine). Bei 1,6 mm ragen sie nicht durch, die Buchse hält dann nur am Lot. Entweder die Front in 1,0 mm bestellen oder die Buchse im Gehäuse abstützen.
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
