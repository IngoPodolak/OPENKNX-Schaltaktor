"""Schaltplan der Grundplatine (Basis) des 12-fach-Schaltaktors, Designrichtlinie 4. Fassung (kein Controller auf der Basis)."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from schem import Sheet, write_project

R0603 = "Resistor_SMD:R_0603_1608Metric"
R1206 = "Resistor_SMD:R_1206_3216Metric"
C0603 = "Capacitor_SMD:C_0603_1608Metric"
C0805 = "Capacitor_SMD:C_0805_2012Metric"
C1206 = "Capacitor_SMD:C_1206_3216Metric"

GND = "GND_M"
V33 = "+3V3_M"
V33A = "+3V3A_M"
V12 = "+12V_M"
NCH = 12
NADC = (NCH + 3) // 4

cnt = {}


def ref(p):
    cnt[p] = cnt.get(p, 0) + 1
    return "%s%d" % (p, cnt[p])


def R(s, val, a, b, fp=R0603, **k):
    return s.add("Device:R", ref("R"), val, fp, {"1": a, "2": b}, **k)


def C(s, val, a, b, fp=C0603):
    return s.add("Device:C", ref("C"), val, fp, {"1": a, "2": b})


def flag(s, net):
    s.add("power:PWR_FLAG", ref("#FLG"), "PWR_FLAG", "", {"1": net})


def rp2040_core(s, v33, gnd, pre, gpio):
    """RP2040 mit Quarz, Flash, Entkopplung. gpio: dict GPIO-Nummer -> Netz"""
    nets = {}
    for p in ["1", "10", "22", "33", "42", "49", "43", "44", "48"]:
        nets[p] = v33
    nets["23"] = nets["50"] = nets["45"] = pre + "DVDD"
    nets["57"] = gnd
    nets["19"] = gnd
    nets["20"] = pre + "XIN"
    nets["21"] = pre + "XOUT"
    nets["24"] = pre + "SWCLK"
    nets["25"] = pre + "SWDIO"
    nets["26"] = pre + "RUN"
    nets["46"] = gpio.pop("USB_DM", None)
    nets["47"] = gpio.pop("USB_DP", None)
    q = {"51": "SD3", "52": "SCLK", "53": "SD0", "54": "SD2", "55": "SD1", "56": "SS"}
    for p, n in q.items():
        nets[p] = pre + "QSPI_" + n
    gp = {0: 2, 1: 3, 2: 4, 3: 5, 4: 6, 5: 7, 6: 8, 7: 9, 8: 11, 9: 12, 10: 13, 11: 14, 12: 15, 13: 16, 14: 17,
          15: 18, 16: 27, 17: 28, 18: 29, 19: 30, 20: 31, 21: 32, 22: 34, 23: 35, 24: 36, 25: 37, 26: 38, 27: 39,
          28: 40, 29: 41}
    for g, pin in gp.items():
        nets[str(pin)] = gpio.get(g)
    nets = {k: v for k, v in nets.items() if v is not None}
    s.add("MCU_RaspberryPi:RP2040", ref("U"), "RP2040", "", nets)
    s.add("Memory_Flash:W25Q128JVS", ref("U"), "W25Q128JVSIQ", "Package_SO:SOIC-8_5.23x5.23mm_P1.27mm",
          {"1": pre + "QSPI_SS", "2": pre + "QSPI_SD1", "3": pre + "QSPI_SD2", "4": gnd, "5": pre + "QSPI_SD0",
           "6": pre + "QSPI_SCLK", "7": pre + "QSPI_SD3", "8": v33})
    C(s, "100n", v33, gnd)
    s.add("Device:Crystal_GND24", ref("Y"), "12MHz ABM8-272-T3", "Crystal:Crystal_SMD_3225-4Pin_3.2x2.5mm",
          {"1": pre + "XIN", "2": gnd, "3": pre + "XOSC", "4": gnd})
    R(s, "1k", pre + "XOUT", pre + "XOSC")
    C(s, "15p", pre + "XIN", gnd)
    C(s, "15p", pre + "XOSC", gnd)
    R(s, "10k", pre + "RUN", v33)
    for _ in range(6):
        C(s, "100n", v33, gnd)
    C(s, "1u", v33, gnd)
    C(s, "1u", pre + "DVDD", gnd)
    C(s, "100n", pre + "DVDD", gnd)
    C(s, "100n", pre + "DVDD", gnd)


def build():
    sheets = []

    # ---------------- Netzteil, Klemmen Versorgung ----------------
    s = Sheet("netzteil.kicad_sch", "Netzteil und Versorgung", "A3")
    s.note("Versorgung L/N je 2-polige Klemme (ein + weiter) zum Durchschleifen, 16 A. GND_M liegt auf N (Netzpotenzial!).")
    s.add("aktor:Klemme", ref("X"), "L ein/weiter", "aktor:WAGO_2604-1102", {"1": "L_SUP"}, fields={"Klemme": "L L"})
    s.add("aktor:Klemme", ref("X"), "N ein/weiter", "aktor:WAGO_2604-1102", {"1": "N"}, fields={"Klemme": "N N"})
    s.add("Device:Fuse", ref("F"), "T 1A 250V (JFC2410-1100TS)", "aktor:Fuse_2410_Littelfuse_443", {"1": "L_SUP", "2": "L_F"})
    s.add("Device:Varistor", ref("RV"), "S07K275", "Varistor:RV_Disc_D7mm_W3.4mm_P5mm", {"1": "L_NTC", "2": "N"})
    s.add("Device:Thermistor_NTC", ref("TH"), "NTC 10R (Einschaltstrom)", "Varistor:RV_Disc_D7mm_W3.4mm_P5mm", {"1": "L_F", "2": "L_NTC"})
    s.add("Converter_ACDC:HLK-5M12", ref("PS"), "HLK-5M12", "", {"1": "L_NTC", "2": "N", "3": GND, "4": V12})
    s.add("Device:C_Polarized", ref("C"), "220u 25V", "Capacitor_SMD:CP_Elec_8x10", {"1": V12, "2": GND})
    s.add("Device:NetTie_2", ref("NT"), "N-GND_M", "NetTie:NetTie-2_SMD_Pad0.5mm", {"1": "N", "2": GND})
    # 3,3 V Buck
    s.add("Regulator_Switching:AP63203WU", ref("U"), "AP63200WU-7", "",
          {"1": "FB_33", "2": V12, "3": V12, "4": GND, "5": "SW_33", "6": "BST_33"})
    C(s, "10u 25V", V12, GND, C1206)
    C(s, "100n", "BST_33", "SW_33")
    s.add("Device:L", ref("L"), "6.8u 2A", "Inductor_SMD:L_Taiyo-Yuden_NR-50xx", {"1": "SW_33", "2": V33})
    C(s, "22u", V33, GND, C1206)
    C(s, "22u", V33, GND, C1206)
    # einstellbarer Regler (die 3,3-V-Ausfuehrung AP63203 ist nicht lieferbar): 0,8 V x (1 + 31,6k/10k) = 3,33 V
    R0402 = "Resistor_SMD:R_0402_1005Metric"
    s.add("Device:R", "R123", "31.6k 1% 0402", R0402, {"1": V33, "2": "FB_33"})
    s.add("Device:R", "R124", "10k 0402", R0402, {"1": "FB_33", "2": GND})
    for n in [V12, V33, GND, "N", "L_SUP"]:
        flag(s, n)
    sheets.append(s)

    # ---------------- SELV-Insel, Trennstelle, Ausgaberegister, Waechter ----------------
    s = Sheet("schnittstelle.kicad_sch", "SELV-Insel (KNX, X1), Isolator ISO7762, Register, Waechter", "A2")
    s.note("Designrichtlinie 4. Fassung: Die Basis hat KEINEN Mikrocontroller. Der RP2040 der Front steuert ueber SPI durch den ISO7762.")
    s.note("SELV-Insel links unten: KNX-Klemme, X1, Seite 1 ISO7762, BASE_ID, 1-Wire-Fuehler. 8 mm + Fraesschlitz zur Netzseite.")
    s.note("Zyklus: Front schiebt 6 Byte in die 595-Kette (je Relaispaar ein Register: Spulen, Messchip-Auswahl), LATCH steigend uebernimmt und triggert den Waechter.")
    s.note("Waechter 74LVC1G123 (ca. 220 ms): ohne LATCH-Impulse -> /OE high -> keine Spulenpulse, bistabile Relais halten (Ausfallzustand).")
    GK = "GND_K"
    s.add("aktor:KNX_Klemme", ref("X"), "KNX", "", {"1": "KNX+", "2": GK})
    s.add("Connector_Generic:Conn_02x07_Odd_Even", ref("J"), "X1 zur Front (SELV)",
          "Connector_PinHeader_2.54mm:PinHeader_2x07_P2.54mm_Vertical",
          {"1": "KNX+", "2": GK, "3": GK, "4": GK, "5": "+5V_F", "6": "+3V3_F", "7": "F_SCK", "8": "F_MOSI",
           "9": "F_MISO", "10": "F_CS_ADC", "11": "F_LATCH", "12": "F_IRQ", "13": "1WIRE", "14": "BASE_ID"})
    R(s, "0R (Kennung Schaltaktor)", "BASE_ID", GK)
    s.add("Sensor_Temperature:DS18B20", ref("U"), "DS18B20 (Geraetetemperatur)", "Package_TO_SOT_THT:TO-92_Inline_Wide",
          {"1": GK, "2": "1WIRE", "3": "+3V3_F"})
    s.add("aktor:ISO7762", ref("U"), "CA-IS3762LW (oder ISO7762FDWR)", "",
          {"1": "+3V3_F", "2": "F_SCK", "3": "F_MOSI", "4": "F_CS_ADC", "5": "F_LATCH", "6": "F_MISO", "7": "F_IRQ",
           "8": GK, "9": GND, "10": "IRQ_M", "11": "MISO_M", "12": "LATCH_M", "13": "MEN_M", "14": "MOSI_M",
           "15": "SCK_M", "16": V33})
    C(s, "100n", "+3V3_F", GK)
    C(s, "1u", "+3V3_F", GK)
    C(s, "100n", V33, GND)
    C(s, "1u", V33, GND)
    for n in ["+3V3_F", GK, "KNX+", "+5V_F"]:
        flag(s, n)
    # Waechter: Q high solange LATCH-Flanken kommen; /OE = NOT Q
    s.add("74xGxx:74LVC1G123", ref("U"), "74LVC1G123DCUR", "Package_SO:VSSOP-8_2.3x2mm_P0.5mm",
          {"1": GND, "2": "LATCH_M", "3": "WD_CLR", "5": "WD_Q", "6": "WD_C", "7": "WD_RC", "4": GND, "8": V33})
    R(s, "470k", "WD_RC", V33)
    C(s, "470n", "WD_C", "WD_RC")
    R(s, "10k", "WD_CLR", V33)
    C(s, "1u", "WD_CLR", GND)       # Einschalt-Reset: Ausgaenge bleiben aus bis zum ersten gueltigen Zyklus
    C(s, "100n", V33, GND)
    s.add("74xGxx:74LVC1G04", ref("U"), "74LVC1G04GW", "Package_TO_SOT_SMD:SOT-353_SC-70-5",
          {"2": "WD_Q", "4": "SR_OE", "3": GND, "5": V33})
    R(s, "10k", "SR_OE", V33)
    C(s, "100n", V33, GND)
    # 595-Kette: je Relaispaar (Spalte) ein 74HC595 + ULN2003A direkt daneben, damit die Spulenleitungen lokal bleiben.
    # Bitbelegung je Register: siehe Kommentar im Block unten (haengt von gerade/ungerade ab).
    NPAIR = NCH // 2
    chain = ["MOSI_M"] + ["SR_D%d" % (u + 1) for u in range(NPAIR - 1)] + [None]
    for u in range(NPAIR):
        # Treiber (oben) und Register (unten) sitzen uebereinander; die Leitungen Q -> IN laufen kreuzungsfrei unter den
        # Bausteinen, die Busseite zeigt zu den Spulenpins. Unter den Lastbahnen sind keine Vias moeglich, deshalb
        # haengt die Belegung von der Einbaulage ab (gerade Register: Spulen links, ungerade: rechts, um 180 Grad gedreht):
        #   gerade   j: Q1..Q4 (Pins 1-4) -> IN7..IN4, NCS a/b = Q5, Q6
        #   ungerade j: Q7..Q4 (Pins 7-4) -> IN1..IN4, NCS a/b = Q3, Q2
        ca, cb = "%02d" % (2 * u + 1), "%02d" % (2 * u + 2)
        qc = ["Q%d_%d" % (u, i) for i in range(4)]
        if u % 2 == 0:
            qpin, inpin, npin = ["1", "2", "3", "4"], [7, 6, 5, 4], ["5", "6"]
        else:
            qpin, inpin, npin = ["7", "6", "5", "4"], [1, 2, 3, 4], ["3", "2"]
        n595 = {"8": GND, "9": chain[u + 1], "10": V33, "11": "SCK_M", "12": "LATCH_M", "13": "SR_OE",
                "14": chain[u], "16": V33, npin[0]: "NCS_" + ca, npin[1]: "NCS_" + cb}
        for k in range(4):
            n595[qpin[k]] = qc[k]
        for pn in ("15", "1", "2", "3", "4", "5", "6", "7"):
            n595.setdefault(pn, None)
        s.add("74xx:74HC595", ref("U"), "74HC595PW", "Package_SO:TSSOP-16_4.4x5mm_P0.65mm", n595)
        C(s, "100n", V33, GND)
        for n in ["NCS_" + ca, "NCS_" + cb]:
            R(s, "4.7k", n, V33)       # Ausgangspuffer des Messchips gesperrt, solange die Register hochohmig sind
        outs = ["RST_" + ca, "SET_" + ca, "RST_" + cb, "SET_" + cb]
        nets = {"8": GND, "9": V12}
        for k in range(4):             # unbenutzte Eingaenge bleiben offen (interner Pull-down)
            nets[str(inpin[k])] = qc[k]
            nets[str(17 - inpin[k])] = outs[k]
        s.add("Transistor_Array:ULN2003A", ref("U"), "ULN2003APWR", "Package_SO:TSSOP-16_4.4x5mm_P0.65mm", nets)
        C(s, "100n", V12, GND)
    ref("U")                             # U18 entfallen (frueher Taktfreigabe der Messchips)
    C(s, "100n", V33, GND)
    R(s, "10k", "MISO_M", V33)
    R(s, "10k", "IRQ_M", GND)
    sheets.append(s)

    # ---------------- Messchips ----------------
    s = Sheet("messung.kicad_sch", "Messchips BL0942 (je Kanal einer)", "A2")
    s.note("Je Kanal ein BL0942: rechnet Urms, Irms, Wirkleistung, Energie und Frequenz selbst. Die Front liest per UART (9600 Baud, 8N1).")
    s.note("Anfrage ueber MOSI_M an alle Chips zugleich (SCK_M ruht). NCS_xx aus dem Register des Relaispaars schaltet die Antwort genau eines Chips ueber 74LVC1G125 auf MISO_M. SEL offen = UART, SCLK_BPS an 3,3 V = 9600 Baud.")
    s.note("CF1 von Kanal 1 liegt auf IRQ_M: Die Firmware stellt ihn auf Spannungs-Nulldurchgang (Zeitbezug fuer Phasenerkennung und Schalten im Nulldurchgang).")
    R0402 = "Resistor_SMD:R_0402_1005Metric"
    s.note("Spannung: 4x560k + 511R -> 52 mV eff. bei 230 V (max. 70 mV). Strom: Hall-Ausgang ueber 10u + 33k/1k -> 26 mV eff. bei 20 A (max. 30 mV).")
    for ch in range(1, NCH + 1):
        c = "%02d" % ch
        s.newrow()
        s.add("aktor:BL0942", ref("U"), "BL0942 (SSOP-10)", "",
              {"1": V33, "2": "IP_" + c, "3": GND, "4": "U_" + c, "5": GND,
               "6": "IRQ_M" if ch == 1 else None, "7": None, "8": V33, "9": "MOSI_M", "10": "BLTX_" + c})
        s.add("Device:R", "R%d" % (110 + ch), "10k 0402", R0402, {"1": "BLTX_" + c, "2": V33})
        s.add("74xGxx:74LVC1G125", "U%d" % (50 + ch), "74LVC1G125GW", "Package_TO_SOT_SMD:SOT-353_SC-70-5",
              {"1": "NCS_" + c, "2": "BLTX_" + c, "3": GND, "4": "MISO_M", "5": V33})
    sheets.append(s)

    # ---------------- Kanaele ----------------
    for blk in range(NADC):
        last = min(blk * 4 + 4, NCH)
        s = Sheet("kanal_%02d-%02d.kicad_sch" % (blk * 4 + 1, last),
                  "Kanaele %d-%d" % (blk * 4 + 1, last), "A2")
        s.note("Strompfad: Eingang -> Hall-Sensor -> Relais -> Ausgang. 20 A, Leiterbahnen 2 oz + verzinnt.")
        s.note("Spannungsteiler 4x560k (1206, je 200 V) + 511R fuer den BL0942 (Blatt Messung), Messstrom ca. 0,1 mA.")
        for j in range(4):
            ch = blk * 4 + j + 1
            if ch > NCH:
                continue
            c = "%02d" % ch
            s.newrow()
            s.add("aktor:Klemme", ref("X"), "Eingang %d" % ch, "", {"1": "LIN_" + c}, fields={"Klemme": "E%d" % ch})
            s.add("aktor:Klemme", ref("X"), "Ausgang %d" % ch, "", {"1": "LOUT_" + c}, fields={"Klemme": "%d" % ch})
            s.add("aktor:CC6920BSO", ref("U"), "CC6920BSO-30A", "",
                  {"1": "LIN_" + c, "2": "LIN_" + c, "3": "LS_" + c, "4": "LS_" + c, "8": V33, "7": "IOUT_" + c,
                   "6": None, "5": GND})
            C(s, "100n", V33, GND)
            s.add("aktor:HF163F_L16", ref("K"), "HF163F-L16/12-HT-L2", "",
                  {"4": ("LS_" if ch % 2 else "LOUT_") + c, "5": ("LOUT_" if ch % 2 else "LS_") + c, "2": V12,   # gerade Kanaele: Relais um 180 Grad gedreht
                   "1": "RST_" + c, "3": "SET_" + c})  # Pin 3 (Reihe des Kontakts bei 17,5 mm) = Setzspule laut Datenblatt
            R(s, "560k 1%", "LIN_" + c, "UA_" + c, R1206)
            R(s, "560k 1%", "UA_" + c, "UB_" + c, R1206)
            R(s, "560k 1%", "UB_" + c, "UC_" + c, R1206)
            R(s, "560k 1%", "UC_" + c, "U_" + c, R1206)
            R(s, "511R 0.1%", "U_" + c, GND)
            C(s, "10u X5R", "IOUT_" + c, "IC_" + c)
            R(s, "33k 0.1%", "IC_" + c, "IP_" + c)
            R(s, "1k 0.1%", "IP_" + c, GND)
            C(s, "33n X7R", "IP_" + c, GND)
            C(s, "33n X7R", "U_" + c, GND)      # Filter am Spannungseingang VP (511R || 33n = 9,4 kHz), wie in der BL0942-Applikation
        sheets.append(s)
    return sheets


if __name__ == "__main__":
    out = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "leistung"))
    write_project(out, "aktor_leistung", build(), "Leistungsplatine 12-fach Schaltaktor")
    print("geschrieben:", out)
