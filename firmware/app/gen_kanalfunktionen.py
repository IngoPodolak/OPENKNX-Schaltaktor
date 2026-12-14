#!/usr/bin/env python3
"""Kanalfunktionen des Schaltaktors 12-fach (Modul SAX) - erzeugt drei Dateien:

  Kanalfunktionen.share.xml     Parameter, Objekte und Typen des Moduls SAX (ohne eigene ETS-Seiten)
  Kanalfunktionen.zuordnung.xml Seite "Kanalzuordnung" (Tabelle: Funktion, Phase, Drehstrom-Überwachung)
  Kanalfunktionen.kanal.xml     Kanalseite je Kanal als Vorlage (%CC%, %Z%): Schaltkanal / Thermostat / Behang

Die beiden letzten setzt swa_einbinden.py in das Modul OFM-SwitchActuator ein: Die ETS zeigt damit
einen einzigen Bereich "Schaltaktor" - Allgemein, Kanalzuordnung, dann je Kanal die passende Seite.

Behang (Rollladen/Jalousie) belegt den gewählten und den nächsten Kanal (auf/ab), Drehstrom den gewählten
und die zwei nächsten (L1 = Leitkanal, L2, L3). Welche Kanäle zu einer Gruppe gehören, steht in der
versteckten "wirksamen Funktion" je Kanal (Assign, Zeile für Zeile aus der Zeile davor); die Firmware
rechnet dasselbe aus der Auswahl (FunctionSel) nach.
Alle 12 Kanäle haben denselben Speicheraufbau (BLOCK Byte), die Firmware rechnet SAX_Ch1<Name> + Kanal * BLOCK.
Aufruf:  python3 gen_kanalfunktionen.py   (im Ordner app/)
"""
from pathlib import Path

CH = 12
BLOCK = 64            # Byte je Kanal
GLOBAL_OFF = CH * BLOCK
KO_CH_BASE = 10       # erste KO-Nummer der Kanäle (relativ zu KoSingleOffset)
KO_CH_SIZE = 44       # KOs je Kanal

# Funktionswerte (gleich in Firmware: SaxFunction)
F_SWITCH, F_THERMO, F_THREE, F_SHUTTER, F_BLIND, F_DOWN, F_L2, F_UNUSED, F_L3, F_MEASURE = 0, 1, 2, 3, 4, 5, 6, 7, 8, 9
SEL_MEASURE = 6   # Auswahlwert "nur messen" (3 Bit), wirksame Funktion F_MEASURE (9)

