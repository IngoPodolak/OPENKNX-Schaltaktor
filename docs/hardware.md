# Hardware

## Blockschaltbild

```
 Kanaleingang (von LS/FI) ──► Hall-Sensor CC6920 ──► Relais HFE20 (bistabil) ──► Abgang (oben)
          │                         │ IOUT/VZCR
          └─ Teiler 4×560k+6,19k    │
                 │ U_xx             ▼
                 └──────────► ADS131M08 (3 Stück, je 4 Kanäle U+I) ──SPI──► RP2040 "Mess-Controller"
                                                                               │ 74HC595 ×3 ► ULN2803 ×3 ► Relais-Spulen (12 V)
 L/N Einspeisung ──► Sicherung T1A ► NTC ► Varistor ► HLK-5M12 (12 V) ► AP63203 (3,3 V)
                                                                               │ UART + RUN/BOOT
 ═════════════════════ Stiftleiste 1×8 (Netzpotential!) ═══════════════════════╪═══════════════
 Frontplatine:                                         ISO7741 (verstärkt, 8 mm, Schlitz)
                                                                               │
 KNX ─► NanoBCU ─► RP2040 "KNX-Controller" ─► 74HC595 ×4 (LEDs), 74HC165 ×2 (Taster), USB-C
```

## Leistungsplatine (`leistung/`)

- 206 × 86 mm, **4 Lagen**:
  - **F.Cu:** Laststrompfade als Kupferflächen (5,5 mm breit) und 230-V-Netzteil.
  - **In1.Cu:** durchgehende GND_M-Fläche. GND_M liegt auf N-Potential, ist also netzbezogen.
  - **In2.Cu und B.Cu:** Kleinspannungs-Signale. Die SMD-Bauteile sitzen auf B.Cu.
- Das komplette Messteil liegt auf **N-Potential**. GND_M und N sind über einen NetTie verbunden. Diese Platine enthält also **keine SELV**.
- 12 Spalten im Raster 29,5 mm mit je zwei Kanälen (14,75 mm Klemmenraster):
  - Relaisreihe A: Körper y 18–30,7 mm.
  - Relaisreihe B: Körper y 37–49,7 mm.
  - Die Relais sind abwechselnd gedreht. So stehen immer Spule neben Spule oder Kontakt neben Kontakt; die Kontaktpins sind diagonal um 7,2 mm versetzt.
- Klemmen:
  - Abgänge WAGO 2604-1101 oben (Pins y 5,5 / 13,7).
  - Eingänge unten (Pins y 72,3 / 80,5).
  - Einspeisung L und N je als 2-polige WAGO 2604-1102 unten rechts.
- Hall-Sensoren bei y 63,5 im Eingangsstrompfad. Die Teilerketten stehen senkrecht direkt neben der Kanalklemme.
- Steuerblöcke auf der Unterseite unter den Relaiskörpern:
  - Spalten 0/2/4: ADCs (Reihe A) und ULN2803 (Reihe B).
  - Spalte 1: RP2040 + Flash.
  - Spalte 3: Schieberegister und Temperatursensor.
  - Spalte 5: Regler.
- Steckverbinder zur Frontplatine: 1×8 oben rechts (x 185,5 mm, y 19,2 mm).

### Netzklassen und Regeln

| Klasse | Netze | Abstand / Breite |
|---|---|---|
| HV | `LIN_*`, `LS_*`, `LOUT_*`, `UA/UB/UC_*`, `L_SUP`, `L_F`, `L_NTC` | 3,2 mm / 1,0 mm |
| PWR | `+12V_M`, `GND_M`, `N`, `SET_*`, `RST_*` | 0,15 mm / 0,5 mm |
| Default | alles andere | 0,15 mm / 0,2 mm |

Die Zusatzregeln in `aktor_leistung.kicad_dru` (50 Regeln) werden von `gen/gen_rules.py` erzeugt:

