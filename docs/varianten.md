# Varianten erstellen

Das Projekt ist so aufgebaut, dass sich weitere Geräte und Varianten aus denselben Bausteinen ableiten lassen.
Jede Variante muss die [OpenKNX-Designrichtlinie](openknx-designrichtlinie.md) einhalten.

## Was wo festgelegt ist

| Was | Datei | Größe |
|---|---|---|
| Kanalzahl | `gen/design_power.py` | `NCH = 12` (ein Messchip, ein halbes Register und ein halber Treiber je Kanal) |
| Schaltung je Kanal (Relais, Hall, Teiler) | `gen/design_power.py` (Kanal-Blätter) | |
| Frontplatine (KNX, LEDs, Taster, Isolator) | `gen/design_front.py` | Kanalzahl aus der Schleife `range(1, 13)` |
| Symbole und Footprints | `gen/gen_lib.py`, `gen/gen_fp.py` | |
| Platinengröße, Spaltenraster, Klemmenlage | `gen/gen_pcb_power.py` | `W`, `H`, `X0 = 20`, `COLW = 26`, Kanal `T(k) = 26,5 + 13·(k−1)` |
| Platzierung Controllerfront | `gen/gen_pcb_front.py` | `T(k)`, Servicefeld links, Gerätespalte rechts |
| Isolationsregeln | `gen/gen_rules.py`, `front/aktor_front.kicad_dru` | |
| Netzklassen | `gen/setup_pro.py` | |

## Typische Varianten

| Variante | Änderung |
|---|---|
| **6-fach, 6 TE** | `NCH = 6`, `NCOL = 3`; Platinenbreite 101 mm (Insel 18 + 3 × 26 + Netzteil 5 mm zu knapp → Netzteil-Modul kleiner wählen). |
| **ohne Messung (nur Schalten)** | Hall-Sensoren durch Drahtbrücke/Kupfer ersetzen, Teiler und Messchips entfallen. Die Sicherungsüberwachung entfällt dann ebenfalls, oder man setzt einen einfachen Spannungsdetektor je Kanal ein. |
| **500 A Einschaltstrom** | Relais HFE20 (29 × 12,7) statt HF163F-L16: Spalten 29,5 mm, dann nur noch 10 Kanäle in 12 TE (Insel + Netzteil). |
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
