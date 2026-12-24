# Hardware

Stand 13.12.2026, Designrichtlinie 4. Fassung (siehe [openknx-designrichtlinie.md](../common/designrichtlinie.md) und [common/controllerfront](../common/controllerfront/README.md)).

## Blockschaltbild

```
 Kanaleingang (unten, von LS/FI) ─► Hall CC6920 ─► Relais HF163F-L16 (bistabil) ─► Abgang (oben)
        │                              │ Ausgang über 10 µF + 33k/1k
        └─ Teiler 4×560k + 511 Ω        ▼
               └────────────► BL0942 je Kanal (rechnet Urms, Irms, P, Energie, Frequenz)
                                         ▲ UART 9600 Baud: Anfrage an alle, Antwort je Kanal über 74LVC1G125 (NCS aus dem 595 des Relaispaars)
 L/N (unten) ─► T1A ► NTC ► Varistor ► HLK-5M12 (12 V) ► AP63200 (3,3 V)        │
                                                                              74HC595 ×6 ─► ULN2003A ×6 ─► 24 Spulen
                                                         Wächter 74LVC1G123 ─► /OE  │
 ═════════════════ ISO7762 (verstärkt, 8 mm, Frässchlitz) ═══════════════════════╪════════════
 SELV-Insel (Basis, links): KNX-Klemme (unten, Pole nebeneinander, + rechts) · X1 2×7 · BASE_ID 0 Ω · DS18B20
                                         │ X1 (direkt gesteckt)
 Controllerfront: NanoBCU V2 · RP2040 (einziger Controller) · USB-C · 14 RGB-Lichtpunkte · 74HC165 · Taster · DS2484
```

## Grundplatine (`leistung/`)

**Aufbau und Lagen**
- 206 × 86 mm, **4 Lagen**:
  - F.Cu: Lastströme im Kanalbereich (Klemme → Hall-Sensor → oberes Ende der Kanalbahn) und kurze Stücke an den Relais; sonst Massefläche.
  - In1 (2 oz): die langen Lastbahnen durch die Relaisreihen (LS der Kanäle mit Relais in Reihe A, LOUT der Kanäle mit Relais in Reihe B). Übergang F.Cu → In1 über 6 Durchkontaktierungen 0,9/0,5 mm je Kanal bei y 46–48.
  - In1: GND_M-Fläche (netzbezogen), **unter allen Lastbahnen ausgespart** (zwischen F.Cu und In1 liegen nur ca. 0,2 mm Prepreg).
  - In2/B.Cu: Signale.
  - SMD-Bauteile sitzen auf B.Cu.
- **Kein Mikrocontroller.** Register und Messchips hängen an den isolierten Leitungen der Front.

**Relais**
- 12 × Hongfa HF163F-L16 (24 × 10 mm), in 6 Spalten zu 26 mm und zwei Reihen (A: y 17,3–27,3, B: y 33,3–43,3).
- Die Relais sind abwechselnd gedreht. So liegen an den Spaltengrenzen immer Spule neben Spule oder Kontakt neben Kontakt mit ≥ 4 mm.

**Kanäle und Klemmen**
- Raster **13 mm**: Kanal k bei x = 26,5 + 13·(k−1). Ein- und Ausgangsklemme sowie Hall-Sensor stehen auf derselben Linie.
- Lastbahnen 4 mm breit (2 oz außen, ohne Lötstopp und mit Lot verstärkt), die Innenlagenbahnen zwischen den Relaisreihen 3,5 mm (2 oz, nicht verstärkbar). Schmaler als beim ersten Entwurf, damit zwischen den Bahnen Platz für Durchkontaktierungen der Steuerleitungen bleibt (Via-Kupfer ≥ 3,05 mm zum Lastkupfer).
- Lange Steuer- und Versorgungsnetze (SPI, Latch, OE, SEL, ADC-Takt, +12 V, +3,3 V) laufen als Sammelschienen auf In2 zwischen y 48 und 64 (gen/trunks.py).

**SELV-Insel** x 0–10 mm, auf ganzer Höhe:
- KNX-Klemme unten (y 76–82);
- X1-Stiftleiste 2 × 7 (Pin 1 bei x 2,5 / y 40, im Buckel → steckt direkt in die Front);
- Seite 1 des ISO7762 (Mitte x 13,7 / y 36, Unterseite, Frässchlitz darunter);
- DS18B20 und BASE_ID-Widerstand.
- Die Netzseite beginnt erst bei x ≥ 18 mm.

