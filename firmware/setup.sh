#!/usr/bin/env bash
# Holt OAM-SwitchActuator mit seinen Abhängigkeiten nach build/, legt die eigene Applikation Schaltaktor12
# und die Hardwareschicht (hw/) hinein. Danach lässt sich die Firmware mit PlatformIO bauen.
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
# KNX-Stack: Endlosschleife und Neustartschleife, wenn das erste Objekt ohne Gruppenadresse sendet (in OpenKNX ab September 2026 behoben, noch nicht im Release)
grep -q "half-open" knx/src/knx/association_table_object.cpp || git -C knx apply "$HERE/patches/knx.patch"
# feste Hardware mit Messung (ohne Auswahl in der ETS)
grep -q SWA_FixedCanMeasure OFM-SwitchActuator/src/SwitchActuatorModule.share.xml || git -C OFM-SwitchActuator apply "$HERE/patches/OFM-SwitchActuator.patch"
# Kanalfunktionen (Tabelle und Kanalseiten) in den Bereich "Schaltaktor" einsetzen
python3 "$HERE/app/swa_einbinden.py" OFM-SwitchActuator/src "$HERE/app"
# GPIO-Manager: Erweiterungstyp für die eigene Hardwareschicht
grep -q OPENKNX_GPIO_T_CUSTOM OGM-Common/src/OpenKNX/GPIO/GPIO.h || git -C OGM-Common apply "$HERE/patches/OGM-Common.patch"
# Platine, Umgebung und Hardwaremodul in der Applikation
grep -q BOARD_OPENKNX_SCHALTAKTOR12 OAM-SwitchActuator/include/hardware.h || git -C OAM-SwitchActuator apply "$HERE/patches/OAM-SwitchActuator.patch"
# Firmware-Stand (dritte Stelle der Version, steht in der Info-Ausgabe der Konsole)
sed -i "s/firmwareRevision = [0-9]*;/firmwareRevision = 5;/" OAM-SwitchActuator/src/main.cpp
# OpenKNX-Module für Raumtemperaturregelung und Beschattung (in festem Stand)
for m in OFM-ClimateControl:0b1b82a OFM-ShutterControllerModule:e3f37c0; do
  name="${m%%:*}"; rev="${m##*:}"
  [ -d "$name/.git" ] || git clone --branch v1 "https://github.com/OpenKNX/$name.git" "$name"
  git -C "$name" checkout -q "$rev"
  ln -sfn "../../$name" "OAM-SwitchActuator/lib/$name"
  echo "ok  $name @ $rev"
done
# Objektblock 100 je Raum bzw. Beschattungskanal (übersichtliche Nummern): unsichtbares Reserve-Objekt %K99%
for t in OFM-ClimateControl/src/ClimateControl.templ.xml OFM-ShutterControllerModule/src/ShutterControllerModule.templ.xml; do
  grep -q '%CC%999' "$t" || sed -i '0,/<ComObjectTable>/s//<ComObjectTable>\n<ComObject Id="%AID%_O-%TT%%CC%999" Name="C%C%Reserve" Number="%K99%" ObjectSize="1 Bit" Text="Reserve" FunctionText="Reserve" ReadFlag="Disabled" WriteFlag="Disabled" CommunicationFlag="Disabled" TransmitFlag="Disabled" UpdateFlag="Disabled" ReadOnInitFlag="Disabled" DatapointType="DPST-1-1" \/>/' "$t"
done
# Objekte des Beschattungscontrollers "Beschattung n" statt "Jalousie n" (sonst verwechselbar mit Aktorkanälen)
sed -i 's/Jalousie %C%/Beschattung %C%/g' OFM-ShutterControllerModule/src/ShutterControllerModule.*.xml
cp "$HERE"/hw/Sa12*.h "$HERE"/hw/Sa12*.cpp OAM-SwitchActuator/src/
cp "$HERE"/../common/firmware/BasisKennung.h OAM-SwitchActuator/src/   # Prüfung der Basis-Kennung (für alle Geräte gleich)
cp "$HERE"/app/Schaltaktor12*.xml "$HERE"/app/Kanalfunktionen.share.xml "$HERE"/app/SaxModule.h "$HERE"/app/SaxModule.cpp OAM-SwitchActuator/src/
cp "$HERE/app/knxprod.h" OAM-SwitchActuator/include/knxprod.h
# Messchip-Bibliothek in festem Stand. Sie bindet "bl0942.h" klein geschrieben ein, die Datei heißt BL0942.h:
# unter Windows egal, unter Linux/macOS fehlt sie sonst -> Kopie mit kleinem Namen dazulegen.
BL_REV="31546b6"
[ -d BL0942/.git ] || git clone --branch spi-support https://github.com/ab-tools/BL0942.git BL0942
git -C BL0942 checkout -q "$BL_REV"
rm -rf OAM-SwitchActuator/lib/BL0942; mkdir -p OAM-SwitchActuator/lib/BL0942
cp -r BL0942/src BL0942/library.properties OAM-SwitchActuator/lib/BL0942/
[ -f OAM-SwitchActuator/lib/BL0942/src/bl0942.h ] || cp BL0942/src/BL0942.h OAM-SwitchActuator/lib/BL0942/src/bl0942.h
printf '{"type": "library", "name": "BL0942", "version": "1.0.1", "spec": {"owner": null, "id": null, "name": "BL0942", "requirements": null, "uri": "git+https://github.com/ab-tools/BL0942#spi-support"}}' > OAM-SwitchActuator/lib/BL0942/.piopm
echo "Fertig."
echo "  ETS-Applikation: build/OAM-SwitchActuator/src/Schaltaktor12.xml"
echo "  Firmware bauen:  cd build/OAM-SwitchActuator && pio run -e release_OpenKNX_Schaltaktor12"
echo "  Ergebnis:        .pio/build/release_OpenKNX_Schaltaktor12/firmware.uf2"
