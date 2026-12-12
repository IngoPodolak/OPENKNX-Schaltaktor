# Generatoren (KiCad aus Python)

Bibliothek, Schaltpläne, Platzierung, Regeln und Routing-Schritte werden aus Python-Skripten erzeugt.
So lassen sich Varianten reproduzierbar ableiten.
Danach kann in KiCad normal von Hand weitergearbeitet werden.

## Voraussetzungen

- KiCad 7 (Python-Modul `pcbnew`, `kicad-cli`)
- Python 3
- [OpenKNX-KiCad-Lib](https://github.com/OpenKNX/OpenKNX-KiCad-Lib) geklont neben diesem Repository, oder Pfad in `OPENKNX_KICAD_LIB`
- Für die automatische Verdrahtung:
  - [Freerouting](https://github.com/freerouting/freerouting) v1.9.0 als `~/tools/freerouting.jar`, oder Pfad in `FREEROUTING_JAR`;
  - `xvfb-run`.

## Reihenfolge

```bash
python3 gen/gen_lib.py            # lib/aktor.kicad_sym
python3 gen/gen_fp.py             # lib/aktor.pretty
python3 gen/design_power.py       # Schaltplan Leistungsplatine -> leistung/
python3 gen/design_front.py       # Schaltplan Frontplatine     -> front/
python3 gen/gen_pcb_power.py      # Platzierung, Strompfade, Schlitze, Innenlage GND_M
python3 gen/gen_rules.py          # leistung/aktor_leistung.kicad_dru
python3 gen/setup_pro.py leistung/aktor_leistung.kicad_pro   # Netzklassen (nach dem Speichern der Platine!)
python3 gen/gen_pcb_front.py
python3 gen/setup_pro.py front/aktor_front.kicad_pro
python3 gen/drc.py <platine>      # DRC-Bericht nach Typen
python3 gen/render.py <platine> <png> <Lagen>   # Vorschaubild
```

## Routing

`gen/route_step.py` exportiert Netzgruppen als Specctra-DSN und liest die SES-Antwort wieder ein. Dabei gilt:

- Netzspannungsnetze und schon verlegte Netze bleiben als Hindernisse erhalten.
- Neue Spuren werden gesperrt.

Freerouting 1.9 öffnet bei Warnungen einen Dialog. `gen/fr19.sh` erkennt das und legt ein Bildschirmfoto ab.

| Platine | Vorgehen |
|---|---|
| Frontplatine | `gen/route_front.sh`: erst die Netzseite rechts vom Isolator, dann die SELV-Seite mit Sperrfläche (8 mm) |
| Leistungsplatine | erst die Analoggruppe (`U_*, IP_*, IN_*, IOUT_*, IZ_*`), dann alle übrigen Kleinspannungsnetze. In1.Cu wird im DSN als `power`-Lage markiert, GND_M wird am Ende über Vias an die Innenlage angebunden. |

Nach dem Routing in KiCad alle Zonen neu füllen (B) und den DRC laufen lassen.
