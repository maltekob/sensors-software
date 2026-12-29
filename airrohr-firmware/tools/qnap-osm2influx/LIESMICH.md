# openSenseMap → InfluxDB auf dem QNAP

Geräte am Standort Haus am Hang erreichen die InfluxDB in Detmold nicht. Dieser Dienst läuft auf
dem QNAP, holt ihre Werte alle 5 Minuten von der openSenseMap ab und schreibt sie in die Datenbank
`sensoren`. Grafana zeigt sie unter demselben Gerätenamen (`node`) wie bisher.

- **Startet von selbst:** nach einem Neustart des QNAP und nach einem Absturz (`restart: always`).
- **Schließt Lücken:** Nach einem Ausfall holt er ab dem letzten gespeicherten Wert alles nach.
- **Keine Doppelten:** Wiederholtes Abholen überschreibt denselben Messpunkt.
- **Keine Freigaben nötig:** Er baut nur ausgehende Verbindungen auf. Port 8086 nie ins Internet freigeben.

Übertragen wird nur, was auf der openSenseMap steht, also z. B. keine WLAN-Stärke.

## Einrichten (einmalig, etwa 10 Minuten)

1. **Ordner anlegen:** In der *File Station* im freigegebenen Ordner `Container` den Ordner
   `osm2influx` anlegen und `osm2influx.py` und `stationen.json` hineinkopieren. Heißt der Ordner der
   Container Station anders, den Pfad unter `volumes` in `docker-compose.yml` anpassen.
2. **Container anlegen:** *Container Station → Anwendungen → Erstellen*, Name `osm2influx`, den Inhalt
   von `docker-compose.yml` einfügen, *Validieren*, *Erstellen*.
3. **Prüfen:** *Container → osm2influx → Protokolle*. Dort steht `Start: 2 Stationen …` und danach je
   Station die Zahl der übertragenen Punkte. Beim ersten Mal sind es viele (Nachholen).
4. **Grafana:** oben bei `node` das Gerät wählen.

Steht im Protokoll `FEHLER`, wird der Zeitraum beim nächsten Durchlauf wiederholt. Nur wenn es
stundenlang so bleibt, eingreifen.

## Station ergänzen

In `stationen.json` einen Block kopieren: `node` ist `esp8266-<Chip-ID>`, `box` und `sensoren` sind die
IDs von der openSenseMap, `seit` der früheste abzuholende Zeitpunkt. Danach den Container neu starten.
Geräte, die selbst in die InfluxDB schreiben, gehören nicht hinein.

## Entfernen

Anwendung in der Container Station löschen. Abgeholte Werte sind am Tag `quelle=opensensemap` zu
erkennen und lassen sich damit gezielt löschen:
`DELETE FROM feinstaub WHERE quelle='opensensemap'`
