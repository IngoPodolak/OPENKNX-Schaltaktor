# Sicherheit und Isolation

> Kein zertifiziertes Gerät. Einbau, Prüfung und Inbetriebnahme nur durch eine Elektrofachkraft.
>
> **Warnung – bis zum Wärmetest am Muster:** höchstens **10 A je Kanal** und **80 A für das ganze Gerät** anschließen. Die Firmware begrenzt das derzeit **nicht** (ihre Grenzen liegen bei 120 A gesamt). Der Temperaturfühler U2 (DS18B20) sitzt am linken Rand der Grundplatine, weit weg von den heißen Kanälen; eine örtliche Überhitzung an einzelnen Relais oder Lastbahnen erkennt er **nicht**.

## Potentialbereiche

| Bereich | Potential | Wo |
|---|---|---|
| Lastkreise | je Kanal eigene Phase möglich (L1/L2/L3), 400 V zwischen Kanälen | Leistungsplatine F.Cu, Klemmen, Relais |
| Messteil, Relaistreiber, Mess-Controller | netzbezogen (GND_M = N) | Leistungsplatine In1/In2/B.Cu |
| KNX, Bedienung, USB-C | SELV | SELV-Insel der Basis (KNX-Klemme, X1, Seite 1 ISO7762) und gesamte Controllerfront |

## Abstände

| Zwischen | Luft-/Kriechstrecke | Umsetzung |
|---|---|---|
| Netz ↔ netzbezogene Kleinspannung | ≥ 3,0 mm | Regel in `aktor_leistung.kicad_dru` |
| Kanal ↔ Nachbarkanal (400 V) | ≥ 4,0 mm | Regel + Frässchlitze zwischen Kontaktpins |
| offener Relaiskontakt | ≥ 3,0 mm | Regel je Kanal |
| Netzseite ↔ KNX/SELV | ≥ 8,0 mm (verstärkt) | ISO7762 (Gehäuse 8 mm), Frässchlitz darunter, Regel „SELV-Insel“ in `aktor_leistung.kicad_dru`; Netzspannung kommt nie auf die Front |

Innenlage In1 (GND_M) liegt unter den 230-V-Flächen der Oberseite.
Zwischen beiden liegt das Prepreg (ca. 0,2 mm). Das ist Basisisolierung zwischen Netz und **netzbezogener** Kleinspannung und damit zulässig.
SELV gibt es auf der Leistungsplatine nicht.
In den Innenlagen halten alle Kleinspannungsleiter 3,2 mm Abstand zu den 230-V-Bohrungen.

## Netzteil

- Nur gekapseltes Modul **HLK-5M12**. Kein Kondensatornetzteil, kein trafoloser Buck.
- Davor:
  - Feinsicherung **T 1 A** 250 V (JFC2410-1100TS, SMD 2410),
  - Einschalt-NTC 10 Ω,
  - Varistor **S07K275**.
- Der Durchschleifpfad L/N (16 A) läuft an der Feinsicherung vorbei.

## Spannungsmessung

- Teiler je Kanal: **4 × 560 kΩ (1206, 200 V je Widerstand) in Reihe** + 511 Ω, 33 nF.
- Jeder 1206-Widerstand sieht höchstens etwa 100 V.
- Querstrom etwa 0,1 mA. Bei 12 Kanälen an einem FI ergibt das 1,2 mA. Das liegt weit unter der Auslöseschwelle eines 30-mA-FI.

## Relais

- Hongfa HF163F-L16, bistabil, AgSnO2, 16 A (max. 20 A), 192 A / 1,2 ms, 5 kV Spule ↔ Kontakt.
- Ab Werk wird ohne Bezug zum Nulldurchgang geschaltet; ausgelegt ist das Relais dafür (192 A Einschaltspitze). Mit eingemessener Ansprechzeit schaltet die Firmware (ab 1.1.2) im Nulldurchgang. Das schont die Kontakte, erhöht aber die zulässige Last nicht.

## Prüfung vor dem ersten Einbau

1. Sichtprüfung:
   - Schlitze gefräst,
   - keine Lötbrücken,
   - Abstände der THT-Lötstellen.
2. **Hochspannungsprüfung** 2,5–4 kV AC (oder 3,5–5,6 kV DC), 60 s:
   - Prüfspannung zwischen allen L/N-/Kanalklemmen (gebrückt) und KNX + USB-Schirm (gebrückt).
   - Kein Durchschlag, Ableitstrom < 1 mA.
