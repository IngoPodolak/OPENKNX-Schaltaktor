# Kanalfunktionen (ab Applikation 0.3, Aufbau seit 0.4/0.5)

In der ETS gibt es **einen** Bereich „Schaltaktor“:

1. **Allgemein** – wie bisher (Gesamtleistung, Frontbedienung …)
2. **Kanalzuordnung** – eine Tabelle mit einer Zeile je Kanal: **Bezeichnung** (Kanalname), **Funktion**, **Phase**, bei Drehstrom „Phasenausfall melden“
3. danach je Kanal **die Seite, die sich aus der Funktion ergibt** – Kanäle, die zu einer Gruppe gehören oder nicht benutzt sind, haben keine eigene Seite

| Funktion | belegt | Seite |
| --- | --- | --- |
| **Schalten** | 1 Kanal | „Kanal n“: Schalten, Ein-/Ausschaltverzögerung, Treppenlicht mit Vorwarnung und Nachtriggern, Sperre, Szenen, Zentral, Öffner/Schließer, Messwerte, Vorsicherung |
| **Heizen/Kühlen (Raumregelung)** | 1 Kanal | „Kanal n: Heizen/Kühlen“: Kopplung an einen Raum der OpenKNX-Raumtemperaturregelung |
| **Drehstrom** | 3 nebeneinanderliegende Kanäle: gewählter Kanal = L1, die zwei nächsten = L2, L3 | „Kanal n“ wie ein Schaltkanal (alle Zeitfunktionen); L2 und L3 schalten immer mit |
| **Rollladen**, **Jalousie**, **Raffstore** | 2 Kanäle: gewählter Kanal fährt auf, der nächste ab (Jalousie/Raffstore mit Lamelle) | „Kanal n Rollladen: Name“ |
| **Markise**, **Leinwand** | 2 Kanäle: gewählter Kanal fährt ein, der nächste aus | „Kanal n Markise: Name“ |
| **Vorhang**, **Fenster / Dachfenster** | 2 Kanäle: gewählter Kanal öffnet, der nächste schließt | „Kanal n Vorhang: Name“ |
| **nicht benutzt** (Standard) | 1 Kanal | keine (Relais bleibt aus) |

Gruppen können an **jedem** Kanal beginnen (Drehstrom bis Kanal 10, Antriebe bis Kanal 11). Sobald eine Zeile eine Gruppe beginnt, zeigen die folgenden Zeilen „↳ Ab / Ausfahren / Schließen (zu Kanal n)“ bzw. „↳ Drehstrom L2/L3 (zu Kanal n)“ statt einer Auswahl.

**Bezeichnung:** Ein Name je Kanal bzw. je Gruppe: Bei Rollladen, Jalousie und Drehstrom gibt es das Namensfeld nur am ersten Kanal. Der Name steht auch im Seitentitel zusammen mit der Art (z. B. „Kanal 3 Rollladen: Küche“, ohne Namen „Kanal 3 Rollladen: ...“) und in den Objekttexten mit Art und Kanalnummer („Rollladen 3: Küche Auf/Ab“, „Schalt 5: Büro Wirkleistung“, „Drehstrom 1: Pumpe Strom gesamt“).

In der Tabelle zeigt die ETS Werte, die vom Standard abweichen, blau (ETS-Standard). „nicht benutzt“ ist der Standard und bleibt deshalb weiß.

Entfallen sind die Auswahl „Kanalaktivität“ und die festen Dreiergruppen (1–3, 4–6 …) des Schaltkanals. Beides ergibt sich jetzt aus der Tabelle.

## Schaltkanal und Drehstrom: Funktionen

**Option „Nur messen“** (auf der Seite von Schalten und Drehstrom, unter der Kanaldefinition): Das Relais ist dauerhaft ein, bei Drehstrom alle drei; der Kanal nimmt keine Schaltbefehle an. Messwerte, Vorsicherung und Zähler bleiben aktiv. Alles andere (Schaltfunktionen, Status, Verhalten, Treppenlicht, Szenen, Zwangsführung, Verknüpfung, Neustart) ist **ausgegraut**, die zugehörigen Objekte entfallen.

Die Kanalseite enthält alles, was ein Schaltkanal bei MDT oder Gira kann:

