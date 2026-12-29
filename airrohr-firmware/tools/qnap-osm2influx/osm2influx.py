#!/usr/bin/env python3
"""Holt Messwerte von der openSenseMap ab und schreibt sie in eine InfluxDB 1.x.

Fuer Geraete, die die InfluxDB nicht direkt erreichen (anderer Standort). Laeuft als
Dauerdienst auf dem Rechner mit der Datenbank, siehe LIESMICH.md. Nur Standardbibliothek.

Luecken: Der Stand steht in der Datenbank selbst. Nach Stromausfall, Neustart oder
Internetausfall wird ab dem letzten Wert nachgeholt. Jeder Punkt traegt den Zeitstempel
der openSenseMap, mehrfaches Abholen ueberschreibt ihn also, statt ihn zu verdoppeln.
Abgeholte Punkte tragen das Tag quelle=opensensemap und lassen sich daran erkennen.

  python osm2influx.py            Dauerbetrieb
  python osm2influx.py --einmal   ein Durchlauf
  python osm2influx.py --probe    nur lesen und anzeigen, nichts schreiben
"""
import datetime
import json
import math
import os
import re
import sys
import time
import urllib.error
import urllib.parse
import urllib.request

INFLUX = os.environ.get("INFLUX_URL", "http://127.0.0.1:8086").rstrip("/")
DB = os.environ.get("INFLUX_DB", "sensoren")
OSM = os.environ.get("OSM_URL", "https://api.opensensemap.org").rstrip("/")
PAUSE = int(os.environ.get("PAUSE_SEKUNDEN", "300"))
STATIONEN = os.environ.get("STATIONEN", os.path.join(os.path.dirname(os.path.abspath(__file__)), "stationen.json"))
LEBENSZEICHEN = os.environ.get("LEBENSZEICHEN", "/tmp/osm2influx.ok")

MESSUNG = "feinstaub"
QUELLE = "opensensemap"
SCHRITT = 7 * 86400000        # je Anfrage 7 Tage, die openSenseMap liefert hoechstens 10000 Werte
HOECHSTZAHL = 10000
UEBERLAPPUNG = 2 * 3600000    # verspaetet eingetroffene Werte noch mitnehmen
ABSTAND_DIREKT = 60000        # dieselbe Sendung nicht doppelt, wenn das Geraet auch direkt schreibt


