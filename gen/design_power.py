"""Schaltplan der Leistungsplatine (Netzseite, Bezug N) des 16-fach-Schaltaktors."""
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
    s.add("Memory_Flash:W25Q128JVS", ref("U"), "W25Q16JVSSIQ", "Package_SO:SOIC-8_5.23x5.23mm_P1.27mm",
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
    s.add("Device:Fuse", ref("F"), "T 1A 250V (Littelfuse 0443001)", "aktor:Fuse_2410_Littelfuse_443", {"1": "L_SUP", "2": "L_F"})
    s.add("Device:Varistor", ref("RV"), "S07K275", "Varistor:RV_Disc_D7mm_W3.4mm_P5mm", {"1": "L_NTC", "2": "N"})
    s.add("Device:Thermistor_NTC", ref("TH"), "NTC 10R (Einschaltstrom)", "Varistor:RV_Disc_D7mm_W3.4mm_P5mm", {"1": "L_F", "2": "L_NTC"})
    s.add("Converter_ACDC:HLK-5M12", ref("PS"), "HLK-5M12", "", {"1": "L_NTC", "2": "N", "3": GND, "4": V12})
    s.add("Device:C_Polarized", ref("C"), "220u 25V", "Capacitor_SMD:CP_Elec_8x10", {"1": V12, "2": GND})
    s.add("Device:NetTie_2", ref("NT"), "N-GND_M", "NetTie:NetTie-2_SMD_Pad0.5mm", {"1": "N", "2": GND})
    # 3,3 V Buck
    s.add("Regulator_Switching:AP63203WU", ref("U"), "AP63203WU-7", "",
          {"1": V33, "2": V12, "3": V12, "4": GND, "5": "SW_33", "6": "BST_33"})
    C(s, "10u 25V", V12, GND, C1206)
    C(s, "100n", "BST_33", "SW_33")
    s.add("Device:L", ref("L"), "6.8u 2A", "Inductor_SMD:L_Taiyo-Yuden_NR-50xx", {"1": "SW_33", "2": V33})
    C(s, "22u", V33, GND, C1206)
    C(s, "22u", V33, GND, C1206)
    s.add("Device:FerriteBead_Small", ref("FB"), "600R@100MHz", "Inductor_SMD:L_0603_1608Metric", {"1": V33, "2": V33A})
    C(s, "10u", V33A, GND, C0805)
    # Temperatur
    s.add("Device:Thermistor_NTC", ref("TH"), "NTC 10k B3950", R0603, {"1": V33, "2": "NTC_M"})
    R(s, "10k 1%", "NTC_M", GND)
    C(s, "100n", "NTC_M", GND)
    for n in [V12, V33, V33A, GND, "N", "L_SUP"]:
        flag(s, n)
    sheets.append(s)

    # ---------------- Mess-Controller, Isolation, Relaistreiber ----------------
    s = Sheet("controller.kicad_sch", "Mess-Controller, Trennstelle, Relaistreiber", "A2")
    s.note("RP2040 Netzseite: ADC-Abtastung, Leistungsberechnung, Relaispulse, Nullpunktschaltung.")
    s.note("Trennstelle (ISO7741) sitzt auf der Frontplatine. J zur Frontplatine fuehrt Netzpotenzial (N)!")
    gpio = {0: "M_TX", 1: "M_RX", 2: "SR_SER", 3: "SR_CLK", 4: "SR_LAT", 5: "SR_OE", 6: "M_BOOT",
            10: "ADC_SCLK", 11: "ADC_DIN", 12: "ADC_DOUT", 13: "CS_A", 14: "CS_B", 15: "CS_C", 16: "CS_D",
            17: "DRDY_A", 18: "DRDY_B", 19: "DRDY_C", 20: "DRDY_D", 21: "ADC_CLK", 22: "ADC_SYNC", 26: "NTC_M"}
    for i, L in enumerate("ABCD"):
        if i >= NADC:
            gpio[13 + i] = None
            gpio[17 + i] = None
    rp2040_core(s, V33, GND, "M_", gpio)
    # RUN kommt von der KNX-Seite
    R(s, "0R", "M_RUN_ISO", "M_RUN")
    s.add("Connector_Generic:Conn_01x04", ref("J"), "SWD (nur ohne Netz!)", "Connector_PinHeader_1.27mm:PinHeader_1x04_P1.27mm_Vertical_SMD_Pin1Left",
          {"1": V33, "2": "M_SWCLK", "3": "M_SWDIO", "4": GND})
    s.add("Connector_Generic:Conn_02x04_Odd_Even", ref("J"), "zur Frontplatine (Netzseite!)",
          "Connector_PinHeader_2.54mm:PinHeader_1x08_P2.54mm_Vertical",
          {"1": V33, "2": GND, "3": "M_RX", "4": "M_TX", "5": "M_RUN_ISO", "6": "M_BOOT", "7": GND, "8": V33})
    flag(s, "M_DVDD")
    # Schieberegister + ULN2803 fuer 32 Spulen
    R(s, "10k", "SR_OE", V33)
    NDRV = (2 * NCH + 7) // 8
    for u in range(NDRV):
        ser = "SR_SER" if u == 0 else "SR_D%d" % u
        nxt = "SR_D%d" % (u + 1) if u < NDRV - 1 else None
        q = ["Q%d_%d" % (u, i) for i in range(8)]
        s.add("74xx:74HC595", ref("U"), "74HC595PW", "Package_SO:TSSOP-16_4.4x5mm_P0.65mm",
              {"15": q[0], "1": q[1], "2": q[2], "3": q[3], "4": q[4], "5": q[5], "6": q[6], "7": q[7],
               "8": GND, "9": nxt, "10": V33, "11": "SR_CLK", "12": "SR_LAT", "13": "SR_OE", "14": ser, "16": V33})
        C(s, "100n", V33, GND)
        outs = []
        for j in range(4):
            ch = u * 4 + j + 1
            outs += (["SET_%02d" % ch, "RST_%02d" % ch] if ch <= NCH else [None, None])
        s.add("Transistor_Array:ULN2803A", ref("U"), "ULN2803ADWR", "Package_SO:SOIC-18W_7.5x11.6mm_P1.27mm",
              {"1": q[0], "2": q[1], "3": q[2], "4": q[3], "5": q[4], "6": q[5], "7": q[6], "8": q[7], "9": GND,
               "10": V12, "18": outs[0], "17": outs[1], "16": outs[2], "15": outs[3], "14": outs[4],
               "13": outs[5], "12": outs[6], "11": outs[7]})
    sheets.append(s)

    # ---------------- ADCs ----------------
    s = Sheet("adc.kicad_sch", "Messwandler ADS131M08 (%dx)" % NADC, "A2")
    s.note("Je ADC 4 Kanaele: AIN(2j)=Spannung, AIN(2j+1)=Strom. Gemeinsamer SPI-Bus, Takt 8,192 MHz vom RP2040 (GPOUT0).")
    s.note("REFIN: interne Referenz genutzt, Beschaltung vor Fertigung gegen Datenblatt pruefen.")
    ainp = ["29", "32", "1", "4", "5", "8", "9", "12"]
    ainn = ["30", "31", "2", "3", "6", "7", "10", "11"]
    for a, L in enumerate("ABCD"[:NADC]):
        nets = {"15": V33A, "26": V33, "24": "CAP_" + L, "14": "REFIN_" + L, "17": "CS_" + L, "19": "ADC_SCLK",
                "21": "ADC_DIN", "20": "ADC_DOUT", "18": "DRDY_" + L, "16": "ADC_SYNC", "23": "ADC_CLK",
                "27": GND, "13": GND, "28": GND, "25": GND}
        for j in range(4):
            ch = a * 4 + j + 1
            used = ch <= NCH
            nets[ainp[2 * j]] = ("U_%02d" % ch) if used else GND
            nets[ainn[2 * j]] = GND
            nets[ainp[2 * j + 1]] = ("IP_%02d" % ch) if used else GND
            nets[ainn[2 * j + 1]] = ("IN_%02d" % ch) if used else GND
        s.add("aktor:ADS131M08_TQFP", ref("U"), "ADS131M08IPBSR", "", nets)
        C(s, "220n", "CAP_" + L, GND)
        C(s, "1u", "REFIN_" + L, GND)
        C(s, "1u", V33A, GND)
        C(s, "100n", V33A, GND)
        C(s, "1u", V33, GND)
        C(s, "100n", V33, GND)
    sheets.append(s)

    # ---------------- Kanaele ----------------
    for blk in range(NADC):
        last = min(blk * 4 + 4, NCH)
        s = Sheet("kanal_%02d-%02d.kicad_sch" % (blk * 4 + 1, last),
                  "Kanaele %d-%d" % (blk * 4 + 1, last), "A2")
        s.note("Strompfad: Eingang -> Hall-Sensor -> Relais -> Ausgang. 20 A, Leiterbahnen 2 oz + verzinnt.")
        s.note("Spannungsteiler 4x560k (1206, je 200 V) + 6,19k: 358 Vpk -> 0,99 Vpk (ADC +-1,2 V), Messstrom ca. 0,1 mA.")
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
                   "6": "IZ_" + c, "5": GND})
            C(s, "100n", V33, GND)
            s.add("aktor:HFE20_2C", ref("K"), "HFE20-1/12-HT-L2 (W+AgSnO2)", "",
                  {("3" if ch % 2 else "4"): "LS_" + c, ("4" if ch % 2 else "3"): "LOUT_" + c, "5": V12,
                   "1": "SET_" + c, "2": "RST_" + c})  # Kontakte je nach Einbaulage vertauscht (Layout)
            R(s, "560k 1%", "LIN_" + c, "UA_" + c, R1206)
            R(s, "560k 1%", "UA_" + c, "UB_" + c, R1206)
            R(s, "560k 1%", "UB_" + c, "UC_" + c, R1206)
            R(s, "560k 1%", "UC_" + c, "U_" + c, R1206)
            R(s, "6.19k 0.1%", "U_" + c, GND)
            C(s, "10n C0G", "U_" + c, GND)
            R(s, "3.3k 0.1%", "IOUT_" + c, "IP_" + c)
            R(s, "10k 0.1%", "IP_" + c, GND)
            C(s, "10n C0G", "IP_" + c, GND)
            R(s, "3.3k 0.1%", "IZ_" + c, "IN_" + c)
            R(s, "10k 0.1%", "IN_" + c, GND)
            C(s, "10n C0G", "IN_" + c, GND)
        sheets.append(s)
    return sheets


if __name__ == "__main__":
    out = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "leistung"))
    write_project(out, "aktor_leistung", build(), "Leistungsplatine 12-fach Schaltaktor")
    print("geschrieben:", out)
