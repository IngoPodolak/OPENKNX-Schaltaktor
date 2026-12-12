#!/bin/bash
# Freerouting v1.9.0: https://github.com/freerouting/freerouting/releases
# fr19.sh <dsn> <ses> <passes>  -- Freerouting 1.9 im virtuellen Display, Dialog-Erkennung
rm -f "$2"
xvfb-run -a -s "-screen 0 1280x900x24" sh -c "java -jar ${FREEROUTING_JAR:-$HOME/tools/freerouting.jar} -de $1 -do $2 -mp $3 -mt 0 > $2.log 2>&1 & JP=\$!; sleep 40; grep -q 'Starting auto' $2.log || { import -window root $2.png; kill \$JP; exit 3; }; wait \$JP"
