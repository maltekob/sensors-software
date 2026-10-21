# BME280: Ausfall durch die I2C-Entsperrroutine

Beobachtet an beiden Geräten. Dieses Dokument hält Ursache, Beweislage und die
Korrektur vom 21.10.2026 fest. Es ersetzt die Fassungen vom 19. und 20.10.2026,
die zuerst eine Unterversorgung und dann „lauter Nullen“ aus einem blockierten Bus
als Ursache nannten. Beides traf nicht zu, siehe „Was die früheren Fassungen
falsch sahen“.

## Kurzfassung

Ursache ist ein **Softwarefehler**, der mit dem Update vom 11.10.2026 in die
Firmware kam (Commit `3f7ea86`, „Zweizonige Bewässerung und Absicherung für
Zisternenbetrieb“; in der Sicherung vom 24.07.2026 fehlt er noch): die Routine
`i2c_bus_entsperren()`.

Sie lief nach einer gestörten Messung und setzte am Ende mit
`digitalWrite(..., HIGH)` die **Ausgangsregister** von SDA (D3) und SCL (D4) auf
High. Der I2C-Treiber des ESP8266-Kerns zieht eine Leitung aber nur auf Low, indem
er ihren Ausgangstreiber einschaltet, und setzt dabei voraus, dass das Register Low
enthält. `pinMode()` und `Wire.begin()` setzen es nicht zurück. Nach dem ersten
Aufruf konnte der ESP8266 deshalb **keinen einzigen Takt mehr erzeugen**. Jede
Messung lief ohne Daten ab, und der Treiber rechnete daraus jedes Mal dieselben
Werte: **−141,86 °C, 591,51 hPa, 100 %**.

Ein Neustart über das Webinterface half nicht, erst das Trennen der Versorgung.
Behoben am 21.10.2026, Einzelheiten unter „Was die Firmware jetzt tut“.

## Verlauf

| Gerät | Beginn | Ende | beendet durch |
|---|---|---|---|
| `.25` (ChipId 11587316) | 17.10.2026 15:45 | 18.10.2026 16:35 | Gerät drei Stunden außer Betrieb, danach Neustart |
| `.92` (ChipId 14061978) | 19.10.2026 13:34 | 19.10.2026 20:03 | Trennen der Versorgung (zwei OTA-Neustarts vorher halfen nicht) |
| `.25` | 20.10.2026 16:31 | 21.10.2026 02:01 | Trennen der Versorgung („Reset Reason: Power On“); ein Neustart über das Webinterface um 01:51 half nicht |

Vor dem 11.10.2026 lief der BME280 an `.25` acht Wochen ohne einen einzigen
Ausfall, auch an Tagen mit über 40 °C im Gehäuse.

## Die Beweisführung

### 1. Die Werte stammen aus Übertragungen ohne Daten

Antwortet der Sensor nicht, liefert `Wire.read()` aus dem leeren Empfangspuffer −1.
Der Treiber prüfte das nicht und rechnete mit diesen Bytes weiter. Mit der
Kompensationsformel aus `bmx280_i2c.cpp` (typische Kalibrierwerte des Datenblatts):

| Inhalt der Datenregister | Temperatur | Feuchte |
|---|---|---|
| Übertragung ohne Daten (−1, also 0xFF…) | −140,9 °C | **100 %** |
| lauter Nullen | −140,9 °C | 0 % |

Gemessen wurden 100 %. Damit scheidet „lauter Nullen“ aus, und es bleibt die
Übertragung ohne Daten. Die Temperatur allein unterscheidet die beiden Fälle nicht.

### 2. Der Quelltext des ESP8266-Kerns 2.7.4

- `core_esp8266_si2c.cpp`: `SDA_LOW()` ist `GPES = (1 << pin)`, schaltet also nur
  den Ausgangstreiber ein. Das Ausgangsregister (`GPO`) wird nirgends beschrieben.
- `core_esp8266_wiring_digital.cpp`: `pinMode(..., INPUT_PULLUP)` lässt `GPO`
  unverändert, `digitalWrite(pin, HIGH)` setzt das Bit (`GPOS`).

