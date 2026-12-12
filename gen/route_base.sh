#!/bin/bash
# Grundplatine in Gruppen (Freerouting 1.9 stuerzt bei sehr grossen Laeufen intern ab)
# Aufruf: route_base.sh "<Netzmuster>" <Paesse>
cd "$(dirname "$0")/.."
B=leistung/aktor_leistung.kicad_pcb
/usr/bin/python3 gen/route_step.py export $B /tmp/pb.dsn "$1" 2>/dev/null
python3 - <<'PY'
import re
s=open('/tmp/pb.dsn').read()
s=re.sub(r'(\(layer In1\.Cu\s*\(type )signal', r'\1power', s)
import os
if os.environ.get("RIPUP"):
    import sys; sys.path.insert(0,'gen'); from trunks import NAMES
    def unfix(m):
        line=m.group(0)
        nm=re.search(r'\(net "?([^")]+)"?\)', line)
        if line.startswith('(wire (path In2.Cu') and nm and nm.group(1) in NAMES:
            return line
        return line.replace('(type fix)','(type route)')
    s=re.sub(r'\(wire \(path (?!F\.Cu)[^\n]*?\(type fix\)', unfix, s)
    s=re.sub(r'(\(via [^\n]*?)\(type fix\)', r'\1(type route)', s)
open('/tmp/pb.dsn','w').write(s)
PY
gen/fr19.sh /tmp/pb.dsn /tmp/pb.ses ${2:-12}
grep -q "(wire" /tmp/pb.ses && /usr/bin/python3 gen/route_step.py import $B /tmp/pb.ses 2>/dev/null || echo "SES ohne Leiterbahnen"
python3 gen/setup_pro.py leistung/aktor_leistung.kicad_pro
echo FERTIG
