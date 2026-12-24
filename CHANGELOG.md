# Änderungen

## 2026-12-24 (Korrektur Prototyp, Test-Zweig `korrektur-prototyp`, Firmware 1.1.5)
- **WAGO-Klemmen X1, X2, X4–X27 (2604):** Bohrung 1,3 → **1,4 mm**. Der Stift misst 0,8 × 1,0 mm (Diagonale 1,28 mm), WAGO nennt 1,3 (+0,1) mm, JLCPCB bohrt +0,13/−0,08 mm: Die kleinste Bohrung war 1,22 mm und damit zu eng. Restring jetzt 0,5 mm. Generator `gen/gen_fp.py` (eine Konstante für beide Bauformen) und Platine geändert; Lage der Klemmen unverändert, Gehäuse unverändert.
- **Innenlage unter dem Netzteil:** GND_M (= N) auf In1 lag unter L_SUP, L_NTC und L_F der Oberseite (zusammen etwa 15 mm², nur 0,2 mm Prepreg dazwischen). Neue Sperrflächen „N-Aussparung Netzteil“ (Kupfer + 1 mm, `gen/hv_aussparung.py`, aufgerufen von `gen/gen_pcb_power.py`). Überdeckung jetzt 0 mm², seitlich mindestens 1,0 mm; die GND_M-Fläche bleibt zusammenhängend (gleiche 3 Teilflächen, alle 57 Durchkontaktierungen angebunden).
- **Firmware 1.1.5 – Fronttaste:** Eine gehaltene Taste schaltete das Relais alle 250 ms um. Jetzt schaltet sie einmal je Druck (Flanke, 250 ms Entprellung), erst nach dem Loslassen wieder; eine beim Start gedrückte Taste schaltet nicht. Kurzer Druck, Treppenlicht und Verhalten bei Sperre wie bisher. Änderung in `firmware/patches/OFM-SwitchActuator.patch`, neue Tests 1b–1d in `firmware/test/test_sax.cpp`.
- **Bestellanleitung** (`docs/fertigung.md`): 4 Lagen, **2 oz außen und innen von Hand einstellen** (Vorgabe innen 0,5 oz); NanoBCU nur 5-V-Ausführung (R4 = 33 kΩ, Pin 7 messen); Stiftmaß des KNX-Steckers noch offen; NanoBCU-Stifte über K2 bündig kürzen; K10 Stift 1 nur 0,40 mm neben U59.
- Regelprüfung vorher/nachher gleich (0 offene Verbindungen, keine Abstandsfehler); Gerber und Bohrdaten neu, Stückliste und Bestückungsliste unverändert.

## 2026-12-24 (Prüfung: Korrekturen, Test-Zweig `pruefung-korrekturen`)
- **Stapelabstand 26 mm** (nur Schaltaktor, Dimmer und Heizungsaktor bleiben 24 mm): Die NanoBCU sitzt genau über Relais K2; bei 24 mm blieben nur etwa 0,6 mm Luft (mit ungekürzten Stiften 0), nicht 1,5–2 mm wie bisher in `docs/hardware.md` stand. Jetzt 2,6 mm. Neuer Wert `stapel` in `gehaeuse/gehaeuse.json`, ausgewertet von `common/werkzeuge/gehaeuse.py`.
- **Isolierhaube über K2** (neues Druckteil `druck/SA-12_isolierhaube.3mf`): feste Wand zwischen NanoBCU und Relais, Schürzen 8 mm auf den Seiten zur NanoBCU, Wege um die Haube mindestens 10,7 mm. Mit einem Tropfen Silikon auf K2 festsetzen.
- **X1:** Die Buchsenleiste PZ254V-22-14 passt auch bei 26 mm (Stiftspitze 21–25 mm nötig, vorhanden 23 mm, Steckweg 5,5 mm).
- **Frontkappe** 2 mm höher (`druck/SA-12_kappe.3mf`); alle übrigen Druckteile unverändert.
- **Firmware: falsche Grundplatine sperrt alles.** Die Front misst die Kennung an X1.14 (16 Messungen je Runde, Median, Entscheidung nach 3 gleichen Runden, `common/firmware/BasisKennung.h`). Bis zur Freigabe schiebt sie nichts über X1 und gibt keine LATCH-Flanke; bei falscher Kennung blinkt NETZ schnell rot und das Protokoll meldet den Fehler. Neue Tests in `test/test_sa12hardware.cpp` und `common/firmware/test_basiskennung.cpp`. ETS-Objekte, Parameter und Speicher unverändert. Die UF2-Datei ist noch nicht neu übersetzt.
- **Warnhinweise** in `README.md` und `docs/sicherheit.md`: bis zum Wärmetest höchstens 10 A je Kanal und 80 A gesamt; der Temperaturfühler U2 sitzt weit von den Relais und erkennt keine örtliche Überhitzung.
- **Anleitung NanoBCU:** gerade Stiftleiste, etwa 6 mm Abstand, Stifte bündig kürzen (vorher stand „gewinkelt“).

## 2026-12-23 (Universal-Front v1.1: USB-C bündig)
- **USB-C-Buchse 10,5 mm hoch** (G-Switch GT-USB-7051A, C2843970) statt 8,8 mm: Die alte lag 2,8 mm tief, Kabel mit dickem Steckergehäuse kamen nicht ganz hinein. Jetzt endet die Buchse am Boden einer 1,2 mm tiefen Mulde in der Frontkappe (13,0 × 7,2 mm, größer als jedes genormte Steckergehäuse). Die Frontplatine gilt weiter für alle drei Geräte; die 8,8-mm-Buchse passt nicht mehr darauf.
- **Neue Bestelldateien** für die Frontplatine (Gerber und Stückliste). Schaltung und Firmware unverändert.
- **Gehäuse:** Frontkappe neu (`druck/SA-12_kappe.3mf`), weiter ohne Stützen druckbar.

## 2026-12-23 (Grundplatine v0.5, Löcher)
- **Löcher vergrößert:** Varistor und NTC 0,6 → 1,0 mm (der Draht ist selbst 0,6 mm dick), Netzteil HLK-5M12 1,0 → 1,2 mm.
- Relais HF163F-L16 nochmals gegen die Hongfa-Zeichnung geprüft: Lochbild, Setz- und Rücksetzspule stimmen. Die JLCPCB-Bibliothek zählt die Spulenpins andersherum.
- **Gehäuse, Unterteil:** Die Auflageleiste ist dort ausgespart, wo Lötstellen oder Bauteile unter der Platine liegen; vorher hätte die Platine auf Lötstellen aufgelegen. Nur `druck/SA-12_unterteil.3mf` neu.
- **Neue Gerber-Datei.** Stückliste, CPL und Firmware unverändert.

## 2026-12-23 (Grundplatine v0.4, zwei Bauteile lagen übereinander)
- **R123 lag unter dem Chip U4** (beide auf der Unterseite): U4 (Wächter) hätte sich nicht auflöten lassen. R123 sitzt jetzt neben R124 am Regler.
- **Elko C1 verdeckte den Lötpunkt von Pin 3 des Netzteils PS1.** C1 sitzt jetzt oberhalb des Netzteils, mit eigener breiter Bahn zu Pin 4.
- **Neue Bestelldateien** (Gerber und CPL). Ältere Dateien nicht mehr verwenden. Stückliste und Firmware unverändert.
- Schaltplan: Versorgungspins von U4 ergänzt (auf der Platine waren sie angeschlossen).
- Neues Prüfwerkzeug `common/werkzeuge/kollision.py`.

