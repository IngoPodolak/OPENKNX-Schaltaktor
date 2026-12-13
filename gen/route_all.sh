#!/bin/bash
# Grundplatine komplett verdrahten: Sammelschienen, kurze Verbindungen zuerst (bleiben fest), dann der Rest,
# zum Schluss Masseflaechen auf B.Cu und In2.  Voraussetzung: gen_pcb_power.py ist gelaufen.
cd "$(dirname "$0")/.."
B=leistung/aktor_leistung.kicad_pcb
[ -f gen/mr_core.so ] || gcc -O3 -shared -fPIC -o gen/mr_core.so gen/mr_core.c
/usr/bin/python3 gen/trunks.py $B > /dev/null
/usr/bin/python3 gen/mr_dump.py $B /tmp/mr1.json
ESC=${ESC:-1.0} python3 gen/mr_route.py /tmp/mr1.json /tmp/mr1_res.json "Q*,NCS_*,IC_*,IOUT_*,IP_*,U_*" > /tmp/mr1.log; tail -1 /tmp/mr1.log
/usr/bin/python3 gen/mr_import.py $B /tmp/mr1_res.json
/usr/bin/python3 gen/mr_dump.py $B /tmp/mr2.json
cp $B /tmp/ra_step1.kicad_pcb
ESC=${ESC2:-0.8} ESCX="Q*,NCS_*" python3 gen/mr_route.py /tmp/mr2.json /tmp/mr2_res.json > /tmp/mr2.log; tail -3 /tmp/mr2.log
/usr/bin/python3 gen/mr_import.py $B /tmp/mr2_res.json
/usr/bin/python3 gen/pour_gnd.py $B
python3 gen/setup_pro.py leistung/aktor_leistung.kicad_pro > /dev/null
echo ALLES
