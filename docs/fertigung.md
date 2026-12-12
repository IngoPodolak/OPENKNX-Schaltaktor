# Fertigung (JLCPCB)

## Leiterplatten

| Platine | Lagen | Größe | Kupfer | Besonderheiten |
|---|---|---|---|---|
| Leistung | 4 | 206 × 86 mm | außen 2 oz, innen 1 oz | Frässchlitze (1,2 mm) als Langlöcher in Edge.Cuts; Laststrombahnen ohne Lötstopp, mit Lot verstärkt |
| Front | 2 | 206 × 50 mm | 1 oz | 1-mm-Schlitz unter dem ISO7741 |

Gemeinsame Bestelloptionen:

- FR4 TG155, 1,6 mm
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

Die Fertigungsdaten werden in `fertigung/` erzeugt (folgt):

- `*-gerber.zip`: Gerber und Bohrdaten
- `*-bom.csv`: Comment, Designator, Footprint, LCSC
- `*-cpl.csv`: Designator, Mid X, Mid Y, Layer, Rotation

## Inbetriebnahme

Siehe [sicherheit.md](sicherheit.md). Prüfschritte:

1. KNX- und Frontseite zuerst ohne Netz in Betrieb nehmen.
2. Danach das Netz über einen Trenntrafo zuschalten.
