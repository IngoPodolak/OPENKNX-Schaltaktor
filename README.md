<p align="center">
  <img src="gehaeuse/bilder/SA-12_schraeg.png" alt="Schaltaktor SA-12" width="640">
</p>

<h1 align="center">OpenKNX Schaltaktor SA-12</h1>

<p align="center"><b>KNX-Schaltaktor 12-fach · 16 A · Leistungsmessung je Kanal · Hutschiene 12 TE</b></p>

<p align="center">
  <img src="https://img.shields.io/badge/Status-Entwicklung-orange" alt="Status: Entwicklung">
  <img src="https://img.shields.io/badge/OpenKNX-RP2040%20%C2%B7%20NanoBCU-2ea44f" alt="OpenKNX">
  <img src="https://img.shields.io/badge/ETS-SA--12--Schaltaktor%201.1-informational" alt="ETS-Applikation">
  <img src="https://img.shields.io/badge/Hardware-CERN--OHL--S--2.0-blue" alt="Hardware-Lizenz">
  <img src="https://img.shields.io/badge/Software-GPL--3.0-blue" alt="Software-Lizenz">
</p>

---

## Beschreibung

> **Warnung – bis zum Wärmetest am Muster:** höchstens **10 A je Kanal** und **80 A für das ganze Gerät** anschließen. Die Firmware begrenzt das derzeit **nicht** (ihre Grenzen liegen bei 120 A gesamt). Der Temperaturfühler U2 (DS18B20) sitzt am linken Rand der Grundplatine, weit weg von den heißen Kanälen; eine örtliche Überhitzung an einzelnen Relais oder Lastbahnen erkennt er **nicht**.


Der **SA-12** ist ein KNX-Schaltaktor für die Hutschiene mit 12 bistabilen 16-A-Relais und einem eigenen Energiemess-Chip je Kanal. Jeder Kanal misst Spannung, Strom, Wirkleistung und Energie und überwacht seine Vorsicherung. In der ETS bekommt jeder Kanal eine Funktion – vom einfachen Schaltkanal über Drehstromgruppen bis zu Rollladen, Jalousie, Markise oder Raumregelung – und dazu die passenden Seiten und Objekte.

- **12 Kanäle, je 16 A** (max. 20 A), Einschaltstrom 192 A / 1,2 ms – geeignet für Induktionskochfeld, Hebeanlage, große LED-Netzteile und CEE-Steckdosen
- **Leistungsmessung je Kanal** (BL0942 + Hall-Sensor): Spannung, Strom, Wirkleistung, Energie; Leistung je Phase und gesamt; Phase je Kanal wird automatisch erkannt
- **Überwachung der Vorsicherung bzw. des FI** je Kanal mit KNX-Alarm und rotem Lichtpunkt
- **Kanalfunktionen:** Schalten (Zeitfunktionen, Treppenlicht, Szenen, Zwangsführung, Verknüpfung, Zähler, Reset-Funktion, „nur messen“), **Drehstrom** auf drei nebeneinanderliegenden Kanälen mit Messwerten je Phase, **Antriebe** (Rollladen, Jalousie, Raffstore, Markise, Vorhang, Leinwand, Fenster) mit Fahrzeit-Erkennung über den Motorstrom, **Heizen/Kühlen** über die Raumregelung
- **Bestehende OpenKNX-Module:** Beschattungscontroller (Sonnenstand, Fensterkontakt, Aussperrschutz), Klimasteuerung (PI-Regler, PWM), Logikmodul, Funktionsblöcke
- **Übersichtliche Objekte:** „Jalousie 1: Wohnzimmer Auf/Ab“, je Kanal ein eigener Nummernblock (Kanal 3 = 300–399)
- **Sicherer Ausfallzustand:** ohne Front bzw. Bus keine Spulenpulse, die bistabilen Relais halten ihren Zustand

Das Gerät gehört zu einer **OpenKNX-Gerätefamilie** mit gemeinsamer Technik und Optik: Alle Geräte nutzen dieselbe
[Controllerfront](common/controllerfront/README.md) (RP2040, NanoBCU V2, USB-C, RGB-Lichtpunkt und Taster je Kanal)
und folgen derselben [Designrichtlinie](common/designrichtlinie.md) (schwarzes Gehäuse mit weißer Schrift,
WAGO-Hebelklemmen, Abgänge oben, Einspeisung und KNX unten, gleicher Platinenstapel).

> [!WARNING]
> Entwicklungsstand: Noch kein Muster gebaut, Firmware nur am Rechner geprüft. 230/400-V-Gerät ohne Zulassung – Aufbau, Prüfung und Einbau nur durch eine Elektrofachkraft, vor dem ersten Einbau Hochspannungsprüfung (siehe [Sicherheit](docs/sicherheit.md)).

## Eckdaten