3. Isolationsmessung 500 V DC zwischen benachbarten Kanälen: > 100 MΩ.
4. Erstes Einschalten:
   - KNX/USB **ohne** Netz,
   - danach Netz über einen Trenntrafo mit Strombegrenzung.

## Thermik

- Je Kanal fallen bei 20 A etwa 2–2,5 W Verlust an.
- Summenstrom-Startwert 120 A je Gerät. Den Endwert im Wärmetest bestätigen.
- Überlast- und Temperaturschutz in der Firmware: siehe „Erwärmung und Summenstrom“.

## Grenzen

- Kein Motorschutz. Drehstrommotoren über Schütz schalten.
- Jalousien nur mit Software-Verriegelung (keine Umschaltrelais).
- Gehäuse aus PC-FR (UL 94 V-0). PLA ist ungeeignet.

## Innenlage unter Lastkupfer

Die N-bezogene Fläche auf In1 ist unter allen Lastbahnen (zuzüglich 1 mm) ausgespart, seit 24.12.2026 auch unter den Netzleitungen des Netzteils (L_SUP, L_F, L_NTC: Bahnen und SMD-Pads der Sicherung, `gen/hv_aussparung.py`). Vorher lagen dort etwa 15 mm² L-Kupfer direkt über N. Zwischen F.Cu und In1 liegen nur etwa 0,2 mm Prepreg; das soll bei Stoßspannungen nicht die Strecke zwischen L und N sein. Signale kreuzen Lastbahnen nur auf In2 oder B.Cu (mindestens 1,2 mm FR4 dazwischen).

## Erwärmung und Summenstrom

Lastbahnen 4 mm, 2 oz, verzinnt: bei 16 A Dauerstrom überschlägig 35–40 K Erwärmung.

**Schutzfunktion (ab Firmware 1.1.3, `firmware/hw/Sa12Guard.h`):**

| | Warnung (NETZ orange) | Lastabwurf |
|---|---|---|
| Summenstrom aller Kanäle | über 100 A | über 120 A, länger als 60 s |
| Temperatur (DS18B20 auf der Grundplatine) | über 65 °C | über 75 °C, länger als 10 s |

**Grenze des Temperaturschutzes:** Der DS18B20 (U2) sitzt am linken Rand (x ≈ 8 mm), die Relais zwischen x ≈ 43 und 153 mm. Er misst die Luft im Gehäuse, nicht die Stelle, die zuerst heiß wird. Bis der Wärmetest gemacht ist, gilt deshalb unabhängig von diesen Schwellen: höchstens 10 A je Kanal und 80 A gesamt.

Abgeworfen wird jeweils der Kanal mit dem größten Strom, eine Drehstrom-Gruppe als Ganzes, dann alle 30 s der nächste, bis die Werte passen. Antriebe bleiben ausgenommen. Abgeworfene Kanäle nehmen keine Schaltbefehle an, bis 10 min lang alles unter den Warnschwellen liegt; danach wieder einschalten (Zwangsführung, Heizen/Kühlen und „nur messen“ übernehmen von selbst). Verbraucher, die nicht ausfallen dürfen, bei der Auslegung berücksichtigen. Die Grenzwerte sind Startwerte und im Wärmetest zu bestätigen. Bis Firmware 1.1.2 stand der Schutz nur in den Unterlagen.

## Lastbahnen auf der Innenlage (Stand 12.12.2026)

Die langen Lastbahnen durch die Relaisreihen liegen auf In1. Damit gilt der 3-mm-Abstand für Durchkontaktierungen nur noch um Stifte und um das Lastkupfer der Oberseite; zu den Innenlagenbahnen halten Durchkontaktierungen 1 mm Abstand in der Ebene. Masseflächen und Signale liegen nie direkt über oder unter einer Innenlagenbahn auf der Nachbarlage (F.Cu), Signale kreuzen nur auf In2/B.Cu (über 1 mm FR4).

Erwärmung der Innenlagenbahn (3,5 mm × 70 µm, ca. 25 mm lang, 0,08 Ω/m): bei 16 A rund 0,5 W je Bahn. Überschlag nach IPC-2221 (außen) etwa 30 K, die Formel für Innenlagen ist deutlich pessimistischer. Bewertung: 16 A Dauerstrom je Kanal mit Summenstromgrenze vertretbar, 20 A nicht dauerhaft. Am Muster mit Wärmebild nachmessen.
