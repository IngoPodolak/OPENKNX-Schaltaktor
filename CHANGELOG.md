# Änderungen

## 2026-12-12 (Designrichtlinie 3. Fassung)
- Gemeinsamer Baustein `common/controllerfront/`: Frontplatine als kompletter KNX-Controller (NanoBCU V2 mit VCC2 5 V, RP2040 + 16 MB Flash, USB-C vorne, adressierbare RGB-LEDs, PROG-LED diskret, 74HC165), busversorgt; Blockschaltbild, Verbinder X1 (2 × 7), GPIO-Belegung, 10 Vorschaubilder der Frontoptik.
- Designrichtlinie 3. Fassung: USB-C in der Front unter der Magnetkappe, KNX-Klemme bleibt unten, Trennung ISO7741 auf der Basis, Basis-Controller für Echtzeitaufgaben.
- Frontoptik festgelegt: Variante 1 „Lichtpunkt“ (ein runder RGB-Lichtpunkt je Kanal) für alle Geräte.
- Offen: KiCad-Daten auf die Controllerfront umstellen.

## 2026-12-12
- Repository angelegt, Dokumentation und gemeinsame OpenKNX-Designrichtlinie.
- Frontplatine: KNX-Klemme, PROG, BOOT und USB-C nach unten auf die Einspeiseseite verlegt (Designrichtlinie).
- Leistungsplatine auf 4 Lagen umgestellt (In1 = GND_M-Fläche, In2/B = Signale), da 2 Lagen wegen der 230-V-Sperrflächen nicht verdrahtbar waren.
- Netzklassen: Signal-/Versorgungsabstand 0,15 mm, damit RP2040 (0,4 mm Raster) anschließbar ist.

## 2026-12-11
- Konzept 12 Kanäle, Schaltpläne Leistungs- und Frontplatine, Bibliothek, Platzierung beider Platinen, Isolationsregeln.