| Merkmal | Wert |
|---|---|
| Bauform | Hutschiene **12 TE** (oder Aufputz) · Basis 206 × 86 mm, 4 Lagen · Controllerfront 101 × 36 mm |
| Kanäle | 12 × Relais Hongfa HF163F-L16, bistabil, 16 A AC1 (max. 20 A), 230/400 V, Raster 13 mm |
| Messung | je Kanal Belling BL0942 + Cross Chip CC6920BSO-30A: U, I, P, Energie, Frequenz |
| Diagnose | Vorsicherung/FI je Kanal, Phasenausfall, Strom an Endlagen (Antriebe), Wartungszähler |
| Summenstrom | Startwert 120 A je Gerät (im Wärmetest zu bestätigen) · **bis zum Wärmetest höchstens 10 A je Kanal und 80 A gesamt** |
| Anschlüsse | WAGO-Hebelklemmen · **oben:** Abgänge 1–12 · **unten:** Eingänge E1–E12, L L N N, KNX |
| Bedienung | je Kanal Taster und RGB-Lichtpunkt, NETZ und HAND, PROG, USB-C vorne |
| Elektronik | Front: RP2040, 16 MB Flash, NanoBCU V2 · Basis: kein eigener Controller, Ansteuerung über isolierte Leitungen der Front |
| Trennung Netz ↔ KNX | ISO7762F (verstärkt), 8 mm Kriechstrecke mit Frässchlitz |
| Versorgung | Basis aus dem Netz (HLK-5M12, 12 V) · Front aus dem KNX-Bus |
| Firmware-Update | USB-C an der Front (KNX über OpenKNX-Toolbox vorbereitet) |
| Gehäuse | 3D-Druck, gemeinsames Hutschienengehäuse der Familie (OpenSCAD): schwarz, Schrift weiß, Akzente rot, ohne Stützen druckbar – Druckdateien (3MF) vorhanden |

## Bilder

| Gerät | Basis (Oberseite) |
|:---:|:---:|
| <img src="gehaeuse/bilder/SA-12_vorn.png" alt="Gerät" width="420"><br><img src="gehaeuse/bilder/SA-12_explosion.png" alt="Explosionsdarstellung" width="420"> | <img src="docs/bilder/platine_basis_oben.png" alt="Basis oben" width="420"> |
| **Basis (Unterseite)** | **Controllerfront (Ober- und Unterseite)** |
| <img src="docs/bilder/platine_basis_unten.png" alt="Basis unten" width="420"> | <img src="common/controllerfront/bilder/platine_front_oben.png" alt="Front oben" width="420"><br><img src="common/controllerfront/bilder/platine_front_unten.png" alt="Front unten" width="420"> |

<sub>Gehäuse aus `common/werkzeuge/gehaeuse.py`, Platinenansichten aus `common/werkzeuge/platinenbild.py`, beide direkt aus den KiCad-Daten: Lötstopp schwarz, Druck weiß, ENIG – wie für die Fertigung vorgesehen.</sub>

## Dokumentation

| Dokument | Inhalt |
|---|---|
| [Konzept](docs/konzept.md) | Funktionen, Messprinzip, Sicherungsüberwachung, Drehstrom, Antriebe, Lichtpunkte |
| [Kanalfunktionen und Objekte](docs/kanalfunktionen.md) | ETS: Kanalzuordnung, Schalten, Drehstrom, Antriebe, Heizen/Kühlen, **Objektnummern** |
| [Firmware](firmware/README.md) | Aufbau der Firmware, Übersetzen, ETS-Applikation |
| [Hardware](docs/hardware.md) | Blockschaltbild, Platinen, Pinbelegung, Lagenaufbau |
| [Sicherheit](docs/sicherheit.md) | Isolationskoordination, Netzteil, Prüfungen, Grenzen |
| [Fertigung](docs/fertigung.md) | JLCPCB-Bestellung, Bestückung, Inbetriebnahme |
| [Lieferbarkeit](docs/lieferbarkeit.md) | Bauteile, Ersatztypen |
| [Gehäuse](gehaeuse/README.md) | 3D-Druck-Gehäuse, Ansichten, Druckdateien |
| [Varianten](docs/varianten.md) | weitere Geräte aus diesem Projekt ableiten |
| [Generator](docs/generator.md) | KiCad-Dateien aus Python-Skripten erzeugen |
| [Designrichtlinie](common/designrichtlinie.md) · [Controllerfront](common/controllerfront/README.md) | gemeinsame Regeln und Front der Familie |
| [Änderungen](CHANGELOG.md) | Versionsgeschichte |

## Firmware und ETS-Applikation