# --- Parameter je Kanal: (nr, name, type, offset, bit, default, text) ------------------------------------
P = [
    (1, "FunctionSel", "SAXFuncSel", 0, 0, 7, "Funktion"),
    (3, "Phase", "SAXPhase", 0, 6, 0, "Phase"),
    (4, "Function", "SAXFunc", 1, 0, 7, "Wirksame Funktion"),
    (5, "PhaseMonitor", "OnOffYesNo", 1, 4, 0, "Phasenausfall melden"),
    # Behang
    (10, "RuntimeMode", "SAXRuntime", 2, 0, 0, "Fahrzeit"),
    (11, "AlarmWind", "OnOffYesNo", 2, 1, 0, "Reagiert auf Windalarm"),
    (12, "AlarmRain", "OnOffYesNo", 2, 2, 0, "Reagiert auf Regenalarm"),
    (13, "AlarmFrost", "OnOffYesNo", 2, 3, 0, "Reagiert auf Frostalarm"),
    (14, "AlarmAction", "SAXMove", 2, 4, 1, "Bei Wetteralarm"),
    (15, "LockAction", "SAXMove", 2, 6, 3, "Bei Sperre"),
    (16, "BusReturnAction", "SAXMove", 3, 0, 0, "Nach Busspannungswiederkehr"),
    (17, "TimeUp", "SAXTimeS", 4, 0, 30, "Fahrzeit Auf"),
    (18, "TimeDown", "SAXTimeS", 8, 0, 30, "Fahrzeit Ab"),
    (19, "SlatTime", "SAXSlatS", 12, 0, 1.5, "Wendezeit Lamelle (0 → 100 %)"),
    (20, "SlatStep", "SAXStep", 16, 0, 20, "Lamellenschritt (Stopp/Lamelle)"),
    (21, "PauseReverse", "SAXPause", 17, 0, 5, "Umschaltpause bei Richtungswechsel"),
    (22, "EndExtra", "SAXPercent", 18, 0, 10, "Nachlauf in die Endlage"),
    (23, "CurrentThreshold", "SAXmA", 19, 0, 5, "Endlage erkannt unter"),
    # Thermostat
    (30, "TMode", "SAXHeatCool", 3, 2, 0, "Betriebsart"),
    (31, "TModeByKo", "OnOffYesNo", 3, 3, 0, "Heizen/Kühlen über Objekt umschalten"),
    (32, "TEmergency", "SAXEmergency", 3, 4, 2, "Notbetrieb bei fehlender Ist-Temperatur"),
    (33, "TContact", "SAXContact", 3, 6, 0, "Stellantrieb"),
    (34, "TSetpoint", "SAXTempC", 20, 0, 21, "Sollwert nach Neustart"),
    (35, "THysteresis", "SAXHystK", 24, 0, 0.5, "Hysterese (gesamt)"),
    (36, "TMonitor", "SAXMinutes", 28, 0, 30, "Ist-Temperatur überwachen (0 = nein)"),
    (37, "TEmergencyPwm", "SAXPercent", 29, 0, 30, "Notbetrieb Einschaltdauer"),
    (38, "TPwmCycle", "SAXMinutesPwm", 30, 0, 15, "Notbetrieb Zykluszeit"),
    (39, "TFrost", "SAXFrost", 31, 0, 7, "Frostschutz (Heizen) unter"),
    # Zusatzfunktionen Schaltkanal (wie MDT/Gira)
    (40, "ForceEnd", "SAXForceEnd", 32, 0, 0, "Nach Ende der Zwangsführung"),
    (41, "LinkMode", "SAXLink", 32, 2, 0, "Verknüpfung"),
    (42, "LinkInit", "SAXLinkInit", 32, 5, 1, "Verknüpfungsobjekt nach Neustart"),
    (43, "CountersOn", "OnOffYesNo", 32, 6, 0, "Betriebsstunden und Schaltspiele zählen"),
    (44, "LoadOn", "OnOffYesNo", 32, 7, 0, "Laststatus melden"),
    (45, "ForceActive", "OnOffYesNo", 33, 0, 0, "Zwangsführung"),
    (46, "UnderAlarm", "OnOffYesNo", 33, 1, 0, "Unterstrom melden (Last ausgefallen)"),
    (47, "OverAlarm", "OnOffYesNo", 33, 2, 0, "Überstrom melden"),
    (48, "OverOff", "OnOffYesNo", 33, 3, 0, "Bei Überstrom Kanal ausschalten"),
    (49, "HoursLimit", "SAXHours", 34, 0, 0, "Wartung fällig nach Betriebsstunden (0 = nein)"),
    (50, "CyclesLimit", "SAXCycles", 36, 0, 0, "Wartung fällig nach Schaltspielen (0 = nein)"),
    (51, "LoadThreshold", "SAXmA", 40, 0, 5, "Last erkannt ab"),
    (52, "UnderThreshold", "SAXmA16", 41, 0, 50, "Unterstrom, wenn eingeschaltet und unter"),
    (53, "OverThreshold", "SAXmA16", 43, 0, 10000, "Überstrom über"),
    (54, "AlarmDelay", "SAXDelayS", 45, 0, 5, "Verzögerung der Strommeldungen"),
    (55, "AutoOn", "OnOffYesNo", 33, 4, 0, "Nach dem Ausschalten automatisch wieder einschalten"),
    (56, "RestartKo", "OnOffYesNo", 33, 5, 0, "Objekt Neustart (aus, warten, ein)"),
    (57, "RestartTime", "SAXRestartS", 46, 0, 10, "Auszeit"),
    (58, "MeasureOnly", "OnOffYesNo", 33, 6, 0, "Nur messen (Relais dauerhaft ein)"),
    # Fensterkontakt Behang (wie OFM-ShutterControllerModule: offen / gekippt)
    (60, "WinOn", "OnOffYesNo", 55, 5, 0, "Fensterkontakt"),
    (61, "WinTiltOn", "OnOffYesNo", 55, 6, 0, "Eigener Kontakt für gekippt"),
    (62, "WinOpenInvert", "SAXContactKo", 55, 0, 0, "Objekt Fenster offen"),
    (63, "WinTiltInvert", "SAXContactKo", 55, 1, 0, "Objekt Fenster gekippt"),
    (64, "WinOpenPosCtl", "SAXWinPos", 48, 0, 1, "Fenster offen: Position anfahren"),
    (65, "WinOpenSlatCtl", "SAXWinPos", 48, 2, 0, "Fenster offen: Lamelle"),
    (66, "WinTiltPosCtl", "SAXWinPos", 48, 4, 0, "Fenster gekippt: Position anfahren"),
    (67, "WinTiltSlatCtl", "SAXWinPos", 48, 6, 1, "Fenster gekippt: Lamelle"),
    (68, "WinOpenPos", "SAXPercent", 49, 0, 0, "Fenster offen: Position Höhe"),
    (69, "WinOpenSlat", "SAXPercent", 50, 0, 0, "Fenster offen: Position Lamelle"),
    (70, "WinTiltPos", "SAXPercent", 51, 0, 50, "Fenster gekippt: Position Höhe"),
    (71, "WinTiltSlat", "SAXPercent", 52, 0, 50, "Fenster gekippt: Position Lamelle"),
    (72, "WinLockOutOn", "OnOffYesNo", 55, 4, 1, "Aussperrschutz (Fenster offen)"),
    (73, "WinLockOut", "SAXPercent", 53, 0, 0, "Aussperrschutz: nicht tiefer als"),
    (74, "WinWait", "SAXWinWait", 54, 0, 2, "Kontaktänderung auswerten nach"),
    (75, "WinAfter", "SAXWinAfter", 55, 2, 1, "Nach dem Schließen"),
    # Drehstrom-Messwerte (Leitkanal)
    (90, "DsSend", "OnOffYesNo", 58, 0, 1, "Messwerte je Phase und gesamt senden"),
    (91, "DsChangePct", "SAXPercent", 59, 0, 5, "Bei Änderung um"),
    (92, "DsCyclic", "SAXCyclicS", 60, 0, 300, "Zyklisch senden (0 = nicht)"),
    # Fensterkontakt Thermostat (wie MDT)
    (80, "TWinOn", "OnOffYesNo", 56, 0, 0, "Fensterkontakt"),
    (81, "TWinInvert", "SAXContactKo", 56, 1, 0, "Objekt Fensterkontakt"),
    (82, "TWinAction", "SAXTWin", 56, 2, 1, "Bei offenem Fenster"),
    (83, "TWinDelay", "SAXWinWait", 57, 0, 30, "Verzögerung"),
]
RO_PARAMS = (40, 41, 42, 45, 48, 55, 56, 57)   # bei "nur messen" ausgegraut (zweite ParameterRef, nur lesen)
SUFFIX = {"SAXCyclicS": "s", "SAXWinWait": "s", "SAXRestartS": "s", "SAXHours": "h", "SAXmA16": "mA", "SAXDelayS": "s", "SAXTimeS": "s", "SAXSlatS": "s", "SAXStep": "x 10 ms", "SAXPause": "x 100 ms", "SAXPercent": "%",
          "SAXmA": "x 10 mA", "SAXTempC": "°C", "SAXHystK": "K", "SAXMinutes": "min", "SAXMinutesPwm": "min", "SAXFrost": "°C"}

