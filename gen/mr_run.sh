#!/bin/bash
# Rasterrouter mit Wiederholung: Netze, die offen bleiben, kommen im naechsten Durchlauf zuerst an die Reihe.
# mr_run.sh <geometrie.json> <ergebnis.json> [Durchlaeufe]
D=$(dirname "$0"); F=""; BEST=99999
for i in $(seq 1 ${3:-6}); do
  FIRST="$F" python3 $D/mr_route.py "$1" /tmp/mr_try.json > /tmp/mr_try.log 2>&1
  N=$(python3 -c "import json;r=json.load(open('/tmp/mr_try.json'));print(sum(r['fail'].values()))")
  NEW=$(python3 -c "import json;r=json.load(open('/tmp/mr_try.json'));print(','.join(n for n in r['fail'] if not n.startswith('+') and n!='GND_M'))")
  echo "Durchlauf $i: offen $N  $(python3 -c "import json;r=json.load(open('/tmp/mr_try.json'));print({k:v for k,v in r['fail'].items() if k.startswith('+') or k=='GND_M'}, len(r['fail']))")"
  if [ "$N" -lt "$BEST" ]; then BEST=$N; cp /tmp/mr_try.json "$2"; fi
  [ "$N" = 0 ] && break
  F="$NEW,$F"
done
echo "bestes Ergebnis: offen $BEST"