## 2026-12-22 (Firmware 1.1.4, Probelauf der fertigen Firmware)
- **KNX-Stack: Endlosschleife behoben.** Sendete ein Objekt ohne Gruppenadresse, dessen Nummer kleiner ist als die des ersten verknüpften Objekts, blieb das Gerät hängen und startete alle 16 s neu. Der Fehler steckt in den veröffentlichten Ständen von OpenKNX/knx und ist dort erst in einem Entwicklungszweig behoben (`knx.patch`). Solche Objekte senden außerdem nicht mehr an 0/0/0.
- **Automatisches Wiedereinschalten:** In der Hälfte der Fälle wurde sofort statt nach der eingestellten Zeit wieder eingeschaltet; behoben, neuer Test.
- Konsolenbefehle `sax`, `sa12 netz` und `sa12 zeit` kamen nie an, weil OFM-SwitchActuator alle Befehle mit „sa“ abfing; behoben.
- Geprüft mit der fertigen uf2 in einem RP2040-Emulator an einer Grundplatine nach der Netzliste der Platine: Start, KNX-Anmeldung, PROG-Taste, Programmierung über den Bus, Schalten der Relais, Messchips, Phasenerkennung, Nulldurchgang, Fronttasten. Nicht am Gerät erprobt.
- ETS-Applikation und Platinen unverändert.

## 2026-12-22 (Prüfung vor der Bestellung)
- **Front, USB-C-Buchse:** Das Langloch 0,72 × 0,52 mm für den Führungszapfen lag unter der Fertigungsgrenze von JLCPCB (nicht metallisierte Langlöcher ab 1,0 mm). Jetzt zwei runde Löcher 0,6 und 0,75 mm; Leiterbahnen unverändert.
- Grundplatine und Firmware unverändert.

## 2026-12-22 (Firmware 1.1.3, Isolationsabstand, zweite Prüfung)
- **Schwerer Fehler behoben (seit 0.9):** `measureOnly()` rief sich selbst auf. Das Gerät hätte sich aufgehängt, sobald ein Kanal in der ETS eine Schaltfunktion hat.
- **Objekte „Sperre“ und „Fahrzeit messen“ der Antriebe wirken wieder.** Der Code dazu war mit 0.11 versehentlich entfallen.
- **Gespeicherte Werte** (Lage der Antriebe, Betriebsstunden, Schaltspiele) wurden nach einem Busspannungsausfall falsch zurückgelesen; behoben.
- Konsolenbefehl `sax` griff bei „nur messen“ ins Leere; behoben. Einstellung „Phasen automatisch erkennen“ wird beachtet.
- **Neu: Überlast- und Temperaturschutz** mit Warnung und Lastabwurf. War dokumentiert, aber nicht umgesetzt.
- **Platine:** Pads des Isolators U3 gekürzt, Masseflächen zurückgenommen: überall mindestens 8 mm zwischen KNX und Netz (vorher 7,25 mm an den Pads).
- Neuer Probelauf aller Kanalfunktionen (`firmware/test/test_sax.cpp`). ETS-Applikation unverändert 1.1. Beschriftung der Front: „gesamt 120 A“.

## 2026-12-22 (Grundplatine v0.3, Firmware 1.1.2, Gehäuse)
- **Messchip BL0942 im lieferbaren Gehäuse SSOP-10** (TSSOP-14 ohne Bestand). Diese Bauform hat keinen Chip-Select. Abfrage deshalb über UART, je Kanal ein Puffer 74LVC1G125 (U51–U62) und ein Pull-up (R111–R122). U18 entfällt.
- **Automatische Phasenerkennung und Schalten im Nulldurchgang (Firmware 1.1.2):** Phasenlage aus Momentanwerten der Messchips, Zeitbezug über CF1 des Messchips von Kanal 1 (neue Leiterbahn U19 Pin 6 → IRQ_M). „Leistung je Phase“ zählt jetzt auch Kanäle auf „automatisch“. Drehfeldprüfung im Protokoll. Schalten im Nulldurchgang ist aus, bis die Ansprechzeiten der Relais eingemessen sind (`sa12 zeit`). Am Rechner geprüft, nicht am Gerät.
- **Spannungsteiler:** In der Stückliste standen 560-kΩ-Widerstände in 0603 mit 75 V auf 1206-Lötflächen am 230-V-Teiler; jetzt 1206 mit 200 V (C137254).
- **Sicherung F1:** Littelfuse 0443001 ist 10,1 mm lang und passte nicht; jetzt JFC2410-1100TS.
- Regler AP63200WU-7 mit Teiler R123/R124 statt AP63203 (kein Bestand), neuer Elko, 511 Ω, DS18B20 mit weitem Lötbild, Pull-down der IRQ-Leitung direkt am Isolator.
- **Bestückungsliste:** Alle ICs der Unterseite standen um 90° verdreht darin; berichtigt.
- **Firmware:** neue Abfrage mit Prüfsumme. Fehlt die Netzspannung der Grundplatine, leuchtet NETZ rot und die Messwerte gehen auf 0 (vorher Fantasiewerte von rund 1200 V und 50 A). ETS-Applikation unverändert 1.1. Nicht am Gerät erprobt.
- DRC: 0 Abstandsfehler, 0 offene Verbindungen; Schaltplan und Platine verglichen.
- **Gehäuse (gemeinsamer Generator):**
  - Die Rastarme der Frontkappe hingen lose im Modell und wären beim Druck abgefallen; jetzt fest mit der Kappe verbunden und so versetzt, dass sie neben der Buchse X1 Federweg haben.
  - Die Frontplatine wird in der Kappe gehalten (vorher nur von X1; am rechten Rand hätte sie bei Tastendruck nachgegeben).
  - Rundum 0,35 mm Luft für die Basisplatine (vorher 0). Tasten 0,5 mm länger, passend zu den 1,5 mm hohen Tastern.
  - Lichtpunkte als geschlossene weiße Fenster mit Lichtschacht statt offener Löcher, neues Fenster für die PROG-LED, größere USB-C-Öffnung.
  - Tasten mit der Sichtseite aufs Bett, Auflageleisten angeschrägt, Lüftungsschlitze unten und oben, Schrift durchgehend fett.
- **Gemeinsame Controllerfront:** Lichtpunkte WS2812B-2020-V6 (C52917434) statt des nicht mehr lagernden Typs. Leiterbild unverändert, Front in allen drei Repositories identisch.
- **Neues Werkzeug `common/werkzeuge/cpl_pruefen.py`:** gleicht Drehung und Lage aller Teile mit der Bauteil-Bibliothek von JLCPCB ab und meldet Teile, die nicht auf ihr Lötbild passen.

## 2026-12-15 (Applikation 1.1: Treppenlicht)
- **Treppenlicht in den Schaltkanälen** (und beim Drehstrom-Leitkanal): Seite „Treppenlicht“ unter „Zusatzfunktionen“. Zeit, verlängerbar, vorzeitig ausschaltbar, **Vorwarnung** (vor dem Ausschalten 1 s aus, danach noch die Vorwarnzeit an). Das OpenKNX-Schaltaktormodul hatte die Parameter angelegt, aber ausgeblendet und nicht umgesetzt; die Umsetzung steckt in `firmware/patches/OFM-SwitchActuator.patch`.
- Release `firmware/release/SA-12-Schaltaktor-1.1.0.zip` und `.uf2` (ersetzt 1.0). Nicht am Gerät erprobt.

