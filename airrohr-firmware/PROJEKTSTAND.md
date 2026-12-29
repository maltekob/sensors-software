# Projektstand

Stand **29.12.2026**. Diese Datei sagt, was läuft, was offen ist und wo es weitergeht. Wie die
Funktionen arbeiten, steht in den verlinkten Dateien. IDs, IP-Adressen und Kennwörter gehören nicht hierher.

## Geräte

| Gerät | Firmware | Zustand |
|---|---|---|
| **T100** (Bewässerung, zwei Bereiche) | `NRZ-2026-12-06-zisterne` | misst und sendet; beide Bereiche auf `0`, Winterpause |
| **Alte Box** (nur Feinstaub und Wetter) | `NRZ-2026-12-06-zisterne` | misst und sendet, Update per WLAN erprobt |
| **Station Detmold** | `NRZ-2026-12-06-zisterne` | misst und sendet, schreibt direkt in die InfluxDB |

Der Quelltext ist weiter als die Geräte: `NRZ-2026-12-29-zisterne` enthält zusätzlich den
API-Schlüssel für die openSenseMap. Sie ist gebaut, aber **noch auf keinem Gerät getestet**.

## Datenwege

- Alle drei Geräte senden an die openSenseMap.
- Die Station Detmold schreibt außerdem direkt in die InfluxDB auf dem QNAP im selben Netz.
- Die beiden anderen erreichen das QNAP nicht. Ihre Werte holt dort der Dienst
  [`qnap-osm2influx`](tools/qnap-osm2influx/LIESMICH.md) alle 5 Minuten von der openSenseMap ab.

## Offen

### 1. API-Schlüssel für die openSenseMap

Geräte einzeln, das nächste erst, wenn das vorige geprüft ist: alte Box, Station Detmold, zuletzt T100.

1. Version und Einstellungen notieren, dann `NRZ-2026-12-29-zisterne` flashen, ohne den Speicher zu löschen.
2. Prüfen: neue Version läuft, Einstellungen unverändert.
3. Schlüssel eintragen und prüfen wie in der
   [readme](../readme.md#opensensemap-mit-api-schlüssel-absichern) beschrieben.
4. *Enable authentication* in der openSenseMap **erst danach** einschalten. Vorher eingeschaltet,
   nimmt sie von der alten Firmware keine Werte mehr an.

Nimmt die openSenseMap trotz Schlüssel nichts an, zuerst HTTP-Code und Antworttext ansehen.
Die T100 nicht per WLAN flashen, solange der Empfang schlechter als −80 dBm ist (zuletzt −88 dBm).

### 2. T100 im Frühjahr

1. **Ventile richtig zuordnen:** Zurzeit vertauscht. Relais 1 (D5, rote Ader an `NO1`) öffnet den
   Schlauch zum 2. OG, Relais 2 (D7, schwarze Ader an `NO2`) den zum 1. OG. Bei gezogenem
   Netzstecker die rote und die schwarze Ader am Relais in der Elektronikbox tauschen. **Nicht in
   der Firmware ändern**, die Pinbelegung muss für alle Geräte gleich bleiben.
2. Beide Bereiche mit Luft prüfen (durchpusten), bevor Wasser angeschlossen wird.
3. Schlauch, LAN-Kabel und Sensoren im 2. OG einbauen.
4. WLAN verbessern, z. B. mit einem Repeater.
5. Wasserprobe unter Aufsicht. Bisher gab es nur Lufttests.
6. Erst danach die Automatik einschalten.

Kalibrierung: nass `250`, trocken `700`. In sehr nasser Erde lagen die Rohwerte zwischen 257 und 320.

### 3. Noch nicht geprüft

- `tools/flash-usb.py` als kompletter Durchlauf an einem echten Gerät, bisher nur mit Speicherabbildern
- Start von `osm2influx` nach einem Neustart des QNAP

## Entscheidungen, die gelten

- **Pinbelegung:** Bereich 1 = D5, Bereich 2 = D7. Ein Tausch per Firmware wurde am 29.12. zurückgenommen.
- **Speicheraufteilung:** `4m2m`, die offizielle Firmware nutzt `4m3m`. Deshalb auf Geräten mit
  offizieller Firmware nie direkt mit esptool flashen, sondern mit `pio run -e nodemcuv2 -t upload`.
- **`airrohr-cfg.h` nicht mit `airrohr-cfg.h.py` neu erzeugen**, neue Einstellungen in beiden Dateien von Hand ergänzen.
- **InfluxDB (Port 8086) nie ins Internet freigeben**, sie hat keine Anmeldung.
- **QNAP:** nur das Abbild `python:3.12-slim-bullseye` und `network_mode: host`, Gründe in der `docker-compose.yml`.
