# Kanalfunktionen (ab Applikation 0.3)

Unter **„Kanalfunktionen → Kanalzuordnung“** bekommt jeder der 12 Kanäle eine Funktion, eine Phase und bei Drehstrom einen Leitkanal. Die Tabelle ist die zentrale Stelle; die Seiten unter „Schaltaktor“ gelten nur noch für Kanäle mit der Funktion **Schaltkanal**. Bei allen anderen Funktionen zeigt die Schaltkanal-Seite nur einen Hinweis.

| Funktion | was der Kanal macht | eigene Seite |
| --- | --- | --- |
| **Schaltkanal** (Standard) | wie bisher: Schalten, Ein-/Ausschaltverzögerung, Treppenlicht mit Vorwarnung und Nachtriggern, Sperre, Szenen, Zentral, Öffner/Schließer, Messwerte, Vorsicherung. Optional mit **Drehstrom-Überwachung** (siehe unten) | Schaltaktor → Kanal n |
| **Schaltkanal mit Thermostat** | Zweipunktregler, schaltet den Kanal selbst nach Ist- und Sollwert (Heizen oder Kühlen) | Kanal n: Thermostat |
| **Drehstrom-Folgekanal** | schaltet immer mit seinem Leitkanal (frei wählbar, Kanal 1–12), hat keine eigenen Objekte | – |
| **Rollladen** / **Jalousie** | nur auf ungeraden Kanälen 1, 3, 5, 7, 9, 11: dieser Kanal fährt **auf**, der folgende **ab** | Kanal n/n+1: Behang |
| **nicht benutzt** | Relais bleibt aus, keine Objekte | – |

Die früheren festen Dreiergruppen des Schaltkanals für Drehstrom (Kanal 1 mit 2 und 3 usw.) gibt es weiterhin. Mit dem Drehstrom-Folgekanal ist die Zuordnung aber frei, zum Beispiel Kanal 5 als Leitkanal mit 9 und 12 als Folgekanälen.

## Phase

Je Kanal: **automatisch**, **L1**, **L2** oder **L3**. Die Phase wird gebraucht für

- **Leistung je Phase**: 3 Objekte „Leistung L1/L2/L3“ (DPT 14.056), Summe der Kanäle mit fest zugeordneter Phase. Sie senden bei einer Änderung um mindestens 10 W und 5 % sowie alle 5 Minuten.
- die Zuordnung in der Visualisierung bzw. für ein Lastmanagement.

**Stand „automatisch“:** Die Phasenerkennung ist vorbereitet (Parameter, Konzept unten), aber **noch nicht in der Firmware**. Kanäle mit „automatisch“ zählen in der Leistung je Phase bis dahin nicht mit. Wer die Summen jetzt braucht, stellt die Phase fest ein.

### Konzept für die automatische Erkennung

Jeder Kanal hat einen eigenen Messchip BL0942. Der liefert neben den Effektivwerten auch die **Momentanwerte der Spannung** (Register V_WAVE, ca. 7,8 kHz Abtastrate). Ablauf:

1. Bezugskanal wählen: der erste Kanal mit Spannung (über 160 V). Er gilt als Bezug „0°“, also L1 für dieses Gerät.
2. Je Kanal abwechselnd mit dem Bezugskanal ca. 100 ms V_WAVE lesen (5 Perioden). Die beiden Messchips hängen am selben SPI-Bus; jeder Messblock bekommt einen Zeitstempel aus dem gemeinsamen Zeitgeber der Front.
3. Phasenlage der Grundschwingung je Block mit einer Ausgleichsrechnung bei 50 Hz bestimmen (Sinus und Kosinus über die Abtastwerte aufsummieren), über den Zeitstempel auf denselben Zeitpunkt umrechnen.
4. Differenz zum Bezug: etwa 0° → gleiche Phase, etwa 120° → nächste, etwa 240° → übernächste. Toleranz ±30°, sonst „unbekannt“. Ergebnis 3-mal bestätigen.
5. Das Gerät kennt nur relative Lagen. Welche Phase „L1“ heißt, legt ein Kanal mit fester Phase fest. Gibt es keinen, gilt der Bezugskanal als L1.
6. Wiederholen nach jedem Neustart und wenn ein Kanal neu Spannung bekommt (Vorsicherung wieder ein).