| Bereich | Funktionen |
| --- | --- |
| Schaltfunktionen | Schließer/Öffner, Einschalt- und Ausschaltverzögerung, Zentralfunktion |
| Status | Status, zusätzlicher invertierter Status, zyklisch senden |
| Verhalten | bei Sperren / Entsperren (aus, ein, unverändert, nachgeführt), bei Busspannungsausfall und -wiederkehr |
| Treppenlicht (Unterseite, ab 1.1) | Zeit, verlängerbar (Nachtriggern), vorzeitig ausschaltbar, Vorwarnung: vor dem Ausschalten 1 s aus, danach noch die Vorwarnzeit an; Taster an der Front wirkt wie ein EIN-Telegramm (bei laufendem Licht wie AUS, wenn ausschaltbar). Eine Sperre hält die Zeit an. |
| Szenen (Unterseite) | 8 Szenen, lernbar |
| Messungen (Unterseite) | Wirkleistung, Strom, Spannung (bei Änderung / zyklisch), Vorsicherung |
| **Erweitert** (Unterseite, neu) | **Zwangsführung** (DPT 2.001; Ende: Zustand wie vorher, aus, ein oder nachgeführt). **Verknüpfung** (UND, ODER, Exklusiv-ODER, Tor) mit eigenem Objekt. **Betriebsstunden** (DPT 7.007) und **Schaltspiele** (DPT 12.001) mit Rücksetzen und Meldung „Wartung fällig“ nach Stunden oder Schaltspielen. Laststrom: siehe unten (Funktionsblöcke) |

**Wiedereinschalten / Neustart** (auf „Erweitert“, z. B. als Reset für Router oder Modem):
- *Automatisch wieder einschalten*: Jedes Ausschalten (Bus, Fronttaste, Zentral) schaltet den Kanal nach der Auszeit (1–65000 s) wieder ein.
- *Objekt Neustart* (DPT 1.017): ein Telegramm schaltet aus, wartet die Auszeit und schaltet wieder ein. Ist der Kanal schon aus, schaltet er nach der Auszeit ein.
- Objekt „Neustart läuft“ (1.001) zeigt die laufende Auszeit. Sperre und Zwangsführung verhindern das Wiedereinschalten; wird der Kanal in der Auszeit von Hand eingeschaltet, endet sie. Eine eingestellte Ein-/Ausschaltverzögerung wirkt zusätzlich. Bei Drehstrom schaltet die ganze Gruppe.

Rangfolge: Die Zwangsführung gilt vor Sperre, Zeitfunktionen und Verknüpfung. Während sie läuft, merkt sich der Kanal das Objekt „Schalten“ für das Ende „nachgeführt“. Die Verknüpfung wirkt auf das Objekt „Schalten“ und auf die Zentralfunktion.

Zähler werden bei Busspannungsausfall gespeichert. Ein Schaltspiel ist jedes Einschalten.

## Phase

Je Kanal: **automatisch**, **L1**, **L2** oder **L3**. Die Phase wird gebraucht für

- **Leistung je Phase**: 3 Objekte „Leistung L1/L2/L3“ (DPT 14.056), Summe der Kanäle mit fest zugeordneter Phase. Sie senden bei einer Änderung um mindestens 10 W und 5 % sowie alle 5 Minuten.
- die Zuordnung in der Visualisierung bzw. für ein Lastmanagement.

**„automatisch“ (ab Firmware 1.1.2):** Das Gerät erkennt die Phase selbst, sobald am Kanaleingang Spannung liegt. Das dauert nach dem Einschalten etwa 10–20 s. Kanäle ohne Spannung behalten die letzte Zuordnung.

- Das Gerät kennt nur die Lage der Kanäle zueinander. Was „L1“ heißt, legt ein Kanal mit **fest eingestellter** Phase fest. **Empfehlung: einen Kanal fest einstellen, alle anderen auf „automatisch“ lassen.** Ohne feste Vorgabe gilt der erste Kanal mit Spannung als L1; das kann nach einem Neustart anders ausfallen.
- **Drehfeld:** Bei Drehstrom-Gruppen prüft die Firmware die Reihenfolge der drei Zuleitungen und meldet Linksfeld oder zwei Zuleitungen auf derselben Phase, vorerst nur im Protokoll (ein eigenes Objekt käme mit der nächsten ETS-Applikation).
- Anzeige: Konsolenbefehle `sax` (Phase je Kanal) und `sa12 netz` (Phasenlage in Grad).

