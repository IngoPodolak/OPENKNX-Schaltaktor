#!/usr/bin/env python3
"""Erzeugt Kanalfunktionen.share.xml (Modul SAX) für den Schaltaktor 12-fach.

Seite "Kanalzuordnung": je Kanal Funktion (Schaltkanal, Schaltkanal mit Thermostat, Drehstrom-Folgekanal,
Rollladen, Jalousie, nicht benutzt), Phase (automatisch, L1-L3) und Drehstrom-Leitkanal bzw. Phasenüberwachung.
Rollladen/Jalousie belegen ein Kanalpaar: ungerader Kanal = Auf, folgender Kanal = Ab.
Dazu je Funktion eine eigene Seite mit Parametern und KOs.

Alle 12 Kanäle haben denselben Speicheraufbau (BLOCK Byte je Kanal), damit die Firmware mit
SAX_Ch1<Name> + (Kanal-1) * BLOCK auf jeden Kanal zugreifen kann.
Aufruf:  python3 gen_kanalfunktionen.py   (im Ordner app/)
"""
from pathlib import Path

CH = 12
BLOCK = 32            # Byte je Kanal
GLOBAL_OFF = CH * BLOCK
KO_CH_BASE = 10       # erste KO-Nummer der Kanäle (relativ zu KoSingleOffset)
KO_CH_SIZE = 18       # KOs je Kanal

# Funktionswerte (gleich in Firmware: SaxFunction)
F_SWITCH, F_THERMO, F_FOLLOW, F_SHUTTER, F_BLIND, F_DOWN, F_UNUSED = 0, 1, 2, 3, 4, 5, 7

