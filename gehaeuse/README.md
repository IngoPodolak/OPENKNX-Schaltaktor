# Gehäuse

Folgt, sobald die Klemmen- und Bauteillage der Basis feststeht (Basis ist platziert, aber noch nicht verdrahtet).

Das Gehäuse wird nach der **gemeinsamen Gehäusevorgabe** der Designrichtlinie gebaut (Abschnitt 3.1), wie beim LED-Dimmer und Heizungsaktor:

- 12 TE; Basis 22 mm über der Hutschienen-Auflage, Stapelabstand 22 mm, Schulter 44 mm, Frontfläche 58,8 mm.
- **Klemmenblende** oben und unten als eigenes Druckteil (schwarz, Schrift weiß): deckt die Basis ab, sichtbar sind nur die WAGO-Klemmen, der KNX-Stecker (mit Griffmulde) und ggf. Sicherungen; Hebel frei bedienbar; Beschriftung an den Klemmen.
- **Runde Tastenkappen** Ø 4,4 mm im Frontdeckel geführt, ohne Federzungen; Magnetkappe/Frontblende wie beim Dimmer.
- Vorlage: `OPENKNX-Dimmer/gehaeuse/case.py` (CadQuery) bzw. `OPENKNX-Heizungsaktor/gen/housing.py` (OpenSCAD).

Nach dem ersten Prototyp sind noch Anpassungen am Gehäuse möglich.