So funktioniert es: Je Messung liest die Front in etwa 70 ms rund zehn Momentanwerte der Spannung mit Zeitstempel und legt eine Sinuskurve hindurch. Verglichen wird mit der Netzuhr, die der Nulldurchgangs-Ausgang des Messchips von Kanal 1 führt. Toleranz ±30°, zwei übereinstimmende Messungen nötig. Rechenweg: `firmware/hw/Sa12Mains.h`.

## Schalten im Nulldurchgang (ab Firmware 1.1.2)

- **Einschalten** im Nulldurchgang der Spannung: kleinerer Einschaltstrom bei LED-Netzteilen.
- **Ausschalten** kurz vor dem Nulldurchgang des Stroms (ab 0,3 A, darunter vor dem der Spannung): weniger Abbrand.
- Der Schaltbefehl verzögert sich dadurch um höchstens 10 bis 25 ms. Bei Busspannungsausfall wird sofort geschaltet.

**Ab Werk ist es aus.** Ein Relais braucht nach dem Befehl einige Millisekunden (Datenblatt: höchstens 15 ms). Diese Ansprechzeit muss bekannt sein; mit einem falschen Wert würde das Gerät regelmäßig im ungünstigsten Moment schalten. Deshalb am ersten Gerät je Kanal mit dem Oszilloskop messen und eintragen:

`sa12 zeit 3 9.5 7.2` (Kanal 3: ein 9,5 ms, aus 7,2 ms; `alle` statt der Nummer gilt für alle Kanäle; 0 schaltet die Funktion ab). Die Werte bleiben gespeichert. Gemessen wird vom Beginn des Spulenimpulses bis zum Schließen bzw. Öffnen des Kontakts. **Das ist eine Messung an offener Netzspannung und nur etwas für Elektrofachkräfte** – oder das Relais einzeln ohne Netzspannung am Labornetzteil messen.

## Drehstrom

- **Drehstrom-Messwerte** (Unterseite beim Leitkanal): Wirkleistung, Strom und Spannung je Phase L1/L2/L3 sowie Wirkleistung gesamt und Strom gesamt (Summe). Senden bei Änderung (in %, mindestens 1 W / 0,01 A / 1 V) und optional zyklisch. Gesendet wird, sobald alle drei Messchips laufen.

- Der gewählte Kanal (L1) ist der Leitkanal und wird wie ein Schaltkanal eingestellt. Zeitfunktionen, Treppenlicht, Sperre und Szenen wirken auf alle drei Kanäle; L2 und L3 haben keine eigenen Objekte.
- **Phasenausfall melden** (Spalte in der Tabelle): Das Objekt **„Drehstrom: Phasenausfall“** (DPT 1.005) meldet eine 1, sobald an einem der drei Kanäle die Vorsicherung ausgelöst hat (keine Spannung am Kanaleingang). Bei einem Motor kann man es zum Abschalten verwenden.

## Antriebe (Rollladen, Jalousie, Raffstore, Markise, Vorhang, Leinwand, Fenster)

Alle Antriebe arbeiten gleich; die Art bestimmt Seitentitel, Texte und ob es eine Lamelle gibt (Jalousie, Raffstore). Am Bus gilt für alle: Auf bzw. 0 % = erster Kanal (auf / einfahren / öffnen), Ab bzw. 100 % = Folgekanal (ab / ausfahren / schließen).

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
- **fest eingestellt:** Fahrzeit auf und ab in Sekunden. Fahrten in die Endlage laufen um den „Nachlauf“ länger, damit der Antrieb sicher anschlägt.
- **automatisch (Strommessung):** Bei jeder Fahrt bis in die Endlage misst der Messchip den Motorstrom. Fällt er für 0,8 s unter die Schwelle (Standard 50 mA), hat der Endschalter abgeschaltet: Das Relais geht sofort aus. Begann die Fahrt in der anderen Endlage, ist die Zeit gemessen und wird gespeichert (bleibt auch bei Busspannungsausfall erhalten). Fließt nach dem Start 3 s lang gar kein Strom, stand der Antrieb schon in der Endlage. Das Objekt „Fahrzeit messen“ startet eine **Lernfahrt**: ganz auf, ganz ab (Zeit ab), ganz auf (Zeit auf). Die eingestellten Zeiten gelten bis zur ersten Messung und als Höchstdauer (× 1,3).

