# Fertigungsdaten Grundplatine

| Datei | Inhalt |
|---|---|
| `aktor_leistung-gerber.zip` | Gerber und Bohrdaten (4 Lagen; beim Bestellen **2 oz außen und 2 oz innen** von Hand einstellen, Vorgabe innen ist 0,5 oz) |
| `aktor_leistung-bom.csv` | Stückliste für JLCPCB – **alle Zeilen mit LCSC-Nummer** (Stand 14.12.2026), Spalte „Hinweis“ nennt Ersatztypen |
| `aktor_leistung-cpl.csv` | Bestückungspositionen |
| `aktor_leistung-schaltplan.pdf` | Schaltplan |

Bestelloptionen und Selbstlöt-Teile: [docs/fertigung.md](../docs/fertigung.md). Bestand und Ersatztypen: [docs/lieferbarkeit.md](../docs/lieferbarkeit.md).
Die Frontplatine ist für alle Geräte gleich: `common/controllerfront/kicad/front/fertigung/`.