## 2026-12-14 (Gehäuse, KNX-Klemme gedreht)
- Druckdateien als 3MF in `gehaeuse/druck/` (je Teil eine Datei, Schrift und Akzente als Teile im selben Objekt, Farben vorbelegt) statt einzelner STL; neues Werkzeug `common/werkzeuge/druck3mf.py`.
- „KNX“ in der Reihe der Gruppentitel, „HAND“ über der Leuchte in der Flucht von „NETZ“.
- Gehäuse: KNX-Öffnung innen über die ganze Breite offen (statt Schlitz) und auf derselben Linie wie die übrigen Klemmen; „KNX“ steht auf der Höhe der anderen Klemmenbeschriftungen.
- Gehäuse überarbeitet: KNX-Öffnung reicht durch die Außenwand (Leitungen von außen, Stecker samt Leitungen nach vorne abziehbar); Hebelklemmen und Sicherungen enden auf einer Linie, der Streifen zur Frontkappe ist gleich breit; RESET, PROG, USB und BOOT linksbündig in einer Spalte.
- **Gehäuse neu (gemeinsam für alle Geräte):** `common/werkzeuge/gehaeuse.py` erzeugt aus den KiCad-Platinen und `gehaeuse/gehaeuse.json` das Hutschienengehäuse – Unterteil, Klemmenblenden oben/unten, Frontkappe als Wanne, Tasten, Riegel. Schwarz mit weißer Schrift (0,6 mm eingelegt), Kürzel, PROG, RESET und KNX rot. Platine überall abgedeckt, offen nur über den Hebeln der Klemmen und dem KNX-Stecker; Riegel ohne Werkzeug lösbar. Druck ohne Stützen, Druckdateien in `gehaeuse/druck/`, Ansichten in `gehaeuse/bilder/`, Beschreibung in `gehaeuse/README.md`.
- **KNX-Klemme um 90° gedreht:** Pole jetzt nebeneinander wie beim Original-Stecker (rot + rechts, schwarz − links, Leitung von unten). Fertigungsdaten und Platinenbilder neu, DRC ohne neue elektrische Fehler.
- Designrichtlinie, Abschnitt 3.1 (Gehäuse), auf den neuen Stand gebracht.

## 2026-12-14 (Repository aufgeräumt, ETS-Applikation 1.0)
- **README neu** im gemeinsamen Aufbau der Familie: Beschreibung, Eckdaten, Bilder, Dokumentation, Firmware und ETS-Applikation, Projektstand, Aufbau, Gerätefamilie.
- **Einheitliche Benennung:** ETS-Produkt „Schaltaktor SA-12“, Applikation „SA-12-Schaltaktor“, Bestellnummer `SA-12`; Release als `firmware/release/SA-12-Schaltaktor-1.0.0.zip` (OpenKNX-Format: Firmware, ETS-Daten, `Build-knxprod.ps1`, Liesmich) und `.uf2`. Der knxprod-Bausatz entfällt.
- Applikation **1.0** (ersetzt 0.15 bis 0.1): nur neue Namen, Funktionen wie 0.15. Nach 0.15 erlaubt das Versionsbyte der ETS kein 0.16.
- **Bilder:** Platinenansichten Basis oben/unten und Controllerfront aus den KiCad-Daten (`common/werkzeuge/platinenbild.py`).
- Designrichtlinie nur noch in `common/designrichtlinie.md` (Doppel in `docs/` und `common/` entfernt), Lizenzdatei `LICENSE` wie in den anderen Repositories.

## ETS-Applikation und Firmware 0.15 – 14.12.2026
- **Objektnummern neu geordnet** (noch nichts verbunden): Kanal n = n00–n99 (n00–n09 Schaltkanal, n10–n53 Antrieb/Heizen/Drehstrom/Zusatz, Rest Puffer); zentrale Objekte 20–35; Klimasteuerung 1300 und Raum r ab 1300 + 100·r; Beschattung 2000 und Kanal k ab 2000 + 100·k; Logik 3000–3296; Funktionsblöcke 3400–3499. Tabelle in `docs/kanalfunktionen.md`.
- Blockgröße 100 über ein unsichtbares Reserve-Objekt (%K99%) in den Vorlagen von OFM-SwitchActuator, OFM-ClimateControl und OFM-ShutterControllerModule (`swa_einbinden.py`, `setup.sh`).
- `release/Schaltaktor12-0.15.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation und Firmware 0.14 – 14.12.2026
- **Objektnamen nach Funktion:** Jedes Objekt nennt Art, Nummer des (ersten) Kanals, Namen und Bedeutung, z. B. „Jalousie 1: Wohnzimmer Auf/Ab“, „Rollladen 2: Küche Position Höhe“, „Schalt 3: Büro Wirkleistung“, „Drehstrom 1: Pumpe Wirkleistung L2“, „Heizen/Kühlen 5: Bad Status Stellgröße“. Spalte „Funktion“ ebenso („Jalousie 1“). Kein „SA n“ mehr.
- Seiten „Kanal n Schalten: Name“ bzw. „Kanal n Drehstrom: Name“. Bei Drehstrom entfallen die Einzel-Messobjekte des ersten Kanals (dafür L1/L2/L3/gesamt).
- Objekte des Beschattungscontrollers heißen „Beschattung n“ statt „Jalousie n“ (nicht mit Aktorkanälen verwechselbar).
- Objektnummern unverändert. `release/Schaltaktor12-0.14.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation und Firmware 0.13 – 14.12.2026
- Antriebe, Abschnitt **Richtung**: „Relais tauschen“ (Motor andersherum angeschlossen, statt umzuklemmen; gilt auch für die Endlagenerkennung über den Strom) und „Objekt Auf/Ab umkehren“ (0 = Ab, 1 = Auf; Positionen, Status und Beschattungscontroller unverändert).
- `release/Schaltaktor12-0.13.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation und Firmware 0.12 – 14.12.2026
- Weitere **Antriebsarten** in der Kanalzuordnung: Raffstore (mit Lamelle), Markise, Vorhang, Leinwand, Fenster / Dachfenster – zusätzlich zu Rollladen und Jalousie. Folgezeilen heißen passend „↳ Ab / Ausfahren / Schließen“.
- Seitentitel zeigen Art und Namen, z. B. „Kanal 1 Rollladen: Küche“ (statt „Kanal 1: Behang“); ebenso „Kanal n Heizen/Kühlen: Name“.
- Funktionsauswahl 4 Bit. `release/Schaltaktor12-0.12.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation und Firmware 0.11 – 14.12.2026 (OpenKNX-Module statt Eigenbau)
- **Raumtemperaturregelung:** OpenKNX **OFM-ClimateControl** (6 Räume, je 2 Systeme: PI/PWM, Heizen/Kühlen, Fenster offen, Sommer/Winter). Der eigene Zweipunkt-Thermostat entfällt; die Funktion heißt „Heizen/Kühlen (Raumregelung)“ und koppelt das Relais an den PWM-Ausgang von Raum/System.
- **Beschattung:** OpenKNX **OFM-ShutterControllerModule** (6 Kanäle: Sonnenstand, Helligkeit, Nacht, Fenster offen/gekippt, Aussperrschutz, manuell). Der eigene Fensterkontakt beim Behang entfällt; der Behang wird über „Jalousiensteuerung: Kanal n“ intern gekoppelt (Ausgänge → Behang, Lage → Eingänge).
- **Laststrom-Meldungen** entfallen zugunsten der Funktionsblöcke (Wertüberwachung).
- KNX-Flashbereich 64 KB (ETS-Daten ~39 KB). Objekte bis 1703. `setup.sh` holt ClimateControl und ShutterController in festem Stand; Build-Schalter `OPENKNX_SUN_POSITION`.
- `release/Schaltaktor12-0.11.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation und Firmware 0.10 – 14.12.2026
- **Drehstrom-Messwerte** beim Leitkanal: Wirkleistung, Strom, Spannung je Phase und Wirkleistung/Strom gesamt, bei Änderung und zyklisch.
- 44 Objekte je Kanal in den Kanalfunktionen (Nummern ab Kanal 2 verschoben), Objekte bis 1117. `release/Schaltaktor12-0.10.uf2`, knxprod-Bausatz neu.

## ETS-Applikation und Firmware 0.9 – 14.12.2026
- Standardfunktion in der Kanalzuordnung ist **„nicht benutzt“**.
- **„Nur messen“** ist keine eigene Funktion mehr, sondern eine Option bei Schalten und Drehstrom (Drehstrom: alle drei Relais dauerhaft ein, alle drei messen). Nicht mehr wirksame Einstellungen werden **ausgegraut** (zweite Parameter-Referenz nur lesen), ihre Objekte entfallen.
- **Fensterkontakt für Rollladen/Jalousie** nach dem OpenKNX-Beschattungscontroller (offen/gekippt, Position nur hochfahren oder immer, Höhe und Lamelle, Aussperrschutz, Wartezeit, Sperre, Status) und wie MDT nach dem Schließen zurück auf die gewünschte bzw. vorherige Lage.
- **Fensterkontakt für den Thermostat** wie MDT: Verzögerung, bei offenem Fenster Ausgang aus oder Frostschutz.
- 33 statt 29 Objekte je Kanal in den Kanalfunktionen (Nummern ab Kanal 2 verschoben), Objekte bis 985. `release/Schaltaktor12-0.9.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation 0.8 – 14.12.2026
- **Behoben:** Die Seite von Schaltkanal und Drehstrom zeigte weiterhin nur die Kanaldefinition. Ursache: Die Abfragen auf „Kanalaktivität“ und Dreiergruppe waren mit einem Wert erfüllt, den der Parametertyp nicht kennt; die ETS verwirft solche Bedingungen. Beide Abfragen sind jetzt entfernt, der Inhalt (Schaltfunktionen, Status, Verhalten, Sperre, Treppenlicht, Szenen, Messungen) steht direkt auf der Seite. Prüfskript: alle eigenen Bedingungen nutzen nur Werte ihres Typs.
- Funktion „Schaltkanal“ heißt jetzt **„Schalten“**.
- Firmware unverändert bis auf die Versionsnummer (`release/Schaltaktor12-0.8.uf2`).

