# Konzept und Funktionen

## Relais und Lasten

- Bistabile Relais **Hongfa HF163F-L16**: 16 A Dauer (20 A max.), Einschaltstrom 192 A / 1,2 ms, AgSnO2, Isolation Spule ↔ Kontakt 5 kV.
- Ausgelegt für die Lasten im Einfamilienhaus:
  - Induktionskochfeld,
  - Hebeanlage,
  - LED-Netzteile bis Mean Well HLG-600,
  - CEE-Steckdosen 16 A (dreiphasig über eine Gruppe aus 3 Kanälen).
- 500 A Einschaltstrom (wie beim Vorbild) sind dafür nicht nötig. Dafür passen 12 Kanäle in 12 TE.

## Messung je Kanal

- **Strom:** Hall-Sensor Cross Chip CC6920BSO-30A im Eingangsstrompfad. ±30 A Messbereich, weil 20 A effektiv einen Scheitelwert von 28 A haben. 0,9 mΩ, Basisisolierung. Ein Shunt ist nicht möglich, weil jeder Kanal an einer anderen Phase liegen kann.
- **Spannung:** hochohmiger Teiler vom Kanaleingang gegen N.
- **Auswertung:** ein BL0942 je Kanal. Der Chip tastet Spannung und Strom selbst ab und liefert Urms, Irms, Wirkleistung, Energie und Frequenz als Register. Die Firmware liest je Kanal etwa einmal pro Sekunde; es gibt keine schnelle Abtastung im RP2040.
- **Nulldurchgang / Phase:** Die Front liest von jedem Messchip Momentanwerte und berechnet daraus die Phasenlage. Zeitbezug ist der Ausgang CF1 des Messchips von Kanal 1.
- **Berechnung im Mess-Controller:**
  - Urms, Irms, P, S, cos φ, kWh;
  - Phase (0°/120°/240° gegenüber der Versorgungsphase → L1/L2/L3).
- **Unterschiedliche FI je Kanal funktionieren.** Bedingungen:
  - Der Last-N läuft nicht durch den Aktor.
  - L/N der Versorgung kommen aus demselben Kreis.

## Sicherungs-/FI-Überwachung

- Eingang unter 50 V bei vorhandener Versorgung → nach einstellbarer Verzögerung Alarm „Sicherung/FI ausgelöst“.
- Die Überwachung funktioniert auch bei ausgeschaltetem Relais.
- Fehlt die Versorgung, gibt es keinen Kanalalarm, sondern die Meldung „Messteil ohne Versorgung“.
- Weitere Alarme:
  - Strom-Grenzwert,
  - Lastausfall (ein, aber kein Strom),
  - optional Abschalten bei Überlast.

## LED-Bild je Kanal

| Zustand | LED |
|---|---|
| aus, Eingang hat Spannung | aus |
| ein | grün |
| Eingang spannungslos | rot dauerhaft |
| Grenzwert überschritten | rot blinkend |
| Lastausfall | grün blinkend |
| Handbetrieb / gesperrt | rot + grün |

Geräte-LEDs: NETZ grün, HAND gelb, PROG rot.

## Nullpunktschaltung

- **Einschalten** im Spannungsnulldurchgang des eigenen Kanals.
- **Ausschalten** im Stromnulldurchgang.
- Umgesetzt ab Firmware 1.1.2 mit einmal eingemessener Ansprechzeit je Relais (Konsole, `sa12 zeit`); ohne Wert ist die Funktion für den Kanal aus. Selbsttätiges Nachmessen und ein ETS-Parameter fehlen noch.

## Drehstromgruppen (400 V)

> Umgesetzt ab Applikation 0.4: Drehstrom über drei nebeneinanderliegende Kanäle (beliebiger Startkanal), Phasenausfall aus der Überwachung der Vorsicherung, Leistung je Phase. Ab Firmware 1.1.2: automatische Phasenzuordnung, Drehfeld (Meldung im Protokoll) und Schalten im Nulldurchgang, sobald die Ansprechzeiten der Relais eingemessen sind. Siehe [kanalfunktionen.md](kanalfunktionen.md).

- Drei beliebige Kanäle lassen sich zu einer Gruppe koppeln, bis zu 4 Gruppen.
- Jede Phase schaltet in ihrem Nulldurchgang, also um 3,3 ms versetzt.
- Die Gruppe misst Summenleistung und den Strom je Phase.
- Prüfungen:
  - Drehfeld,
  - Phasenzuordnung,
  - Phasenausfall, optional mit Abschalten der ganzen Gruppe.

## Jalousie/Rollladen

> Umgesetzt ab Applikation 0.3, Beschreibung in [kanalfunktionen.md](kanalfunktionen.md). Die Notabschaltung bei Strom auf beiden Kanälen wirkt, wenn die Fahrzeit auf „automatisch“ steht (dann messen beide Kanäle); ein eigenes Alarmobjekt dafür fehlt noch.

- Kanalpaare 1+2 … 11+12, frei gemischt mit Schaltkanälen. Der ungerade Kanal fährt auf, der gerade ab.
- **Laufzeit:** Der Strom fällt am Endschalter auf null. Daraus lernt der Aktor die Fahrzeit und meldet die Position in %.
- **Verriegelung per Software:**
  - Nie beide Relais eines Paars gleichzeitig ein.
  - Umschaltpause 500 ms.
  - Fließt auf beiden Kanälen Strom: Notabschaltung und Alarm.

## Firmware

| Teil | Basis | Aufgaben |
|---|---|---|
| Controllerfront (einziger Controller) | OpenKNX, Basis OAM-SwitchActuator | ETS-Applikation, Objekte, Bedienung, Abfrage der Messchips über die isolierte UART-Strecke, Leistungsberechnung, Relaispulse, Nullpunktschaltung |

Es gibt nur eine Firmware (Front). Updates laufen über KNX (OpenKNX-Toolbox), im Notfall über USB-C (BOOT halten, einstecken).

## Objekte je Kanal

| Objekt | DPT |
|---|---|
| Schalten, Status, Sperre | 1.001 |
| Spannung, Strom, Wirk-/Scheinleistung, cos φ | 14.x |
| Energie | 13.010 (Wh) |
| Erkannte Phase | 5.010 (1/2/3) |
| Eingang spannungslos, Lastausfall, Grenzwert | 1.005 |