# --- Parameter je Kanal: (nr, name, type, offset, bit, default, text) ------------------------------------
P = [
    (1, "FunctionOdd", "SAXFuncOdd", 0, 0, 0, "Funktion"),
    (2, "FunctionEven", "SAXFuncEven", 0, 3, 0, "Funktion"),
    (3, "Phase", "SAXPhase", 0, 6, 0, "Phase"),
    (4, "Function", "SAXFunc", 1, 0, 0, "Wirksame Funktion"),
    (5, "PhaseMonitor", "OnOffYesNo", 1, 3, 0, "Drehstrom-Überwachung"),
    (6, "Leader", "SAXLeader", 1, 4, 1, "Leitkanal"),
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
]
SUFFIX = {"SAXTimeS": "s", "SAXSlatS": "s", "SAXStep": "x 10 ms", "SAXPause": "x 100 ms", "SAXPercent": "%",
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

def pid(c, n): return f"%AID%_UP-%TT%{c:02d}{n:03d}"
def rid(c, n): return f"{pid(c, n)}_R-%TT%{c:02d}{n:03d}01"
def oid(num): return f"%AID%_O-%TT%{num:05d}"
def orid(num): return f"{oid(num)}_R-%TT%{num:05d}01"
def ko_num(c, k): return KO_CH_BASE + (c - 1) * KO_CH_SIZE + k

params, prefs, kos, korefs = [], [], [], []
for c in range(1, CH + 1):
    base = (c - 1) * BLOCK
    for n, name, typ, off, bit, val, text in P:
        ptype = "%AID%_PT-OnOffYesNo" if typ == "OnOffYesNo" else f"%AID%_PT-{typ}"
        suf = f' SuffixText="{SUFFIX[typ]}"' if typ in SUFFIX else ""
        access = ' Access="None"' if name == "Function" else ""
        params.append(f'<Parameter Id="{pid(c, n)}" Name="Ch{c}{name}" ParameterType="{ptype}" Offset="{base + off}" BitOffset="{bit}" Text="{text}" Value="{val}"{suf}{access} />')
        prefs.append(f'<ParameterRef Id="{rid(c, n)}" RefId="{pid(c, n)}" />')
    used = set()
    lst = (K_BLIND if c % 2 == 1 else []) + K_THERMO + K_PHASE
    for k, name, text, size, dpt, fl in lst:
        if k in used: continue
        used.add(k)
        num = ko_num(c, k)
        kos.append(f'<ComObject Id="{oid(num)}" Name="Ch{c}{name}" Text="{text}" Number="{num}" FunctionText="SA {c}" ObjectSize="{size}" {flags(fl)} DatapointType="{dpt}" />')
        korefs.append(f'<ComObjectRef Id="{orid(num)}" RefId="{oid(num)}" />')
for k, name, text, size, dpt, fl, fn in K_GLOBAL:
    kos.append(f'<ComObject Id="{oid(k)}" Name="{name}" Text="{text}" Number="{k}" FunctionText="{fn}" ObjectSize="{size}" {flags(fl)} DatapointType="{dpt}" />')
    korefs.append(f'<ComObjectRef Id="{orid(k)}" RefId="{oid(k)}" />')
# globale Parameter
G = [(901, "PhasePowerSend", "OnOffYesNo", GLOBAL_OFF, 0, 0, "Leistung je Phase senden"),
     (902, "PhaseAuto", "OnOffYesNo", GLOBAL_OFF, 1, 1, "Phasen automatisch erkennen")]
for n, name, typ, off, bit, val, text in G:
    params.append(f'<Parameter Id="%AID%_UP-%TT%00{n}" Name="{name}" ParameterType="%AID%_PT-{typ}" Offset="{off}" BitOffset="{bit}" Text="{text}" Value="{val}" />')
    prefs.append(f'<ParameterRef Id="%AID%_UP-%TT%00{n}_R-%TT%00{n}01" RefId="%AID%_UP-%TT%00{n}" />')
def grid_ref(n): return f"%AID%_UP-%TT%00{n}_R-%TT%00{n}01"

def ko(c, k): return f'<ComObjectRefRef RefId="{orid(ko_num(c, k))}" />'
def pr(c, n, extra=""): return f'<ParameterRefRef RefId="{rid(c, n)}"{extra} />'

# --- Zuordnungstabelle ------------------------------------------------------------------------------------
def assign(c, v): return f'<Assign TargetParamRefRef="{rid(c, 4)}" Value="{v}" />'

def row_cells(c, fparam, values):
    """Funktion in Zelle 2, Phase in 3, Leitkanal/Überwachung in 4, plus Assign der wirksamen Funktion."""
    r = c + 1
    out = [pr(c, fparam, f' Cell="{r},2"'), f'<choose ParamRefId="{rid(c, fparam)}">']
    for v in values:
        out.append(f'<when test="{v}">')
        out.append(assign(c, v))
        if v != F_UNUSED:
            out.append(pr(c, 3, f' Cell="{r},3"'))
        if v == F_SWITCH:
            out.append(pr(c, 5, f' Cell="{r},4"'))
            out.append(f'<choose ParamRefId="{rid(c, 5)}"><when test="1">{ko(c, 17)}</when></choose>')
        if v == F_FOLLOW:
            out.append(pr(c, 6, f' Cell="{r},4"'))
        out.append('</when>')
    out.append('</choose>')
    return out

grid = []
for c in range(1, CH + 1):
    r = c + 1
    grid.append(f'<ParameterSeparator Id="%AID%_PS-nnn" Text="Kanal {c}" Cell="{r},1" />')
    if c % 2 == 1:
        grid += row_cells(c, 1, [F_SWITCH, F_THERMO, F_FOLLOW, F_SHUTTER, F_BLIND, F_UNUSED])
    else:
        grid.append(f'<choose ParamRefId="{rid(c - 1, 1)}">')
        grid.append(f'<when test="{F_SHUTTER} {F_BLIND}">')
        grid.append(f'<ParameterSeparator Id="%AID%_PS-nnn" Text="Ab (gehört zu Kanal {c - 1})" Cell="{r},2" />')
        grid.append(assign(c, F_DOWN))
        grid.append(pr(c, 3, f' Cell="{r},3"'))
        grid.append('</when>')
        grid.append(f'<when test="{F_SWITCH} {F_THERMO} {F_FOLLOW} {F_UNUSED}">')
        grid += row_cells(c, 2, [F_SWITCH, F_THERMO, F_FOLLOW, F_UNUSED])
        grid.append('</when></choose>')

rows = "".join(f'<Row Id="%AID%_PB-nnn_R-{i}" Name="Row{i}" />' for i in range(1, CH + 2))

# --- Seiten je Kanal ---------------------------------------------------------------------------------------
def headline(t): return f'<ParameterSeparator Id="%AID%_PS-nnn" Text="{t}" UIHint="Headline" />'
def info(t): return f'<ParameterSeparator Id="%AID%_PS-nnn" Text="{t}" UIHint="Information" />'

pages = []
for c in range(1, CH + 1):
    if c % 2 == 1:
        b = [f'<choose ParamRefId="{rid(c, 1)}"><when test="{F_SHUTTER} {F_BLIND}">',
             f'<ParameterBlock Id="%AID%_PB-nnn" Name="Blind{c}" Text="Kanal {c}/{c + 1}: Behang" Icon="swap-vertical" ShowInComObjectTree="true">',
             info(f"Kanal {c} fährt auf, Kanal {c + 1} fährt ab. Die Firmware schaltet nie beide Relais zugleich ein und hält bei Richtungswechsel die Umschaltpause ein."),
             headline("Fahrzeiten"), pr(c, 10)]
        b.append(f'<choose ParamRefId="{rid(c, 10)}"><when test="1">')
        b.append(info("Automatisch: Bei einer Fahrt bis in die Endlage misst der Kanal den Motorstrom. Fällt er unter die Schwelle, hat der Endschalter abgeschaltet; die gemessene Zeit wird gespeichert. Die Zeiten unten gelten bis zur ersten Messung. Eine Lernfahrt (ganz auf, ganz ab, ganz auf) startet das Objekt &quot;Fahrzeit messen&quot;."))
        b.append(pr(c, 23))
        b.append('</when></choose>')
        b += [pr(c, 17), pr(c, 18), pr(c, 22), pr(c, 21)]
        b.append(f'<choose ParamRefId="{rid(c, 1)}"><when test="{F_BLIND}">')
        b += [headline("Lamelle"), pr(c, 19), pr(c, 20)]
        b.append('</when></choose>')
        b += [headline("Sicherheit"), pr(c, 15), pr(c, 11), pr(c, 12), pr(c, 13)]
        b.append(f'<choose ParamRefId="{rid(c, 11)}"><when test="1">{pr(c, 14)}</when><when test="0"><choose ParamRefId="{rid(c, 12)}"><when test="1">{pr(c, 14)}</when><when test="0"><choose ParamRefId="{rid(c, 13)}"><when test="1">{pr(c, 14)}</when></choose></when></choose></when></choose>')
        b.append(pr(c, 16))
        b += [ko(c, k) for k in (0, 1, 2, 4, 6, 7, 8, 9)]
        b.append(f'<choose ParamRefId="{rid(c, 1)}"><when test="{F_BLIND}">{ko(c, 3)}{ko(c, 5)}</when></choose>')
        b.append(f'<choose ParamRefId="{rid(c, 10)}"><when test="1">{ko(c, 10)}</when></choose>')
        b.append('</ParameterBlock></when></choose>')
        pages += b
    fp = 1 if c % 2 == 1 else 2
    t = [f'<choose ParamRefId="{rid(c, fp)}"><when test="{F_THERMO}">',
         f'<ParameterBlock Id="%AID%_PB-nnn" Name="Thermo{c}" Text="Kanal {c}: Thermostat" Icon="thermometer" ShowInComObjectTree="true">',
         info("Zweipunktregler: Der Kanal schaltet seinen Stellantrieb oder seine Heizung selbst nach Ist- und Sollwert. Die Zeitfunktionen des Schaltkanals gelten nicht für den Thermostat; das Objekt &quot;Schalten&quot; des Kanals nicht belegen."),
         headline("Regelung"), pr(c, 30), pr(c, 31), pr(c, 34), pr(c, 35), pr(c, 33),
         f'<choose ParamRefId="{rid(c, 30)}"><when test="0">{pr(c, 39)}</when></choose>',
         headline("Überwachung"), pr(c, 36),
         f'<choose ParamRefId="{rid(c, 36)}"><when test="!=0">{pr(c, 32)}<choose ParamRefId="{rid(c, 32)}"><when test="2">{pr(c, 37)}{pr(c, 38)}</when></choose>{ko(c, 16)}</when></choose>',
         ko(c, 11), ko(c, 12), ko(c, 13), ko(c, 15), ko(c, 9),
         f'<choose ParamRefId="{rid(c, 31)}"><when test="1">{ko(c, 14)}</when></choose>',
         '</ParameterBlock></when></choose>']
    pages += t

def enum(vals):
    return "".join(f'<Enumeration Text="{t}" Value="{v}" Id="%ENID%" />' for v, t in vals)
FUNC_ALL = [(0, "Schaltkanal"), (1, "Schaltkanal mit Thermostat"), (2, "Drehstrom-Folgekanal"), (3, "Rollladen (mit nächstem Kanal)"),
            (4, "Jalousie (mit nächstem Kanal)"), (5, "Ab-Kanal eines Behangs"), (7, "nicht benutzt")]
ptypes = f'''
<ParameterType Id="%AID%_PT-SAXFuncOdd" Name="SAXFuncOdd"><TypeRestriction Base="Value" SizeInBit="3" UIHint="DropDown">{enum([f for f in FUNC_ALL if f[0] != 5])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXFuncEven" Name="SAXFuncEven"><TypeRestriction Base="Value" SizeInBit="3" UIHint="DropDown">{enum([f for f in FUNC_ALL if f[0] in (0, 1, 2, 7)])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXFunc" Name="SAXFunc"><TypeRestriction Base="Value" SizeInBit="3">{enum(FUNC_ALL)}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXPhase" Name="SAXPhase"><TypeRestriction Base="Value" SizeInBit="2" UIHint="DropDown">{enum([(0, "automatisch"), (1, "L1"), (2, "L2"), (3, "L3")])}</TypeRestriction></ParameterType>
<ParameterType Id="%AID%_PT-SAXLeader" Name="SAXLeader"><TypeRestriction Base="Value" SizeInBit="4" UIHint="DropDown">{enum([(i, f"folgt Kanal {i}") for i in range(1, CH + 1)])}</TypeRestriction></ParameterType>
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
<ParameterType Id="%AID%_PT-SAXFrost" Name="SAXFrost"><TypeNumber SizeInBit="8" Type="unsignedInt" minInclusive="0" maxInclusive="15" /></ParameterType>'''

N = "\n"
xml = f'''<?xml version="1.0" encoding="utf-8"?>
<KNX xmlns:op="http://github.com/OpenKNX/OpenKNXproducer" xmlns="http://knx.org/xml/project/20">
  <!-- ERZEUGT von gen_kanalfunktionen.py - nicht von Hand ändern. -->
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
{N.join(params)}
              </Union>
            </Parameters>
            <ParameterRefs>
{N.join(prefs)}
            </ParameterRefs>
            <ComObjectTable>
{N.join(kos)}
            </ComObjectTable>
            <ComObjectRefs>
{N.join(korefs)}
            </ComObjectRefs>
          </Static>
          <Dynamic>
            <Channel Name="SaxChannel" Text="Kanalfunktionen" Number="%PREFIX%" Id="%AID%_CH-%PREFIX%" HelpContext="Empty" Icon="electric-switch">
              <ParameterBlock Id="%AID%_PB-nnn" Name="SaxAssign" Text="Kanalzuordnung" Icon="electric-switch" ShowInComObjectTree="true">
                {headline("Funktion je Kanal")}
                {info("Rollladen und Jalousie belegen zwei Kanäle: der gewählte (ungerade) Kanal fährt auf, der folgende ab. Ein Drehstrom-Folgekanal schaltet immer zusammen mit seinem Leitkanal (z. B. L2 und L3 eines Drehstromverbrauchers); er hat keine eigenen Objekte. Bei Kanälen mit Behang, Drehstrom-Folge oder &quot;nicht benutzt&quot; wirken die Einstellungen unter &quot;Schaltaktor&quot; nicht.")}
                {info("Phase: Ordnet den Kanal einem Außenleiter zu (für Leistung je Phase und die Drehstrom-Überwachung). &quot;automatisch&quot; erkennt die Phase aus der Spannungsmessung des Kanals (siehe Hinweis in der Doku).")}
                <ParameterBlock Id="%AID%_PB-nnn" Inline="true" Layout="Grid">
                  <Rows>{rows}</Rows>
                  <Columns>
                    <Column Id="%AID%_PB-nnn_C-1" Name="Col1" Width="14%" />
                    <Column Id="%AID%_PB-nnn_C-2" Name="Col2" Width="36%" />
                    <Column Id="%AID%_PB-nnn_C-3" Name="Col3" Width="20%" />
                    <Column Id="%AID%_PB-nnn_C-4" Name="Col4" Width="30%" />
                  </Columns>
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Kanal" Cell="1,1" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Funktion" Cell="1,2" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Phase" Cell="1,3" UIHint="Headline" />
                  <ParameterSeparator Id="%AID%_PS-nnn" Text="Leitkanal / Drehstrom-Überwachung" Cell="1,4" UIHint="Headline" />
{N.join(grid)}
                </ParameterBlock>
                {headline("Phasen")}
                <ParameterRefRef RefId="{grid_ref(902)}" />
                <ParameterRefRef RefId="{grid_ref(901)}" />
                <choose ParamRefId="{grid_ref(901)}"><when test="1">
                  <ComObjectRefRef RefId="{orid(0)}" /><ComObjectRefRef RefId="{orid(1)}" /><ComObjectRefRef RefId="{orid(2)}" />
                </when></choose>
                {headline("Wetteralarme für Rollladen und Jalousie")}
                {info("Die Alarme gelten für alle Behänge, bei denen &quot;Reagiert auf …&quot; eingestellt ist. Solange ein Alarm ansteht, nimmt der Behang keine Fahrbefehle an.")}
                <ComObjectRefRef RefId="{orid(3)}" /><ComObjectRefRef RefId="{orid(4)}" /><ComObjectRefRef RefId="{orid(5)}" />
              </ParameterBlock>
{N.join(pages)}
            </Channel>
          </Dynamic>
        </ApplicationProgram>
      </ApplicationPrograms>
    </Manufacturer>
  </ManufacturerData>
</KNX>
'''
Path(__file__).with_name("Kanalfunktionen.share.xml").write_text(xml, encoding="utf-8")
print(f"Kanalfunktionen.share.xml geschrieben: {len(params)} Parameter, {len(kos)} KOs, "
      f"KO {0}..{KO_CH_BASE + CH * KO_CH_SIZE - 1} (relativ), Speicher {GLOBAL_OFF + 1} Byte")