## ETS-Applikation und Firmware 0.7 – 14.12.2026
- **Wiedereinschalten / Neustart** je Schaltkanal und Drehstrom (Seite „Erweitert“): automatisch nach jedem Ausschalten wieder ein nach einstellbarer Auszeit, oder per Objekt „Neustart“ (aus – warten – ein), dazu Status „Neustart läuft“. Sperre und Zwangsführung verhindern das Wiedereinschalten.
- 29 statt 27 Objekte je Kanal in den Kanalfunktionen (Nummern ab Kanal 2 verschoben), Objekte bis 937. `release/Schaltaktor12-0.7.uf2`, knxprod-Bausatz neu.

## ETS-Applikation und Firmware 0.6 – 14.12.2026
- **Behoben:** Bei Schaltkanal und Drehstrom fehlten auf der Kanalseite alle Einstellungen (Zeitfunktionen, Verhalten, Sperre, Treppenlicht, Szenen, Messungen). Die Anzeige hing an „Kanalaktivität“ und der festen Dreiergruppe, die nur noch zugewiesen werden; sie hängt jetzt allein an der Funktion aus der Kanalzuordnung.
- Neue Funktion **Nur messen** (Relais dauerhaft ein; Messwerte, Vorsicherung, Zähler, Laststrom).
- Neue Unterseite **Erweitert** je Schaltkanal/Drehstrom wie bei MDT/Gira: Zwangsführung (2.001), Verknüpfung (UND/ODER/XOR/Tor), Betriebsstunden und Schaltspiele mit Wartungsmeldung und Rücksetzen, Laststatus, Unter-/Überstrom mit optionaler Abschaltung.
- Firmware: `SaxModule` (Zusatzfunktionen), `OFM-SwitchActuator.patch` (Haken `swaSwitchFilter`, `applySwitch`, `switchDirect`). 27 statt 18 Objekte je Kanal in den Kanalfunktionen (Nummern ab Kanal 2 verschoben), Objekte bis 913.
- `firmware/release/Schaltaktor12-0.6.uf2`, knxprod-Bausatz neu. Nicht am Gerät erprobt.

## ETS-Applikation und Firmware 0.5 – 14.12.2026
- Kanalzuordnung: **nur ein Name je Gruppe** – bei Rollladen, Jalousie und Drehstrom hat nur der erste Kanal ein Namensfeld, die mitbelegten Kanäle keins. Firmware unverändert bis auf die Versionsnummer (`release/Schaltaktor12-0.5.uf2`). Version 0.5 ersetzt 0.4 bis 0.1.

## Firmware und ETS-Applikation 0.4 – 14.12.2026 (ein Bereich „Schaltaktor“)
- Schaltaktor und Kanalfunktionen sind **ein Bereich**: Allgemein → Kanalzuordnung → je Kanal die Seite, die sich aus der Funktion ergibt (Schaltkanal, Thermostat, Behang). Gruppenmitglieder und unbenutzte Kanäle haben keine Seite. „Kanalaktivität“ und die festen Dreiergruppen des Schaltkanals entfallen.
- **Drehstrom** wie Rollladen: Funktion „Drehstrom“ am ersten Kanal, die zwei nächsten Kanäle gehören dazu (L2, L3). Ersetzt den Drehstrom-Folgekanal mit wählbarem Leitkanal. Rollladen/Jalousie und Drehstrom können an jedem Kanal beginnen.
- Tabelle mit Spalte **Bezeichnung** (Kanalname); der Name steht auch im Seitentitel und in den Objekttexten. Kanalnummern überall 1–12 (vorher in den Schaltkanal-Seiten A–L).
- Firmware: Gruppen werden aus der Auswahl der Reihe nach berechnet (`SaxModule::loadConfig`). Gespeicherte Lage der Behänge im neuen Format, nach dem Update einmal unbekannt (erste Fahrt referenziert oben).
- `firmware/release/Schaltaktor12-0.4.uf2` (ersetzt 0.3), knxprod-Bausatz neu. Version 0.4 ersetzt 0.3, 0.2, 0.1.