**Richtung:** „Relais tauschen“ hilft, wenn der Motor andersherum angeschlossen ist: Der erste Kanal fährt dann ab, der Folgekanal auf, ohne umzuklemmen (auch die Endlagenerkennung über den Strom). „Objekt Auf/Ab umkehren“ dreht nur das Objekt „Auf/Ab“ um (0 = Ab, 1 = Auf), z. B. für Taster oder Visualisierungen, die es so senden; Positionen, Status und der Beschattungscontroller bleiben wie im KNX-Standard.

**Jalousie:** Bei jeder Fahrt drehen sich zuerst die Lamellen: in der „Wendezeit“ von ganz offen auf ganz zu. Erst danach bewegt sich der Antrieb. Nach einer Positionsfahrt stellt die Firmware die Lamellen wieder auf den vorherigen Wert. „Stopp/Lamelle“ im Stillstand dreht um einen Lamellenschritt (Standard 200 ms).

**Lage unbekannt** (nach dem ersten Einschalten): Ein Positionsbefehl fährt zuerst ganz nach oben und dann auf das Ziel. Die Lage wird bei Busspannungsausfall gespeichert.

**Sicherheit:** Sperre und Wetteralarme lösen die eingestellte Aktion aus (Auf, Ab, Stopp oder keine). Solange sie anstehen, nimmt der Antrieb keine Fahrbefehle an, auch nicht von der Fronttaste. Bei Busspannungsausfall hält ein fahrender Antrieb an (die Relais sind bistabil und würden sonst eingeschaltet bleiben). Nach Busspannungswiederkehr folgt die eingestellte Aktion.

**Notabschaltung:** Fließt bei „automatisch“ auf beiden Kanälen des Paars Strom (z. B. verschweißtes Relais), schaltet die Firmware beide aus und vergisst die Lage. Bisher steht das nur im Protokoll, ein Alarmobjekt fehlt noch.

**Fronttasten:** Die Taste des Auf-Kanals fährt auf, die des Ab-Kanals ab. Während der Fahrt hält jede der beiden Tasten an.

### Beschattung, Nacht, Fensterkontakt (Antrieb)

Dafür ist der **OpenKNX-Beschattungscontroller** (OFM-ShutterControllerModule 0.9.1) eingebaut, Bereich **„Jalousiensteuerung“**, 6 Kanäle:
- Beschattung nach Sonnenstand (Azimut/Elevation aus Uhrzeit und Standort), Helligkeit, Temperatur, Wetter-Prognose
- Nachtbetrieb, manueller Betrieb mit Sperre, Szenen
- Fenster **offen / gekippt** mit Position, Lamelle und **Aussperrschutz**

Auf der Antrieb-Seite wählt **„Jalousiensteuerung“** den Beschattungskanal (keine / Kanal 1–6). Der Antrieb fährt dann dessen Ausgänge Höhe, Lamelle, Auf/Ab und Stopp/Schritt, und er meldet Höhe und Lamelle an dessen Eingänge zurück. Die Kopplung läuft intern, Gruppenadressen sind dafür nicht nötig. Taster gehören dann an die Objekte **„Manuell …“** des Beschattungskanals, damit der Controller die Bedienung kennt. Die Objekte des Antriebs selbst wirken weiterhin direkt.

## Heizen/Kühlen (Raumregelung)

Geregelt wird mit der **OpenKNX-Raumtemperaturregelung** (OFM-ClimateControl 0.1), Bereich **„Klimasteuerung (HVAC)“**, 6 Räume mit je 2 Kühl-/Heizsystemen:
- PI-Regler mit Pulsweitenmodulation, Heizen und Kühlen, Betriebsarten
- Sollwerte (getrennt für Heizen/Kühlen, relativ verstellbar), **Fenster offen**
- Sommer-/Winter-Umschaltung, 24-h-Mitteltemperatur
- speichert Betriebsart, Sollwert und Außentemperatur bei Busspannungsausfall

Ein Kanal mit **„Heizen/Kühlen (Raumregelung)“** wählt **Raum** (1–6) und **System** (1/2). Sein Relais folgt dem Objekt „Pulsweitenmodulation“ dieses Systems; dort „Temperaturregelung über“ auf Pulsweitenmodulation stellen. „Stellantrieb stromlos offen“ schaltet das Relais umgekehrt. Objekt des Kanals: „Status Stellgröße“.

## Laststrom (Unter-/Überstrom)

