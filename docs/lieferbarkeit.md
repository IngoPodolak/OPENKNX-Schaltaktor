# Lieferbarkeit der Bauteile

> Stand 14.12.2026. Die Zahlen stammen von den LCSC-Produktseiten; die abgerufenen Seiten waren teils einige Tage bis Wochen alt.
> **Vor der Bestellung im JLCPCB-Bestückungsassistenten den Bestand ansehen** – fehlt ein Teil, dort „Pre-order“/„Global Sourcing“ wählen oder den Ersatztyp aus der Tabelle eintragen.

| Bauteil | LCSC | Bestand zuletzt | Ersatz / Hinweis |
|---|---|---|---|
| Messchip BL0942, TSSOP-14 (12 Stück) | C2909509 | **nicht lagernd** (04.12.) | Kein pinkompatibler Ersatz: Die 10-polige Ausführung hat keinen Chip-Select. Über „Pre-order“ bestellen; bestimmt die Lieferzeit der Platine |
| Hall-Sensor CC6920BSO-30A (12 Stück) | C2880434 | ca. 4.500 | – |
| Isolator CA-IS3762LW | C528660 | ca. 1.200 | TI ISO7762FDWR (C5216457, knapp). Nur Typen mit Ruhepegel **low** |
| Wächter SN74LVC1G123DCUR | C352969 | schwankend (4 … 9.000) | Nexperia 74LVC1G123DC,125 (C77273), gleiches Gehäuse |
| Spannungsregler AP63203WU-7 | C780769 | mehrere Tausend | auf einer Seite als „nicht für Neuentwicklungen“ markiert; AP63203WU-7 bleibt bestellbar |
| ULN2003APWR | C126289 | 3.000 – 7.000 | UTC ULN2003G-P16-R (C91443) |
| 74HC595PW | C5948 | ca. 72.000 | – |
| Sicherung 0443001.DR | C95352 | ca. 2.200 | – |
| Messteiler 511 Ω / 33 kΩ / 1 kΩ, 0,1 % | C666888 / C327457 / C666921 | JLCPCB-Teile | 511 Ω statt 510 Ω (510 Ω gibt es in 0,1 % nicht); die Firmware rechnet mit 511 Ω |
| 33 nF | C106856 | über 1 Mio. | X7R statt C0G (C0G in 0603 nicht lieferbar) |

Alle übrigen Teile der Stückliste sind Standardteile mit hohem Bestand. Relais, WAGO-Klemmen, Netzteil HLK-5M12, KNX-Klemme und Stiftleiste werden selbst beschafft und eingelötet.