Steht das Bit auf High, gibt der eingeschaltete Treiber High aus, und der Bus
bleibt stumm. Jede Übertragung endet mit „Adresse nicht quittiert“.

### 3. Der Prüfstand bildet das Feldverhalten nach

Nachgebildet auf Pegelebene: der I2C-Bus, ein BME280 als Slave, die GPIO-Register
des ESP8266 und dessen I2C-Treiber. Dagegen lief der unveränderte Code aus Treiber
und Firmware (`+` = Messrunde mit gültigem Wert):

| Szenario | alte Fassung | neue Fassung |
|---|---|---|
| eine einzige gestörte Lesung | `------------` dauerhaft | `++++++++++++` |
| … danach Neustart über das Webinterface | `------` | `++++++` |
| … danach Trennen der Versorgung | `++++++` | `++++++` |
| Slave hält SDA in einer Quittung fest | dauerhaft gestört | in derselben Runde frei |
| Slave hängt mitten im Senden (alle 2048 Lagen) | 1024 wieder frei | 2048 wieder frei |
| Sensor eine Zeit lang stumm, dann wieder da | bleibt gestört | findet ihn wieder |
| Start mit blockiertem Bus | nicht gefunden | gefunden |

Die alte Fassung zeigt genau das Bild aus dem Feld, einschließlich des
wirkungslosen Webinterface-Neustarts. Ob die Ausgangsregister einen
Software-Neustart des ESP8266 überstehen, ist nicht dokumentiert. Das Verhalten am
21.10. und der Prüfstand sprechen dafür. Die neue Firmware setzt sie beim Start
ausdrücklich zurück, es kommt darauf also nicht mehr an.

### 4. Der Zusammenhang mit den Updates

- Bis zum 11.10.2026 gab es keine Entsperrroutine. Eine gestörte Messung blieb
  folgenlos, die nächste Messung lief normal.
- Ab dem 11.10. (`3f7ea86`) lief die Routine, sobald eine Messung `NaN` lieferte.
  Ab dann hielt jede einzelne Störung bis zum Abschalten an.
- Ab dem 20.10. (`095bf92`) setzte die neue Plausibilitätsprüfung auch unplausible
  Werte auf `NaN`. Seitdem löste schon jede einzelne fehlerhafte Lesung die Routine
  aus.

Was die erste gestörte Messung jeweils auslöste, lässt sich nicht mehr feststellen.
Einzelne gestörte Übertragungen kommen auf einem I2C-Bus gelegentlich vor. Neu war
nur, dass die Firmware sie seit dem 11.10. in einen Dauerausfall verwandelte.

### 5. Ein zweiter Fehler in derselben Routine

Die STOP-Bedingung wurde erzeugt, ohne SCL vorher auf Low zu ziehen. Ein Slave,
der gerade ein Byte quittiert, hält SDA dann weiter fest, und neun Takte bringen
ihn genau wieder in diese Quittung. Auch dieser Fall wäre nie verheilt.

## Was die Firmware jetzt tut (21.10.2026)

- **Der Treiber prüft jede Übertragung** (`bmx280_i2c.cpp`). Scheitert eine, geben
  die Messfunktionen `NaN` zurück statt Unsinnswerte, und `i2cFehler()` nennt die
  Ursache: Adresse nicht quittiert, Daten nicht quittiert, Bus belegt oder zu wenige
  Bytes. Eine nicht lesbare Chip-Kennung ergibt keinen „BMP280“ mehr.
- **Die Entsperrroutine ist neu geschrieben.** Die Ausgangsregister bleiben Low,
  die Leitungen werden wie im Wire-Treiber nur über den Ausgangstreiber geschaltet.
  Sie gibt bis zu zehn Takte, jeden mit anschließendem STOP-Versuch, nach dem
  Verfahren der I2C-Spezifikation (UM10204, Abschnitt 3.1.16).
- **Rückholung statt bloßem `setSampling()`**: Nach einer gescheiterten Messung wird
  der Bus freigegeben und der Sensor vollständig neu initialisiert (Kennung,
  Soft-Reset, Kalibrierdaten, Messmodus), dann wird einmal neu gemessen.