# --- KOs je Kanal: (index, name, text, size, dpt, flags R W T U) -------------------------------------------
K_BLIND = [
    (0, "UpDown", "Auf/Ab", "1 Bit", "DPST-1-8", "-W--"),
    (1, "StopStep", "Stopp/Lamelle", "1 Bit", "DPST-1-7", "-W--"),
    (2, "Position", "Position Höhe", "1 Byte", "DPST-5-1", "-W--"),
    (3, "SlatPosition", "Position Lamelle", "1 Byte", "DPST-5-1", "-W--"),
    (4, "PositionStatus", "Status Höhe", "1 Byte", "DPST-5-1", "R-T-"),
    (5, "SlatStatus", "Status Lamelle", "1 Byte", "DPST-5-1", "R-T-"),
    (6, "Moving", "Status Fahrt", "1 Bit", "DPST-1-1", "R-T-"),
    (7, "TopEnd", "Status obere Endlage", "1 Bit", "DPST-1-2", "R-T-"),
    (8, "BottomEnd", "Status untere Endlage", "1 Bit", "DPST-1-2", "R-T-"),
    (9, "Lock", "Sperre", "1 Bit", "DPST-1-3", "-W--"),
    (10, "Learn", "Fahrzeit messen (Lernfahrt)", "1 Bit", "DPST-1-17", "-W--"),
]
K_THERMO = [
    (9, "Lock", "Sperre (Ausgang aus)", "1 Bit", "DPST-1-3", "-W--"),
    (11, "Actual", "Ist-Temperatur", "2 Bytes", "DPST-9-1", "-W-U"),
    (12, "Setpoint", "Sollwert", "2 Bytes", "DPST-9-1", "-W--"),
    (13, "SetpointStatus", "Status Sollwert", "2 Bytes", "DPST-9-1", "R-T-"),
    (14, "HeatCool", "Heizen/Kühlen", "1 Bit", "DPST-1-100", "-W--"),
    (15, "Output", "Status Stellgröße", "1 Bit", "DPST-1-1", "R-T-"),
    (16, "Fault", "Fehler Ist-Temperatur (Notbetrieb)", "1 Bit", "DPST-1-5", "R-T-"),
]
K_PHASE = [(17, "PhaseFault", "Drehstrom: Phasenausfall", "1 Bit", "DPST-1-5", "R-T-")]
K_EXTRA = [
    (18, "Force", "Zwangsführung", "2 Bit", "DPST-2-1", "-W--"),
    (19, "Link", "Verknüpfung", "1 Bit", "DPST-1-1", "-W--"),
    (20, "Hours", "Betriebsstunden", "2 Bytes", "DPST-7-7", "R-T-"),
    (21, "Cycles", "Schaltspiele", "4 Bytes", "DPST-12-1", "R-T-"),
    (22, "CounterReset", "Zähler zurücksetzen", "1 Bit", "DPST-1-15", "-W--"),
    (23, "Maintenance", "Wartung fällig", "1 Bit", "DPST-1-5", "R-T-"),
    (24, "Load", "Laststatus", "1 Bit", "DPST-1-2", "R-T-"),
    (25, "Under", "Unterstrom (Last ausgefallen)", "1 Bit", "DPST-1-5", "R-T-"),
    (26, "Over", "Überstrom", "1 Bit", "DPST-1-5", "R-T-"),
    (27, "Restart", "Neustart", "1 Bit", "DPST-1-17", "-W--"),
    (28, "Restarting", "Neustart läuft", "1 Bit", "DPST-1-1", "R-T-"),
    (29, "WinOpen", "Fenster offen (Kontakt)", "1 Bit", "DPST-1-19", "-W-U"),
    (30, "WinTilt", "Fenster gekippt (Kontakt)", "1 Bit", "DPST-1-19", "-W-U"),
    (31, "WinLock", "Fensterfunktion sperren", "1 Bit", "DPST-1-3", "-W--"),
    (32, "WinActive", "Fensterfunktion aktiv", "1 Bit", "DPST-1-1", "R-T-"),
    (33, "PowerL1", "Wirkleistung L1", "4 Bytes", "DPST-14-56", "R-T-"),
    (34, "PowerL2", "Wirkleistung L2", "4 Bytes", "DPST-14-56", "R-T-"),
    (35, "PowerL3", "Wirkleistung L3", "4 Bytes", "DPST-14-56", "R-T-"),
    (36, "PowerSum", "Wirkleistung gesamt", "4 Bytes", "DPST-14-56", "R-T-"),
    (37, "CurrentL1", "Strom L1", "4 Bytes", "DPST-14-19", "R-T-"),
    (38, "CurrentL2", "Strom L2", "4 Bytes", "DPST-14-19", "R-T-"),
    (39, "CurrentL3", "Strom L3", "4 Bytes", "DPST-14-19", "R-T-"),
    (40, "CurrentSum", "Strom gesamt", "4 Bytes", "DPST-14-19", "R-T-"),
    (41, "VoltageL1", "Spannung L1", "4 Bytes", "DPST-14-27", "R-T-"),
    (42, "VoltageL2", "Spannung L2", "4 Bytes", "DPST-14-27", "R-T-"),
    (43, "VoltageL3", "Spannung L3", "4 Bytes", "DPST-14-27", "R-T-"),
]
K_GLOBAL = [
    (0, "PowerL1", "Leistung L1", "4 Bytes", "DPST-14-56", "R-T-", "Phasen"),
    (1, "PowerL2", "Leistung L2", "4 Bytes", "DPST-14-56", "R-T-", "Phasen"),
    (2, "PowerL3", "Leistung L3", "4 Bytes", "DPST-14-56", "R-T-", "Phasen"),
    (3, "Wind", "Windalarm", "1 Bit", "DPST-1-5", "-W-U", "Wetter"),
    (4, "Rain", "Regenalarm", "1 Bit", "DPST-1-5", "-W-U", "Wetter"),
    (5, "Frost", "Frostalarm", "1 Bit", "DPST-1-5", "-W-U", "Wetter"),
]