Offen ist, ob die SPI-Rate (höchstens 900 kHz) und die Abtastung von V_WAVE ohne Lücken reichen. Das lässt sich erst am Muster prüfen. Notfalls reicht schon ein Nulldurchgangs-Vergleich: Der BL0942 hat einen Nulldurchgangs-Ausgang, der hier aber nicht verdrahtet ist.

## Drehstrom

- **Folgekanal:** Ein Kanal mit „Drehstrom-Folgekanal“ folgt dem gewählten Leitkanal (der Schaltkanal oder Thermostat sein muss). Zeitfunktionen, Treppenlicht, Sperre und Szenen des Leitkanals wirken damit auf die ganze Gruppe.
- **Drehstrom-Überwachung** (Haken beim Leitkanal in der Tabelle): Das Objekt **„Drehstrom: Phasenausfall“** (DPT 1.005) meldet eine 1, sobald die Vorsicherung des Leitkanals oder eines seiner Folgekanäle ausgelöst hat (keine Spannung am Kanaleingang). Bei einem Motor kann man es zum Abschalten verwenden.

## Rollladen und Jalousie

Das Kanalpaar wird als Einheit gesteuert. **Die Firmware schaltet nie beide Relais zugleich ein.** Bei einem Richtungswechsel hält sie an, wartet die Umschaltpause ab und fährt dann in die neue Richtung. Eine mechanische Verriegelung gibt es nicht. Deshalb nur Motoren mit eingebauten Endschaltern anschließen, wie es bei Rohrmotoren üblich ist.

| Objekt | Typ |
| --- | --- |
| Auf/Ab | 1.008 |
| Stopp/Lamelle (bei Rollladen: nur Stopp) | 1.007 |
| Position Höhe / Position Lamelle | 5.001 (0 % = oben bzw. offen) |
| Status Höhe / Status Lamelle | 5.001 |
| Status Fahrt, Status obere/untere Endlage | 1.001 / 1.002 |
| Sperre | 1.003 |
| Fahrzeit messen (Lernfahrt) | 1.017 |
| Windalarm, Regenalarm, Frostalarm (für alle Behänge gemeinsam) | 1.005 |

**Fahrzeit:**
- **fest eingestellt:** Fahrzeit auf und ab in Sekunden. Fahrten in die Endlage laufen um den „Nachlauf“ länger, damit der Behang sicher anschlägt.
- **automatisch (Strommessung):** Bei jeder Fahrt bis in die Endlage misst der Messchip den Motorstrom. Fällt er für 0,8 s unter die Schwelle (Standard 50 mA), hat der Endschalter abgeschaltet: Das Relais geht sofort aus. Begann die Fahrt in der anderen Endlage, ist die Zeit gemessen und wird gespeichert (bleibt auch bei Busspannungsausfall erhalten). Fließt nach dem Start 3 s lang gar kein Strom, stand der Behang schon in der Endlage. Das Objekt „Fahrzeit messen“ startet eine **Lernfahrt**: ganz auf, ganz ab (Zeit ab), ganz auf (Zeit auf). Die eingestellten Zeiten gelten bis zur ersten Messung und als Höchstdauer (× 1,3).

**Jalousie:** Bei jeder Fahrt drehen sich zuerst die Lamellen: in der „Wendezeit“ von ganz offen auf ganz zu. Erst danach bewegt sich der Behang. Nach einer Positionsfahrt stellt die Firmware die Lamellen wieder auf den vorherigen Wert. „Stopp/Lamelle“ im Stillstand dreht um einen Lamellenschritt (Standard 200 ms).

