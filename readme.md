# airRohr mit Bodenfeuchte und Bewässerung aus der Zisterne

Dieser Fork erweitert die [airRohr-Firmware von Sensor.Community](https://github.com/opendata-stuttgart/sensors-software)
um **Bodenfeuchtemessung** und eine **Pumpensteuerung für zwei Bewässerungsbereiche**.
Die Steuerung ist für den unbeaufsichtigten Betrieb aus einem begrenzten Wasservorrat
abgesichert. Feinstaub- und Wettersensoren funktionieren weiter wie im Original.
Die Weboberfläche ist deutsch.

Der Code liegt im Branch `zisternenbetrieb`, Ordner [`airrohr-firmware/`](airrohr-firmware/).
Was läuft und was offen ist, steht im [Projektstand](airrohr-firmware/PROJEKTSTAND.md).

## Funktionen

- **Bodenfeuchte** mit kapazitiven Sensoren (HW-390): einer direkt an A0 oder bis zu acht
  über einen Multiplexer 74HC4051, verteilt auf Bereich 1 und Bereich 2.
- **Zwei Pumpen** über ein Low-aktives Relaismodul. Die Automatik arbeitet mit einer
  Ein- und einer Ausschaltschwelle je Bereich, begrenzter Laufzeit am Stück, Sickerpause
  sowie einem Stunden- und einem Tagesbudget. Der Handbetrieb schaltet nach einer
  einstellbaren Zeit selbst ab.
- **Trockenlauferkennung:** Nach jedem Lauf wird geprüft, ob die Bodenfeuchte gestiegen ist.
  Steigt sie gar nicht, wird der Bereich gesperrt (leere Zisterne, unterbrochene Leitung,
  defekte Pumpe). Ein nur zu geringer Anstieg löst lediglich eine Warnung aus.
  Einzelheiten stehen in [ZISTERNENBETRIEB.md](airrohr-firmware/ZISTERNENBETRIEB.md).
- **Außenluftfeuchte:** Sind BME280 und DHT22 beide aktiv, wird sie aus dem Dampfdruck des
  BME280 und der Temperatur des DHT22 berechnet. Das ist sinnvoll, wenn der BME280 im
  wärmeren Gehäuse sitzt.
- **Werteseite** mit Aktualisierung alle 5 s, Pumpenzustand und Warnungen.
- **Datenziele:** Sensor.Community, openSenseMap (auch Bodenfeuchte, Pumpenzustand und
  Außenluftfeuchte), InfluxDB. Ein passendes Grafana-Dashboard liegt bei.
- **Firmware-Update per WLAN** (ArduinoOTA), nur mit gesetztem Passwort.
- **Automatische Updates sind abgeschaltet.** Sonst würde das Gerät die Original-Firmware
  laden und die Bewässerung wäre weg.

## Anschlüsse (NodeMCU v2, ESP8266)

| Pin | Belegung |
|---|---|
| A0 | Bodenfeuchte: Sensor direkt oder Ausgang Z des 74HC4051 |
| D0, D6, D8 | Multiplexer S0, S1, S2 (nur bei mehr als einem Sensor; /EN an GND) |
| D5 | Relais Pumpe 1 (Low-aktiv) |
| D7 | Relais Pumpe 2 (Low-aktiv), **gemeinsam mit DHT22 und DS18B20** |
| D3, D4 | I2C: SDA, SCL (z. B. BME280) |
| D1, D2 | Feinstaubsensor SDS011 (wie im Original) |

D7 kann nur eine Aufgabe übernehmen. Mit DHT22 oder DS18B20 gibt es keinen Bereich 2 und
nur einen Bodenfeuchtesensor ohne Multiplexer. Die Konfigurationsseite verhindert
unzulässige Kombinationen.

Ein Beispielaufbau in einer Abzweigdose OBO T100 mit Netzliste, Kabelsatz und
Verdrahtungsplan liegt in [`airrohr-firmware/doc/T100/`](airrohr-firmware/doc/T100/LIESMICH.md).

## Installieren

### Fertige Firmware

Die Datei `airrohr-zisterne-nodemcuv2-de.bin` steht unter
[Releases](https://github.com/maltekob/sensors-software/releases/latest).

> **Läuft auf dem Gerät schon eine airRohr-Firmware?** Dann nicht direkt mit esptool flashen,
> sondern wie unter [Selbst bauen](#selbst-bauen). Die offizielle Firmware speichert WLAN und
> Einstellungen an einer anderen Stelle. Nur dieser Weg sichert das Gerät und nimmt sie mit.

Ein **neues, leeres** Gerät lässt sich direkt mit
[esptool](https://github.com/espressif/esptool) flashen:

```
pip install esptool
python -m esptool --port COM3 write_flash 0x0 airrohr-zisterne-nodemcuv2-de.bin
```

(`COM3` durch den eigenen Port ersetzen, unter Linux z. B. `/dev/ttyUSB0`.)

### Selbst bauen

**Unter Windows mit VS Code:** Ein Skript richtet Git, VS Code und PlatformIO ein und legt
eine Desktop-Verknüpfung an, siehe [INSTALLATION.md](airrohr-firmware/INSTALLATION.md).

Mit [PlatformIO](https://platformio.org/) auf der Kommandozeile:

```
git clone -b zisternenbetrieb https://github.com/maltekob/sensors-software.git
cd sensors-software/airrohr-firmware
pio run -e nodemcuv2 -t upload
```

Das Hochladen läuft über [`tools/flash-usb.py`](airrohr-firmware/tools/flash-usb.py). Es sichert
zuerst den ganzen Speicher nach `airrohr-sicherungen` im Benutzerordner, übernimmt WLAN und
Einstellungen und prüft den Start. Bei der Umstellung von der offiziellen Firmware schaltet es das
automatische Update ab, das sonst wieder die offizielle Firmware einspielen würde, und lässt die
Bewässerung ausgeschaltet. Die Sicherungen enthalten das WLAN-Passwort und gehören nicht ins Repository.

Findet es keine lesbaren Einstellungen, bricht es ab, ohne etwas zu schreiben. Dann im Ordner
`airrohr-firmware` nach dem Bauen eine der beiden Möglichkeiten wählen:

```
python tools/flash-usb.py --neu                                   (als neues Gerät einrichten)
python tools/flash-usb.py --einstellungen-aus <Sicherung.bin>     (aus einer Sicherung übernehmen)
```

Unter Windows ist `python` hier `%USERPROFILE%\.platformio\penv\Scripts\python.exe`.

### Wenn das Flashen über USB scheitert

- **I2C-Modul an D3 abziehen.** D3 ist GPIO0, und der Pull-up eines BME280 verhindert
  den Download-Modus. esptool meldet dann „Failed to connect“, obwohl Kabel und Treiber
  in Ordnung sind.
- Manche NodeMCU mit CH340-Nachbau öffnen den COM-Port unter Windows nur mit einem älteren
  Treiber (3.5). Neuere Versionen erkennen das Board zwar, scheitern aber beim Öffnen des Ports.

### Später per WLAN

Unter *Konfiguration → Weitere Einstellungen* ein Passwort für das Firmware-Update per WLAN setzen, dann:

```
set OTA_HOST=<IP des Geräts>
set OTA_PASSWORD=<dasselbe Passwort>
pio run -e nodemcuv2_ota -t upload
```

## Einrichten

1. Beim ersten Start öffnet das Gerät den WLAN-Zugangspunkt `airRohr-<Chip-ID>`.
   Damit verbinden, im Browser `192.168.4.1` aufrufen und das eigene WLAN eintragen.
2. Unter *Konfiguration → Sensoren* den Bodenfeuchtesensor einschalten.
   Im Reiter *Bodenfeuchte* die Anzahl der Sensoren je Bereich als `x;y` eintragen
   (zusammen höchstens 8).
3. **Kalibrieren:** Den Rohwert jedes Sensors an trockener Luft und in Wasser ablesen.
   Er steht auf der Werteseite als `[roh …]` vor dem Prozentwert. Den *Trocken*-Wert etwas **über** den
   Luftwert setzen, den *Nass*-Wert etwas unter den Wasserwert.
   Ein zu niedriger Trocken-Wert ist tückisch: Der Sensor fällt dann genau bei
   trockenem Boden aus der Bewertung, und die Automatik wässert nicht.
4. Schwellen und Laufzeiten prüfen. Die Vorgaben sind vorsichtig gewählt:

| Einstellung | Vorgabe |
|---|---|
| Pumpe ein unter / aus über | 58 % / 70 % |
| Laufzeit am Stück, danach Sickerpause | 1 min, 5 min |
| Höchstlaufzeit Automatik | 2 min je Stunde, 30 min je 24 h |
| Handbetrieb schaltet ab nach | 15 min |
| Sperre nach Laufzeit ohne Feuchteanstieg | 5 min |
| geforderter Anstieg je Lauf | 3 Prozentpunkte |

### openSenseMap mit API-Schlüssel absichern

Ab Version `NRZ-2026-12-29-zisterne`, noch nicht an einem Gerät getestet.

Ohne Anmeldung kann jeder, der die öffentlichen IDs kennt, Werte in eine Station schreiben. Mit
Schlüssel geht das nur noch mit dem eigenen Gerät. Jede Station hat ihren eigenen. **Reihenfolge
einhalten**, sonst nimmt die openSenseMap keine Werte mehr an:

1. In der openSenseMap den API-Schlüssel der Station kopieren.
2. Am Gerät unter *Konfiguration → APIs* bei *openSenseMap API-Schlüssel* einfügen und speichern.
   Danach steht dort „gesetzt“, der Schlüssel selbst wird nie angezeigt. Leer lassen heißt
   unverändert, ein einzelnes `-` löscht ihn.
3. Etwa 5 Minuten warten und prüfen, ob weiter Werte ankommen.
4. Erst dann in der openSenseMap die Anmeldung (*Enable authentication*) einschalten und noch einmal
   prüfen. Kommt nichts mehr an, dort wieder ausschalten.

## Grenzen

Der Trockenlaufschutz in der Software erkennt eine leere Zisterne erst, nachdem die Pumpe
schon trocken gelaufen ist. Die Sperren liegen im RAM und überleben keinen Neustart.
**Ein Schwimmerschalter, der die Pumpe direkt vom Strom trennt, bleibt der eigentliche
Schutz.** Arbeiten an 230 V nur mit entsprechender Fachkenntnis.

## Weitere Dateien in `airrohr-firmware/`

| Datei | Inhalt |
|---|---|
| [PROJEKTSTAND.md](airrohr-firmware/PROJEKTSTAND.md) | Stand der Geräte, offene Punkte, nächste Schritte |
| [ZISTERNENBETRIEB.md](airrohr-firmware/ZISTERNENBETRIEB.md) | Absicherung der Pumpensteuerung im Detail |
| [BME280-AUSFALL.md](airrohr-firmware/BME280-AUSFALL.md) | Ausfall des BME280 bei unzureichender Versorgung |
| `grafana-dashboard-bewaesserung.json` | Grafana-Dashboard für die InfluxDB-Daten |
| [`tools/qnap-osm2influx/`](airrohr-firmware/tools/qnap-osm2influx/LIESMICH.md) | Dienst für ein QNAP: holt Werte von der openSenseMap in die InfluxDB |
| `influx-aussenfeuchte-nachtragen.py` | Außenluftfeuchte nachträglich in die InfluxDB schreiben |
| `opensensemap-messwerte-loeschen.ps1` | Fehlwerte von der openSenseMap löschen (eigene IDs eintragen) |

## Lizenz

GPL-3.0 wie das Original, siehe [LICENSE.md](airrohr-firmware/LICENSE.md).

---

# Original-README (Sensor.Community)

firmware master branch: [![Build Status](https://github.com/opendata-stuttgart/sensors-software/actions/workflows/airohr-firmware.yml/badge.svg?branch=master)](https://github.com/opendata-stuttgart/sensors-software/actions/workflows/airohr-firmware.yml?query=branch%3Amaster)  
firmware beta branch: [![Build Status](https://github.com/opendata-stuttgart/sensors-software/actions/workflows/airohr-firmware.yml/badge.svg?branch=beta)](https://github.com/opendata-stuttgart/sensors-software/actions/workflows/airohr-firmware.yml?query=branch%3Abeta)

# Software for Sensor.Community / Luftdaten.Info Sensor

## airrohr-firmware

The maintained main firmware for the Sensor.Community / Luftdaten.Info Sensor. 

## airrohr-update-loader

A transitional firmware which will look for a firmware file
stored on SPIFFS to replace itself with for next reboot
or do an endless loop of panic LED blinking if this fails.

This allows to do an Over-the-air (OTA) procedure on setups
that have a 1M/3M split layout (rather the more modern 2M/2M)
for firmwares larger than 512k (up to ~ 740k).

# Directories 

* BeginnersGuide	Beginners guide to ESP programming with Arduino code
* airrohr-....          currently used versions (2017-05-23+)
* airrohr-update-...	currently used for OTA (2019-08-30+)
* apiclients	clients for the dusti API and other APIs
* arduino	native arduino code
* esp8266-lua	nodemcu firmware code, lua scripts (not maintained after change to arduino)
* esp8266-arduino	programming esp8266 with arduino code/IDE
* r-scripts	sensor data analysis with R
* schematics	frizzing schematics (not updated, 2016-03-01)

# Development

The development is done in the beta branch.
