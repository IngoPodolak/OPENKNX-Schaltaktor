# Gehäuse

Folgt, sobald die Klemmen- und Bauteillage der Basis feststeht (Basis ist platziert, aber noch nicht verdrahtet).

Das Gehäuse wird nach der **gemeinsamen Gehäusevorgabe** der Designrichtlinie gebaut (Abschnitt 3.1), wie beim LED-Dimmer und Heizungsaktor:

- 12 TE; Basis 22 mm über der Hutschienen-Auflage, Stapelabstand **24 mm** (seit 14.12.2026), Schulter 44 mm, Frontfläche 60,8 mm.
- **Klemmenblende** oben und unten als eigenes Druckteil (schwarz, Schrift weiß): deckt die Basis ab, sichtbar sind nur die WAGO-Klemmen, der KNX-Stecker (mit Griffmulde) und ggf. Sicherungen; Hebel frei bedienbar; Beschriftung an den Klemmen.
- **Runde Tastenkappen** Ø 4,4 mm im Frontdeckel geführt, ohne Federzungen; Magnetkappe/Frontblende wie beim Dimmer.
- Vorlage: `OPENKNX-Dimmer/gehaeuse/case.py` (CadQuery) bzw. `OPENKNX-Heizungsaktor/gen/housing.py` (OpenSCAD).

Nach dem ersten Prototyp sind noch Anpassungen am Gehäuse möglich.

## Universal-Front (Stand 14.12.2026)

- Die Frontplatine ist jetzt die gemeinsame 6-TE-Front (101 × 36 mm). Sie sitzt links über X1 (Basis x −0,3 … 100,7 / y 20,9 … 56,9 mm); die rechte Gerätehälfte hat keine Platine.
- Lichtfenster und Tastenkappen folgen dem Raster der Front (6,33 mm), nicht mehr den Klemmen. Die Beschriftung muss Kanal und Klemme zuordnen.
- Befestigung der Front nur im Oberteil: unter der rechten Bohrung steht Relais K7.
- Freiraum unter dem KNX-Modul über Relais K2: 8,3 mm bei 24 mm Stapelabstand (siehe docs/hardware.md).
- USB-C-Buchse abstützen, wenn die Front 1,6 mm dick bestellt wird.