- **Beim Start** werden die Ausgangsregister auf Low gesetzt und der Bus wird
  freigegeben, bevor nach dem Sensor gesucht wird.
- **Wird der Sensor nicht gefunden**, sucht die Firmware jede Minute erneut. Bisher
  blieb ein Fehlschlag beim Start bis zum nächsten Neustart bestehen.
- **Statusseite**, Abschnitt „Fehler“: Die Zeile „BMx280“ zeigt die Zahl der
  Rückholungen seit dem Start und den letzten Befund mit Uhrzeit.

Geprüft mit dem Prüfstand (siehe oben) und durch Übersetzen mit dem
ESP8266-Kern 2.7.4 und GCC 4.8.2, ohne Fehler und Warnungen.

## Vorgehen bei Wiederauftreten

1. **Statusseite ansehen**, Zeile „BMx280“. Eine einzelne Rückholung mit „Sensor
   wieder bereit“ ist der Normalfall einer gestörten Übertragung und braucht nichts.
2. **„Bus belegt, SDA war Low“** heißt: Ein Slave hing, die Routine hat ihn
   befreit.
3. **Bleibt „Sensor quittiert seine Adresse nicht“ über viele Minuten stehen**,
   antwortet der Chip selbst nicht mehr. Erst dann ist die Hardware dran: Spannung
   direkt am Sensormodul messen (siehe Vorfall vom 11.10.).

## Abgrenzung: der Vorfall vom 11.10.2026

Am 11.10.2026 wurde an `.92` ein **anderes** Fehlerbild beobachtet. Der Sensor
antwortete auf seine Adresse und lieferte die Chip-Kennung, nahm aber keine
Registerschreibzugriffe an. Am Sensormodul wurden 0,3 bis 2,5 V statt 3,3 V
gemessen, die Ursache war ein schadhafter Crimp-Kontakt. Das war tatsächlich eine
Versorgungsfrage.

## Was die früheren Fassungen falsch sahen

- **19.10.: „unzureichende Versorgung“.** Sie übertrug den Vorfall vom 11.10. auf die
  späteren Ausfälle. An der Hardware war aber nichts verändert worden.
- **20.10.: „lauter Nullen, blockierter Bus, heilt sich jetzt binnen eines
  Messzyklus“.** Nullen ergäben 0 % Feuchte, gemessen wurden 100 %. Die
  Plausibilitätsprüfung leitete die Werte in die fehlerhafte Entsperrroutine, die
  den Ausfall erst dauerhaft machte. Am 20.10. von 16:31 bis 02:01 heilte sich
  nichts. Auch der dort angeführte Software-Neustart vom 18.10. lässt sich nicht
  belegen: Das Gerät war von 16:35 bis 19:48 drei Stunden außer Betrieb.

## Bereinigung veröffentlichter Fehlwerte

Bereits hochgeladene Werte bleiben stehen, auch wenn die Firmware sie inzwischen
verwirft. Auf der openSenseMap waren das:

```
FgS 20 (.25)   3 x 1416 Werte   17.10.2026 13:45 - 18.10.2026 14:36 UTC
HaH 10 (.92)   3 x   35 Werte   19.10.2026 11:34 - 12:15 UTC
```

Betroffen waren jeweils Temperatur, Luftfeuchte und Luftdruck des BME280; DHT22,
Feinstaub, Bodenfeuchte und Pumpenstatus derselben Zeiträume waren in Ordnung und
mussten erhalten bleiben. Entfernt am 20.10.2026 mit
`opensensemap-messwerte-loeschen.ps1`, das die Zeitfenster und Sensor-IDs festhält.
Vom Ausfall am 20./21.10. wurde nichts veröffentlicht: Die Plausibilitätsprüfung
hielt die Werte zurück, es entstand nur eine Lücke.

Zu beachten: Der Box-Schlüssel genügt dafür nicht, er darf ausschließlich Messwerte
einliefern (die Schnittstelle antwortet sonst mit HTTP 403). Das Löschen verlangt
eine Anmeldung am Konto.