## Firmware und ETS-Applikation 0.3 – 14.12.2026 (Kanalfunktionen)
- Neue Seite **Kanalfunktionen → Kanalzuordnung**: je Kanal Schaltkanal, Schaltkanal mit Thermostat, Drehstrom-Folgekanal (frei wählbarer Leitkanal), Rollladen oder Jalousie (Kanalpaar: ungerader Kanal auf, folgender ab), nicht benutzt; dazu Phase (automatisch, L1–L3) und Drehstrom-Überwachung. Erzeugt von `firmware/app/gen_kanalfunktionen.py`.
- **Rollladen/Jalousie:** Auf/Ab, Stopp/Lamelle, Position Höhe und Lamelle, Status, Endlagen, Sperre, Wind-/Regen-/Frostalarm, Aktion nach Busspannungswiederkehr, Fronttasten. **Fahrzeit fest oder automatisch über die Strommessung** (Endschalter erkannt, Lernfahrt über Objekt); Relais nie zugleich ein, Umschaltpause bei Richtungswechsel, Lage und gelernte Zeiten bleiben bei Busspannungsausfall erhalten.
- **Thermostat:** Zweipunktregler Heizen/Kühlen mit Hysterese, Sollwert-Objekt, Überwachung der Ist-Temperatur mit Notbetrieb (aus, ein, Takten), Frostschutz, Stellantrieb stromlos offen/geschlossen.
- **Drehstrom:** Folgekanäle schalten mit ihrem Leitkanal; Objekt „Drehstrom: Phasenausfall“ aus der Überwachung der Vorsicherung. **Leistung je Phase** (L1–L3).
- Automatische Phasenerkennung: Parameter und Konzept (`docs/kanalfunktionen.md`), in der Firmware noch nicht umgesetzt.
- Firmware: `firmware/app/SaxModule.*`; `OFM-SwitchActuator.patch` erweitert (Kanäle unter fremder Steuerung, `driveRelay`, Messwerte abfragbar, Hinweis auf der Schaltkanal-Seite). Neue Objekte ab Nummer 580, bisherige Nummern unverändert. Applikation 0.3 ersetzt 0.2 und 0.1.
- `firmware/release/Schaltaktor12-0.3.uf2` (ersetzt 0.2) und knxprod-Bausatz neu. Nicht am Gerät erprobt.

## Firmware und ETS-Applikation 0.2 – 14.12.2026
- **Überwachung der Vorsicherung:** Fehlt die Spannung am Kanaleingang länger als 2 s, meldet das neue Objekt „Vorsicherung ausgelöst“ (je Kanal, DPT 1.005) eine 1; Lichtpunkt rot, NETZ-Lichtpunkt orange. Parameter „Vorsicherung überwachen“ je Kanal (Seite „Messungen“).
- Jeder Kanal hat jetzt 10 Objekte (vorher 9). Applikation 0.2 ersetzt 0.1.
- `firmware/release/Schaltaktor12-0.2.uf2`, `firmware/release/knxprod-bausatz.zip` neu erzeugt (OpenKNXproducer: alle Prüfungen ohne Fehler).

## Firmware 0.1 und Stückliste – 14.12.2026
- **Firmware:** Hardwareschicht für die Universal-Controllerfront geschrieben (`firmware/hw/`): Schieberegister und Spulenimpulse (75 ms, höchstens 4 Spulen zugleich), Wächter, Auswahl der 12 Messchips, Tasten und Lichtpunkte. Das Modul `OFM-SwitchActuator` bleibt unverändert. Übersetzt mit PlatformIO, `firmware/release/Schaltaktor12-0.1.uf2`. Rechnertest der Logik bestanden; **noch nicht auf einem Gerät erprobt**.
- **Stückliste:** alle 27 Zeilen mit LCSC-Nummer, Spalte „Hinweis“ mit Ersatztypen. Messteiler unten jetzt **511 Ω 0,1 %** (510 Ω gibt es in 0,1 % nicht), 33 nF als X7R.
- **Lieferbarkeit:** `docs/lieferbarkeit.md` – der Messchip BL0942 (TSSOP-14) war zuletzt nicht lagernd und muss vorbestellt werden.

## 2026-12-14 (Stapelabstand 24 mm)
- **Stapelabstand Basis → Controllerfront für alle drei Geräte von 22 auf 24 mm**, Frontfläche damit 60,8 statt 58,8 mm; Basis (22 mm) und Schulter (44 mm) bleiben. Grund: Das KNX-Modul der Universal-Front liegt über Relais K2 (15,7 mm). Mit 22 mm blieben 6,3 mm; eine NanoBCU mit Stiftleiste misst rund 8,3 mm bis zur Stiftspitze (am Modul gemessen). Jetzt bleiben 8,3 mm, mit bündig gekürzten Stiften rund 1,5–2 mm Luft.
- Stiftleiste X1 der Basis: Stiftenden 19–22 mm über der Platine (vorher 17–20).
- Designrichtlinie (Abschnitt 3.1), gemeinsame Front-Beschreibung, `docs/hardware.md` und `gehaeuse/README.md` angepasst. Die Platinen ändern sich nicht.

## 2026-12-14 (gemeinsame Front: Stand aus allen drei Repositories zusammengeführt)
`common/controllerfront/` ist in Dimmer, Schaltaktor und Heizungsaktor wieder gleich und enthält beides:
- Hinweise zur langen Stiftleiste für X1 und zum Einbau der NanoBCU.
- **Drehwinkel der Bestückungsliste je LCSC-Nummer** statt je Bauform (`kicad/gen/fab.py`, Begründung im Kommentar): RP2040 und Lichtpunkte ohne Korrektur, U6 180°, übrige SOT-23/SOIC 270°, Rückseite gespiegelt. An einer echten Bestellung nicht bestätigt – in der JLCPCB-Vorschau prüfen.
- Abschnitt 6a: Abweichungen des LED-Dimmers (Basis mit eigenem Controller, LATCH = Reset, Isolator F-Typ).
- VBUS-Leiterbahnen der Front verbreitert, wo Platz ist (DRC 0 offen, 0 Abstandsfehler).

## 2026-12-14 (gemeinsamer Front-Ordner, aus dem Heizungsaktor-Repository übernommen)
- Bestückungsdatei der Front (`front_CPL_JLCPCB.csv`): Drehwinkel für JLCPCB umgerechnet (Korrektur je Bauform, Unterseite gespiegelt, `gen/fab.py`); bisher standen die KiCad-Winkel unverändert darin. Gerber-Daten unverändert.
- Front-Beschreibung: Stiftleiste mit langen Stiften für X1 (Stapelabstand 22 mm) und Einbaulage der NanoBCU ergänzt (Lötbild unverändert `NanoBCU_Soldered` der OpenKNX-KiCad-Bibliothek).

## 2026-12-14 (gemeinsame Front: Bestückungsliste und Beschreibung)
Aus dem Dimmer-Repository übernommen, damit `common/controllerfront/` überall gleich bleibt:
- **Bestückungsliste der Front:** Drehwinkel für JLCPCB ergänzt (`kicad/gen/fab.py`): Bauteile auf der Rückseite gespiegelt, Korrektur für U1, U2, U4, U5, U7, U8 (270°) und U6 (180°). Vorher wären diese ICs verdreht bestückt worden. Die Winkel sind aus den Lötbildern der JLC-Bibliothek abgeleitet und an einer echten Bestellung noch nicht bestätigt: in der JLCPCB-Vorschau prüfen.
- **Front-Platine:** VBUS-Leiterbahnen verbreitert, wo Platz ist. DRC weiter 0 offen, 0 Abstandsfehler.
- **Beschreibung:** Abschnitt 6a mit den Abweichungen des LED-Dimmers (Basis mit eigenem Controller, LATCH = Reset).
- Hinweis: Auch die Bestückungsliste der eigenen Basis sollte geprüft werden, ob die Winkel der Bauteile auf der Rückseite für JLCPCB gespiegelt sind (beim Dimmer waren sie es nicht).