Dafür werden die vorhandenen **Funktionsblöcke** genutzt (Bereich „Funktionsblöcke“, **Wertüberwachung** mit Minimum/Maximum). Eingang ist das Objekt **Strom** bzw. **Wirkleistung** des Kanals (Seite „Messungen“). Ein Abschalten bei Überstrom geht über eine Logik auf das Objekt „Schalten“ oder „Zwangsführung“.

## Firmware

| Teil | Datei |
| --- | --- |
| ETS: Parameter und Objekte | `firmware/app/Kanalfunktionen.share.xml` (Modul SAX) |
| ETS: Tabelle und Kanalseiten | `firmware/app/Kanalfunktionen.zuordnung.xml`, `Kanalfunktionen.kanal.xml`; `firmware/app/swa_einbinden.py` setzt sie in den Bereich „Schaltaktor“ ein (ruft `setup.sh` auf). Alle drei Dateien erzeugt `firmware/app/gen_kanalfunktionen.py` |
| Steuerung | `firmware/app/SaxModule.h/.cpp` (Antrieb, Thermostat, Drehstrom, Leistung je Phase), Konsolenbefehl `sax` |
| Anpassung OFM-SwitchActuator | `firmware/patches/OFM-SwitchActuator.patch`: Kanäle mit anderer Funktion nehmen keine Schaltbefehle an. Sie werden über `driveRelay()` geschaltet und messen auch ohne die Einstellung „Messung“. Messwerte und Zustand der Vorsicherung sind abfragbar |

Am Rechner übersetzt; ETS-Applikation ohne Fehler (OpenKNXproducer). **An einem Gerät noch nicht erprobt.** Was vor dem Einsatz am Muster geprüft werden muss:
- Strom-Schwelle und Zeiten der Endlagen-Erkennung mit echten Rohrmotoren (Anlaufstrom, Messzyklus 400 ms des BL0942).
- Spulenimpulse, wenn mehrere Behänge gleichzeitig starten (die Hardwareschicht lässt höchstens 4 Spulen zugleich zu).
- Abgleich der Positionen bei Jalousien (Wendezeit, Lamellenschritt).
- Phasenerkennung und Schalten im Nulldurchgang (am Rechner mit nachgebildeter Grundplatine geprüft).

## Objektnummern (ab 0.15)

Jeder Kanal hat einen eigenen Hunderter-Block, alle Objekte eines Kanals stehen beieinander; dazwischen ist Platz für spätere Erweiterungen. Räume der Klimasteuerung und Beschattungskanäle sind genauso aufgebaut.

| Nummern | Inhalt |
|---|---|
| 1–19 | Allgemein (Heartbeat, Zeit, Diagnose …) |
| 20–22 | Schaltaktor zentral (Zentralfunktion, Gesamtleistung, Gesamtstrom) |
| 30–35 | Kanalfunktionen zentral (Leistung L1–L3, Wind-, Regen-, Frostalarm) |
| **n00–n99** | **Kanal n (1–12)**, z. B. Kanal 3 = 300–399 |
| n00–n09 | Schalten, Status, invertierter Status, Sperren, Sperrstatus, Szene, Wirkleistung, Strom, Spannung, Vorsicherung |
| n10–n20 | Antrieb: Auf/Ab, Stopp/Lamelle, Position Höhe/Lamelle, Status Höhe/Lamelle, Status Fahrt, obere/untere Endlage, Sperre, Lernfahrt |
| n25 | Heizen/Kühlen: Status Stellgröße |
| n27 | Drehstrom: Phasenausfall |
| n28–n38 | Zwangsführung, Verknüpfung, Betriebsstunden, Schaltspiele, Zähler zurücksetzen, Wartung, Neustart, Neustart läuft |
| n43–n53 | Drehstrom: Wirkleistung L1–L3/gesamt, Strom L1–L3/gesamt, Spannung L1–L3 |
| n54–n99 | frei (Puffer) |
| 1300–1303 | Klimasteuerung zentral |
| r00–r42 ab 1400 | Raum r (1–6): Raum 1 = 1400–1499 … Raum 6 = 1900–1999 |
| 2000–2012 | Beschattung zentral |
| k00–k48 ab 2100 | Beschattung k (1–6): 2100–2199 … 2600–2699 |
| 3000–3296 | Logik (3 je Kanal) |
| 3400–3499 | Funktionsblöcke (10 je Block) |
