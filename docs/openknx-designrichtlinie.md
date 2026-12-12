# OpenKNX-Designrichtlinie (gemeinsame Basis aller Geräte)

> Stand 12.12.2026. Ersetzt die frühere Festlegung „KNX oben links“: KNX und USB-C sitzen jetzt immer auf der Seite der Einspeisung.

Diese Richtlinie gilt für alle eigenen OpenKNX-Geräte (Schaltaktor, LED-Dimmer, Heizungsaktor, …).
Jedes neue Gerät und jede Variante wird zuerst gegen diese Liste geprüft.
Abweichungen stehen begründet in der README des jeweiligen Geräts.

## 1. Optik

| Punkt | Festlegung |
|---|---|
| Lötstopplack | **schwarz** (beide Platinen, beide Seiten) |
| Bestückungsdruck | **weiß** |
| Schrift auf der Frontplatine | weiß, serifenlos, Kanalnummern über den Kanälen, Gerätename und TE-Breite oben links |
| Gehäuse | 3D-Druck **schwarz/anthrazit**, Material PC-FR (UL 94 V-0), **kein PLA**; Frontkappe magnetisch (Neodym 4 × 3 mm), Frontplatine sitzt auf Abstandshülsen |
| Frontblende | Kanalnummern oben, LEDs darunter, Taster darunter, durchgehendes Beschriftungsfeld, Typzeile unten; LED-Fenster klar |
| Kanal-LEDs | je Kanal zwei einzelne 0603-LEDs: **grün** = Ausgang ein, **rot** = Fehler (z. B. Sicherung ausgelöst, Überlast) |
| Geräte-LEDs | grün NETZ, gelb HAND, rot PROG |
| Taster | ein Taster je Kanal direkt unter den LEDs, dazu PROG und BOOT |

## 2. Anschlüsse und ihre Lage

```
          OBEN  ── Abgänge zu den Reihenklemmen / Verbrauchern (WAGO-Hebelklemmen)
   ┌────────────────────────────────────────────────────────────┐
   │  K1   K2   K3   …                                     Kn   │
   │  ●●   ●●   ●●   LEDs je Kanal                         ●●   │
   │  [T]  [T]  [T]  Taster je Kanal                       [T]  │
   │                                                            │
   │  KNX  PROG BOOT USB-C                       L L   N N      │
   └────────────────────────────────────────────────────────────┘
          UNTEN ── Eingänge von Sicherung (LS/FI), Einspeisung, KNX, USB-C
```

| Regel | Festlegung |
|---|---|
| Eingänge (von LS/FI) | **immer unten** |
| Abgänge (zu Reihenklemmen/Verbraucher) | **immer oben** |
| Einspeisung L + N | **unten**, je **2 Klemmstellen** pro Leiter zum Durchbrücken auf das nächste Gerät |
| KNX-Klemme | **auf derselben Seite wie die Einspeisung (unten)** – links oder rechts ist frei; Standard: KNX-Spalte links (KNX, PROG, BOOT, USB-C), Gerätespalte rechts (NETZ/Versorgung, HAND) |
| USB-C | **direkt neben der KNX-Klemme**, stehend, von vorne erreichbar (Firmware/Debug) |
| Klemmen | WAGO-Hebelklemmen (Serie 2604 für 230 V/16–20 A, Serie 2601 für Kleinspannung) |
| KNX-Anschluss | Standard-Busklemme rot/schwarz, steckbar |

## 3. Mechanik

- Hutschiene (TH35), Breite in TE (1 TE = 17,5 mm, Platine = TE × 17,5 mm − 4 mm Wand).
- Aufputz-Variante optional: dasselbe Platinenpaket, anderes Gehäuseunterteil.
- **Zwei Platinen übereinander:**
  - Leistungs-/Grundplatine: Klemmen, Relais oder Endstufen, Messung, Netzteil.
  - Frontplatine: KNX, Bedienung, LEDs, Taster, USB-C.
  - Verbindung über eine 1×8-Stiftleiste (Raster 2,54 mm).
- Frontplatine bei allen Geräten gleich aufgebaut; nur Kanalzahl und Raster ändern sich.

## 4. Elektronik-Basis

| Block | Festlegung |
|---|---|
| KNX | OpenKNX **NanoBCU** auf der Frontplatine |
| Controller Frontplatine | RP2040 + QSPI-Flash, USB-C direkt am RP2040 (UF2-Bootloader, BOOT-Taster) |
| LED-/Tasteransteuerung | 74HC595 (LEDs) / 74HC165 (Taster) in Kette |
| Netzspannung im Gerät | nur gekapseltes Netzteilmodul (z. B. HLK-5M12) mit Feinsicherung träge, Varistor und Einschalt-NTC – **kein** Kondensatornetzteil, **kein** trafoloser Buck |
| Trennung Netz ↔ KNX/SELV | digitaler Isolator mit verstärkter Isolierung (ISO7741 o. ä.), **8 mm** Luft-/Kriechstrecke plus Frässchlitz unter dem Isolator |
| Messung | Hall-Stromsensor (günstigste Lösung, z. B. CC6920) + Spannungsteiler aus mehreren 1206-Widerständen in Reihe, simultan abtastender ADC |
| Firmware | OpenKNX-Stack, Updates über KNX (ETS) und USB-C |

## 5. Isolationsabstände (Layout)

| Zwischen | Mindestabstand |
|---|---|
| Netz (230 V) ↔ netzbezogene Kleinspannung | 3,0 mm (Basisisolierung) |
| Phase ↔ andere Phase (400 V) | 4,0 mm |
| offener Relaiskontakt (Eingang ↔ Ausgang) | 3,0 mm |
| Netzseite ↔ KNX/SELV | **8,0 mm** (verstärkt) + Frässchlitz |
| Prüfung | Hochspannungstest 2,5–4 kV zwischen Netz und KNX vor der ersten Inbetriebnahme |

## 6. Fertigung (JLCPCB)

- FR4, 1,6 mm, Kupfer außen 2 oz bei Laststrom-Platinen, sonst 1 oz.
- Lötstopp schwarz, Druck weiß, Oberfläche HASL bleifrei oder ENIG.
- Bestückung: SMD durch JLCPCB (Teile aus der LCSC-Basisbibliothek bevorzugen), THT (Klemmen, Relais, Stiftleisten) selbst.
- Für jede Platine im Ordner `fertigung/`: Gerber, Bohrdaten, BOM und CPL im JLCPCB-Format.

## 7. Repository-Aufbau (für alle Geräte gleich)

```
docs/        Konzept, Sicherheit, Hardware, Varianten, Fertigung, diese Richtlinie
gen/         Python-Generatoren: Bibliothek, Schaltpläne, Platzierung, Regeln, Routing-Helfer
lib/         gemeinsame Symbole und Footprints (KiCad)
leistung/    KiCad-Projekt Leistungs-/Grundplatine
front/       KiCad-Projekt Frontplatine
fertigung/   Ausgabe für JLCPCB (wird erzeugt)
gehaeuse/    3D-Druck-Dateien (folgt)
firmware/    OpenKNX-Firmware (folgt)
```