def flags(f):
    r, w, t, u = (("Enabled" if f[i] != "-" else "Disabled") for i in range(4))
    return f'ReadFlag="{r}" WriteFlag="{w}" CommunicationFlag="Enabled" TransmitFlag="{t}" UpdateFlag="{u}" ReadOnInitFlag="Disabled"'

def ko_num(c, k): return KO_CH_BASE + (c - 1) * KO_CH_SIZE + k

# IDs: Kanal c, Nummer n -> UP-<TT><CC><nnn>; in den Vorlagen für OFM-SwitchActuator steht TT fest (40)
def pid(cc, n, tt="%TT%"): return f"%AID%_UP-{tt}{cc}{n:03d}"
def rid(cc, n, tt="%TT%"): return f"{pid(cc, n, tt)}_R-{tt}{cc}{n:03d}01"
def oid(cc, k, tt="%TT%"): return f"%AID%_O-{tt}{cc}{k:03d}"
def orid(cc, k, tt="%TT%"): return f"{oid(cc, k, tt)}_R-{tt}{cc}{k:03d}01"
C2 = lambda c: f"{c:02d}"
def swa_name(c): return f"%AID%_P-20{c:02d}001_R-20{c:02d}00101"   # Kanalname des Schaltaktors (OFM-SwitchActuator, TT 20)

# ---------------- Statik ----------------
params, prefs, kos, korefs = [], [], [], []
for c in range(1, CH + 1):
    base = (c - 1) * BLOCK
    for n, name, typ, off, bit, val, text in P:
        if typ == "SAXFuncSel":
            typ = "SAXFuncFull" if c <= CH - 2 else ("SAXFuncNoThree" if c == CH - 1 else "SAXFuncBasic")
        ptype = "%AID%_PT-OnOffYesNo" if typ == "OnOffYesNo" else f"%AID%_PT-{typ}"
        suf = f' SuffixText="{SUFFIX[typ]}"' if typ in SUFFIX else ""
        access = ' Access="None"' if name == "Function" else ""
        params.append(f'<Parameter Id="{pid(C2(c), n)}" Name="Ch{c}{name}" ParameterType="{ptype}" Offset="{base + off}" BitOffset="{bit}" Text="{text}" Value="{val}"{suf}{access} />')
        prefs.append(f'<ParameterRef Id="{rid(C2(c), n)}" RefId="{pid(C2(c), n)}" />')
        if n in RO_PARAMS:
            prefs.append(f'<ParameterRef Id="{pid(C2(c), n)}_R-%TT%{C2(c)}{n:03d}02" RefId="{pid(C2(c), n)}" Access="Read" />')
    used = set()
    for k, name, text, size, dpt, fl in K_BLIND + K_THERMO + K_PHASE + K_EXTRA:
        if k in used: continue
        used.add(k)
        kos.append(f'<ComObject Id="{oid(C2(c), k)}" Name="Ch{c}{name}" Text="{text}" Number="{ko_num(c, k)}" FunctionText="SA {c}" ObjectSize="{size}" {flags(fl)} DatapointType="{dpt}" />')
        korefs.append(f'<ComObjectRef Id="{orid(C2(c), k)}" RefId="{oid(C2(c), k)}" Text="{{{{0:SA {c}}}}}: {text}" TextParameterRefId="{swa_name(c)}" />')
for k, name, text, size, dpt, fl, fn in K_GLOBAL:
    kos.append(f'<ComObject Id="{oid("00", k)}" Name="{name}" Text="{text}" Number="{k}" FunctionText="{fn}" ObjectSize="{size}" {flags(fl)} DatapointType="{dpt}" />')
    korefs.append(f'<ComObjectRef Id="{orid("00", k)}" RefId="{oid("00", k)}" />')
G = [(901, "PhasePowerSend", "OnOffYesNo", GLOBAL_OFF, 0, 0, "Leistung je Phase senden"),
     (902, "PhaseAuto", "OnOffYesNo", GLOBAL_OFF, 1, 1, "Phasen automatisch erkennen")]
for n, name, typ, off, bit, val, text in G:
    params.append(f'<Parameter Id="{pid("00", n)}" Name="{name}" ParameterType="%AID%_PT-{typ}" Offset="{off}" BitOffset="{bit}" Text="{text}" Value="{val}" />')
    prefs.append(f'<ParameterRef Id="{rid("00", n)}" RefId="{pid("00", n)}" />')

def enum(vals):
    return "".join(f'<Enumeration Text="{t}" Value="{v}" Id="%ENID%" />' for v, t in vals)
FUNC_ALL = [(0, "Schalten"), (1, "Thermostat"), (2, "Drehstrom (mit den 2 nächsten Kanälen)"),
            (3, "Rollladen (mit nächstem Kanal)"), (4, "Jalousie (mit nächstem Kanal)"), (5, "Ab-Kanal eines Behangs"),
            (6, "Drehstrom L2"), (7, "nicht benutzt"), (8, "Drehstrom L3"), (9, "Nur messen")]