- **Netz ↔ Kleinspannung:** 3 mm.
- **Je Kanal:**
  - fremde Phase 4 mm,
  - offener Kontakt 3 mm,
  - gleiches Potential LIN/LS 0,25 mm,
  - innerhalb der Teilerkette 0,4 mm.

### Relaisbeschaltung je Kanal

| Kanal | Eingang | Ausgang |
|---|---|---|
| ungerade (1, 3, …) | Pin 3 (LS) | Pin 4 (LOUT) |
| gerade (2, 4, …) | Pin 4 | Pin 3 |

Spule: Pin 5 = +12 V, Pin 1 = SET, Pin 2 = RESET. Pulsdauer mindestens 50 ms, Schaltzeit höchstens 10 ms.

### RP2040 Mess-Controller – GPIO

| GPIO | Funktion |
|---|---|
| 0 / 1 | UART TX / RX zur Frontplatine (über Isolator) |
| 2–5 | Schieberegister SER, CLK, LAT, OE |
| 6 | BOOT (von der Frontplatine) |
| 10–12 | SPI zu den ADCs |
| 13–15 | CS_A … CS_C |
| 17–19 | DRDY_A … DRDY_C |
| 21 | ADC-Takt (8,192 MHz) |
| 22 | ADC-SYNC |
| 26 | Temperatur-NTC |

## Frontplatine (`front/`)

- 206 × 50 mm (Koordinaten y 15–65 im Bezugssystem der Leistungsplatine), 2 Lagen.
- **Oben:** je Kanal grüne LED (y 30), rote LED (y 33,5) und Taster (y 40,5). NETZ- und HAND-LED oben links.
- **Unten links (Seite der Einspeisung):** KNX-Klemme, PROG (mit LED), BOOT, USB-C.
- **Unterseite:**
  - RP2040 + Flash + Quarz im oberen Streifen.
  - NanoBCU mittig unten.
  - Schieberegister rechts unten.
- **Rechts außen:** ISO7741 über einem 1-mm-Frässchlitz. Rechts davon liegt die Netzseite mit der Buchsenleiste zur Leistungsplatine.
  - Dort gilt **8 mm** Abstand zwischen Netz- und KNX-Seite (`aktor_front.kicad_dru`).
  - Für die automatische Verdrahtung wird die Netzseite zuerst in einem eigenen Bereich verlegt, danach die KNX-Seite mit einer Sperrfläche.

### RP2040 KNX-Controller – GPIO

| GPIO | Funktion |
|---|---|
| 0 / 1 | KNX-UART (NanoBCU) |
| 2 | SAV (Bus-Spannungsausfall) |
| 4 / 5 | UART zum Mess-Controller |
| 6 / 7 | RUN / BOOT des Mess-Controllers (Firmware durchreichen) |
| 8–11 | LED-Schieberegister |
| 12–14 | Taster-Schieberegister |
| 15 / 16 | PROG-LED / PROG-Taste |
| USB | USB-C (UF2) |

### Verbindung der Platinen (1×8, Raster 2,54 mm)

| Pin | Signal |
|---|---|
| 1 | +3V3_M |
| 2 | GND_M |
| 3 | M_RX |
| 4 | M_TX |
| 5 | M_RUN_ISO |
| 6 | M_BOOT |
| 7 | GND_M |
| 8 | +3V3_M |

**Achtung:** Alle 8 Leitungen liegen auf Netzpotential. Die Trennung erfolgt erst auf der Frontplatine im ISO7741.

## Offene Prüfpunkte

- Beschaltung von REFIN am ADS131M08 (interne Referenz) gegen das Datenblatt prüfen.
- Pinbelegung ISO7741 ↔ verwendetes Symbol (ADuM1401-Belegung) prüfen.
- Ob der CC6920BSO-30A den Einschaltstrom von 500 A / 2 ms verträgt.
- Genaue HFE20-Bestellnummer (W+AgSnO2, 12 V, Doppelspule).
- Einbaulage der USB-C-Buchse: stehend, von vorne erreichbar.
- Stapelabstand der beiden Platinen ca. 22 mm (Relais 15,7 mm, HLK-Modul ca. 18 mm).