def melde(text):
    print(datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M:%S UTC ") + text, flush=True)


def zeit_ms(text):
    """'2026-12-25 23:07:03.221+00' und '2026-12-25T23:07:03.221Z' -> Millisekunden."""
    m = re.match(r"(\d{4}-\d\d-\d\d)[T ](\d\d:\d\d:\d\d)(?:\.(\d+))?(?:Z|\+00(?::?00)?)$", text)
    if not m:
        raise ValueError("unbekannte Zeitangabe: %r" % text)
    t = datetime.datetime.strptime(m.group(1) + m.group(2) + "+0000", "%Y-%m-%d%H:%M:%S%z")
    return int(t.timestamp()) * 1000 + int(((m.group(3) or "") + "000")[:3])


def iso(ms):
    t = datetime.datetime.fromtimestamp(ms // 1000, datetime.timezone.utc)
    return t.strftime("%Y-%m-%dT%H:%M:%S") + ".%03dZ" % (ms % 1000)


def hole_json(url):
    anfrage = urllib.request.Request(url, headers={"User-Agent": "osm2influx/1.0"})
    with urllib.request.urlopen(anfrage, timeout=60) as r:
        return json.loads(r.read().decode("utf-8"))


def influx_letzter(node, bedingung):
    q = "SELECT * FROM \"%s\" WHERE \"node\"='%s' AND %s ORDER BY time DESC LIMIT 1" % (MESSUNG, node, bedingung)
    d = hole_json(INFLUX + "/query?" + urllib.parse.urlencode({"db": DB, "epoch": "ms", "q": q}))
    ergebnis = d["results"][0]
    if "error" in ergebnis:
        raise RuntimeError("InfluxDB: " + ergebnis["error"])
    reihen = ergebnis.get("series")
    return reihen[0]["values"][0][0] if reihen else None


def influx_schreibe(zeilen):
    for i in range(0, len(zeilen), 2000):
        anfrage = urllib.request.Request(INFLUX + "/write?" + urllib.parse.urlencode({"db": DB, "precision": "ms"}),
                                         data="\n".join(zeilen[i:i + 2000]).encode("utf-8"), method="POST")
        with urllib.request.urlopen(anfrage, timeout=60) as r:
            if r.status != 204:
                raise RuntimeError("InfluxDB: HTTP %d" % r.status)


def osm_werte(box, sensor, von, bis):
    """Alle Werte eines Sensors im Zeitraum; teilt ihn, falls die Hoechstzahl erreicht ist."""
    d = hole_json("%s/boxes/%s/data/%s?%s" % (OSM, box, sensor, urllib.parse.urlencode(
        {"from-date": iso(von), "to-date": iso(bis), "format": "json"})))
    if not isinstance(d, list):
        raise RuntimeError("openSenseMap: unerwartete Antwort")
    if len(d) >= HOECHSTZAHL and bis - von > 60000:
        mitte = (von + bis) // 2
        return osm_werte(box, sensor, von, mitte) + osm_werte(box, sensor, mitte, bis)
    werte = []
    for zeile in d:
        try:
            wert = float(zeile["value"])
        except (TypeError, ValueError):
            continue
        if math.isfinite(wert):
            werte.append((zeit_ms(zeile.get("time") or zeile["createdAt"]), wert))
    return werte


def hole_station(st, schreiben):
    """Ein Durchlauf fuer eine Station; liefert die Zahl der uebertragenen Punkte."""
    eigener = influx_letzter(st["node"], "\"quelle\"='%s'" % QUELLE)
    direkt = influx_letzter(st["node"], "\"quelle\"=''")

    if eigener is not None and schreiben:
        # Nicht /boxes/<ID> abfragen: Diese Uebersicht hinkt bis zu einer Stunde nach (gemessen
        # am 29.12.2026: 55 min), neue Werte wuerden so lange uebersehen.
        sensoren = hole_json("%s/boxes/%s/sensors?count=1" % (OSM, st["box"]))["sensors"]
        neueste = [zeit_ms(s["lastMeasurement"]["createdAt"]) for s in sensoren
                   if isinstance(s.get("lastMeasurement"), dict) and s["lastMeasurement"].get("createdAt")]
        if neueste and max(neueste) <= eigener:
            return 0

    von = zeit_ms(st["seit"])
    if eigener is not None:
        von = max(von, eigener - UEBERLAPPUNG)
    if direkt is not None:
        von = max(von, direkt + ABSTAND_DIREKT)
    jetzt = int(time.time() * 1000)

    anzahl = 0
    while von < jetzt:
        bis = min(von + SCHRITT, jetzt)
        punkte = {}
        # Scheitert ein Sensor, wird der ganze Zeitraum verworfen und spaeter wiederholt.
        # Sonst entstuende eine Luecke, die niemand mehr schliesst.
        for feld, sensor in st["sensoren"].items():
            for t, wert in osm_werte(st["box"], sensor, von, bis):
                punkte.setdefault(t, {})[feld] = wert
            time.sleep(0.2)
        zeilen = ["%s,node=%s,quelle=%s %s %d" % (MESSUNG, st["node"], QUELLE, ",".join(
            "%s=%r" % (feld, wert) for feld, wert in sorted(punkte[t].items())), t) for t in sorted(punkte)]
        if schreiben and zeilen:
            influx_schreibe(zeilen)
        if not schreiben and zeilen:
            melde("%s: %s bis %s, %d Punkte, letzter: %s" % (st["name"], iso(min(punkte)), iso(max(punkte)),
                                                           len(zeilen), zeilen[-1]))
        anzahl += len(zeilen)
        von = bis
    return anzahl


def lies_stationen():
    with open(STATIONEN, encoding="utf-8") as f:
        stationen = json.load(f)
    for st in stationen:
        if not re.fullmatch(r"[A-Za-z0-9_-]+", st["node"]):
            raise ValueError("node ungueltig: %r" % st["node"])
        for wort in [st["box"], *st["sensoren"], *st["sensoren"].values()]:
            if not re.fullmatch(r"[A-Za-z0-9_]+", wort):
                raise ValueError("ID oder Feldname ungueltig in %s: %r" % (st["name"], wort))
        zeit_ms(st["seit"])
    return stationen


def durchlauf(stationen, schreiben=True):
    gut = True
    for st in stationen:
        try:
            n = hole_station(st, schreiben)
            if n:
                melde("%s: %d Punkte %s" % (st["name"], n, "uebertragen" if schreiben else "waeren zu uebertragen"))
        except Exception as e:  # eine gestoerte Station darf den Dienst und die anderen nicht anhalten
            gut = False
            melde("%s: FEHLER %s: %s - wird nachgeholt" % (st["name"], type(e).__name__, e))
    return gut


def main():
    stationen = lies_stationen()
    if "--probe" in sys.argv:
        sys.exit(0 if durchlauf(stationen, schreiben=False) else 1)
    if "--einmal" in sys.argv:
        sys.exit(0 if durchlauf(stationen) else 1)
    melde("Start: %d Stationen, alle %d s nach %s/%s" % (len(stationen), PAUSE, INFLUX, DB))
    while True:
        if durchlauf(stationen):
            with open(LEBENSZEICHEN, "w") as f:
                f.write("ok")
        time.sleep(PAUSE)


if __name__ == "__main__":
    main()
