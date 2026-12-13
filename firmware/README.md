# Firmware und ETS-Applikation

> Stand 13.12.2026: **ETS-Applikation 0.1 fertig** (geprüft mit OpenKNXproducer 4.3.12, alle Prüfungen ohne Fehler).
> Die **Firmware** (Hardwareschicht für SPI-Register, Relais-Spulen, BL0942, Nulldurchgang, Front) **folgt** – bis dahin passt keine Firmware zu dieser knxprod.

## Grundlage

OpenKNX [`OAM-SwitchActuator`](https://github.com/OpenKNX/OAM-SwitchActuator) mit dem Modul `OFM-SwitchActuator` (Schaltkanäle mit Strommessung, Frontbedienung), Logikmodul (99 Kanäle) und Funktionsblöcken – wie beim LED-Dimmer.

| Ordner/Datei | Inhalt |
| --- | --- |
| `app/Schaltaktor12.xml`, `.conf.xml`, `.share.xml` | eigene Applikation: **12 Kanäle**, Strommessung fest eingeschaltet, Frontbedienung |
| `app/knxprod.h` | vom OpenKNXproducer erzeugte Kopfdatei (Parameter- und KO-Nummern für die Firmware) |
| `patches/OFM-SwitchActuator.patch` | kleine Ergänzung `%SWA_FixedCanMeasure%`: feste Hardware ohne Auswahlfeld, aber mit Messung |
| `setup.sh` | holt OAM-SwitchActuator in genau dem Stand und legt die Applikation hinein |
| `release/knxprod-bausatz.zip` | aufgelöste Applikation (`Schaltaktor12.xml` + baggages) zum Signieren auf einem PC mit ETS |

## Kennung

| | |
| --- | --- |
| OpenKNX-Kennung | `0xAF` (Bereich für private Entwicklungen) |
| Applikationsnummer | `0x53` (Dimmer `0x2C`, Heizungsaktor `0x12`) |
| Version | 0.1 |
| Produkt | „Schaltaktor REG 12CH (OpenKNX)“, Bestellnummer `OpenKnxSchaltaktor12` |

Vor einer Veröffentlichung als OpenKNX-Gerät die Kennung mit dem OpenKNX-Projekt abstimmen.

## knxprod erzeugen

Auf einem Windows-PC mit ETS: `release/knxprod-bausatz.zip` entpacken, `OpenKNXproducer-x64.exe` (Release 4.3.12, Ordner `tools\Windows`) dazulegen, `knxprod-erzeugen.bat` starten, `Schaltaktor12.knxprod` in die ETS importieren.

## Offen

- Hardwareschicht der Firmware (RP2040 der Controllerfront: SPI über ISO7762 zu 74HC595/ULN2003 und 12 × BL0942, Wächter über LATCH, Nulldurchgang aus der Messung).
- Jalousie/Rollladen über Kanalpaare: im Modul `OFM-SwitchActuator` nicht enthalten – eigenes Modul (z. B. OpenKNX-Rollladenmodul) in einer späteren Version.
