# OpenKNX Schaltaktor 12-fach mit Leistungsmessung

KNX-Schaltaktor auf OpenKNX-Basis für die Hutschiene (12 TE) oder Aufputz:

- **12 Kanäle in 12 TE**, je **16 A** (max. 20 A), Einschaltstrom **192 A / 1,2 ms**: bistabile Relais Hongfa HF163F-L16. Geeignet für Induktionskochfeld, Hebeanlage, Mean Well HLG-600 und CEE-Steckdosen 16 A.
- **Leistungsmessung je Kanal**: ein Energiemess-Chip BL0942 je Kanal mit Hall-Stromsensor und Spannungsteiler am eigenen Kanal. Er liefert Urms, Irms, Wirkleistung, Energie und Frequenz fertig berechnet.
- **Sicherungs-/FI-Überwachung je Kanal**: Ist der Eingang spannungslos, leuchtet die LED rot und ein KNX-Alarm geht raus.
- **400-V-Drehstromgruppen**: drei beliebige Kanäle frei koppelbar; Drehfeld- und Phasenausfall-Prüfung.
- **Jalousie/Rollladen** auf Kanalpaaren, mit Laufzeiterkennung über den Motorstrom und Verriegelung per Software.
- **Nullpunktschaltung**, mit laufend nachgemessener Relais-Schaltzeit.
- WAGO-Hebelklemmen: **Eingänge, L L N N und KNX unten**, **Abgänge oben**. USB-C vorne im Servicefeld der Front.
- **Gemeinsame Controllerfront** der OpenKNX-Familie (NanoBCU, RP2040, RGB-Lichtpunkte); die Basis hat keinen eigenen Controller.

> **Status:** Entwicklung. Grundplatine fertig verdrahtet (KiCad-Prüfung ohne offene Verbindung und ohne Abstandsfehler, Grenzwerte von JLCPCB für 2 oz eingehalten), Fertigungsdaten in `fertigung/`. Als Front dient die **Universal-Controllerfront** der Familie (101 × 36 mm, 4 Lagen) aus `common/controllerfront/kicad/`; die frühere eigene Front (206 × 45 mm) ist entfallen. Noch kein Muster gebaut. Vor der Bestellung die offenen Punkte in [docs/hardware.md](docs/hardware.md) lesen (Ablauf in der Firmware; Stapelabstand jetzt 24 mm wegen des KNX-Moduls über Relais K2).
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
| [docs/kanalfunktionen.md](docs/kanalfunktionen.md) | Kanalzuordnung in der ETS: Schaltkanal, Thermostat, Drehstrom (3 Kanäle), Rollladen/Jalousie mit automatischer Fahrzeit, Phase |
| [docs/hardware.md](docs/hardware.md) | Blockschaltbild, Platinen, Pinbelegungen, Lagenaufbau, Layout-Geometrie |
| [docs/sicherheit.md](docs/sicherheit.md) | Isolationskoordination, Netzteil, Prüfungen, Grenzen |
| [docs/varianten.md](docs/varianten.md) | wie aus diesem Projekt weitere Varianten entstehen |
| [docs/fertigung.md](docs/fertigung.md) | JLCPCB-Bestellung, Bestückung, Inbetriebnahme |
| [docs/generator.md](docs/generator.md) | wie die KiCad-Dateien aus den Python-Skripten erzeugt werden |

## Aufbau des Repositorys

`common/` ist in allen Geräte-Repositories (Schaltaktor, Dimmer, Heizungsaktor) gleich: Designrichtlinie und Controllerfront.

```
common/      gemeinsame Bausteine der Familie (Designrichtlinie, Controllerfront mit KiCad- und Fertigungsdaten)
docs/        Dokumentation (Deutsch)
gen/         Python-Generatoren (KiCad 7): Bibliothek, Schaltpläne, Platzierung, Regeln, Routing-Helfer
lib/         Projektbibliothek: Symbole (aktor.kicad_sym) und Footprints (aktor.pretty)
leistung/    KiCad-Projekt Grundplatine (Basis, 4 Lagen)
fertigung/   Gerber, Bohrdaten, BOM, CPL für JLCPCB
gehaeuse/    3D-Druck-Gehäuse (folgt)
firmware/    OpenKNX-Firmware 0.2 und ETS-Applikation (Hardwareschicht in firmware/hw, noch nicht am Gerät erprobt)
```

Die KiCad-Projekte lassen sich direkt in **KiCad 7 oder neuer** öffnen. Alle Bibliotheken liegen relativ im Repository.

## Eckdaten

| Merkmal | Wert |
|---|---|
| Breite | 12 TE (Grundplatine 206 × 86 mm, 4 Lagen; Universal-Front 101 × 36 mm, sitzt links über X1) |
| Kanäle | 12, Raster 13 mm |
| Relais | Hongfa HF163F-L16, bistabil, 16 A (max. 20 A), 192 A / 1,2 ms |
| Schaltstrom | 16 A AC1 je Kanal, 230/400 V |
| Summenstrom | Startwert 120 A je Gerät, im Wärmetest bestätigen |
| Messung | 12 × Belling BL0942 (ein Messchip je Kanal), 12 × Cross Chip CC6920BSO-30A |
| Ausfallzustand | Wächter in Hardware: ohne Front/Bus keine Spulenpulse, bistabile Relais halten |
| Versorgung Netzseite | L/N, gekapseltes Modul HLK-5M12 (12 V) + AP63203 (3,3 V) |
| KNX | KNX-Klemme unten auf der Basis (SELV-Insel), NanoBCU V2 + RP2040 auf der Controllerfront |
| Trennung Netz ↔ KNX | ISO7762 auf der Basis (verstärkt), 8 mm, Frässchlitz; SPI direkt von der Front |
| Firmware-Update | KNX (ETS/OpenKNX-Toolbox) oder USB-C |

## Vorbild und Dank

- Funktionsumfang angelehnt an den [AB-SmartHouse Schaltaktor 6-fach mit Strommessung](https://www.ab-smarthouse.com/produkt/knx-kompatibler-schaltaktor-6-fach-6-te-strommessung/)
- [OpenKNX](https://github.com/OpenKNX): Stack, NanoBCU und [KiCad-Bibliothek](https://github.com/OpenKNX/OpenKNX-KiCad-Lib)

## Lizenz

Hardware (KiCad, Gehäuse, Dokumentation): CERN-OHL-S-2.0 · Skripte in `gen/`: GPL-3.0-or-later (wie die übrigen Geräte der Familie).