SEL = [(7, "nicht benutzt")] + [f for f in FUNC_ALL if f[0] in (0, 1, 2, 3, 4)]
ptypes = f"""
<ParameterType Id="%AID%_PT-SAXFuncFull" Name="SAXFuncFull"><TypeRestriction Base="Value" SizeInBit="3" UIHint="DropDown">{enum(SEL)}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXFuncNoThree" Name="SAXFuncNoThree"><TypeRestriction Base="Value" SizeInBit="3" UIHint="DropDown">{enum([f for f in SEL if f[0] != 2])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXFuncBasic" Name="SAXFuncBasic"><TypeRestriction Base="Value" SizeInBit="3" UIHint="DropDown">{enum([f for f in SEL if f[0] in (0, 1, 7)])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXFunc" Name="SAXFunc"><TypeRestriction Base="Value" SizeInBit="4">{enum(FUNC_ALL)}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXPhase" Name="SAXPhase"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "automatisch"), (1, "L1"), (2, "L2"), (3, "L3")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXRuntime" Name="SAXRuntime"><TypeRestriction Base="Value" SizeInBit="1">{enum([(0, "fest eingestellt"), (1, "automatisch (Strommessung)")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXMove" Name="SAXMove"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "keine Aktion"), (1, "Auf"), (2, "Ab"), (3, "Stopp")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXHeatCool" Name="SAXHeatCool"><TypeRestriction Base="Value" SizeInBit="1">{enum([(0, "Heizen"), (1, "Kühlen")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXEmergency" Name="SAXEmergency"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "Ausgang aus"), (1, "Ausgang ein"), (2, "Takten (Einschaltdauer)")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXContact" Name="SAXContact"><TypeRestriction Base="Value" SizeInBit="1">{enum([(0, "stromlos geschlossen"), (1, "stromlos offen")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXTimeS" Name="SAXTimeS"><TypeFloat Encoding="IEEE-754 Single" minInclusive="1" maxInclusive="600" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXSlatS" Name="SAXSlatS"><TypeFloat Encoding="IEEE-754 Single" minInclusive="0.1" maxInclusive="10" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXTempC" Name="SAXTempC"><TypeFloat Encoding="IEEE-754 Single" minInclusive="5" maxInclusive="35" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXHystK" Name="SAXHystK"><TypeFloat Encoding="IEEE-754 Single" minInclusive="0.1" maxInclusive="5" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXStep" Name="SAXStep"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="5" maxInclusive="100" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXPause" Name="SAXPause"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="2" maxInclusive="50" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXPercent" Name="SAXPercent"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="0" maxInclusive="100" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXmA" Name="SAXmA"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="1" maxInclusive="100" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXMinutes" Name="SAXMinutes"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="0" maxInclusive="240" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXMinutesPwm" Name="SAXMinutesPwm"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="5" maxInclusive="60" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXForceEnd" Name="SAXForceEnd"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "Zustand wie vor der Zwangsführung"), (1, "aus"), (2, "ein"), (3, "nachgeführter Zustand")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXLink" Name="SAXLink"><TypeRestriction Base="Value" SizeInBit="3" UIHint="DropDown">{enum([(0, "keine"), (1, "UND"), (2, "ODER"), (3, "Exklusiv-ODER"), (4, "Tor (Schalten nur bei Verknüpfung = 1)")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXLinkInit" Name="SAXLinkInit"><TypeRestriction Base="Value" SizeInBit="1">{enum([(0, "0"), (1, "1")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXHours" Name="SAXHours"><TypeNumber SizeInBit="16" Type="unsignedInt" minInclusive="0" maxInclusive="65000" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXCycles" Name="SAXCycles"><TypeNumber SizeInBit="32" Type="unsignedInt" minInclusive="0" maxInclusive="100000000" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXmA16" Name="SAXmA16"><TypeNumber SizeInBit="16" Type="unsignedInt" minInclusive="10" maxInclusive="20000" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXDelayS" Name="SAXDelayS"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="1" maxInclusive="120" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXRestartS" Name="SAXRestartS"><TypeNumber SizeInBit="16" Type="unsignedInt" minInclusive="1" maxInclusive="65000" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXContactKo" Name="SAXContactKo"><TypeRestriction Base="Value" SizeInBit="1" UIHint="DropDown">{enum([(0, "1 = offen, 0 = geschlossen"), (1, "0 = offen, 1 = geschlossen")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXWinPos" Name="SAXWinPos"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "nein"), (1, "nur hochfahren / öffnen"), (2, "immer")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXWinAfter" Name="SAXWinAfter"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "stehen bleiben"), (1, "vorherige bzw. zwischenzeitlich gewünschte Position")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXWinWait" Name="SAXWinWait"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="0" maxInclusive="255" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXTWin" Name="SAXTWin"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "Ausgang aus"), (1, "Frostschutz")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXCyclicS" Name="SAXCyclicS"><TypeNumber SizeInBit="16" Type="unsignedInt" minInclusive="0" maxInclusive="65000" /></ParameterType>
<ParameterType Id="%AID%_PT-SAXFrost" Name="SAXFrost"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="0" maxInclusive="15" /></ParameterType>"""

NL = "\n"
share = f"""<?xml version="1.0" encoding="utf-8"?>
<KNX xmlns:op="http://github.com/OpenKNX/OpenKNXproducer" xmlns="http://knx.org/xml/project/20">
  <!-- ERZEUGT von gen_kanalfunktionen.py - nicht von Hand ändern. Die ETS-Seiten stehen im Modul OFM-SwitchActuator. -->
  <ManufacturerData>
    <Manufacturer RefId="M-00FA">
      <ApplicationPrograms>
        <ApplicationProgram>
          <Static>
            <ParameterTypes>{ptypes}
            </ParameterTypes>
            <Parameters>
              <Union SizeInBit="{(GLOBAL_OFF + 1) * 8}">
                <Memory CodeSegment="%AID%_RS-04-00000" Offset="0" BitOffset="0" />
{NL.join(params)}
              </Union>
            </Parameters>
            <ParameterRefs>
{NL.join(prefs)}
            </ParameterRefs>
            <ComObjectTable>
{NL.join(kos)}
            </ComObjectTable>
            <ComObjectRefs>
{NL.join(korefs)}
            </ComObjectRefs>
          </Static>
          <Dynamic />
        </ApplicationProgram>
      </ApplicationPrograms>
    </Manufacturer>
  </ManufacturerData>
</KNX>
"""

# ---------------- Seite Kanalzuordnung (im Bereich Schaltaktor, TT fest 40) ----------------
T = "40"
def prA(c, n, extra=""): return f'<ParameterRefRef RefId="{rid(C2(c), n, T)}"{extra} />'
def koA(c, k): return f'<ComObjectRefRef RefId="{orid(C2(c), k, T)}" />'
def assign(c, v): return f'<Assign TargetParamRefRef="{rid(C2(c), 4, T)}" Value="{v}" />'
def headline(t): return f'<ParameterSeparator Id="%AID%_PS-nnn" Text="{t}" UIHint="Headline" />'
def info(t): return f'<ParameterSeparator Id="%AID%_PS-nnn" Text="{t}" UIHint="Information" />'

