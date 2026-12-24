# Firmware und ETS-Applikation

> Stand 15.12.2026: **ETS-Applikation 1.1 und Firmware 1.1.5 liegen vor** (1.1: Treppenlicht in den Schaltkanälen) (Produkt „Schaltaktor SA-12“, Applikation „SA-12-Schaltaktor“): mit Überwachung der Vorsicherung und neu den **Kanalfunktionen** (Rollladen, Jalousie, Raffstore, Markise, Vorhang, Leinwand, Fenster, Thermostat, Drehstrom, Phase; siehe [docs/kanalfunktionen.md](../docs/kanalfunktionen.md)). Die Firmware ist übersetzt (`release/SA-12-Schaltaktor-1.1.5.uf2`),
> die Logik der Hardwareschicht im Rechnertest geprüft. **Auf einem Gerät gelaufen ist sie noch nicht** – es gibt noch keine Platine.

## Grundlage

Grundsatz: Wo es ein OpenKNX-Modul gibt, wird es genutzt; eigener Code nur, wo keins existiert (Hardwareschicht, Behang-Motorsteuerung, Kanalzuordnung, Kopplungen).

| Modul | Zweck |
| --- | --- |
| OFM-SwitchActuator (gepatcht) | Schaltkanäle mit Messung |
| OFM-ClimateControl 0.1 (`0b1b82a`) | Raumtemperaturregelung, 6 Räume |
| OFM-ShutterControllerModule 0.9.1 (`e3f37c0`) | Beschattungscontroller, 6 Kanäle |
| OFM-LogicModule, OFM-FunctionBlocks | Logiken, Wertüberwachung u. a. |