**Netzteil-Spalte** rechts (x 176–206):
- L L / N N unten (WAGO 2604-1102, L bei 178/183, N bei 191/196); alle WAGO-2604-Klemmen mit 1,4-mm-Bohrung (Stift 0,8 × 1,0 mm);
- HLK-5M12, Feinsicherung, NTC, Varistor;
- darunter auf B.Cu der Regler; der Elko C1 sitzt oberhalb des Netzteils auf B.Cu (seit v0.4), damit alle Pins des Netzteils lötbar bleiben.

### Ansteuerung (Front → Isolator → Basis)

| Signal | Basis |
|---|---|
| SCK_M, MOSI_M | 595-Kette (6 Register, 48 Bit); MOSI auch an die Empfangsleitung (RX) aller Messchips |
| LATCH_M | RCLK der 595-Kette, Trigger des Wächters |
| MEN_M (X1: CS_ADC) | seit v0.3 ohne Funktion |
| MISO_M | Antwort (TX) des gewählten Messchips über seinen Puffer 74LVC1G125, Pull-up 10 k |
| IRQ_M | CF1 des Messchips von Kanal 1 (U19 Pin 6): Spannungs-Nulldurchgang, low in der positiven Halbwelle, 570 µs verspätet. Pull-down 10 k direkt am Isolator |

**Ablauf einer Abfrage** (Messchip BL0942 im SSOP-10, SEL offen = UART, SCLK_BPS an 3,3 V = 9600 Baud, 8N1):
1. 6 Byte schieben (NCS des Kanals low), LATCH → der Puffer dieses Kanals liegt auf MISO.
2. MOSI 4,5 ms low: alle Messchips verwerfen, was sie vom Schieben mitgelesen haben. Danach 1,2 ms Ruhe.
3. Anfrage 0x58 0xAA auf MOSI (an alle), 23 Byte Antwort des gewählten Chips auf MISO, Prüfsumme prüfen. SCK ruht dabei, die Register bleiben also stehen.

Ein Kanal dauert rund 33 ms, alle zwölf rund 0,4 s. Das entspricht der Messperiode des Chips. Soll ein Relais schalten, bricht die Firmware die Abfrage ab und wiederholt sie danach.

**Belegung der 595-Kette** (erstes geschobenes Byte landet im letzten Register):

| Register | Bits |
|---|---|
| gerades Register j (0, 2, 4), Kanäle a = 2j+1, b = 2j+2 | Q1 RST a, Q2 SET a, Q3 RST b, Q4 SET b, Q5 NCS a, Q6 NCS b |
| ungerades Register j (1, 3, 5) | Q7 RST a, Q6 SET a, Q5 RST b, Q4 SET b, Q3 NCS a, Q2 NCS b |

Die Belegung hängt von der Einbaulage ab (ungerade Paare sind um 180° gedreht), damit die Leitungen Register → Treiber ohne Kreuzung und ohne Durchkontaktierung unter den Bausteinen laufen. NCS ist low-aktiv; Pull-ups halten es im Ausfallzustand inaktiv.

Die Front schiebt 6 Byte je Zyklus. Register und Treiber sitzen je Relaispaar direkt nebeneinander, damit die Spulenleitungen innerhalb der Spalte bleiben.

**Wächter.** Der 74LVC1G123 läuft etwa 220 ms (470 kΩ / 470 nF).
- Bleiben die LATCH-Flanken aus, geht /OE der Register high. Dann gibt es keine Spulenpulse, und die bistabilen Relais halten ihren Zustand.
- Beim Einschalten bleibt /OE high, bis der erste Zyklus kommt.

**Spulen.** 12 V, Doppelspule.
- Treiber: ULN2003A (TSSOP-16), einer je Relaispaar (4 von 7 Stufen genutzt, freie Eingänge auf GND), Freilauf über COM an +12 V.
- Puls ≥ 75 ms (5 × Schaltzeit laut Datenblatt).

### Netzklassen

