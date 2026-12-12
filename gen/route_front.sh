#!/bin/bash
# Controllerfront: alle Signale ausser GND_K (Masseflaechen danach)
cd "$(dirname "$0")/.."
B=front/aktor_front.kicad_pcb
/usr/bin/python3 gen/route_step.py export $B /tmp/pf.dsn "[!G]*" 2>/dev/null
gen/fr19.sh /tmp/pf.dsn /tmp/pf.ses ${PASSES:-30}
/usr/bin/python3 gen/route_step.py import $B /tmp/pf.ses 2>/dev/null
python3 gen/setup_pro.py front/aktor_front.kicad_pro
echo FERTIG
