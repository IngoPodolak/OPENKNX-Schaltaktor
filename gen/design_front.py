"""Schaltplan der Frontplatine (KNX-Seite, SELV) des 16-fach-Schaltaktors."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from schem import Sheet, write_project
import design_power as dp
from design_power import R, C, flag, rp2040_core, ref, R0603, C0603, C0805, NCH

GND = "GND_K"
V33 = "+3V3_K"


def build():
    dp.cnt.clear()
    sheets = []

    s = Sheet("knx_mcu.kicad_sch", "KNX-Controller, Busankopplung, USB-C", "A2")
    s.note("KNX-Seite (SELV). NanoBCU versorgt alles aus dem Bus; USB-C nur zum Firmware-Aufspielen.")
    s.note("USB-Boot: BOOT-Taste halten, USB einstecken. Mess-Controller wird ueber K_TX/K_RX/K_BOOT mitgeflasht.")
    s.add("aktor:KNX_Klemme", ref("X"), "KNX", "", {"1": "KNX+", "2": GND})
    s.add("aktor:NanoBCU", ref("M"), "NanoBCU", "",
          {"1": "KNX+", "2": GND, "3": "K_SAV", "4": "KNX_TXD", "5": "KNX_RXD", "6": "3V3_BCU"})
    s.add("Device:D_Schottky", ref("D"), "BAT54J", "Diode_SMD:D_SOD-323F", {"1": V33, "2": "3V3_BCU"})
    C(s, "10u", "3V3_BCU", GND, C0805)
    # USB
    s.add("Connector:USB_C_Receptacle_USB2.0_16P", ref("J"), "USB-C", "Connector_USB:USB_C_Receptacle_HRO_TYPE-C-31-M-12",
          {"A1": GND, "A12": GND, "B1": GND, "B12": GND, "A4": "VBUS_USB", "A9": "VBUS_USB", "B4": "VBUS_USB",
           "B9": "VBUS_USB", "A5": "CC1", "B5": "CC2", "A6": "USB_D+", "B6": "USB_D+", "A7": "USB_D-",
           "B7": "USB_D-", "S1": GND})
    R(s, "5.1k", "CC1", GND)
    R(s, "5.1k", "CC2", GND)
    R(s, "27R", "USB_D+", "K_USB_DP")
    R(s, "27R", "USB_D-", "K_USB_DM")
    s.add("Regulator_Linear:AP2112K-3.3", ref("U"), "AP2112K-3.3TRG1", "",
          {"1": "VBUS_USB", "2": GND, "3": "VBUS_USB", "5": "3V3_USB"})
    C(s, "1u", "VBUS_USB", GND)
    C(s, "1u", "3V3_USB", GND)
    s.add("Device:D_Schottky", ref("D"), "BAT54J", "Diode_SMD:D_SOD-323F", {"1": V33, "2": "3V3_USB"})
    C(s, "10u", V33, GND, C0805)
    gpio = {0: "KNX_TXD", 1: "KNX_RXD", 2: "K_SAV", 4: "K_TX", 5: "K_RX", 6: "K_RUN", 7: "K_BOOT",
            8: "LED_SER", 9: "LED_CLK", 10: "LED_LAT", 11: "LED_OE", 12: "BTN_PL", 13: "BTN_CLK", 14: "BTN_Q",
            15: "PROG_LED", 16: "PROG_BTN", "USB_DM": "K_USB_DM", "USB_DP": "K_USB_DP"}
    rp2040_core(s, V33, GND, "K_", gpio)
    # BOOT-Taste (USB-Bootloader)
    R(s, "1k", "K_QSPI_SS", "BOOTSEL")
    s.add("Switch:SW_Push", ref("SW"), "BOOT", "Button_Switch_SMD:SW_Push_1P1T_NO_CK_KMR2", {"1": "BOOTSEL", "2": GND})
    # Prog
    s.add("Switch:SW_Push", ref("SW"), "PROG", "Button_Switch_SMD:SW_Push_1P1T_NO_CK_KMR2", {"1": "PROG_BTN", "2": GND})
    R(s, "10k", "PROG_BTN", V33)
    C(s, "100n", "PROG_BTN", GND)
    s.add("Device:LED", ref("D"), "rot PROG", "LED_SMD:LED_0603_1608Metric", {"1": "PROG_K", "2": "PROG_LED"})
    R(s, "1k", "PROG_K", GND)
    # Trennstelle: Seite 1 = KNX/SELV, Seite 2 = Netzseite (rechts auf der Frontplatine, 8 mm + Schlitz)
    s.add("Isolator:ADuM1401xRW", ref("U"), "ISO7741DWR", "Package_SO:SOIC-16W_7.5x10.3mm_P1.27mm",
          {"1": V33, "2": GND, "3": "K_TX", "4": "K_RUN", "5": "K_BOOT", "6": "K_RX", "7": V33,
           "8": GND, "9": "GND_M", "10": "+3V3_M", "11": "M_TX", "12": "M_BOOT", "13": "M_RUN_ISO", "14": "M_RX",
           "15": "GND_M", "16": "+3V3_M"})
    C(s, "100n", V33, GND)
    C(s, "1u", V33, GND)
    C(s, "100n", "+3V3_M", "GND_M")
    C(s, "1u", "+3V3_M", "GND_M")
    # Verbindung zur Leistungsplatine (NETZPOTENZIAL!)
    s.add("Connector_Generic:Conn_02x04_Odd_Even", ref("J"), "zur Leistungsplatine (Netzseite!)",
          "Connector_PinSocket_2.54mm:PinSocket_1x08_P2.54mm_Vertical",
          {"1": "+3V3_M", "2": "GND_M", "3": "M_RX", "4": "M_TX", "5": "M_RUN_ISO", "6": "M_BOOT", "7": "GND_M", "8": "+3V3_M"})
    flag(s, "+3V3_M")
    flag(s, "GND_M")
    R(s, "10k", "K_RUN", V33)
    R(s, "10k", "K_BOOT", V33)
    s.add("Connector_Generic:Conn_01x04", ref("J"), "SWD KNX", "Connector_PinHeader_1.27mm:PinHeader_1x04_P1.27mm_Vertical",
          {"1": V33, "2": "K_SWCLK", "3": "K_SWDIO", "4": GND})
    for n in [V33, GND, "VBUS_USB", "3V3_BCU", "K_DVDD", "KNX+"]:
        flag(s, n)
    sheets.append(s)

    # ---------------- LEDs und Taster ----------------
    s = Sheet("bedienung.kicad_sch", "Status-LEDs und Taster", "A1")
    s.note("Je Kanal zwei LEDs (gruen + rot, 0603) und Taster. LEDs ueber 74HC595, Taster ueber 2x 74HC165.")
    s.note("Helligkeit per PWM an LED_OE. Vorwiderstand 1k -> ca. 1,3 mA (rot) aus 3,3 V.")
    outs = []
    NL = (2 * NCH + 2 + 7) // 8
    for u in range(NL):
        ser = "LED_SER" if u == 0 else "LED_D%d" % u
        nxt = "LED_D%d" % (u + 1) if u < NL - 1 else None
        q = [("LQ%d_%d" % (u, i)) if (8 * u + i) < 2 * NCH + 2 else None for i in range(8)]
        outs += q
        s.add("74xx:74HC595", ref("U"), "74HC595PW", "Package_SO:TSSOP-16_4.4x5mm_P0.65mm",
              {"15": q[0], "1": q[1], "2": q[2], "3": q[3], "4": q[4], "5": q[5], "6": q[6], "7": q[7],
               "8": GND, "9": nxt, "10": V33, "11": "LED_CLK", "12": "LED_LAT", "13": "LED_OE", "14": ser, "16": V33})
        C(s, "100n", V33, GND)
    R(s, "10k", "LED_OE", V33)
    used = set()
    for ch in range(1, NCH + 1):
        s.newrow() if ch % 4 == 1 else None
        g, r = outs[2 * (ch - 1)], outs[2 * (ch - 1) + 1]
        used |= {g, r}
        s.add("Device:LED", ref("D"), "gruen K%d" % ch, "LED_SMD:LED_0603_1608Metric", {"1": GND, "2": "LGA_%02d" % ch})
        s.add("Device:LED", ref("D"), "rot K%d" % ch, "LED_SMD:LED_0603_1608Metric", {"1": GND, "2": "LRA_%02d" % ch})
        R(s, "1k", g, "LGA_%02d" % ch)
        R(s, "1k", r, "LRA_%02d" % ch)
    s.newrow()
    s.add("Device:LED", ref("D"), "gruen NETZ", "LED_SMD:LED_0603_1608Metric", {"1": "NETZ_K", "2": outs[2 * NCH]})
    R(s, "1k", "NETZ_K", GND)
    s.add("Device:LED", ref("D"), "gelb HAND", "LED_SMD:LED_0603_1608Metric", {"1": "HAND_K", "2": outs[2 * NCH + 1]})
    R(s, "1k", "HAND_K", GND)
    # unbenutzte Ausgaenge LQ4_2..LQ4_7 bleiben offen -> Netze ohne Gegenstelle vermeiden
    s.newrow()
    btn = [("BTN_%02d" % i) if i <= NCH else V33 for i in range(1, 17)]
    for k in range(2):
        d = btn[8 * k: 8 * k + 8]
        q7 = "BTN_Q" if k == 0 else "BTN_C1"
        ds = "BTN_C1" if k == 0 else GND
        s.add("74xx:74HC165", ref("U"), "74HC165PW", "Package_SO:TSSOP-16_4.4x5mm_P0.65mm",
              {"1": "BTN_PL", "2": "BTN_CLK", "11": d[0], "12": d[1], "13": d[2], "14": d[3], "3": d[4],
               "4": d[5], "5": d[6], "6": d[7], "8": GND, "9": q7, "10": ds, "15": GND, "16": V33})
        C(s, "100n", V33, GND)
    for i, b in enumerate(btn[:NCH]):
        if i % 8 == 0:
            s.newrow()
        s.add("Switch:SW_Push", ref("SW"), "Taster K%d" % (i + 1), "Button_Switch_SMD:SW_Push_1P1T_NO_CK_KMR2",
              {"1": b, "2": GND})
        R(s, "10k", b, V33)
    sheets.append(s)
    return sheets, outs


if __name__ == "__main__":
    out = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "front"))
    sh, outs = build()
    write_project(out, "aktor_front", sh, "Frontplatine 12-fach Schaltaktor")
    print("geschrieben:", out)