| Klasse | Netze | Abstand / Breite |
|---|---|---|
| HV | `LIN_*`, `LS_*`, `LOUT_*`, `UA/UB/UC_*`, `L_SUP`, `L_F`, `L_NTC` | 3,2 / 1,0 mm |
| PWR | `+12V_M`, `GND_M`, `N`, `SET_*`, `RST_*` | 0,2 / 0,5 mm (Vorgabe; verlegt mit 0,2–0,4 mm) |
| Default | Rest | 0,2 / 0,2 mm |

Zusatzregeln (`gen/gen_rules.py`):
- Netz ↔ Kleinspannung 3 mm
- fremde Phase 4 mm
- offener Kontakt 3 mm
- **SELV-Insel ↔ alles andere 8 mm** (außer innerhalb des ISO7762)

## Controllerfront (Universal-Front der Familie)

Seit 14.12.2026 hat der Schaltaktor keine eigene Front mehr. Er nutzt die Universal-Front aus [common/controllerfront](../common/controllerfront/README.md) (KiCad- und Fertigungsdaten dort unter `kicad/`).

- 101 × 36 mm, 4 Lagen. Sie sitzt **links** über X1 und deckt im Bezugssystem der Basis etwa x −0,3 … 100,7 / y 20,9 … 56,9 mm. Die Front steht links rund 0,3 mm über die Basis hinaus.
- X1: alle 14 Pins stimmen mit der Basis überein, Pin 1 liegt auf Pin 1 (geprüft an beiden Platinen).
- Lichtpunkte und Taster der 12 Kanäle liegen im Raster 6,33 mm in der linken Gerätehälfte, **nicht mehr über den Kanalklemmen** (Raster 13 mm). Die Zuordnung muss die Beschriftung des Gehäuses herstellen.
- 1-Wire über den DS2484 der Front (3,3 V) an X1.13; der DS18B20 der Basis hängt an +3,3 V der Front. Auf der Basis ist kein Pull-up nötig.
- Kennung: BASE_ID 0 Ω nach Masse (R1) = Schaltaktor.
- +5 V der Front (X1.5) nutzt die Basis nicht.

**Bauhöhe und Isolierhaube (Stand 24.12.2026):** Das KNX-Modul (NanoBCU) sitzt auf der Rückseite der Front über Basis x 15,8 … 34,6 / y 38,1 … 57,1 mm und damit genau über dem unteren Teil von **Relais K2** (Körper x 21,0 … 45,1 / y 33,3 … 43,4; 15,7 mm hoch). Eine NanoBCU mit gerader Stiftleiste (etwa 6 mm Abstand) reicht 7,7 mm unter die Front, mit ungekürzten Stiften 8,3 mm. Bei 24 mm Stapelabstand blieben über dem Relais nur etwa **0,6 mm** Luft (ungekürzte Stifte: 0 mm) – die frühere Angabe „1,5–2 mm“ an dieser Stelle war falsch.
- Der Schaltaktor hat deshalb **26 mm Stapelabstand** (Dimmer und Heizungsaktor bleiben bei 24 mm). Über K2 bleiben 2,6 mm (ungekürzte Stifte 2,0 mm). Die übrigen Bauteile der Front-Rückseite haben mindestens 8,5 mm Luft zu den Relais.
- **Isolierhaube** (Druckteil `gehaeuse/druck/SA-12_isolierhaube.3mf`, PC-FR oder PETG, 1 mm Wand): Deckel über der ganzen Oberseite von K2, Schürzen 8 mm tief an der linken, oberen und unteren Seite; rechts liegt K3 nur 1,5 mm daneben, dort ist keine Schürze nötig (die NanoBCU endet 10,5 mm vor dem Relaisende). Zwischen Haube und NanoBCU bleiben 1,6 mm (ungekürzte Stifte 1,0 mm).
- Kürzester Weg von der NanoBCU zum Relais um die Haube herum: 11,0 mm über die Schürzen, 10,7 mm über die offene rechte Seite (gerechnet mit ungekürzten Stiften). Damit sind die geforderten **8 mm Luft- und Kriechstrecke** eingehalten, auch wenn man das Relaisgehäuse wie ein spannungsführendes Teil behandelt.
- Die Haube wird auf K2 gesteckt (0,15 mm Spiel je Seite) und mit einem Tropfen Silikon oder Sekundenkleber auf dem Relais gesichert; nach oben hält sie die Frontkappe nicht. Am ersten Muster prüfen, ob sie stramm sitzt.

