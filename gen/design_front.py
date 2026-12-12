"""Schaltplan der Controllerfront (gemeinsamer Baustein der OpenKNX-Familie, siehe common/controllerfront).
Designrichtlinie 4. Fassung: einziger Controller des Geraets, nur busversorgt, X1 2x7 zur Basis."""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from schem import Sheet, write_project
import design_power as dp
from design_power import R, C, flag, rp2040_core, ref, R0603, C0603, C0805, NCH

GND = "GND_K"
V33 = "+3V3_F"
V5 = "+5V_F"
NLED = NCH + 2          # NETZ, HAND, Kanal 1..n
BTN_SMD = "Button_Switch_SMD:SW_Push_1P1T_NO_CK_KMR2"


def build():
    dp.cnt.clear()
    sheets = []

    # ---------------- Controller-Kern ----------------
    s = Sheet("kern.kicad_sch", "Controller-Kern: NanoBCU, RP2040, USB-C, X1", "A2")
    s.note("Controllerfront nach common/controllerfront (Version 0.2). Versorgung nur aus dem KNX-Bus (NanoBCU VCC2 = 5 V).")
    s.note("USB-C nur zum Flashen/Testen ohne Bus; VCC2 und VBUS ueber Schottky-Dioden entkoppelt.")
    s.add("aktor:NanoBCU", ref("M"), "NanoBCU V2 (VCC2 = 5 V)", "",
          {"1": "KNX+", "2": GND, "3": "KNX_SAVE", "4": "KNX_TX", "5": "KNX_RX", "7": "VCC2_BCU"})
    s.add("Device:D_Schottky", ref("D"), "B5819WS", "Diode_SMD:D_SOD-323F", {"1": V5, "2": "VCC2_BCU"})
    C(s, "10u", "VCC2_BCU", GND, C0805)
    # USB-C
    s.add("Connector:USB_C_Receptacle_USB2.0_16P", ref("J"), "USB-C (stehend, unter Magnetkappe)",
          "Connector_USB:USB_C_Receptacle_HRO_TYPE-C-31-M-12",
          {"A1": GND, "A12": GND, "B1": GND, "B12": GND, "A4": "VBUS_USB", "A9": "VBUS_USB", "B4": "VBUS_USB",
           "B9": "VBUS_USB", "A5": "CC1", "B5": "CC2", "A6": "USB_D+", "B6": "USB_D+", "A7": "USB_D-",
           "B7": "USB_D-", "S1": GND})
    R(s, "5.1k", "CC1", GND)
    R(s, "5.1k", "CC2", GND)
    R(s, "27R", "USB_D+", "USB_DP")
    R(s, "27R", "USB_D-", "USB_DM")
    s.add("Device:D_Schottky", ref("D"), "B5819WS", "Diode_SMD:D_SOD-323F", {"1": V5, "2": "VBUS_USB"})
    C(s, "10u", V5, GND, C0805)
    # 3,3 V
    s.add("Regulator_Linear:AP2112K-3.3", ref("U"), "AP2112K-3.3TRG1 (oder ME6211C33)", "",
          {"1": V5, "2": GND, "3": V5, "5": V33})
    C(s, "1u", V5, GND)
    C(s, "10u", V33, GND, C0805)
    # RP2040, GPIO nach common/controllerfront/gpio_front.csv
    gpio = {0: "KNX_TX", 1: "KNX_RX", 2: "KNX_SAVE", 3: "1WIRE", 4: "SPI_MISO", 5: "CS_ADC", 6: "SPI_SCK",
            7: "SPI_MOSI", 8: "LED_DATA_3V3", 9: "PROG_LED", 10: "PROG_BTN", 11: "IN_CLK", 12: "IN_LOAD",
            13: "IN_DATA", 14: "IRQ", 15: "LATCH", 16: "I2C_SDA", 17: "I2C_SCL", 26: "ADC_KNX", 27: "ADC_5V",
            28: "BASE_ID", "USB_DM": "USB_DM", "USB_DP": "USB_DP"}
    rp2040_core(s, V33, GND, "K_", gpio)
    # BOOT / RESET
    R(s, "1k", "K_QSPI_SS", "BOOTSEL")
    s.add("Switch:SW_Push", ref("SW"), "BOOT", BTN_SMD, {"1": "BOOTSEL", "2": GND})
    s.add("Switch:SW_Push", ref("SW"), "RESET", BTN_SMD, {"1": "K_RUN", "2": GND})
    # Messungen
    R(s, "220k", "KNX+", "ADC_KNX")
    R(s, "22k", "ADC_KNX", GND)
    C(s, "100n", "ADC_KNX", GND)
    R(s, "10k", V5, "ADC_5V")
    R(s, "10k", "ADC_5V", GND)
    R(s, "10k", "BASE_ID", V33)
    # 1-Wire direkt am GPIO (DS2484 optional, nicht bestueckt)
    R(s, "4.7k", "1WIRE", V33)
    # I2C nur auf Testpunkten (Reserve fuer DS2484)
    R(s, "4.7k", "I2C_SDA", V33)
    R(s, "4.7k", "I2C_SCL", V33)
    # X1 zur Basis (Buchsenleiste, Unterseite)
    s.add("Connector_Generic:Conn_02x07_Odd_Even", ref("J"), "X1 zur Basis",
          "Connector_PinSocket_2.54mm:PinSocket_2x07_P2.54mm_Vertical",
          {"1": "KNX+", "2": GND, "3": GND, "4": GND, "5": V5, "6": V33, "7": "SPI_SCK", "8": "SPI_MOSI",
           "9": "SPI_MISO", "10": "CS_ADC", "11": "LATCH", "12": "IRQ", "13": "1WIRE", "14": "BASE_ID"})
    s.add("Connector_Generic:Conn_01x04", ref("J"), "SWD", "Connector_PinHeader_1.27mm:PinHeader_1x04_P1.27mm_Vertical_SMD_Pin1Left",
          {"1": V33, "2": "K_SWCLK", "3": "K_SWDIO", "4": GND})
    R(s, "10k", "IRQ", V33)
    R(s, "10k", "SPI_MISO", V33)
    for n in [V33, V5, GND, "KNX+", "VBUS_USB", "K_DVDD", "VCC2_BCU"]:
        flag(s, n)
    sheets.append(s)

    # ---------------- Bedienung und Anzeige ----------------
    s = Sheet("bedienung.kicad_sch", "RGB-Lichtpunkte, Taster, PROG", "A1")
    s.note("RGB-Kette (WS2812B-2020, 5 V): Index 0 NETZ, 1 HAND, 2..n+1 Kanal 1..n. Pegelwandler 74AHCT1G125.")
    s.note("Eingaenge 74HC165: Bit 0 = HAND, Bit 1..n = Kanaltaster 1..n, Rest unbenutzt (high).")
    s.add("74xGxx:74AHCT1G125", ref("U"), "74AHCT1G125GW", "Package_TO_SOT_SMD:SOT-353_SC-70-5",
          {"1": GND, "2": "LED_DATA_3V3", "4": "LED_D0", "3": GND, "5": V5})
    C(s, "100n", V5, GND)
    names = ["NETZ", "HAND"] + ["K%d" % i for i in range(1, NCH + 1)]
    for i, nm in enumerate(names):
        if i % 4 == 0:
            s.newrow()
        s.add("LED:WS2812B-2020", ref("D"), "RGB %s" % nm, "",
              {"3": "LED_D%d" % i, "1": ("LED_D%d" % (i + 1)) if i < NLED - 1 else None, "4": V5, "2": GND})
        C(s, "100n", V5, GND)
    s.newrow()
    s.add("Device:LED", ref("D"), "rot PROG", "LED_SMD:LED_0603_1608Metric", {"1": "PROG_K", "2": "PROG_LED"})
    R(s, "1k", "PROG_K", GND)
    s.add("Switch:SW_Push", ref("SW"), "PROG", BTN_SMD, {"1": "PROG_BTN", "2": GND})
    R(s, "10k", "PROG_BTN", V33)
    C(s, "100n", "PROG_BTN", GND)
    btn = ["BTN_HAND"] + ["BTN_%02d" % i for i in range(1, NCH + 1)]
    btn += [V33] * (16 - len(btn))
    for k in range(2):
        d = btn[8 * k: 8 * k + 8]
        q7 = "IN_DATA" if k == 0 else "IN_C1"
        ds = "IN_C1" if k == 0 else GND
        s.add("74xx:74HC165", ref("U"), "74HC165PW", "Package_SO:TSSOP-16_4.4x5mm_P0.65mm",
              {"1": "IN_LOAD", "2": "IN_CLK", "11": d[0], "12": d[1], "13": d[2], "14": d[3], "3": d[4],
               "4": d[5], "5": d[6], "6": d[7], "8": GND, "9": q7, "10": ds, "15": GND, "16": V33})
        C(s, "100n", V33, GND)
    for i, b in enumerate(btn[:NCH + 1]):
        if i % 7 == 0:
            s.newrow()
        lbl = "Taster HAND" if i == 0 else "Taster K%d" % i
        s.add("Switch:SW_Push", ref("SW"), lbl, BTN_SMD, {"1": b, "2": GND})
        R(s, "10k", b, V33)
    sheets.append(s)
    return sheets, None


if __name__ == "__main__":
    out = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "front"))
    sh, _ = build()
    write_project(out, "aktor_front", sh, "Controllerfront 12-fach Schaltaktor")
    print("geschrieben:", out)