## 2026-12-14 (Umstellung auf die Universal-Front)
- Geprüft: Universal-Controllerfront v1.0 gegen die Schaltaktor-Basis. X1 stimmt Pin für Pin und in der Lage überein; Front-Platine ohne offene Verbindung und ohne Abstandsfehler, Schaltplan und Platine gleich; Polaritäten und Pinbelegungen (Dioden, Regler, DS2484, NanoBCU Rx/Tx, LEDs, Register) in Ordnung.
- **Offen:** Das KNX-Modul liegt jetzt teilweise über Relais K2, Freiraum 6,3 mm – nur mit flach eingelöteter NanoBCU. Am Modul nachmessen.
- **Firmware-Hinweis** in `docs/hardware.md` und in der gemeinsamen Front-Beschreibung: X1.10 ist beim Schaltaktor high-aktiv; keine LATCH-Flanke vor dem Schieben.
- Entfernt: frühere eigene Front (`front/`, 206 × 45 mm), ihre Fertigungsdaten und Generatoren. `gen/fab.sh` erzeugt nur noch die Grundplatine.
- Doku angepasst (README, hardware, fertigung, generator, gehaeuse): Lage der Front, Lichtpunkte/Taster nicht mehr über den Klemmen, Befestigung, Hinweis zur Platinendicke wegen der USB-C-Buchse.
- Hinweis: `common/controllerfront/README.md` wurde hier ergänzt; derselbe Absatz muss in die Repositories von Dimmer und Heizungsaktor.

## 2026-12-13 (ETS-Applikation)
- **ETS-Applikation Schaltaktor12 0.1** auf Basis von OpenKNX `OAM-SwitchActuator`: 12 Kanäle, Strommessung fest eingeschaltet, Frontbedienung, Logikmodul und Funktionsblöcke. Kennung `0xAF53`. Geprüft mit OpenKNXproducer 4.3.12 (keine Fehler), Bausatz für die knxprod in `firmware/release/`.
- Firmware (Hardwareschicht) folgt; Jalousiebetrieb über Kanalpaare in einer späteren Version.

## 2026-12-13 (Grundplatine auf 0,2 mm Abstand umgebaut)
- **Grundplatine erfüllt jetzt die Grenzwerte von JLCPCB für 2 oz Kupfer:** Leiterbahnabstand 0,2 mm, Leiterbahnbreite 0,2 mm, Restring 0,2 mm. KiCad-Prüfung mit diesen Regeln: keine offene Verbindung, kein Abstandsfehler. Die Lastbahnen sind dafür **nicht** schmaler geworden (weiter 4 mm), die Erwärmung bleibt wie bisher.
- Kanalzone neu aufgeteilt (Unterseite, je Kanal gleich):
  - Kleinteile links vom Messchip so geordnet, dass jedes Netz in einer Reihe liegt: oben 10 µF und 33 kΩ (IC), darunter 33 nF und 1 kΩ (Masse oben, IP unten). Die Auswahlleitung NCS läuft unter 10 µF und 33 kΩ hindurch zu Pin 7.
  - Der Stromeingang IP läuft links an den Pins entlang zu Pin 2. Die Massepins bekommen ihre Masse von rechts und unten: Pins 5/6 unter dem Gehäuse hindurch über den Filterkondensator, Pin 3 und der 510 Ω von der Masse-Durchkontaktierung des Hall-Sensors.
  - Der 100-nF-Kondensator sitzt jetzt direkt zwischen den beiden Durchkontaktierungen des Hall-Sensors (Masse/+3,3 V). Der Messchip hängt mit rund 10 mm Leitung an demselben Kondensator.
  - Gasse zwischen zwei Kanälen: eine feste Spalte Durchkontaktierungen genau auf den Sammelschienen der Innenlage (Takt, MOSI, MISO, Masse); alle Anschlüsse der Busseite des Messchips sind fest verlegt.
  - Sammelschienen auf In2 neu: Takt 54,3 / MOSI 55,3 / MISO 56,7 / +3,3 V 59,9 mm.
- Schaltregler 3,3 V von Hand verlegt: Eingangskondensator hochkant direkt am Regler (Masse an Pin 4, +12 V unter dem Gehäuse an Pin 2/3), Schaltknoten 0,4 mm breit ohne Lagenwechsel zur Drossel, Bootstrap-Kondensator direkt dahinter. Vorher lief der Schaltknoten mit 0,2 mm über zwei Durchkontaktierungen.
- Watchdog: 10 kΩ gedreht und Rücksetzleitung fest verlegt; eigene Masse-Durchkontaktierung für den Stützkondensator und für die Netzbrücke N–GND_M.
- Meldeleitung IRQ (Kanal 1) fest in die Gasse gelegt.
- Regeln: Netzklassen und Mindestabstand 0,2 mm (`gen/setup_pro.py`), Ausnahme im Isolator 0,2 statt 0,15 mm (`gen/gen_rules.py`), Router-Vorgabe `CLR` 0,2 mm.
- `gen/route_all.sh`: letzte Stufe mit `ESC2=0.7` und dem Schiebetakt zuerst (`FIRST2`); mit `BOARD=` und `T=` lassen sich mehrere Varianten nebeneinander rechnen. Der Lauf ist empfindlich: kleine Änderungen an der Platzierung können einzelne Verbindungen offen lassen, dann `ESC2` (0.7–0.8) oder `FIRST2` variieren und immer mit dem KiCad-DRC gegenprüfen.
- Versuch, die Spulenleitungen der Relais vorab auf Ober- und Unterseite zu legen (`COIL=1`, `mr_dump.py … F`): funktioniert, nimmt aber dem Bus Platz und ist deshalb abgeschaltet.
- Bleibt: 13 Hinweise „Bauteilrahmen überlappen“ (10 µF/33 nF je Kanal und Eingangskondensator/Zeitglied am Regler stehen 0,3 mm auseinander – bestückbar), einige Leitungsstummel der Auswahlleitungen (ohne Funktion), Bestückungsdruck über Lötflächen.
- Fertigungsdaten der Grundplatine neu erzeugt (Gerber, Bohrdaten, BOM, CPL).