**Befestigung:** Die rechte Bohrung der Front (Basis etwa x 99,0 / y 34,5) liegt über Relais K7 – dort ist keine Stütze zur Basis möglich, die Front muss im Gehäuseoberteil gehalten werden.

**Firmware – weicht vom allgemeinen Ablauf der Front-Beschreibung ab:**
- X1.10 (CS_ADC) und IRQ haben beim Schaltaktor keine Funktion.
- MOSI und MISO (GPIO 7 und 4) liegen beim RP2040 an keinem Hardware-UART; die Firmware nutzt dafür zwei PIO-Automaten.
- Der gültige Ablauf steht oben unter „Ablauf einer Abfrage“.

## Offene Prüfpunkte vor der Bestellung

1. **HF163F-L16:** Lochbild und Spulenpins gegen die Hongfa-Zeichnung geprüft (22.12.2026).
2. **Einschaltstrom Mean Well HLG-600** gegen 192 A / 1,2 ms des Relais prüfen; Nullpunktschaltung ist vorgesehen.
3. ISO7762: Kanalrichtung gegen X1-Belegung, Verfügbarkeit bei LCSC.
4. BL0942: Am Musteraufbau den Gleichtaktbereich der Eingänge bestätigen (das Datenblatt nennt nur die Eingangspegel).
5. Stehende USB-C-Buchse: siehe Hinweis zur Platinendicke in fertigung.md.
6. CC6920BSO-30A bei 192-A-Spitzen (Hall-Leiterwiderstand 0,9 mΩ).

## Aufteilung der Unterseite (Stand der Platzierung)

- **Kanalzone** (y 47–57, je Kanal 13 mm breit): Messchip BL0942 (Bus-Pins zur Gasse rechts), Kleinteile links, darunter der Spannungsteiler als 2×2-Block (y 60–69). Durchkontaktierungen sind nur in der Gasse zwischen zwei Kanälen möglich (x = T − 7,1), weil oben die Lastbahnen liegen.
  - Reihenfolge links vom Messchip (von oben): 10 µF und 33 kΩ, darunter 33 nF und 1 kΩ; der 100 nF sitzt zwischen den beiden Durchkontaktierungen des Hall-Sensors. Die meisten Verbindungen dieser Zone sind im Generator fest vorgegeben, damit überall 0,2 mm Abstand bleibt (Grenze von JLCPCB bei 2 oz).
- **Sammelschienen** auf In2 zwischen y 53 und 65 (Raster ≥ 1,3 mm, `gen/trunks.py`); die +3,3-V-Schiene läuft durch das Versorgungs-Via jedes Hall-Sensors.
- **Fenster zwischen den Relais** (Reihe B): Treiber oben, Register unten, Kleinteile (2 Kondensatoren, 2 Pull-ups) auf der Q-Seite. Unter den Bausteinen liegen die Lastbahnen der Innenlage, Durchkontaktierungen gehen deshalb nur in einem 2 mm breiten Feld neben den Spulenpins und an einer Stelle zwischen den beiden Bausteinen. Dieses Fenster ist fest vorverdrahtet: jeder Busanschluss des Registers (Takt, Übernahme, Freigabe, Daten ein/aus, +3,3 V) und +12 V des Treibers hat eine eigene Durchkontaktierung im Feld, die Masse sitzt an der Stelle zwischen den Bausteinen.

## Ansichten der Grundplatine (Stand 13.12.2026)

| Lage | Bild |
|---|---|
| Oberseite (Lastkupfer, Klemmen) | ![Oberseite](bilder/basis_oben.png) |
| Innenlage 1 (Masse, lange Lastbahnen) | ![Innenlage 1](bilder/basis_innen1.png) |
| Innenlage 2 (Sammelschienen, Busse) | ![Innenlage 2](bilder/basis_innen2.png) |
| Unterseite (Messung, Register, Treiber) | ![Unterseite](bilder/basis_unten.png) |

## Ergebnis der Gesamtprüfung (13.12.2026)

