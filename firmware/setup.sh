#!/usr/bin/env bash
# Holt OAM-SwitchActuator mit seinen Abhängigkeiten nach build/ und legt die eigene Applikation Schaltaktor12 hinein.
# Aufruf im Ordner firmware/:  ./setup.sh
# ETS-Applikation prüfen/auflösen:  cd build/OAM-SwitchActuator/src && OpenKNXproducer create --Debug Schaltaktor12
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
BUILD="$HERE/build"; mkdir -p "$BUILD"; cd "$BUILD"
OAM_REV="15822590d528c68e826ee5d78d358f06f16461b4"   # OAM-SwitchActuator, Stand der Applikation 0.1
[ -d OAM-SwitchActuator/.git ] || git clone https://github.com/OpenKNX/OAM-SwitchActuator.git
git -C OAM-SwitchActuator checkout -q "$OAM_REV"
tail -n +2 OAM-SwitchActuator/dependencies.txt | tr -d '\r' | while read -r hash branch path url; do
  [ -z "${hash:-}" ] && continue
  name="$(basename "$path")"
  [ -d "$name/.git" ] || git clone --branch "$branch" "$url" "$name"
  git -C "$name" checkout -q "$hash"
  rm -rf "OAM-SwitchActuator/lib/$name"; ln -s "../../$name" "OAM-SwitchActuator/lib/$name"
  echo "ok  $name @ $hash"
done
# feste Hardware mit Messung (ohne Auswahl in der ETS)
grep -q SWA_FixedCanMeasure OFM-SwitchActuator/src/SwitchActuatorModule.share.xml || git -C OFM-SwitchActuator apply "$HERE/patches/OFM-SwitchActuator.patch"
cp "$HERE"/app/Schaltaktor12*.xml OAM-SwitchActuator/src/
cp "$HERE/app/knxprod.h" OAM-SwitchActuator/include/knxprod.h
echo "Fertig. Applikation: build/OAM-SwitchActuator/src/Schaltaktor12.xml"
