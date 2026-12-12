#!/bin/bash
# Grundplatine komplett verdrahten: Sammelschienen, kurze Verbindungen zuerst (bleiben fest), dann der Rest,
# zum Schluss Masseflaechen auf B.Cu und In2.  Voraussetzung: gen_pcb_power.py ist gelaufen.
cd "$(dirname "$0")/.."
B=leistung/aktor_leistung.kicad_pcb
[ -f gen/mr_core.so ] || gcc -O3 -shared -fPIC -o gen/mr_core.so gen/mr_core.c
/usr/bin/python3 gen/trunks.py $B > /dev/null
/usr/bin/python3 gen/mr_dump.py $B /tmp/mr1.json
python3 gen/mr_route.py /tmp/mr1.json /tmp/mr1_res.json "Q*,NCS_*,IC_*,IOUT_*,IP_*,U_*" | tail -1
/usr/bin/python3 gen/mr_import.py $B /tmp/mr1_res.json
/usr/bin/python3 gen/mr_dump.py $B /tmp/mr2.json
python3 gen/mr_route.py /tmp/mr2.json /tmp/mr2_res.json | tail -1
/usr/bin/python3 gen/mr_import.py $B /tmp/mr2_res.json
/usr/bin/python3 gen/pour_gnd.py $B
python3 gen/setup_pro.py leistung/aktor_leistung.kicad_pro > /dev/null
echo ALLES
