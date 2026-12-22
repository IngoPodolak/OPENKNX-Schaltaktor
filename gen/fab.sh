#!/bin/bash
# Fertigungsdaten JLCPCB: Gerber + Bohrdaten (zip), Bestueckliste, Positionsdatei, Schaltplan-PDF
cd "$(dirname "$0")/.."
mkdir -p fertigung
for P in leistung/aktor_leistung; do   # die Controllerfront hat eigene Fertigungsdaten in common/controllerfront/kicad/front/fertigung/
  N=$(basename $P)
  D=$(mktemp -d)
  L="F.Cu,B.Cu,F.Paste,B.Paste,F.SilkS,B.SilkS,F.Mask,B.Mask,Edge.Cuts"
  [ "$N" = aktor_leistung ] && L="F.Cu,In1.Cu,In2.Cu,B.Cu,F.Paste,B.Paste,F.SilkS,B.SilkS,F.Mask,B.Mask,Edge.Cuts"
  kicad-cli pcb export gerbers --layers "$L" --subtract-soldermask --no-x2 -o $D/ $P.kicad_pcb >/dev/null
  kicad-cli pcb export drill --format excellon --excellon-separate-th --generate-map --map-format gerberx2 -o $D/ $P.kicad_pcb >/dev/null
  (cd $D && zip -q -r - .) > fertigung/${N}-gerber.zip
  rm -rf $D
  kicad-cli pcb export pos --format csv --units mm --side both -o /tmp/${N}-pos.csv $P.kicad_pcb >/dev/null
  python3 gen/jlc.py $P.kicad_pcb /tmp/${N}-pos.csv fertigung/${N}
  python3 common/werkzeuge/cpl_pruefen.py $P.kicad_pcb fertigung/${N}-bom.csv fertigung/${N}-cpl.csv   # Drehung/Lage nach der JLCPCB-Bibliothek
  kicad-cli sch export pdf -o fertigung/${N}-schaltplan.pdf $P.kicad_sch >/dev/null
done
ls -la fertigung
