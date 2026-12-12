# OpenKNX Schaltaktor 12-fach mit Leistungsmessung

> **Umstellung auf die gemeinsame Controllerfront (Designrichtlinie 4. Fassung, 12.12.2026):** NanoBCU, RP2040, USB-C und adressierbare RGB-LEDs wandern auf die Frontplatine, die Trennung (ISO7762) auf die Basis, die Basis hat keinen eigenen Controller mehr. Konzept, Blockschaltbild und Pinbelegung: [`common/controllerfront/`](common/controllerfront/README.md). Die KiCad-Daten dieses Geräts sind noch auf dem alten Stand und werden nachgezogen.

KNX-Schaltaktor auf OpenKNX-Basis für die Hutschiene (12 TE) oder Aufputz:

- **12 Kanäle**, je **20 A AC1**, Einschaltstrom **500 A / 2 ms** (bistabile Relais Hongfa HFE20 mit Wolfram-Vorkontakt)
- **Wirkleistungsmessung je Kanal**: Strom (Hall-Sensor) und Spannung des eigenen Kanals gleichzeitig. Daraus kommen Urms, Irms, P, S, cos φ und kWh sowie die erkannte Phase L1/L2/L3.
- **Sicherungs-/FI-Überwachung je Kanal**: Ist der Eingang spannungslos, leuchtet die LED rot und ein KNX-Alarm geht raus.
- **400-V-Drehstromgruppen**: drei beliebige Kanäle frei koppelbar; Drehfeld- und Phasenausfall-Prüfung.
- **Jalousie/Rollladen** auf Kanalpaaren, mit Laufzeiterkennung über den Motorstrom und Verriegelung per Software.
- **Nullpunktschaltung**, mit laufend nachgemessener Relais-Schaltzeit.
- WAGO-Hebelklemmen, **Eingänge unten, Abgänge oben**, L + N zum Durchbrücken, **KNX + USB-C unten**.

> **Status:** Entwicklung. Schaltpläne fertig, Platzierung fertig, Verdrahtung (Routing) läuft, Fertigungsdaten folgen.
> Kein zertifiziertes Gerät. Einbau nur durch eine Elektrofachkraft. Vor dem ersten Einbau Hochspannungsprüfung (siehe [Sicherheit](docs/sicherheit.md)).

## Gemeinsame Basis

Alle OpenKNX-Geräte dieser Reihe (Schaltaktor, LED-Dimmer, Heizungsaktor …) folgen der
**[OpenKNX-Designrichtlinie](docs/openknx-designrichtlinie.md)**. Die Richtlinie legt Folgendes fest:

- Optik: schwarz, weiße Schrift
- Klemmenlage
- USB-C
- Platinenstapel
- Isolationsabstände
- Fertigung

## Dokumentation

| Dokument | Inhalt |
|---|---|
| [docs/openknx-designrichtlinie.md](docs/openknx-designrichtlinie.md) | gemeinsame Regeln für alle Geräte |
| [docs/konzept.md](docs/konzept.md) | Funktionen, Messprinzip, Sicherungsüberwachung, Drehstrom, Jalousie, LED-Bild |
| [docs/hardware.md](docs/hardware.md) | Blockschaltbild, Platinen, Pinbelegungen, Lagenaufbau, Layout-Geometrie |
| [docs/sicherheit.md](docs/sicherheit.md) | Isolationskoordination, Netzteil, Prüfungen, Grenzen |
| [docs/varianten.md](docs/varianten.md) | wie aus diesem Projekt weitere Varianten entstehen |
| [docs/fertigung.md](docs/fertigung.md) | JLCPCB-Bestellung, Bestückung, Inbetriebnahme |
| [docs/generator.md](docs/generator.md) | wie die KiCad-Dateien aus den Python-Skripten erzeugt werden |

## Aufbau des Repositorys

```
docs/        Dokumentation (Deutsch)
gen/         Python-Generatoren (KiCad 7): Bibliothek, Schaltpläne, Platzierung, Regeln, Routing-Helfer
lib/         Projektbibliothek: Symbole (aktor.kicad_sym) und Footprints (aktor.pretty)
leistung/    KiCad-Projekt Leistungsplatine (4 Lagen, Netzseite)
front/       KiCad-Projekt Frontplatine (2 Lagen, KNX/SELV)
fertigung/   Gerber, Bohrdaten, BOM, CPL für JLCPCB (folgt)
gehaeuse/    3D-Druck-Gehäuse (folgt)
firmware/    OpenKNX-Firmware (folgt)
```

Die KiCad-Projekte lassen sich direkt in **KiCad 7 oder neuer** öffnen. Alle Bibliotheken liegen relativ im Repository.

## Eckdaten

| Merkmal | Wert |
|---|---|
| Breite | 12 TE (Leistungsplatine 206 × 86 mm) |
| Kanäle | 12, Raster 14,75 mm |
| Schaltstrom | 20 A AC1 je Kanal, 230/400 V |
| Summenstrom | Startwert 120 A je Gerät, im Wärmetest bestätigen |
| Messung | 3 × TI ADS131M08 (24 Kanäle simultan), 12 × Cross Chip CC6920BSO-30A |
| Versorgung Netzseite | L/N, gekapseltes Modul HLK-5M12 (12 V) + AP63203 (3,3 V) |
| KNX | OpenKNX NanoBCU, RP2040 auf der Frontplatine |
| Trennung Netz ↔ KNX | ISO7741 (verstärkt), 8 mm Kriechstrecke, Frässchlitz |
| Firmware-Update | KNX (ETS/OpenKNX-Toolbox) oder USB-C |

## Vorbild und Dank

- Funktionsumfang angelehnt an den [AB-SmartHouse Schaltaktor 6-fach mit Strommessung](https://www.ab-smarthouse.com/produkt/knx-kompatibler-schaltaktor-6-fach-6-te-strommessung/)
- [OpenKNX](https://github.com/OpenKNX): Stack, NanoBCU und [KiCad-Bibliothek](https://github.com/OpenKNX/OpenKNX-KiCad-Lib)

## Lizenz

Noch festzulegen (Vorschlag: Hardware CERN-OHL-S-2.0, Firmware GPL-3.0 wie OpenKNX).