def own_cells(c, values):
    r = c + 1
    # Bezeichnung nur bei Kanälen mit eigener Auswahl (bei einer Gruppe nur am ersten Kanal)
    out = [f'<ParameterRefRef RefId="{swa_name(c)}" Cell="{r},2" />', prA(c, 1, f' Cell="{r},3"'), f'<choose ParamRefId="{rid(C2(c), 1, T)}">']
    for v in values:
        out += [f'<when test="{v}">', assign(c, F_MEASURE if v == SEL_MEASURE else v)]
        if v != F_UNUSED:
            out.append(prA(c, 3, f' Cell="{r},4"'))
        if v == F_THREE:
            out.append(prA(c, 5, f' Cell="{r},5"'))
            out.append(f'<choose ParamRefId="{rid(C2(c), 5, T)}"><when test="1">{koA(c, 17)}</when></choose>')
        out.append('</when>')
    return out + ['</choose>']

grid = []
for c in range(1, CH + 1):
    r = c + 1
    grid.append(f'<ParameterSeparator Id="%AID%_PS-nnn" Text="Kanal {c}" Cell="{r},1" />')
    own = [F_UNUSED, F_SWITCH, F_THERMO] + ([F_THREE] if c <= CH - 2 else []) + ([F_SHUTTER, F_BLIND] if c <= CH - 1 else [])
    if c == 1:
        grid += own_cells(c, own)
        continue
    def member(text, v):
        return [f'<ParameterSeparator Id="%AID%_PS-nnn" Text="{text}" Cell="{r},3" />', assign(c, v), prA(c, 3, f' Cell="{r},4"'), '</when>']
    grid.append(f'<choose ParamRefId="{rid(C2(c - 1), 4, T)}">')
    grid.append(f'<when test="{F_THREE}">'); grid += member(f"↳ Drehstrom L2 (zu Kanal {c - 1})", F_L2)
    if c >= 3:
        grid.append(f'<when test="{F_L2}">'); grid += member(f"↳ Drehstrom L3 (zu Kanal {c - 2})", F_L3)
    grid.append(f'<when test="{F_SHUTTER} {F_BLIND}">'); grid += member(f"↳ Ab (zu Kanal {c - 1})", F_DOWN)
    grid.append(f'<when test="{F_SWITCH} {F_THERMO} {F_DOWN} {F_UNUSED} {F_L3} {F_MEASURE}">')
    grid += own_cells(c, own)
    grid.append('</when></choose>')
rows = "".join(f'<Row Id="%AID%_PB-nnn_R-{i}" Name="Row{i}" />' for i in range(1, CH + 2))
gref = lambda n: rid("00", n, T)
zuordnung = f"""<?xml version="1.0" encoding="utf-8"?>
<KNX xmlns:op="http://github.com/OpenKNX/OpenKNXproducer" xmlns="http://knx.org/xml/project/20">
  <!-- ERZEUGT von gen_kanalfunktionen.py. Wird von swa_einbinden.py hinter die Seite "Allgemein" des Schaltaktors gesetzt. -->
  <ManufacturerData><Manufacturer><ApplicationPrograms><ApplicationProgram><Dynamic><ChannelIndependentBlock>
              <ParameterBlock Id="%AID%_PB-nnn" Name="SaxAssign" Text="Kanalzuordnung" Icon="format-list-bulleted" ShowInComObjectTree="true">
                {headline("Funktion je Kanal")}
                {info("Aus der Funktion ergeben sich die Kanalseiten. Rollladen und Jalousie belegen zwei Kanäle (gewählter Kanal fährt auf, der nächste ab), Drehstrom drei (gewählter Kanal = L1, wird wie Schalten eingestellt; die zwei nächsten schalten immer mit). Thermostat: Zweipunktregler, der Kanal schaltet selbst nach Ist- und Sollwert.")}
                <ParameterBlock Id="%AID%_PB-nnn" Inline="true" Layout="Grid">
                  <Rows>{rows}</Rows>
                  <Columns>
                    <Column Id="%AID%_PB-nnn_C-1" Name="Col1" Width="9%" />
                    <Column Id="%AID%_PB-nnn_C-2" Name="Col2" Width="25%" />
                    <Column Id="%AID%_PB-nnn_C-3" Name="Col3" Width="33%" />
                    <Column Id="%AID%_PB-nnn_C-4" Name="Col4" Width="14%" />
                    <Column Id="%AID%_PB-nnn_C-5" Name="Col5" Width="19%" />
                  </Columns>
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Kanal" Cell="1,1" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Bezeichnung" Cell="1,2" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Funktion" Cell="1,3" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Phase" Cell="1,4" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Phasenausfall melden" Cell="1,5" UIHint="Headline" />
{NL.join(grid)}
                </ParameterBlock>
                {headline("Phasen")}
                {info("Phase: ordnet den Kanal einem Außenleiter zu (Leistung je Phase). &quot;automatisch&quot; ist vorbereitet, aber noch nicht in der Firmware: diese Kanäle zählen bis dahin nicht mit.")}
                <ParameterRefRef RefId="{gref(901)}" />
                <choose ParamRefId="{gref(901)}"><when test="1">
                  <ComObjectRefRef RefId="{orid('00', 0, T)}" /><ComObjectRefRef RefId="{orid('00', 1, T)}" /><ComObjectRefRef RefId="{orid('00', 2, T)}" />
                </when></choose>
                {headline("Wetteralarme für Rollladen und Jalousie")}
                {info("Gelten für alle Behänge, bei denen &quot;Reagiert auf …&quot; eingestellt ist. Solange ein Alarm ansteht, nimmt der Behang keine Fahrbefehle an.")}
                <ComObjectRefRef RefId="{orid('00', 3, T)}" /><ComObjectRefRef RefId="{orid('00', 4, T)}" /><ComObjectRefRef RefId="{orid('00', 5, T)}" />
              </ParameterBlock>
  </ChannelIndependentBlock></Dynamic></ApplicationProgram></ApplicationPrograms></Manufacturer></ManufacturerData>
</KNX>
"""