## 2026-12-13 (zweite Gesamtprüfung)
- Fertigung mit 2 oz Kupfer: JLCPCB verlangt mindestens 0,2 mm Leiterbahnabstand und 0,2 mm Restring. Restringe korrigiert (alle Signal-Durchkontaktierungen 0,6 / 0,2 mm, DS18B20-Bohrung 0,65 mm). Der Abstand war an diesem Stand noch 0,15 mm (erledigt, siehe oben).
- Leistungsbilanz korrigiert: Der Hall-Sensor CC6920BSO braucht typ. 20 mA (nicht 10 mA), zusammen 240 mA. Logik und Messung liegen damit bei etwa 1,2–1,3 W aus dem 12-V-Netzteil; für Spulen bleiben rund 300 mA, die Grenze „höchstens 4 Spulen gleichzeitig“ bleibt.
- Messauflösung: Der Hall-Sensor rauscht; nach dem Filter rechne ich mit einer Grundanzeige von einigen 0,1 A. Kleine Ströme (unter etwa 0,3 A) sind als Stromwert nicht verlässlich; die Wirkleistung mittelt das Rauschen besser weg. Am Muster nachmessen.
- USB-C-Buchse: Der Hersteller empfiehlt 0,8 mm Platinendicke (Haltelaschen 0,95 mm lang). Die Front deshalb in 1,0 mm bestellen; bei 1,6 mm ragen die Laschen nicht durch und halten nur über das Lot im Loch.
- Geprüft und in Ordnung: Netzliste und Platine beider Platinen stimmen überein; Hall-Sensor (Pinbelegung, 44 mV/A bei 3,3 V, 600 V Arbeitsisolation), WAGO 2604 (Raster 5 mm, Höhe 16,7 mm), Gerber-Pakete vollständig (2 bzw. 4 Kupferlagen, Bohrdaten getrennt).
- Hinweis Schaltplan: Beim Wächter 74LVC1G123 fehlt im Schaltplan die Versorgungseinheit des Symbols; auf der Platine sind Pin 4 (Masse) und Pin 8 (+3,3 V) angeschlossen.

## 2026-12-13 (lieferbare Bauteile)
- USB-C der Front: Shou Han TYPE-C 16P LTH8.8 (LCSC C5187469, stehend, 8,8 mm, bei JLCPCB bestückbar) statt GCT USB4115-03-C. Lötbild nach der Herstellerzeichnung: 16 Lötflächen 0,30 × 0,87 mm, 4 Haltelaschen als Langloch 0,85 × 0,60 mm bei ±2,40 / ±2,15 mm, 2 Führungsbohrungen bei ±3,75 mm. Pin- und Lochlage sind mit der bisherigen Buchse identisch, die Verdrahtung bleibt (eine Leiterbahn um 0,15 mm versetzt). Die GCT-Buchse passt mechanisch weiter auf dieses Lötbild und kann als Ersatz dienen.
- Nulldurchgang je Kanal über Dioden (12 × 1N4148WS auf eine gemeinsame Meldeleitung) versucht und wieder verworfen: Die Leitung vom Pin ZX muss in der Gasse zwischen zwei Kanälen an den Durchkontaktierungen der Schienen vorbei, dafür ist dort kein Platz (zwei Verdrahtungsläufe, 109 bzw. 26 offene Verbindungen). Die Platine bleibt beim Stand davor.
- Stattdessen in der Firmware: Die Nulldurchgänge aller drei Phasen werden aus dem Kurvenform-Register der Messchips bestimmt (zwei Abtastwerte um den Nulldurchgang, dazwischen interpoliert). ZX von Kanal 1 bleibt als Zeitbezug verdrahtet, ist dafür aber nicht nötig.
- Isolator: Chipanalog CA-IS3762LW (LCSC C528660, lagernd) als Bestückung, ISO7762FDWR bleibt Alternative. Pinbelegung, Gehäuse (SOIC-16 breit, 8 mm Kriechstrecke, verstärkte Isolierung, 5 kV) und Ruhepegel Low sind laut Datenblatt gleich; an der Platine ändert sich nichts.

## 2026-12-13 (Gesamtprüfung, Korrekturen)
- **Controllerfront, USB-C:** liegende Buchse durch die stehende GCT USB4115-03-C ersetzt (Höhe 9,25 mm, Einführung von vorn unter der Magnetkappe; Lötbild aus der KiCad-Bibliothek). USB-Netze, +5 V, MISO, CS und 1-Wire im Bereich der Buchse neu verlegt, R2 (CC2) unter die Buchse gesetzt. Prüfung ohne offene Verbindung und ohne Abstandsfehler. Die Buchse ist bei LCSC derzeit nicht lagernd (Bezug z. B. über DigiKey), also selbst bestücken oder beistellen.
- **Isolator:** ISO7762**F**DWR statt ISO7762DWR (Ruhepegel Low). Grund: Mit Ruhepegel High läge LATCH beim Einschalten auf High, der Wächter 74LVC1G123 würde beim Loslassen von CLR einmal auslösen und die Register 200 ms lang mit zufälligem Inhalt freigeben (Relais könnten schalten). Mit Low bleibt alles gesperrt, bis die Front den ersten Übernahmeimpuls schickt.
- **Messung:** Filterkondensator 33 nF am Spannungseingang VP jedes BL0942 (parallel zum 510 Ω, Grenzfrequenz 9,5 kHz) ergänzt; Grundplatine danach neu verdrahtet (weiter ohne offene Verbindung und ohne Abstandsfehler).
- Netzliste der Front war veraltet (Stand 11.12.), neu erzeugt.
- Geprüft und in Ordnung: Pinbelegung ISO7762, 74HC595, ULN2003A, BL0942, AP63203, 74LVC1G123, RP2040 (SPI0, UART0, USB, Quarz, Flash), X1 Stift für Stift deckungsgleich zwischen Basis und Front, Pegel der Messeingänge (Strom 39 mV Spitze bei 30 A, Spannung 81 mV Spitze bei 253 V), Spulenstrom 50 mA je Impuls am ULN2003A.
- Hinweise für Aufbau und Firmware stehen in docs/hardware.md, Abschnitt „Ergebnis der Gesamtprüfung“.

