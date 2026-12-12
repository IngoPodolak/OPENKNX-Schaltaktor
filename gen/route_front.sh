#!/bin/bash
# Frontplatine: Netzseite zuerst (nur rechts vom Isolator), dann SELV (nur links)
set -e
cd "$(dirname "$0")/.."
B=front/aktor_front.kicad_pcb
FR="xvfb-run -a java -jar ${FREEROUTING_JAR:-$HOME/tools/freerouting.jar}"
E="-1,10,0.7,70;205.3,10,207,70;-1,10,207,15.7;-1,64.3,207,70"
/usr/bin/python3 gen/pour.py $B GND_K:0.3,15.3,179.3,64.7 GND_M:180.7,15.3,205.7,64.7 2>/dev/null; python3 gen/setup_pro.py front/aktor_front.kicad_pro
KEEP="0,0,183.3,70;$E" /usr/bin/python3 gen/route_step.py export $B /tmp/fa.dsn "M_*,+3V3_M,GND_M" 2>/dev/null
rm -f /tmp/fa.ses; $FR -de /tmp/fa.dsn -do /tmp/fa.ses -mp 20 -mt 0 > /tmp/fa.log 2>&1
/usr/bin/python3 gen/route_step.py import $B /tmp/fa.ses 2>/dev/null; python3 gen/setup_pro.py front/aktor_front.kicad_pro
KEEP="176.6,0,210,70;$E" /usr/bin/python3 gen/route_step.py export $B /tmp/fb.dsn "*" 2>/dev/null
rm -f /tmp/fb.ses; $FR -de /tmp/fb.dsn -do /tmp/fb.ses -mp ${PASSES:-40} -mt 0 > /tmp/fb.log 2>&1
/usr/bin/python3 gen/route_step.py import $B /tmp/fb.ses 2>/dev/null; python3 gen/setup_pro.py front/aktor_front.kicad_pro
echo FERTIG
