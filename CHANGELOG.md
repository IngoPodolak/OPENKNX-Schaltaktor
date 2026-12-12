# Änderungen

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
- Offen: Verdrahtung der Basis. Stand nach KiCad-Prüfung: 77 von rund 700 Verbindungen offen (davon 34 × +3,3 V, 11 × Masse, rund 20 Busanschlüsse), dazu 32 knappe Abstandsfehler aus dem Router. Die Platine im Repo enthält deshalb nur die geprüfte Platzierung.

## 2026-12-12
- Repository angelegt, Dokumentation und gemeinsame OpenKNX-Designrichtlinie.
- Frontplatine: KNX-Klemme, PROG, BOOT und USB-C nach unten auf die Einspeiseseite verlegt (Designrichtlinie).
- Leistungsplatine auf 4 Lagen umgestellt (In1 = GND_M-Fläche, In2/B = Signale), da 2 Lagen wegen der 230-V-Sperrflächen nicht verdrahtbar waren.
- Netzklassen: Signal-/Versorgungsabstand 0,15 mm, damit RP2040 (0,4 mm Raster) anschließbar ist.

## 2026-12-11
- Konzept 12 Kanäle, Schaltpläne Leistungs- und Frontplatine, Bibliothek, Platzierung beider Platinen, Isolationsregeln.
