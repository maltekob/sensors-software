#!/usr/bin/env python3
# ============================================================================
#  WERKZEUG - NICHT TEIL DER FIRMWARE
#
#  Traegt das Feld outdoor_humidity nachtraeglich in die lokale InfluxDB ein,
#  fuer Messpunkte aus der Zeit vor dem 20.10.2026. Ab dann berechnet die
#  Firmware den Wert selbst und sendet ihn mit (siehe aussenfeuchte() in
#  airrohr-firmware.ino).
#
#  ACHTUNG: Schreibt in eine Datenbank. Ein Feld laesst sich nachtraeglich nur
#  entfernen, indem man die ganzen Punkte loescht oder die Serie verwirft -
#  beides nimmt auch die uebrigen Messwerte mit. Deshalb erst --probe laufen
#  lassen und das Ergebnis pruefen.
#
#  Aufruf:
#     python influx-aussenfeuchte-nachtragen.py --probe      nur rechnen
#     python influx-aussenfeuchte-nachtragen.py --schreiben  eintragen
# ============================================================================
"""Berechnet die Aussenluftfeuchte aus der Historie und traegt sie nach.

Der Rechenweg ist derselbe wie in der Firmware: Der Wasserdampfgehalt ist in
Gehaeuse und Ansaugkanal gleich, nur die Temperatur unterscheidet sich. Also
Dampfdruck vom BME280, Temperatur vom DHT22.

Nanosekunden sind Pflicht: InfluxDB hat die Zeitstempel beim Schreiben selbst
vergeben, sie liegen nicht auf vollen Sekunden. Wer mit Sekundenaufloesung
zurueckschreibt, legt neue Punkte neben die alten statt ihnen ein Feld
hinzuzufuegen.
"""
import argparse
import datetime
import json
import math
import sys
import urllib.parse
import urllib.request

HOST = 'http://192.168.178.48:8086'
DB = 'sensoren'
NODE = 'esp8266-11587316'          # 192.168.178.25, das Geraet mit DHT22
MESSUNG = 'feinstaub'

# Grenzen wie in der Firmware
MAX_DELTA_T = 10.0                 # AUSSENFEUCHTE_MAX_DELTA_T
T_MIN, T_MAX = -40.0, 85.0         # Messbereich des BME280 laut Datenblatt
DHT_MIN, DHT_MAX = -40.0, 80.0

TAGE_JE_SCHRITT = 2                # Abfragegroesse
ZEILEN_JE_SENDUNG = 5000           # Schreibgroesse


def abfrage(q, epoch='ns'):
    url = '%s/query?db=%s&epoch=%s&q=%s' % (HOST, DB, epoch, urllib.parse.quote(q))
    with urllib.request.urlopen(url, timeout=120) as r:
        d = json.loads(r.read().decode('utf-8'))
    reihen = d['results'][0].get('series')
    return reihen[0]['values'] if reihen else []


def schreibe(zeilen):
    url = '%s/write?db=%s&precision=ns' % (HOST, DB)
    daten = '\n'.join(zeilen).encode('utf-8')
    req = urllib.request.Request(url, data=daten, method='POST')
    with urllib.request.urlopen(req, timeout=120) as r:
        if r.status not in (200, 204):
            raise RuntimeError('HTTP %s' % r.status)


def saettigungsdampfdruck(t):
    """Magnus-Formel, dieselben Konstanten wie dew_point() in der Firmware."""
    return 6.112 * math.exp(17.62 * t / (243.12 + t))


def aussenfeuchte(t_bme, rh_bme, t_dht):
    """Gibt (Wert, umgerechnet) zurueck oder (None, False).

    Bildet nach, was aussenfeuchte() in der Firmware tut - einschliesslich des
    Rueckfalls auf den unveraenderten BME280-Wert, wenn der DHT22 nicht taugt.
    """
    if t_bme is None or rh_bme is None:
        return None, False
    if not (T_MIN <= t_bme <= T_MAX) or rh_bme < 0.0 or rh_bme > 100.0:
        return None, False
    if t_dht is None or not (DHT_MIN < t_dht < DHT_MAX) or abs(t_bme - t_dht) > MAX_DELTA_T:
        return rh_bme, False
    rh = rh_bme * saettigungsdampfdruck(t_bme) / saettigungsdampfdruck(t_dht)
    return (100.0 if rh > 100.0 else rh), True


