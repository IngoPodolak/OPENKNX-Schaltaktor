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
python3 gen/gen_rules.py leistung/aktor_leistung.kicad_dru
python3 gen/setup_pro.py leistung/aktor_leistung.kicad_pro   # Netzklassen (nach dem Speichern der Platine!)
python3 gen/gen_pcb_front.py
python3 gen/setup_pro.py front/aktor_front.kicad_pro
python3 gen/drc.py <platine>      # DRC-Bericht nach Typen
python3 gen/render.py <platine> <png> <Lagen>   # Vorschaubild
```

## Verdrahtung (Routing)

`gen/route_step.py` exportiert die Platine als Specctra-DSN und liest die SES-Datei von Freerouting wieder ein (eigener Importer).
- Netzspannungsnetze und schon verlegte Netze bleiben als Hindernisse erhalten.
- `UNLOCK=1` erlaubt dem Router, bestehende Bahnen umzulegen; `REPLACE=1` ersetzt beim Import alle Bahnen.
- `KEEP="x0,y0,x1,y1;…"` legt Sperrflächen nur für den Router an (z. B. Platinenrand).
- `NOZONES=NETZ` blendet Flächen eines Netzes für den Export aus.

| Skript | Zweck |
|---|---|
| `gen/route_base.sh "<Muster>" <Pässe>` | Grundplatine in Gruppen: alle Signale außer Masse, In1 im DSN als Versorgungslage (keine Bahnen). `RIPUP=1` gibt bestehende Bahnen (außer Lastkupfer und Sammelschienen) zum Umlegen frei, `REPLACE_NETS=1` ersetzt beim Import die Netze aus der SES |
| `gen/trunks.py` | Sammelschienen der langen Netze auf In2 (vor dem letzten Routinglauf) |
| `gen/route_front.sh` | Controllerfront: alle Signale |
| `gen/fr19.sh` | Freerouting 1.9 im virtuellen Display, erkennt Warn-Dialoge |
| `gen/pour.py` | Masseflächen auf F.Cu/B.Cu |
| `gen/stitch.py` | Via + kurze Bahn je SMD-Massepad, das noch keine Verbindung hat |
| `gen/stitch_grid.py`, `gen/stitch_islands.py` | Rastervias bzw. ein Via je Flächeninsel |
| `gen/silk.py` | weiße Beschriftung (Kanalnummern, Klemmen, Typzeile) |
| `gen/fab.sh` + `gen/jlc.py` | Gerber/Bohrdaten (zip), BOM und CPL im JLCPCB-Format, Schaltplan-PDF nach `fertigung/` |

Ablauf Grundplatine:

```bash
gen/route_base.sh "U_*,IP_*,IN_*,IOUT_*,IZ_*,CAP_*,REFIN_*" 10   # Messkanäle zuerst
python3 gen/trunks.py leistung/aktor_leistung.kicad_pcb           # Sammelschienen auf In2
RIPUP=1 REPLACE_NETS=1 gen/route_base.sh "[!G]*" 20               # restliche Signale
python3 gen/stitch.py leistung/aktor_leistung.kicad_pcb GND_M     # Massepads auf die In1-Fläche
```

Die Sperrflächen „HV-Sperre“ (Lastkupfer + 3,05 mm, nur F.Cu) sind nur für den Autorouter da: Durchkontaktierungen gehen durch alle Lagen und dürfen dem Lastkupfer nicht näher als 3 mm kommen.

### Eigener Rasterrouter (Grundplatine)

Freerouting kommt mit den vielen Sperrflächen nicht zurecht. Für die Basis gibt es deshalb einen eigenen Router:

```bash
python3 gen/trunks.py leistung/aktor_leistung.kicad_pcb           # Sammelschienen auf In2
python3 gen/mr_dump.py leistung/aktor_leistung.kicad_pcb mr.json  # Geometrie auslesen (pcbnew)
gcc -O3 -shared -fPIC -o gen/mr_core.so gen/mr_core.c             # Suchkern
python3 gen/mr_route.py mr.json ergebnis.json ["Netzmuster,..."]   # verdrahten (numpy, scipy)
python3 gen/mr_import.py leistung/aktor_leistung.kicad_pcb ergebnis.json
```

- Raster 0,1 mm, Lagen B.Cu und In2, Abstände wie in den Regeln (0,2 mm Signal – Grenze von JLCPCB bei 2 oz; `CLR` ändert den Wert, 3,0 mm zu Netzspannung, SELV-Insel getrennt).
- Durchkontaktierungen nur dort, wo auf F.Cu kein Lastkupfer in 3 mm Nähe liegt.
- Bleibt ein Netz offen, darf es fremde, schon verlegte Signalbahnen verdrängen; die kommen danach neu an die Reihe. Versorgungsnetze werden nicht verdrängt.
- Masse: jedes Pad braucht nur den Weg zur nächsten Durchkontaktierung (In1 ist Massefläche).
- Fluchtweg: mit `ESC=<mm>` bleibt vor jedem Pin der 16-poligen Bausteine (Register, Spulentreiber) ein Streifen nach außen frei, damit Nachbarleitungen mittlere Pins nicht einschließen; `ESCX` nennt Netze ohne Fluchtweg.
- Der ganze Ablauf steht in `gen/route_all.sh`: Schienen, zuerst die kurzen Verbindungen (bleiben fest), dann alles Übrige, Masseflächen auf B.Cu/In2. Dauer etwa 10 Minuten. Danach `python3 gen/silk.py basis <platine>` für die Beschriftung.
- Stellgrößen von `route_all.sh`: `ESC2` (Fluchtweg der letzten Stufe, Vorgabe 0.7), `FIRST2` (Netze, die zuerst verlegt werden), `BOARD=<kopie.kicad_pcb>` und `T=<ordner>/` für einen Lauf auf einer Kopie (mit `.map.json` und `.kicad_pro` daneben). Bleibt nach einer Änderung etwas offen, zwei Varianten nebeneinander rechnen und die fehlerfreie übernehmen.
- Viele Verbindungen der Kanalzone, des Schaltreglers und des Watchdogs legt schon `gen/gen_pcb_power.py` fest (Liste `pretracks`); der Router verlegt nur den Rest.
- `python3 gen/mr_dump.py <platine> <json> F` gibt statt In2 die Oberseite als zweite Lage aus (mit `mr_import.py … F` zurück); gedacht für Spulenleitungen unter den Relais, derzeit nicht benutzt.
- Stand: verlegt die Grundplatine vollständig (0 offen); das Ergebnis wird immer mit dem KiCad-DRC gegengeprüft (`gen/drc.py`).

Nach dem Routing in KiCad alle Zonen neu füllen (B) und den DRC laufen lassen.

### Hinweise (Stand 13.12.2026)

- `gen/design_power.py` und `gen/design_front.py` schreiben die Projektdatei (`.kicad_pro`) neu. Danach immer `python3 gen/setup_pro.py <projekt>.kicad_pro` aufrufen, sonst prüft der DRC mit den KiCad-Vorgaben statt mit den Projektregeln.
- Controllerfront: Die Buchse USB4115-03-C und ihre Umgebung (USB-Netze, +5 V, MISO, CS, 1-Wire, R2) sind von Hand in der Platine verlegt. `gen/gen_pcb_front.py` erzeugt nur die Platzierung; ein kompletter Neuaufbau der Front verwirft diese Handarbeit.
- Skripte, die eine Platine aus einem anderen Ordner laden und im Projektordner speichern, überschreiben ebenfalls die Projektdatei.