# ---------------- Kanalseiten als Vorlage (%CC%, %Z%) im Template des Schaltaktors ----------------
def pr(n): return f'<ParameterRefRef RefId="{rid("%CC%", n, T)}" />'
def ko(k): return f'<ComObjectRefRef RefId="{orid("%CC%", k, T)}" />'
def ch(n): return rid("%CC%", n, T)
NAME = '<ParameterRefRef RefId="%AID%_P-%TT%%CC%001_R-%TT%%CC%00101" IndentLevel="1" />'
TITLE = 'TextParameterRefId="%AID%_P-%TT%%CC%001_R-%TT%%CC%00101"'
blind = [f'<ParameterBlock Id="%AID%_PB-nnn" Name="Blind" Text="Kanal %Z%: {{{{0: Behang}}}}" {TITLE} Icon="swap-vertical" ShowInComObjectTree="true">',
         headline("Kanaldefinition"), NAME,
         f'<choose ParamRefId="{ch(4)}"><when test="{F_SHUTTER}">{info("Rollladen: Kanal %Z% fährt auf, der nächste Kanal fährt ab. Nie beide Relais zugleich, Umschaltpause bei Richtungswechsel.")}</when>'
         f'<when test="{F_BLIND}">{info("Jalousie: Kanal %Z% fährt auf, der nächste Kanal fährt ab. Nie beide Relais zugleich, Umschaltpause bei Richtungswechsel.")}</when></choose>',
         headline("Fahrzeiten"), pr(10),
         f'<choose ParamRefId="{ch(10)}"><when test="1">',
         info("Automatisch: Bei jeder Fahrt bis in die Endlage misst der Kanal den Motorstrom. Fällt er unter die Schwelle, hat der Endschalter abgeschaltet; begann die Fahrt in der anderen Endlage, wird die Zeit gespeichert. Die Zeiten unten gelten bis zur ersten Messung. Das Objekt &quot;Fahrzeit messen&quot; startet eine Lernfahrt (ganz auf, ganz ab, ganz auf)."),
         pr(23), '</when></choose>',
         pr(17), pr(18), pr(22), pr(21),
         f'<choose ParamRefId="{ch(4)}"><when test="{F_BLIND}">', headline("Lamelle"), pr(19), pr(20), '</when></choose>',
         headline("Fensterkontakt"),
         info("Wie im OpenKNX-Beschattungscontroller: Bei offenem bzw. gekipptem Fenster fährt der Behang auf die eingestellte Position (nur hochfahren oder immer). Der Aussperrschutz verhindert bei offenem Fenster, dass der Behang tiefer fährt. Ohne eigenen Kontakt für gekippt gilt nur offen."),
         pr(60),
         f'<choose ParamRefId="{ch(60)}"><when test="1">'
         + pr(62) + pr(61) + pr(74)
         + pr(64) + f'<choose ParamRefId="{ch(64)}"><when test="!=0">{pr(68)}</when></choose>'
         + f'<choose ParamRefId="{ch(4)}"><when test="{F_BLIND}">{pr(65)}<choose ParamRefId="{ch(65)}"><when test="!=0">{pr(69)}</when></choose></when></choose>'
         + pr(72) + f'<choose ParamRefId="{ch(72)}"><when test="1">{pr(73)}</when></choose>'
         + f'<choose ParamRefId="{ch(61)}"><when test="1">{pr(63)}{pr(66)}<choose ParamRefId="{ch(66)}"><when test="!=0">{pr(70)}</when></choose>'
         + f'<choose ParamRefId="{ch(4)}"><when test="{F_BLIND}">{pr(67)}<choose ParamRefId="{ch(67)}"><when test="!=0">{pr(71)}</when></choose></when></choose>{ko(30)}</when></choose>'
         + pr(75) + ko(29) + ko(31) + ko(32) + '</when></choose>',
         headline("Sicherheit"), pr(15), pr(11), pr(12), pr(13),
         f'<choose ParamRefId="{ch(11)}"><when test="1">{pr(14)}</when><when test="0"><choose ParamRefId="{ch(12)}"><when test="1">{pr(14)}</when><when test="0"><choose ParamRefId="{ch(13)}"><when test="1">{pr(14)}</when></choose></when></choose></when></choose>',
         pr(16)] + [ko(k) for k in (0, 1, 2, 4, 6, 7, 8, 9)] + [
         f'<choose ParamRefId="{ch(4)}"><when test="{F_BLIND}">{ko(3)}{ko(5)}</when></choose>',
         f'<choose ParamRefId="{ch(10)}"><when test="1">{ko(10)}</when></choose>',
         '</ParameterBlock>']
thermo = [f'<ParameterBlock Id="%AID%_PB-nnn" Name="Thermo" Text="Kanal %Z%: {{{{0: Thermostat}}}}" {TITLE} Icon="thermometer" ShowInComObjectTree="true">',
          headline("Kanaldefinition"), NAME,
          info("Zweipunktregler: Der Kanal schaltet seinen Stellantrieb oder seine Heizung selbst nach Ist- und Sollwert."),
          headline("Regelung"), pr(30), pr(31), pr(34), pr(35), pr(33),
          f'<choose ParamRefId="{ch(30)}"><when test="0">{pr(39)}</when></choose>',
          headline("Fensterkontakt"), pr(80),
          f'<choose ParamRefId="{ch(80)}"><when test="1">{pr(81)}{pr(83)}{pr(82)}{ko(29)}{ko(32)}</when></choose>',
          headline("Überwachung"), pr(36),
          f'<choose ParamRefId="{ch(36)}"><when test="!=0">{pr(32)}<choose ParamRefId="{ch(32)}"><when test="2">{pr(37)}{pr(38)}</when></choose>{ko(16)}</when></choose>',
          ko(11), ko(12), ko(13), ko(15), ko(9),
          f'<choose ParamRefId="{ch(31)}"><when test="1">{ko(14)}</when></choose>',
          '</ParameterBlock>']