def hole_zeitraum():
    a = abfrage("SELECT BME280_humidity FROM %s WHERE node='%s' ORDER BY time ASC LIMIT 1" % (MESSUNG, NODE))
    b = abfrage("SELECT BME280_humidity FROM %s WHERE node='%s' ORDER BY time DESC LIMIT 1" % (MESSUNG, NODE))
    if not a or not b:
        sys.exit('Keine Daten fuer %s gefunden.' % NODE)
    return int(a[0][0]), int(b[0][0])


def main():
    p = argparse.ArgumentParser()
    g = p.add_mutually_exclusive_group(required=True)
    g.add_argument('--probe', action='store_true', help='nur rechnen, nichts schreiben')
    g.add_argument('--schreiben', action='store_true', help='Werte eintragen')
    args = p.parse_args()

    von_ns, bis_ns = hole_zeitraum()
    print('Zeitraum: %s bis %s' % (
        datetime.datetime.fromtimestamp(von_ns / 1e9).strftime('%d.%m.%Y %H:%M'),
        datetime.datetime.fromtimestamp(bis_ns / 1e9).strftime('%d.%m.%Y %H:%M')))
    print('Modus:    %s\n' % ('PROBE - es wird nichts geschrieben' if args.probe else 'SCHREIBEN'))

    schritt = TAGE_JE_SCHRITT * 86400 * 10**9
    gesamt = umgerechnet = unveraendert = uebersprungen = geschrieben = 0
    vorhanden = 0
    beispiele = []
    puffer = []
    t = von_ns

    while t <= bis_ns:
        ende = min(t + schritt, bis_ns + 1)
        q = ("SELECT BME280_temperature, BME280_humidity, temperature, outdoor_humidity "
             "FROM %s WHERE node='%s' AND time >= %d AND time < %d" % (MESSUNG, NODE, t, ende))
        for zeile in abfrage(q):
            ts, t_bme, rh_bme, t_dht, vorhanden_wert = zeile
            gesamt += 1
            if vorhanden_wert is not None:
                vorhanden += 1          # schon vorhanden, nicht ueberschreiben
                continue
            wert, korrigiert = aussenfeuchte(t_bme, rh_bme, t_dht)
            if wert is None:
                uebersprungen += 1
                continue
            if korrigiert:
                umgerechnet += 1
            else:
                unveraendert += 1
            if len(beispiele) < 8 and korrigiert and abs(t_bme - t_dht) > 1.0:
                beispiele.append((int(ts), t_bme, rh_bme, t_dht, wert))
            puffer.append('%s,node=%s outdoor_humidity=%.2f %d' % (MESSUNG, NODE, wert, int(ts)))
            if len(puffer) >= ZEILEN_JE_SENDUNG:
                if args.schreiben:
                    schreibe(puffer)
                geschrieben += len(puffer)
                puffer = []
                print('  ... %d Punkte verarbeitet' % geschrieben, end='\r')
        t = ende

    if puffer:
        if args.schreiben:
            schreibe(puffer)
        geschrieben += len(puffer)

    print(' ' * 50, end='\r')
    print('Punkte gesamt:            %7d' % gesamt)
    print('  bereits vorhanden:      %7d  (unberuehrt gelassen)' % vorhanden)
    print('  uebersprungen:          %7d  (Sensorwerte unbrauchbar)' % uebersprungen)
    print('  umgerechnet:            %7d  (BME280-Dampfdruck bei DHT22-Temperatur)' % umgerechnet)
    print('  unveraendert uebernommen:%6d  (DHT22 nicht verwendbar)' % unveraendert)
    print('  %s: %7d' % ('zu schreiben' if args.probe else 'geschrieben', geschrieben))

    if beispiele:
        print('\nBeispiele mit deutlichem Temperaturunterschied:')
        print('  %-17s %8s %8s %8s %8s' % ('Zeit', 'T_BME', 'rF_BME', 'T_DHT', 'Aussen'))
        for ts, tb, rb, td, w in beispiele:
            print('  %-17s %7.2f° %7.2f%% %7.2f° %7.2f%%'
                  % (datetime.datetime.fromtimestamp(ts / 1e9).strftime('%d.%m. %H:%M:%S'), tb, rb, td, w))

    if args.probe:
        print('\nNichts geschrieben. Mit --schreiben erneut aufrufen, wenn das Ergebnis stimmt.')


if __name__ == '__main__':
    main()
