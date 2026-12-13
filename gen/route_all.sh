#!/bin/bash
# Grundplatine komplett verdrahten: Sammelschienen, kurze Verbindungen zuerst (bleiben fest), dann der Rest,
# zum Schluss Masseflaechen auf B.Cu und In2.  Voraussetzung: gen_pcb_power.py ist gelaufen.
cd "$(dirname "$0")/.."
B=${BOARD:-leistung/aktor_leistung.kicad_pcb}
T=${T:-/tmp/}
[ -f gen/mr_core.so ] || gcc -O3 -shared -fPIC -o gen/mr_core.so gen/mr_core.c
# Wahlweise (COIL=1): Spulenleitungen der Relais vorab auf Unter- und Oberseite verlegen. Im Versuch schlechter - die
# Leitungen nehmen dem Bus den Platz auf der Unterseite -, deshalb abgeschaltet.
if [ "${COIL:-0}" = 1 ]; then
/usr/bin/python3 gen/mr_dump.py $B ${T}mr0.json F > /dev/null
LCALL=${LCALL0:-8,0} ESC=${ESC0:-0.8} ESCX="SET_*,RST_*" python3 gen/mr_route.py ${T}mr0.json ${T}mr0_res.json "SET_*,RST_*" > ${T}mr0.log; tail -1 ${T}mr0.log
/usr/bin/python3 gen/mr_import.py $B ${T}mr0_res.json F
fi
/usr/bin/python3 gen/trunks.py $B > /dev/null
/usr/bin/python3 gen/mr_dump.py $B ${T}mr1.json
ESC=${ESC:-1.0} python3 gen/mr_route.py ${T}mr1.json ${T}mr1_res.json "Q*,NCS_*,IC_*,IOUT_*,IP_*,U_*" > ${T}mr1.log; tail -1 ${T}mr1.log
/usr/bin/python3 gen/mr_import.py $B ${T}mr1_res.json
/usr/bin/python3 gen/mr_dump.py $B ${T}mr2.json
cp $B ${T}ra_step1.kicad_pcb
FIRST=${FIRST2:-SCK_M,SET_11,SET_12} ESC=${ESC2:-0.7} ESCX="Q*,NCS_*" python3 gen/mr_route.py ${T}mr2.json ${T}mr2_res.json > ${T}mr2.log; tail -3 ${T}mr2.log
/usr/bin/python3 gen/mr_import.py $B ${T}mr2_res.json
/usr/bin/python3 gen/pour_gnd.py $B
[ -n "$BOARD" ] || python3 gen/setup_pro.py leistung/aktor_leistung.kicad_pro > /dev/null
echo ALLES