**Lage unbekannt** (nach dem ersten Einschalten): Ein Positionsbefehl fährt zuerst ganz nach oben und dann auf das Ziel. Die Lage wird bei Busspannungsausfall gespeichert.

**Sicherheit:** Sperre und Wetteralarme lösen die eingestellte Aktion aus (Auf, Ab, Stopp oder keine). Solange sie anstehen, nimmt der Behang keine Fahrbefehle an, auch nicht von der Fronttaste. Bei Busspannungsausfall hält ein fahrender Behang an (die Relais sind bistabil und würden sonst eingeschaltet bleiben). Nach Busspannungswiederkehr folgt die eingestellte Aktion.

**Notabschaltung:** Fließt bei „automatisch“ auf beiden Kanälen des Paars Strom (z. B. verschweißtes Relais), schaltet die Firmware beide aus und vergisst die Lage. Bisher steht das nur im Protokoll, ein Alarmobjekt fehlt noch.

**Fronttasten:** Die Taste des Auf-Kanals fährt auf, die des Ab-Kanals ab. Während der Fahrt hält jede der beiden Tasten an.

## Thermostat

Zweipunktregler mit Hysterese um den Sollwert (z. B. 21 °C, Hysterese 0,5 K: ein unter 20,75 °C, aus über 21,25 °C; beim Kühlen umgekehrt).

| Objekt | Typ |
| --- | --- |
| Ist-Temperatur | 9.001, Eingang |
| Sollwert / Status Sollwert | 9.001 |
| Heizen/Kühlen (wenn eingestellt) | 1.100 (1 = Heizen) |
| Sperre (Ausgang aus) | 1.003 |
| Status Stellgröße | 1.001 |
| Fehler Ist-Temperatur (Notbetrieb) | 1.005 |

- **Stellantrieb** stromlos geschlossen oder stromlos offen: Bei „stromlos offen“ schaltet das Relais umgekehrt.
- **Überwachung:** Kommt länger als die eingestellte Zeit keine Ist-Temperatur, meldet „Fehler“ eine 1 und der Kanal geht in den Notbetrieb: Ausgang aus, Ausgang ein oder **Takten** (z. B. 30 % von 15 min).
- **Frostschutz** (nur Heizen): Unter der Frostgrenze (Standard 7 °C) heizt der Kanal auch bei Sperre.
- Sollwert und Betriebsart werden bei Busspannungsausfall gespeichert.
- Die Zeitfunktionen und das Objekt „Schalten“ des Schaltkanals wirken auf einem Thermostat-Kanal nicht. Messwerte und Vorsicherung des Kanals bleiben.

## Firmware

| Teil | Datei |
| --- | --- |
| ETS-Seiten und Objekte | `firmware/app/Kanalfunktionen.share.xml`, erzeugt von `firmware/app/gen_kanalfunktionen.py` |
| Steuerung | `firmware/app/SaxModule.h/.cpp` (Behang, Thermostat, Drehstrom, Leistung je Phase), Konsolenbefehl `sax` |
| Anpassung OFM-SwitchActuator | `firmware/patches/OFM-SwitchActuator.patch`: Kanäle mit anderer Funktion nehmen keine Schaltbefehle an. Sie werden über `driveRelay()` geschaltet und messen auch ohne die Einstellung „Messung“. Messwerte und Zustand der Vorsicherung sind abfragbar |

Am Rechner übersetzt; ETS-Applikation ohne Fehler (OpenKNXproducer). **An einem Gerät noch nicht erprobt.** Was vor dem Einsatz am Muster geprüft werden muss:
- Strom-Schwelle und Zeiten der Endlagen-Erkennung mit echten Rohrmotoren (Anlaufstrom, Messzyklus 400 ms des BL0942).
- Spulenimpulse, wenn mehrere Behänge gleichzeitig starten (die Hardwareschicht lässt höchstens 4 Spulen zugleich zu).
- Abgleich der Positionen bei Jalousien (Wendezeit, Lamellenschritt).
- Automatische Phasenerkennung (noch nicht programmiert, siehe oben).
