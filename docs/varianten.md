# Varianten erstellen

Das Projekt ist so aufgebaut, dass sich weitere Geräte und Varianten aus denselben Bausteinen ableiten lassen.
Jede Variante muss die [OpenKNX-Designrichtlinie](openknx-designrichtlinie.md) einhalten.

## Was wo festgelegt ist

| Was | Datei | Größe |
|---|---|---|
| Kanalzahl, ADC-Anzahl | `gen/design_power.py` | `NCH = 12`, `NADC = 3` |
| Schaltung je Kanal (Relais, Hall, Teiler) | `gen/design_power.py` (Kanal-Blätter) | |
| Frontplatine (KNX, LEDs, Taster, Isolator) | `gen/design_front.py` | Kanalzahl aus der Schleife `range(1, 13)` |
| Symbole und Footprints | `gen/gen_lib.py`, `gen/gen_fp.py` | |
| Platinengröße, Spaltenraster, Klemmenlage | `gen/gen_pcb_power.py` | `W`, `H`, Spalten `x_j = 2,5 + 29,5·j` |
| Platzierung Frontplatine | `gen/gen_pcb_front.py` | `col_x(j)` |
| Isolationsregeln | `gen/gen_rules.py`, `front/aktor_front.kicad_dru` | |
| Netzklassen | `gen/setup_pro.py` | |

## Typische Varianten

| Variante | Änderung |
|---|---|
| **6-fach, 6 TE** | `NCH = 6`, `NADC = 2`; Platinenbreite 101 mm. Spaltenzahl in `gen_pcb_power.py` auf 3 reduzieren, Netzteil-Spalte bleibt. |
| **ohne Messung (nur Schalten)** | Hall-Sensoren durch Drahtbrücke/Kupfer ersetzen, Teiler und ADCs entfallen. Die Sicherungsüberwachung entfällt dann ebenfalls, oder man setzt einen einfachen Spannungsdetektor je Kanal ein. |
| **16 A statt 20 A** | Relais HFE20 → 16-A-Typ mit gleichem Raster. Leiterbreiten können bleiben. |
| **Jalousieaktor** | Hardware identisch. Nur die Firmware (Kanalpaare) ändert sich. |
| **Aufputz** | Platinen identisch. Nur das Gehäuse-Unterteil ändert sich (`gehaeuse/`). |
| **anderes Gerät der Reihe (Dimmer, Heizungsaktor)** | Frontplatine übernehmen: KNX, PROG, BOOT, USB-C unten auf der Einspeiseseite, LED-/Tasterreihe. Nur die Leistungsplatine wird neu entworfen. |

## Vorgehen

1. Neuen Branch oder eigenes Repository `OPENKNX-<Gerät>` anlegen.
2. `docs/openknx-designrichtlinie.md` unverändert übernehmen.
3. Parameter in `gen/` anpassen und die Generatoren laufen lassen (siehe [generator.md](generator.md)).
4. In KiCad prüfen:
   - Designprüfung (DRC) ohne Fehler bei `clearance`, `hole_clearance` und `unconnected_items`.
   - Isolationsabstände nach [sicherheit.md](sicherheit.md).
5. Fertigungsdaten erzeugen ([fertigung.md](fertigung.md)).