**Verpolung und Fehlanschluss**
- L und N an der Geräteeinspeisung vertauscht: kein Schaden, aber die Spannungsmessung stimmt nicht mehr (die Elektronik liegt dann auf L; Kanäle derselben Phase zeigen 0 V, andere Phasen 400 V). Die Firmware soll das erkennen und als Fehler anzeigen. Die Trennung zur KNX-Seite bleibt voll erhalten.
- N nicht angeschlossen: Gerät bleibt aus, Relais behalten ihren Zustand.
- Eingang und Ausgang eines Kanals vertauscht: kein Schaden; die Sicherungserkennung sieht dann die Lastseite und die Leistung wird negativ.
- KNX verpolt: hängt vom Verpolschutz der NanoBCU ab (auf der Front ist keiner zusätzlich); der Messteiler für die Busspannung verträgt es.
- X1 lässt sich nur in einer Lage stecken, wenn die Front verschraubt ist; ohne Gehäuse beim Aufstecken auf Pin 1 achten.

**Einschalten und Ausfall**
- Ohne Front oder ohne Übernahmeimpulse sind die Register hochohmig, die Treiber aus (Pull-down im ULN2003A), die Antwortpuffer der Messchips gesperrt (Pull-ups).
- Die Firmware schiebt zuerst Nullen in die Kette und gibt dann den ersten Übernahmeimpuls; danach alle < 200 ms einen weiteren.
- Netz weg, KNX da: Front läuft weiter, die Messchips antworten nicht → Lichtpunkt NETZ rot, Messwerte gehen auf 0, die Vorsicherungen gelten als „unbekannt“ (ab Firmware 1.1.1).

**Leistungsbilanz**
- 12-V-Netzteil 5 W: Logik und Messung brauchen etwa 1,2–1,3 W (davon 12 Hall-Sensoren mit je typ. 20 mA), eine Spule 0,6 W für 75 ms. Die Firmware schaltet deshalb höchstens 4 Spulen gleichzeitig (gestaffelt), nie Setz- und Rücksetzspule eines Relais zusammen.
- Front aus dem KNX-Bus: RP2040, Isolator und 14 RGB-LEDs. LED-Helligkeit in der Firmware begrenzen (Richtwert ≤ 10 %), sonst reicht der Busstrom nicht.

**X1**
- Pin 10 (in der gemeinsamen Front „CS_ADC“) ist beim Schaltaktor ohne Funktion.
- Stapelabstand 26 mm: Die Unterkante der 8,5 mm hohen Buchse liegt 17,5 mm über der Basis. Die Stiftleiste der Basis braucht Stiftenden **21–25 mm** über der Platine (3,5–7,5 mm Steckweg). Die PZ254V-22-14-A70-2600 (C56446369) passt ohne Nacharbeit: Stiftende 23 mm (5,5 mm Steckweg), oberer Kunststoffkörper endet bei 16 mm, 1,5 mm unter der Buchse – nicht nach unten schieben.

**Messung**
- Nulldurchgang und Phase: Die 10-polige Ausführung des BL0942 hat keinen festen Nulldurchgangs-Ausgang (ZX), aber den einstellbaren Ausgang CF1. Der von Kanal 1 ist auf IRQ_M verdrahtet; die Firmware stellt ihn über das Register OT_FUNX (0x18 = 0x26) um. Die Lage der anderen Kanäle berechnet sie aus Momentanwerten (Register V_WAVE, I_WAVE), siehe firmware/README.md. Hat Kanal 1 keine Spannung, führt ein anderer Kanal rechnerisch die Netzuhr.
- Hall-Sensor: Stromwerte unter etwa 0,3 A sind wegen des Sensorrauschens nicht verlässlich; die Wirkleistung kleiner Lasten ist ungenau (am Muster nachmessen).
- Der 100-nF-Kondensator des Hall-Sensors versorgt auch den Messchip (etwa 5 mm Leiterbahn).

**OpenKNX**
- RP2040 + NanoBCU an UART0 entspricht den üblichen OpenKNX-Geräten; Stack, ETS-Applikation und das Schaltaktor-Modul lassen sich verwenden.
- Neu zu schreiben ist die Hardware-Schicht: Relais über die 595-Kette (statt GPIO) und BL0942 über UART mit Auswahl aus dem Register (erledigt, `firmware/hw/`).