OpenKNX [`OAM-SwitchActuator`](https://github.com/OpenKNX/OAM-SwitchActuator) mit dem Modul `OFM-SwitchActuator` (Schaltkanäle mit Strommessung, Frontbedienung), Logikmodul (99 Kanäle) und Funktionsblöcken – wie beim LED-Dimmer.

| Ordner/Datei | Inhalt |
| --- | --- |
| `app/Schaltaktor12.xml`, `.conf.xml`, `.share.xml` | eigene Applikation: **12 Kanäle**, Strommessung fest eingeschaltet, Frontbedienung |
| `app/gen_kanalfunktionen.py` → `Kanalfunktionen.share.xml`, `.zuordnung.xml`, `.kanal.xml`; `app/swa_einbinden.py` | Kanalfunktionen: Parameter/Objekte (Modul SAX), Tabelle „Kanalzuordnung“ und Kanalseiten; das Einbinde-Skript setzt Tabelle und Seiten in den Bereich „Schaltaktor“ ein |
| `app/SaxModule.h/.cpp` | Firmware der Kanalfunktionen |
| `app/knxprod.h` | vom OpenKNXproducer erzeugte Kopfdatei (Parameter- und KO-Nummern für die Firmware) |
| `patches/OFM-SwitchActuator.patch` | `%SWA_FixedCanMeasure%` (feste Hardware mit Messung), **Überwachung der Vorsicherung** (Parameter, Objekt je Kanal, Auswertung der Kanalspannung) und die Haken für die Kanalfunktionen (`swaExternalControl`, `driveRelay`, Hinweis auf der Kanalseite) |
| `hw/Sa12Hardware.*`, `hw/Sa12Logic.h` | **Hardwareschicht**: Schieberegister, Spulenimpulse, Wächter, Messchip-Auswahl, Tasten, Lichtpunkte |
| `patches/OGM-Common.patch` | GPIO-Manager: Erweiterungstyp `OPENKNX_GPIO_T_CUSTOM` (Treiber kommt aus der Firmware) |
| `patches/OAM-SwitchActuator.patch` | Platine `BOARD_OPENKNX_SCHALTAKTOR12` (Pins, Umrechnung der Messwerte), Build-Umgebung, Hardwaremodul in `main.cpp` |
| `hw/Sa12Mains.h` | Rechenlogik für Phasenlage, Netzuhr und Schaltzeitpunkt |
| `test/test_sa12logic.cpp`, `test_sa12mains.cpp` | Rechnertests der Registerbelegung, Spulenimpulse und Tastenkette bzw. der Phasenrechnung |
| `test/test_sax.cpp` (mit `test/mock_sax/`, `test/param_abbild.py`) | Probelauf aller Kanalfunktionen: echter Code von SaxModule und OFM-SwitchActuator mit den Standardwerten der ETS-Applikation, nachgebildeten Relais, Lasten und Antrieben, dazu Zufallsbedienung |
| `test/test_sa12hardware.cpp` (mit `test/mock/`) | Probelauf der echten Hardwareschicht an einer nachgebildeten Grundplatine (Messchips, Relais, Drehstromnetz) |
| `release/SA-12-Schaltaktor-1.1.5.zip` | Release-Paket im OpenKNX-Format: Firmware, ETS-Daten (`Schaltaktor12.xml` + baggages), `Build-knxprod.ps1`, Liesmich |
| `release/SA-12-Schaltaktor-1.1.5.uf2` | dieselbe Firmware einzeln |
| `setup.sh` | holt OAM-SwitchActuator in genau dem Stand und legt die Applikation hinein |

## Kennung

| | |
| --- | --- |
| OpenKNX-Kennung | `0xAF` (Bereich für private Entwicklungen) |
| Applikationsnummer | `0x53` (Dimmer `0x2C`, Heizungsaktor `0x12`) |
| Version | 1.0 (ersetzt 0.15 bis 0.1; nach 0.15 ist im Versionsbyte der ETS kein 0.16 möglich) |
| Produkt | „Schaltaktor SA-12“, Applikation „SA-12-Schaltaktor“, Bestellnummer `SA-12` |

Vor einer Veröffentlichung als OpenKNX-Gerät die Kennung mit dem OpenKNX-Projekt abstimmen.

## knxprod erzeugen

Auf einem Windows-PC mit ETS und den [OpenKNX-Tools](https://github.com/OpenKNX/OpenKNXproducer/releases): `release/SA-12-Schaltaktor-1.1.5.zip` entpacken, im Ordner `ETS-Applikation` das Skript `Build-knxprod.ps1` ausführen, `Schaltaktor12.knxprod` in die ETS importieren. Das Paket entsteht mit `common/werkzeuge/release_paket.py` (gleicher Aufbau bei allen Geräten der Familie).

## Firmware

**Aufspielen:** BOOT-Taster der Front gedrückt halten, USB-C anstecken, `release/SA-12-Schaltaktor-1.1.5.uf2` auf das Laufwerk `RPI-RP2` kopieren. Danach in der ETS die Applikation programmieren.

**Selbst bauen** (PlatformIO, Git):

```
cd firmware
./setup.sh
cd build/OAM-SwitchActuator
pio run -e release_OpenKNX_Schaltaktor12
```

**So arbeitet die Hardwareschicht.** Das OpenKNX-Modul `OFM-SwitchActuator` spricht für Relais, Taster und Lichtpunkte nur „Pins“ an. Die Hardwareschicht stellt sie als virtuelle Pins bereit (`0x0100` …) und setzt sie um:

| virtueller Pin | Bedeutung | Umsetzung |
| --- | --- | --- |
| `0x0100`–`0x010B`, `0x0110`–`0x011B` | Relais ein / aus, Kanal 1–12 | Impuls 75 ms auf die passende Spule; höchstens 4 Spulen gleichzeitig, nie beide Spulen eines Relais |
| `0x0120`–`0x012B` | ohne Funktion | die Hardwareschicht fragt die Messchips selbst ab und übergibt fertige Werte an das Modul |
| `0x0140`–`0x014B` | Lichtpunkt Kanal 1–12 | grün, wenn der Kanal ein ist (Helligkeit 20 von 255) |
| `0x0150`–`0x015B` | Taster Kanal 1–12 | Tastenkette der Front, alle 5 ms gelesen |
| `0x0160`–`0x016B` | Vorsicherung Kanal 1–12 ausgelöst | Lichtpunkt rot (vor grün); NETZ-Lichtpunkt orange, solange eine Vorsicherung ausgelöst ist |

- Alle 50 ms (und bei jeder Änderung) schiebt die Front die 6 Registerbytes neu und gibt eine LATCH-Flanke. Sie übernimmt die Ausgänge und hält den Wächter der Basis wach. Bleibt die Firmware stehen, schaltet die Basis nach ca. 0,2 s alle Spulentreiber ab; die Relais behalten ihre Stellung.
- Vor jeder LATCH-Flanke wird vollständig neu geschoben, weil die Register während einer Messabfrage mittakten (siehe `docs/hardware.md`).
- **Basis-Kennung (X1.14, ab Zweig `pruefung-korrekturen`):** Vor allem anderen misst die Firmware die Kennung der Grundplatine (je Runde 16 Messungen, gewertet der Median; entschieden erst nach 3 gleichen Runden, `common/firmware/BasisKennung.h`). Bis zur Freigabe schiebt sie nichts über X1 und gibt keine LATCH-Flanke: Der Wächter hält alle Spulentreiber aus. Ist es keine Schaltaktor-Basis (0 V; Dimmer 1,05 V, Heizungsaktor 1,65 V, keine Basis 3,3 V), bleibt es dabei: NETZ blinkt schnell rot, im Protokoll steht alle 60 s ein Fehler, Schaltbefehle wirken nicht. Ergibt die Messung später dreimal in Folge 0 V (z. B. nach einer gestörten ersten Messung), wird freigegeben. Konsolenbefehl `sa12` zeigt Tasten, Kennung und ob die Ausgänge gesperrt sind. ETS-Objekte, Parameter und Speicher sind unverändert.

**Vorsicherung (ab 0.2).** Jeder Messchip misst die Spannung am Kanaleingang, also hinter dem LS/FI und vor dem Relais. Fehlt sie länger als 2 s (unter 100 V), sendet das neue Objekt **„Vorsicherung ausgelöst“** (DPT 1.005, je Kanal) eine 1, der Lichtpunkt des Kanals leuchtet rot und der NETZ-Lichtpunkt orange. Kehrt die Spannung zurück (über 160 V), sendet es eine 0. Das funktioniert unabhängig davon, ob das Relais ein oder aus ist.

- ETS: Kanal → „Messungen aktivieren“ = Ja → Seite „Messungen“ → **„Vorsicherung überwachen“** (Standard Ja). Für Kanäle ohne Zuleitung auf Nein stellen, sonst melden sie dauernd „ausgelöst“.
- Nach dem Start wird erst gemeldet, wenn die Messchips laufen (ca. 5 s) und ein eindeutiger Zustand vorliegt.
- Grenzen und Wartezeit lassen sich in `hardware.h` ändern (`OPENKNX_SWA_FUSE_LOW_V`, `_OK_V`, `_DELAY_MS`).
- **Objektnummern:** Jeder Kanal hat seit 0.2 10 statt 9 Objekte. Ab Kanal 2 verschieben sich die Nummern. Ein Gerät mit 0.1 lässt sich in der ETS auf 0.2 aktualisieren; die ETS übernimmt die Gruppenadressen.

**Speicher (ab 0.11):** Die ETS-Daten belegen mit Klimasteuerung und Beschattung rund 39 KB; der KNX-Bereich im Flash ist deshalb 64 KB groß (`KNX_FLASH_OFFSET=0xEC000`, wie beim LED-Dimmer). Nach dem Aufspielen von 0.11 das Gerät einmal komplett aus der ETS programmieren. Sonnenstand für den Beschattungscontroller: Build-Schalter `OPENKNX_SUN_POSITION`.

**Abfrage der Messchips.** Über UART mit 9600 Baud, siehe `docs/hardware.md`. Antwortet ein Chip dreimal in Folge nicht oder stimmt die Prüfsumme nicht, gehen Leistung, Strom und Spannung einmal auf 0 und der Zustand der Vorsicherung wird „unbekannt“. Antwortet gar kein Chip (Grundplatine ohne L/N), leuchtet NETZ rot. Bis Firmware 1.1.0 meldete das Gerät in diesem Fall rund 1200 V und 50 A.

**Phasenlage und Nulldurchgang (ab 1.1.2).** Nach jeder Runde Messwerte folgen ein bis zwei Phasenmessungen (je 75 ms). Die Netzuhr läuft auf dem Quarz der Front und wird von CF1 (Kanal 1) geführt. Beim Schalten schiebt die Firmware die Register vorab; die LATCH-Flanke kommt zeitgenau aus dem Hardware-Zeitgeber. Im Probelauf mit nachgebildeter Grundplatine lagen alle Kontakte höchstens 0,4 ms neben dem Nulldurchgang. Dazu kommt am echten Gerät die Streuung der Relais. Bedienung: [docs/kanalfunktionen.md](../docs/kanalfunktionen.md).

Tests ausführen (im Ordner `firmware`):

```
g++ -std=c++17 -Ihw test/test_sa12mains.cpp -o t && ./t
g++ -std=c++17 -Itest/mock -Ihw -I../common/firmware test/test_sa12hardware.cpp hw/Sa12Hardware.cpp -o t && ./t
g++ -std=c++17 -I../common/firmware ../common/firmware/test_basiskennung.cpp -o t && ./t
# Kanalfunktionen: zuerst Schaltaktor12.xml aus dem Release-Paket (Ordner data) nehmen
python3 test/param_abbild.py Schaltaktor12.xml param.bin
S=build/OFM-SwitchActuator/src
g++ -std=c++17 -w -DBOARD_OPENKNX_SCHALTAKTOR12 -Itest/mock_sax -Iapp -Ihw -I$S -Ibuild/OAM-SwitchActuator/include test/test_sax.cpp app/SaxModule.cpp $S/SwitchActuator*.cpp -o t && ./t param.bin
```

**Überlast- und Temperaturschutz (ab 1.1.3).** Siehe [docs/sicherheit.md](../docs/sicherheit.md#erwärmung-und-summenstrom). Der DS18B20 der Grundplatine wird alle 10 s gelesen (`hw/Sa12Temp.h`).

**Messwerte.** Umrechnung nach dem Datenblatt des BL0942 (Vref 1,218 V), eingetragen in `hardware.h`:

| Größe | Rechnung | Wert |
| --- | --- | --- |
| Spannung | Teiler 4 × 560 kΩ / **511 Ω** → 0,22807 mV je V; 73989 × 0,22807 / 1,218 | 13854,4 je V |
| Strom | CC6920BSO-30A 44 mV/A, Teiler 33 kΩ / 1 kΩ → 1,2941 mV je A; 305978 × 1,2941 / 1,218 | 325097 je A |
| Leistung | 3537 × 1,2941 × 0,22807 / 1,218² | 703,7 je W |
| Energie | 3,6 · 10⁶ × 703,7 / (1638,4 × 256) | 6040 Impulse je kWh |

Das sind Rechenwerte aus den Nennwerten der Bauteile (Spannungsteiler 1 %, Hall-Sensor einige %). Am ersten Gerät mit einer bekannten Last abgleichen und die vier Werte anpassen.

**Kanalfunktionen (ab 0.3, ein gemeinsamer Bereich ab 0.4).** Im Bereich „Schaltaktor“ steht nach „Allgemein“ die Tabelle **Kanalzuordnung**: je Kanal Bezeichnung, Funktion (Schaltkanal, Thermostat, Drehstrom über 3 Kanäle, Antriebe über 2 Kanäle: Rollladen, Jalousie, Raffstore, Markise, Vorhang, Leinwand, Fenster/Dachfenster, nicht benutzt) und Phase. Danach folgen nur die Kanalseiten, die sich daraus ergeben. Rollladen/Jalousie mit Position, Lamelle, Sperre, Wetteralarmen und **automatischer Fahrzeit über die Strommessung** (Lernfahrt). Beschreibung: [docs/kanalfunktionen.md](../docs/kanalfunktionen.md). Die neuen Objekte liegen ab Nummer 580 (bis 1117); die Nummern der Schaltkanäle ändern sich nicht. Ein Gerät mit 0.2 lässt sich in der ETS auf 0.15 aktualisieren; die Kanäle sind danach Schaltkanäle wie vorher.

**Noch nicht enthalten / am Muster zu prüfen**

- Vorzeichen der Leistung (`OPENKNX_SWA_BL0942_INVERT_DIRECTION`): Bezug muss positive Leistung ergeben.
- HAND-Taster und HAND-Lichtpunkt haben keine Funktion (das Modul kennt keinen Handbetrieb); die Kanaltaster schalten direkt.
- Schalten im Nulldurchgang: Ansprechzeiten der Relais einmessen (`sa12 zeit`), vorher schaltet das Gerät ohne Bezug zum Netz.
- Grenzwerte des Überlast- und Temperaturschutzes im Wärmetest bestätigen. Ein Alarmobjekt dafür fehlt noch (käme mit der nächsten ETS-Applikation).
- Unter Windows mit PlatformIO-Registry braucht der Bau nichts weiter. Ohne Zugriff auf die Registry die Bibliotheken FastCRC, TimerInterrupt_Generic, Regexp und ANSI (0.2.1) von GitHub nach `build/OAM-SwitchActuator/lib/` legen.

## Offen

- Erprobung der Firmware am ersten Gerät (siehe „Noch nicht enthalten / am Muster zu prüfen“).
- Kanalfunktionen (ab 0.3) am Muster erproben: Endlagen-Erkennung mit echten Rohrmotoren, Jalousie-Abgleich, Thermostat. 
