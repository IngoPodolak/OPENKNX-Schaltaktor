#!/usr/bin/env python3
"""Setzt die Kanalfunktionen (Modul SAX) in die ETS-Seiten von OFM-SwitchActuator ein, damit die ETS einen
einzigen Bereich "Schaltaktor" zeigt: Allgemein, Kanalzuordnung, dann je Kanal die Seite, die zur Funktion passt.

  python3 swa_einbinden.py <OFM-SwitchActuator/src> <app-Ordner>

- SwitchActuatorModule.share.xml: Seite "Kanalzuordnung" (Kanalfunktionen.zuordnung.xml) hinter "Allgemein"
- SwitchActuatorModule.templ.xml je Kanal, nach der wirksamen Funktion (Parameter SAX 004):
    Schaltkanal / Drehstrom L1  -> bisherige Schaltkanal-Seite, "Kanal aktiv" = 1 (Drehstrom mit Hinweis)
    Thermostat                  -> Thermostat-Seite, Schaltkanal aus
    Rollladen / Jalousie        -> Behang-Seite, Schaltkanal aus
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
    thermo, behang = inner(kanal, "Thermostat"), inner(kanal, "Behang")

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
    # Hinweis für Drehstrom oben in der Schaltkanal-Seite
    swa_block.insert(1, ind + f'  <choose ParamRefId="{EFF}"><when test="2"><ParameterSeparator Id="%AID%_PS-nnn" '
                     'Text="Drehstrom: Kanal %Z% (L1) und die zwei nächsten Kanäle (L2, L3) schalten gemeinsam mit den Einstellungen dieser Seite." '
                     'UIHint="Information" /></when></choose>')
    on = f'<Assign TargetParamRefRef="{ACTIVE}" Value="1" />'
    off = f'<Assign TargetParamRefRef="{ACTIVE}" Value="0" />'
    new = [ind + MARK,
           ind + f'<choose ParamRefId="{EFF}">',
           ind + '  <when test="0 2">', ind + "    " + on] + swa_block + [
           ind + '  </when>',
           ind + '  <when test="1">', ind + "    " + off, thermo, ind + '  </when>',
           ind + '  <when test="3 4">', ind + "    " + off, behang, ind + '  </when>',
           ind + '  <when test="5 6 7 8">', ind + "    " + off, ind + '  </when>',
           ind + '</choose>']
    L = L[:s0] + new + L[e0 + 1:]
    # Kanäle überall mit Zahlen 1-12 benennen (wie Tabelle, Front und Doku), nicht mit Buchstaben
    templ.write_text("\n".join(L).replace("%Z%", "%C%"), encoding="utf-8")
print("Kanalfunktionen in OFM-SwitchActuator eingesetzt")