def prr(n): return f'<ParameterRefRef RefId="{pid("%CC%", n, T)}_R-{T}%CC%{n:03d}02" />'   # ausgegraut
def switch_sections(ro):
    p = prr if ro else pr
    k = (lambda x: "") if ro else ko
    return [headline("Zwangsführung"),
            info("Objekt Zwangsführung (DPT 2.001): Steuerung = 1 schaltet den Kanal fest ein oder aus, unabhängig von Schalten, Sperre, Zeitfunktionen und Verknüpfung; Steuerung = 0 beendet die Zwangsführung."),
            p(45), f'<choose ParamRefId="{ch(45)}"><when test="1">{p(40)}{k(18)}</when></choose>',
            headline("Verknüpfung"),
            info("Das Objekt Schalten wird mit dem Objekt Verknüpfung verknüpft, das Ergebnis schaltet den Kanal. Tor: Schaltbefehle wirken nur, solange die Verknüpfung 1 ist."),
            p(41), f'<choose ParamRefId="{ch(41)}"><when test="!=0">{p(42)}{k(19)}</when></choose>',
            headline("Wiedereinschalten / Neustart"),
            info("Reset-Funktion, z. B. für Router oder Modem. Automatisch: Jedes Ausschalten (Bus, Fronttaste, Zentral) schaltet den Kanal nach der Auszeit wieder ein. Objekt Neustart: schaltet aus, wartet die Auszeit und schaltet wieder ein. Sperre und Zwangsführung verhindern das Wiedereinschalten."),
            p(55), p(56),
            f'<choose ParamRefId="{ch(55)}"><when test="1">{p(57)}{k(28)}</when><when test="0"><choose ParamRefId="{ch(56)}"><when test="1">{p(57)}{k(28)}</when></choose></when></choose>',
            f'<choose ParamRefId="{ch(56)}"><when test="1">{k(27)}</when></choose>']
MO = ch(58)
zusatz = ([f'<ParameterBlock Id="%AID%_PB-nnn" Name="Extra" Text="Erweitert" Icon="cog-outline">',
           f'<choose ParamRefId="{MO}"><when test="0">'] + switch_sections(False) +
          ['</when><when test="1">'] + switch_sections(True) + ['</when></choose>',
          headline("Betriebsstunden und Schaltspiele"),
          pr(43), f'<choose ParamRefId="{ch(43)}"><when test="1">{pr(49)}{pr(50)}{ko(20)}{ko(21)}{ko(22)}{ko(23)}</when></choose>',
          headline("Laststrom"),
          info("Wertet den gemessenen Strom des Kanals aus (Messung läuft dafür automatisch)."),
          pr(44), f'<choose ParamRefId="{ch(44)}"><when test="1">{pr(51)}{ko(24)}</when></choose>',
          pr(46), f'<choose ParamRefId="{ch(46)}"><when test="1">{pr(52)}{ko(25)}</when></choose>',
          pr(47), f'<choose ParamRefId="{ch(47)}"><when test="1">{pr(53)}<choose ParamRefId="{MO}"><when test="0">{pr(48)}</when><when test="1">{prr(48)}</when></choose>{ko(26)}</when></choose>',
          pr(54),
          '</ParameterBlock>'])
drehstrom = [f'<choose ParamRefId="{ch(4)}"><when test="{F_THREE}">',
             '<ParameterBlock Id="%AID%_PB-nnn" Name="Three" Text="Drehstrom-Messwerte" Icon="sine-wave">',
             headline("Messwerte je Phase und gesamt"),
             info("L1 = dieser Kanal, L2 und L3 = die zwei nächsten Kanäle. Gesamt = Summe der drei Phasen. Gesendet wird bei Änderung und optional zyklisch."),
             pr(90), f'<choose ParamRefId="{ch(90)}"><when test="1">{pr(91)}{pr(92)}' + "".join(ko(k) for k in range(33, 44)) + '</when></choose>',
             '</ParameterBlock>', '</when></choose>']
messen = [headline("Betrieb"), pr(58),
          f'<choose ParamRefId="{MO}"><when test="1">' + info("Nur messen: Das Relais ist dauerhaft ein (bei Drehstrom alle drei), der Kanal nimmt keine Schaltbefehle an. Messwerte, Vorsicherung, Zähler und Laststrom bleiben aktiv; was nicht mehr wirkt, ist ausgegraut.") + '</when></choose>']
kanal = f"""<?xml version="1.0" encoding="utf-8"?>
<KNX xmlns:op="http://github.com/OpenKNX/OpenKNXproducer" xmlns="http://knx.org/xml/project/20">
  <!-- ERZEUGT von gen_kanalfunktionen.py. swa_einbinden.py setzt die Blöcke in die Kanalvorlage des Schaltaktors. -->
  <Thermostat>
{NL.join(thermo)}
  </Thermostat>
  <Behang>
{NL.join(blind)}
  </Behang>
  <Zusatz>
{NL.join(zusatz)}
  </Zusatz>
  <Messen>
{NL.join(messen)}
  </Messen>
  <Drehstrom>
{NL.join(drehstrom)}
  </Drehstrom>
</KNX>
"""
here = Path(__file__).parent
(here / "Kanalfunktionen.share.xml").write_text(share, encoding="utf-8")
(here / "Kanalfunktionen.zuordnung.xml").write_text(zuordnung, encoding="utf-8")
(here / "Kanalfunktionen.kanal.xml").write_text(kanal, encoding="utf-8")
print(f"geschrieben: {len(params)} Parameter, {len(kos)} KOs, Speicher {GLOBAL_OFF + 1} Byte")