## 2026-12-13 (Grundplatine vollständig verdrahtet)
- Grundplatine fertig verdrahtet: KiCad-Prüfung ohne offene Verbindung und ohne Abstands- oder Kurzschlussfehler (alle Isolationsregeln aktiv). Fertigungsdaten der Basis (Gerber, Bohrdaten, BOM, CPL) in `fertigung/`, Ansichten in `docs/bilder/`.
- Fenster zwischen den Relais fest vorverdrahtet (`gen/gen_pcb_power.py`): Busseite des Registers mit Stichleitung und eigener Durchkontaktierung je Anschluss (zwei versetzte Spalten neben den Spulenpins), +3,3 V der Pins 16/10 unter dem Baustein verbunden, Masse von Treiber/Register und beiden Kondensatoren an der einzigen möglichen Durchkontaktierung der Q-Seite, NCS-Leitungen samt Pull-up kreuzungsfrei.
- Wächter 74LVC1G123: Zeitglied (R/C) direkt an den Pins 6/7 platziert und fest verbunden.
- Router (`gen/mr_route.py`): reservierter Fluchtweg vor den Pins von Register und Treiber (`ESC`, `ESCX`), lange Busse bevorzugt auf In2, Masse erkennt schon angeschlossene Teilstücke; zwei Fehler behoben (eingeschlossener Startpunkt wurde als fertig gemeldet; eigene Bahnen hoben den Abstand zu fremden Pads auf).
- Regel „Innenlage: Via zu Lastbahn“ (1,0 mm) in den Entwurfsregeln; `gen/gen_rules.py` braucht die Zieldatei als Argument.
- Massefläche hält Abstand zur Netzbrücke N–GND_M (`gen/pour_gnd.py`).
- Ablauf in einem Schritt: `gen/route_all.sh` (Schienen, kurze Verbindungen, Rest, Masseflächen).
- Bekannte Hinweise der Prüfung (keine Fehler): 13 Durchkontaktierungen und 4 Schienenenden, die nur auf einer Lage angeschlossen sind; Bestückungsdruck über Lötflächen (wird beim Fertiger beschnitten).
- Geklärt: Die Reihe HF163F-L16 ist laut Hersteller die 16-A-Ausführung (16 A / 277 V AC, höchstens 20 A, Einschaltstrom 192 A / 1,2 ms, 24 × 10 × 15,7 mm); die 10-A-Angabe gehört zur Reihe HF163F-L.
- Geklärt: BL0942 schaltet SDO nach dem Ende eines Lesevorgangs hochohmig (Datenblatt, Abschnitt SPI). Die 12 Messchips dürfen sich also MISO teilen, ein Puffer je Chip ist nicht nötig. A2_NCS hat intern einen Pull-down, die 4,7-kΩ-Pull-ups auf der Platine sind deshalb erforderlich und vorhanden.
- Relais HF163F-L16 gegen die Maßzeichnung des Herstellers geprüft (Datenblatt 2021 Rev. 1.00): Lötbild stimmt (Spulenpins 0 / 3,75 / 7,5 mm, Kontakte bei 17,5 und 21 mm). Zwei Korrekturen: Bohrung der Spulenpins 1,2 mm statt 1,1 mm; Setz- und Rücksetzspule waren vertauscht benannt (Pin 3 = Setzen, Pin 1 = Rücksetzen, Pin 2 = +12 V). Das Kupfer bleibt gleich, getauscht sind die Netznamen und damit die Bitfolge im Register (siehe docs/hardware.md).
- Bestellbezeichnung: HF163F-L16/12-HT-L2 (Standardanschluss, Standardspule 0,6 W, Doppelspule). Die Breitstift-Ausführung „-H1A-“ braucht 1,5-mm-Bohrungen und passt nicht.
- HLG-600H als Last geprüft: Einschaltstrom 70 A / 1 ms bei 230 V (Datenblatt), das Relais verträgt 192 A / 1,2 ms. Mean Well lässt an einem B16-Automaten nur ein Gerät zu (zwei an C16); das gilt für den Automaten vor dem Kanal.
- ISO7762DWR (LCSC C5216456) ist bei LCSC derzeit nicht lagernd. Ausweichtypen im gleichen Gehäuse: ISO7762FDWR (Ruhepegel Low statt High) und ISO6762DWR; Pinbelegung und Ruhepegel vor dem Tausch gegen das Datenblatt prüfen.
- **Offen, Controllerfront:** Die Richtlinie verlangt die USB-C-Buchse stehend nach vorn unter der Magnetkappe. Bestückt ist bisher die liegende Buchse TYPE-C-31-M-12, deren Öffnung parallel zur Platine zeigt. Die Front braucht eine stehende Buchse (Kandidat: Shou Han TYPE-C 16P LTH8.8, LCSC C5187469, 8,8 mm hoch bei 11,6 mm zwischen Platine und Frontfläche) und danach eine neue Verdrahtung. Die Fertigungsdaten der Front bis dahin nicht bestellen.

## 2026-12-12 (Umbau auf Designrichtlinie 4. Fassung)
- Basis ohne Mikrocontroller: 595-Kette, ULN2003A und 3 × ADS131M08 direkt am SPI der Front über ISO7762, Wächter 74LVC1G123.
- SELV-Insel links auf der Basis: KNX-Klemme unten, X1 (2 × 7) direkt gesteckt, BASE_ID 0 Ω, DS18B20.
- Relais Hongfa HF163F-L16 (24 × 10 mm, 16 A, 192 A / 1,2 ms) statt HFE20: 12 Kanäle in 12 TE, Raster 13 mm.
- Neue Controllerfront nach `common/controllerfront` (NanoBCU V2, RP2040, WS2812B-2020, 74HC165, USB-C, BOOT/RESET).
- `common/` aus der Gerätefamilie übernommen.
- Controllerfront vollständig verdrahtet (DRC ohne Abstandsfehler), Gerber/BOM/CPL in `fertigung/`.
- Basis: Lastbahnen 4 mm (2 oz), Router-Sperrflächen auf Lastkupfer + 3,05 mm, Sammelschienen auf In2 (`gen/trunks.py`).
- Basis: je Relaispaar ein 74HC595 + ULN2003A direkt nebeneinander (6 + 6 statt 4 + 4), Spulenleitungen bleiben in der Spalte; 595-Kette 6 Byte, Register 0 Q4–Q7 = SEL_A/B/C, ADC_SYNC.
- Messung vereinfacht: je Kanal ein Energiemess-Chip BL0942 statt 3 × ADS131M08. Die Firmware liest fertige Werte (Urms, Irms, P, Energie, Frequenz); Taktgeber, CS-Gatter und lange Messleitungen entfallen. Nulldurchgang (ZX) des gewählten Kanals über 74LVC1G125 auf IRQ.
- N-Fläche auf In1 unter allen Lastbahnen ausgespart.
- Kanalzone neu geordnet: Spannungsteiler als 2×2-Block unten, Messchip darüber mit Bus-Pins zur Via-Gasse, Kleinteile daneben.
- Register und Spulentreiber je Relaispaar übereinander, Belegung je Einbaulage kreuzungsfrei (siehe docs/hardware.md).
- Nulldurchgang: ZX von Kanal 1 fest auf IRQ; die Puffer je Kanal entfallen.
- Sammelschienen auf In2 mit 1,3 mm Raster (Via je Schiene in der Gasse), +3,3 V durch die Hall-Vias.
- Eigener Rasterrouter mit Verdrängen (`gen/mr_*.py`, `gen/mr_core.c`) statt Freerouting.
- Lange Lastbahnen durch die Relaisreihen auf die Innenlage In1 gelegt (Übergang über 6 Vias je Kanal), Massefläche zusätzlich auf F.Cu; Sperrflächen für den Router stehen jetzt in der Begleitdatei statt in der Platine.
- Router: runde Stifte exakt gerastert, Abstände rasterfest, kurze Verbindungen werden zuerst verlegt und bleiben fest (`gen/route_all.sh`), Masse über Flächen auf B.Cu/In2 (`gen/pour_gnd.py`).
- Stand an diesem Tag (überholt, siehe 13.12.): Verdrahtung der Basis offen. KiCad-Prüfung: 77 von rund 700 Verbindungen offen (davon 34 × +3,3 V, 11 × Masse, rund 20 Busanschlüsse), dazu 32 knappe Abstandsfehler aus dem Router. Die Platine im Repo enthält deshalb nur die geprüfte Platzierung.

## 2026-12-12
- Repository angelegt, Dokumentation und gemeinsame OpenKNX-Designrichtlinie.
- Frontplatine: KNX-Klemme, PROG, BOOT und USB-C nach unten auf die Einspeiseseite verlegt (Designrichtlinie).
- Leistungsplatine auf 4 Lagen umgestellt (In1 = GND_M-Fläche, In2/B = Signale), da 2 Lagen wegen der 230-V-Sperrflächen nicht verdrahtbar waren.
- Netzklassen: Signal-/Versorgungsabstand 0,15 mm, damit RP2040 (0,4 mm Raster) anschließbar ist.

## 2026-12-11
- Konzept 12 Kanäle, Schaltpläne Leistungs- und Frontplatine, Bibliothek, Platzierung beider Platinen, Isolationsregeln.