| | |
|---|---|
| Produkt in der ETS | **Schaltaktor SA-12** |
| Applikation | **SA-12-Schaltaktor**, Version 1.1 |
| Download | [`SA-12-Schaltaktor-1.1.4.zip`](firmware/release/SA-12-Schaltaktor-1.1.4.zip) (Firmware + ETS-Daten im OpenKNX-Format) · [`SA-12-Schaltaktor-1.1.4.uf2`](firmware/release/SA-12-Schaltaktor-1.1.4.uf2) (nur Firmware) |
| Grundlage | OpenKNX **OAM-SwitchActuator** mit OFM-SwitchActuator, dazu OFM-ClimateControl, OFM-ShutterControllerModule, Logikmodul, Funktionsblöcke und das eigene Modul Kanalfunktionen |
| Objekte | „Art Nummer: Name Objekt“, z. B. „Rollladen 3: Küche Position Höhe“ · Kanal n = n00–n99, Tabelle in [docs/kanalfunktionen.md](docs/kanalfunktionen.md#objektnummern-ab-015) |

So kommt das Gerät in Betrieb:

1. **knxprod erzeugen:** Paket entpacken, im Ordner `ETS-Applikation` das Skript `Build-knxprod.ps1` ausführen (Windows mit ETS 5/6 und [OpenKNX-Tools](https://github.com/OpenKNX/OpenKNXproducer/releases)), die entstandene `.knxprod` in der ETS importieren.
2. **Firmware aufspielen:** BOOT-Taste der Front halten, USB-C einstecken, die `.uf2` auf das Laufwerk `RPI-RP2` kopieren (oder `USB-Upload-Firmware.ps1`).
3. **In der ETS:** physikalische Adresse programmieren (PROG-Taste), parametrieren, Applikation programmieren.

Details, Aufbau der Quellen und eigenes Übersetzen: [firmware/README.md](firmware/README.md).

## Projektstand

| Teil | Stand |
|---|---|
| Basis (Leistungsteil) | vollständig verlegt, KiCad-Prüfung ohne Fehler, Fertigungsdaten in `fertigung/` |
| Controllerfront | gemeinsame Universal-Front, Fertigungsdaten in `common/controllerfront/kicad/front/` |
| Firmware / ETS | Applikation 1.0, übersetzt und mit dem OpenKNXproducer geprüft; an Hardware nicht erprobt |
| Gehäuse | Druckdateien (3MF) vorhanden, Anpassung nach dem ersten Muster |
| Offen | Muster, Ansprechzeiten der Relais einmessen (danach Schalten im Nulldurchgang), Wärmetest, Kalibrierung der Messung |

## Aufbau des Repositorys

```
common/       gemeinsame Bausteine der Familie: Controllerfront (KiCad, Fertigung), Designrichtlinie, Werkzeuge
docs/         Dokumentation (Deutsch) und Bilder
firmware/     OpenKNX-Firmware, ETS-Applikation, fertige Pakete in firmware/release/
leistung/     KiCad-Projekt der Basis (Leistungsteil) mit Schaltplan-PDF
fertigung/    Gerber, Bohrdaten, BOM und CPL für JLCPCB
gehaeuse/     3D-Druck-Gehäuse
gen/          Python-Generatoren für Schaltplan, Platine, Fertigung und Gehäuse
lib/          Symbole und Footprints des Projekts
```

`common/` ist in allen Repositories der Familie gleich. Die KiCad-Projekte lassen sich mit **KiCad 7 oder neuer** öffnen; alle Bibliotheken liegen relativ im Repository.

## Gerätefamilie

| Gerät | Kurzbeschreibung | Breite | Repository |
|---|---|---|---|
| **Schaltaktor SA-12** | 12 × 16 A (gesamt 120 A), Leistungsmessung je Kanal, Antriebe, Drehstrom | 12 TE | dieses Repository |
| LED-Dimmer DIM-12 | 12 × 10 A (gesamt 40 A), 12–24 V CV, Strom- und Leistungsmessung, HCL | 6 TE | [OPENKNX-Dimmer](../../../OPENKNX-Dimmer) |
| Heizungsaktor HZA-12 | 12 × Triac 24/230 V AC, Raumregelung, 1-Wire, Abgleich | 6 TE | [OPENKNX-Heizungsaktor](../../../OPENKNX-Heizungsaktor) |

## Vorbild und Dank

- Funktionsumfang angelehnt an den [AB-SmartHouse Schaltaktor 6-fach mit Strommessung](https://www.ab-smarthouse.com/produkt/knx-kompatibler-schaltaktor-6-fach-6-te-strommessung/) und die Schaltaktoren von MDT und Gira
- [OpenKNX](https://github.com/OpenKNX): KNX-Stack, NanoBCU, OpenKNX-Module und [KiCad-Bibliothek](https://github.com/OpenKNX/OpenKNX-KiCad-Lib) – ohne diese Arbeit gäbe es diese Geräte nicht.

## Lizenz

Hardware: **CERN-OHL-S-2.0** · Software und Skripte: **GPL-3.0-or-later** · Einzelheiten in [LICENSE](LICENSE).
