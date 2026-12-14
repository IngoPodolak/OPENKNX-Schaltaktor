#!/usr/bin/env python3
"""Setzt die Kanalfunktionen (Modul SAX) in die ETS-Seiten von OFM-SwitchActuator ein, damit die ETS einen
einzigen Bereich "Schaltaktor" zeigt: Allgemein, Kanalzuordnung, dann je Kanal die Seite, die zur Funktion passt.

  python3 swa_einbinden.py <OFM-SwitchActuator/src> <app-Ordner>

- SwitchActuatorModule.share.xml: Seite "Kanalzuordnung" (Kanalfunktionen.zuordnung.xml) hinter "Allgemein"
- SwitchActuatorModule.templ.xml je Kanal, nach der wirksamen Funktion (Parameter SAX 004):
    Schaltkanal / Drehstrom L1  -> bisherige Schaltkanal-Seite + Unterseite "Erweitert", "Kanal aktiv" = 1
    Option "Nur messen" (Schalten, Drehstrom): Schaltfunktionen, Status, Verhalten, Treppenlicht, Szenen ausgegraut
    Thermostat                  -> Thermostat-Seite, Schaltkanal aus
    Antriebe (Rollladen, Jalousie, Raffstore, Markise, Vorhang, Leinwand, Fenster) -> Antriebsseite, Schaltkanal aus
    Ab-Kanal, L2, L3, unbenutzt -> keine Seite, Schaltkanal aus
  Die Auswahl "Kanalaktivität" und die festen Dreiergruppen des Schaltkanals entfallen (ergibt sich aus der Tabelle).
  Kanalnummern als Zahl (%C%) statt Buchstabe (%Z%).
Mehrfach aufrufen schadet nicht (Marke im Text).
"""
import re
import sys
from pathlib import Path

src, app = Path(sys.argv[1]), Path(sys.argv[2])
MARK = "<!-- SAX: Kanalfunktionen eingesetzt -->"
EFF = "%AID%_UP-40%CC%004_R-40%CC%00401"
ACTIVE = "%AID%_UP-%TT%%CC%002_R-%TT%%CC%00201"


def inner(text, tag):
    m = re.search(rf"<{tag}>\n(.*?)\n\s*</{tag}>", text, re.S)
    assert m, tag
    return m.group(1)


# ---- Seite Kanalzuordnung ----
share = src / "SwitchActuatorModule.share.xml"
s = share.read_text(encoding="utf-8")
if MARK not in s:
    block = inner((app / "Kanalfunktionen.zuordnung.xml").read_text(encoding="utf-8").replace(
        "<ChannelIndependentBlock>", "<ChannelIndependentBlock>\n").replace("</ChannelIndependentBlock>", "\n</ChannelIndependentBlock>"),
        "ChannelIndependentBlock")
    anchor = '              <op:include href="SwitchActuatorModule.templ.xml"'
    assert s.count(anchor) == 1
    s = s.replace(anchor, f"              {MARK}\n{block}\n{anchor}")
    share.write_text(s, encoding="utf-8")

# ---- Kanalseiten ----
templ = src / "SwitchActuatorModule.templ.xml"
t = templ.read_text(encoding="utf-8")
if MARK not in t:
    kanal = (app / "Kanalfunktionen.kanal.xml").read_text(encoding="utf-8")
    thermo, behang, zusatz, messen, drehstrom = (inner(kanal, n) for n in ("Thermostat", "Behang", "Zusatz", "Messen", "Drehstrom"))
    MO = "%AID%_UP-40%CC%058_R-40%CC%05801"
    ro_refs = set()

    # Kanalaktivität nicht mehr zeigen (wird zugewiesen)
    line = f'<ParameterRefRef RefId="{ACTIVE}" IndentLevel="1" HelpContext="%DOC%" />'
    assert t.count(line) == 1
    t = t.replace(line, "")
    # feste Dreiergruppen des Schaltkanals aus: Drehstrom kommt aus der Tabelle
    m = re.search(r'<!-- Sync switch -->\s*<ParameterRefRef RefId="%AID%_P-%TT%%CC%051_R-%TT%%CC%05101" />\s*'
                  r'<choose ParamRefId="%AID%_P-%TT%%CC%051_R-%TT%%CC%05101">.*?</choose>', t, re.S)
    assert m
    t = t[:m.start()] + '<Assign TargetParamRefRef="%AID%_P-%TT%%CC%052_R-%TT%%CC%05201" Value="0" /> <!-- Drehstrom über die Kanalzuordnung -->' + t[m.end():]

    # Schaltkanal-Seite nach Funktion
    L = t.split("\n")
    s0 = [i for i, l in enumerate(L) if 'Text="Kanal %Z%: {{0: ...}}"' in l and "<ParameterBlock" in l]
    assert len(s0) == 1
    s0 = s0[0]
    ind = L[s0][:len(L[s0]) - len(L[s0].lstrip())]
    e0 = [i for i in range(s0 + 1, len(L)) if L[i] == ind + "</ParameterBlock>"][0]
    swa_block = L[s0:e0 + 1]

    # Die Seite darf nicht von Kanalaktivität und Dreiergruppe abhängen (beide nur zugewiesen):
    # die beiden Abfragen ganz entfernen, ihr Inhalt bleibt stehen
    def unwrap(choose_line, keep_when):
        i = [k for k, l in enumerate(swa_block) if l.strip() == choose_line][0]
        ind = swa_block[i][:len(swa_block[i]) - len(swa_block[i].lstrip())]
        end = [k for k in range(i + 1, len(swa_block)) if swa_block[k] == ind + "</choose>"][0]
        body = swa_block[i + 1:end]
        out, k = [], 0
        while k < len(body):
            l = body[k]
            if l.startswith(ind + "  <when ") and not l.startswith(ind + "   "):
                w_end = [j for j in range(k + 1, len(body)) if body[j] == ind + "  </when>"][0]
                if l.strip() == keep_when:
                    out += body[k + 1:w_end]
                k = w_end + 1
            else:
                out.append(l)
                k += 1
        swa_block[i:end + 1] = out
    unwrap(f'<choose ParamRefId="{ACTIVE}">', '<when test=">0">')
    unwrap('<choose ParamRefId="%AID%_P-%TT%%CC%052_R-%TT%%CC%05201">', '<when test="0">')

    # "Nur messen": Schaltfunktionen, Treppenlicht und Szenen ausblenden, Messungen bleiben
    def find(pred, start=0):
        return [i for i in range(start, len(swa_block)) if pred(swa_block[i])][0]
    def readonly(lines):
        """Kopie zum Ausgrauen: Parameter über eine zweite Referenz (nur lesen), ohne Objekte, Tasten und Zuweisungen"""
        out = []
        for l in lines:
            st = l.strip()
            if st.startswith("<ComObjectRefRef") or st.startswith("<Button") or st.startswith("<Assign"):
                continue
            def sub(m):
                ro_refs.add((m.group(1), m.group(2)))
                return f'RefId="%AID%_{m.group(1)}-%TT%%CC%{m.group(2)}_R-%TT%%CC%{m.group(2)}02"'
            if st.startswith("<ParameterRefRef"):
                l = re.sub(r'RefId="%AID%_(U?P)-%TT%%CC%(\d{3})_R-%TT%%CC%\d{3}01"', sub, l)
            out.append(l)
        return out
    def wrap(a, b):  # Zeilen a..b-1: normal, bei "nur messen" ausgegraut
        part = swa_block[a:b]
        swa_block[a:b] = [f'<choose ParamRefId="{MO}"><when test="0">'] + part + ['</when><when test="1">'] + readonly(part) + ['</when></choose>']
    scen_choose = find(lambda l: '<choose ParamRefId="%AID%_UP-%TT%%CC%018_R-%TT%%CC%01801">' in l)
    ind_c = swa_block[scen_choose][:len(swa_block[scen_choose]) - len(swa_block[scen_choose].lstrip())]
    scen_end = find(lambda l: l == ind_c + "</choose>", scen_choose)
    wrap(scen_choose, scen_end + 1)
    meas_choose = find(lambda l: '<choose ParamRefId="%AID%_UP-%TT%%CC%053_R-%TT%%CC%05301">' in l)
    scen_param = find(lambda l: '<ParameterRefRef RefId="%AID%_UP-%TT%%CC%018_R-%TT%%CC%01801"' in l)
    wrap(scen_param, meas_choose)
    hw = find(lambda l: "<!-- HardwareVariantCanMeasure -->" in l and "<choose" in l)
    first = find(lambda l: 'Text="Schaltfunktionen"' in l)
    wrap(first, hw)
    # Seite "Erweitert" (Zwangsführung, Verknüpfung, Zähler, Laststrom) als Unterseite
    swa_block[-1:-1] = [zusatz, drehstrom]
    # Option "Nur messen" unter der Kanaldefinition
    nm = find(lambda l: '<ParameterRefRef RefId="%AID%_P-%TT%%CC%001_R-%TT%%CC%00101"' in l)
    swa_block[nm + 1:nm + 1] = [messen]
    # Hinweis für Drehstrom oben in der Schaltkanal-Seite
    swa_block.insert(1, ind + f'  <choose ParamRefId="{EFF}"><when test="2"><ParameterSeparator Id="%AID%_PS-nnn" '
                     'Text="Drehstrom: Kanal %Z% (L1) und die zwei nächsten Kanäle (L2, L3) schalten gemeinsam mit den Einstellungen dieser Seite." '
                     'UIHint="Information" /></when></choose>')
    # zwei Fassungen der Seite: Schaltkanal und Drehstrom, mit eigenen Objekt-Referenzen (01 = Schalt, 02 = Drehstrom),
    # damit die Objekte "Schalt 3: Büro Schalten" bzw. "Drehstrom 1: Pumpe Wirkleistung L2" heißen
    TITLE_OLD = 'Text="Kanal %Z%: {{0: ...}}"'
    schalt_block = [l.replace(TITLE_OLD, 'Text="Kanal %Z% Schalten: {{0:...}}"') for l in swa_block]
    ds_block = [re.sub(r'(<ComObjectRefRef RefId="%AID%_O-(?:%TT%|40)%CC%\d{3}_R-(?:%TT%|40)%CC%\d{3})01"', r'\g<1>02"',
                       l.replace(TITLE_OLD, 'Text="Kanal %Z% Drehstrom: {{0:...}}"').replace('<Button Id="%AID%_B-%TT%%CC%01"', '<Button Id="%AID%_B-%TT%%CC%02"')) for l in swa_block]
    # Messwerte des einzelnen Kanals entfallen bei Drehstrom (dafür L1/L2/L3/gesamt auf der Seite Drehstrom-Messwerte)
    ds_block = [l for l in ds_block if not re.search(r'<ComObjectRefRef RefId="%AID%_O-%TT%%CC%00[789]_R-', l)]
    on = f'<Assign TargetParamRefRef="{ACTIVE}" Value="1" />'
    off = f'<Assign TargetParamRefRef="{ACTIVE}" Value="0" />'
    new = [ind + MARK,
           ind + f'<choose ParamRefId="{EFF}">',
           ind + '  <when test="0 9">', ind + "    " + on] + schalt_block + [
           ind + '  </when>',
           ind + '  <when test="2">', ind + "    " + on] + ds_block + [
           ind + '  </when>',
           ind + '  <when test="1">', ind + "    " + off, thermo, ind + '  </when>',
           ind + '  <when test="3 4 10 11 12 13 14">', ind + "    " + off, behang, ind + '  </when>',
           ind + '  <when test="5 6 7 8">', ind + "    " + off, ind + '  </when>',
           ind + '</choose>']
    L = L[:s0] + new + L[e0 + 1:]
    # zweite Parameter-Referenzen (nur lesen) für die ausgegrauten Abschnitte
    endrefs = [i for i, l in enumerate(L) if l.strip() == "</ParameterRefs>"][0]
    L[endrefs:endrefs] = [f'              <ParameterRef Id="%AID%_{k}-%TT%%CC%{n}_R-%TT%%CC%{n}02" RefId="%AID%_{k}-%TT%%CC%{n}" Access="Read" />'
                          for k, n in sorted(ro_refs)]
    # Objekt-Referenzen des Schaltkanals: Text mit Funktion, Kanal und Name, dazu die Drehstrom-Fassung
    out = []
    for l in L:
        m = re.match(r'(\s*)<ComObjectRef Id="(%AID%_O-%TT%%CC%\d{3})_R-%TT%%CC%(\d{3})01" RefId="([^"]+)" Text="\{\{0:SA %[CZ]%\}\}: ([^"]+)" (TextParameterRefId="[^"]+") />', l)
        if not m:
            out.append(l)
            continue
        sp, oid, n, ref, txt, tp = m.groups()
        out.append(f'{sp}<ComObjectRef Id="{oid}_R-%TT%%CC%{n}01" RefId="{ref}" Text="Schalt %Z%: {{{{0:}}}} {txt}" FunctionText="Schalt %Z%" {tp} />')
        out.append(f'{sp}<ComObjectRef Id="{oid}_R-%TT%%CC%{n}02" RefId="{ref}" Text="Drehstrom %Z%: {{{{0:}}}} {txt}" FunctionText="Drehstrom %Z%" {tp} />')
    assert sum('Text="Schalt %Z%:' in l for l in out) >= 9
    L = out
    # Objektblock 100 je Kanal (Kanal n = n00..n99): unsichtbares Reserve-Objekt %K99% legt die Blockgröße fest
    ct = [i for i, l in enumerate(L) if l.strip() == "<ComObjectTable>"]
    assert len(ct) == 1
    L.insert(ct[0] + 1, '              <ComObject Id="%AID%_O-%TT%%CC%099" Name="Ch%C%Reserve" Number="%K99%" ObjectSize="1 Bit" Text="Reserve" FunctionText="Reserve" ReadFlag="Disabled" WriteFlag="Disabled" CommunicationFlag="Disabled" TransmitFlag="Disabled" UpdateFlag="Disabled" ReadOnInitFlag="Disabled" DatapointType="DPST-1-1" />')
    # Kanäle überall mit Zahlen 1-12 benennen (wie Tabelle, Front und Doku), nicht mit Buchstaben
    templ.write_text("\n".join(L).replace("%Z%", "%C%"), encoding="utf-8")
print("Kanalfunktionen in OFM-SwitchActuator eingesetzt")
