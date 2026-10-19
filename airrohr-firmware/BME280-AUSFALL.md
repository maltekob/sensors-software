# BME280: Ausfall bei unzureichender Versorgung

Beobachtet am Gerät `192.168.178.92` (ChipId 14061978) am 11.10.2026 und erneut am
19.10.2026. Dieses Dokument hält den Verlauf, die Beweislage und das Vorgehen fest,
damit die Fehlersuche beim nächsten Mal nicht wieder bei der Software beginnt.

## Kurzfassung

Ein BME280 mit grenzwertiger Versorgungsspannung **antwortet weiterhin auf dem
I2C-Bus**, liefert aber falsche Registerinhalte. Das sieht aus der Ferne wie ein
Softwarefehler aus und ist keiner. Ein Software-Neustart des ESP8266 behebt es
nicht, ein Aus- und Einschalten schon.

## Verlauf am 19.10.2026

Werte aus der lokalen InfluxDB, Gerät `esp8266-14061978`:

```
13:33:22   T=21.75 °C   rF=48.9 %   p=101313 Pa     letzter brauchbarer Wert
13:34:26   T=-147.37    rF=100      p=59550.63      Beginn der Störung
...        identisch wiederholt über acht Messungen
13:41:56   T=-147.37    rF=100      p=59550.63
13:42      Neustart durch OTA-Update
ab 13:44   T=-128       rF=-1       p=-1            Fehlerwerte der Firmware
14:15      Neustart durch OTA-Update                weiterhin als BMP280 erkannt
20:03      Neustart durch Trennen der Versorgung    wieder BME280, Werte korrekt
```

Drei Stufen, jede für sich aussagekräftig:

**Stufe 1 – unbrauchbare Kalibrierdaten.** Die acht Messungen ab 13:34 sind
untereinander **identisch**. Ein arbeitender Sensor liefert streuende Werte; hier
wurde achtmal derselbe eingefrorene Registerinhalt gelesen. Die −147,37 °C sind
**kein** Fehlerwert der Firmware – der wäre −128,0 (siehe `fetchSensorBMX280()`).
Der Chip wurde also gelesen und lieferte Unsinn.

**Stufe 2 – falsche Chip-Kennung.** Nach dem nächsten Neustart erkannte die
Firmware einen BMP280 statt eines BME280 und schaltete die Luftfeuchte ab. Ursache
ist die Reihenfolge in `bmx280_i2c.cpp`:

```c
_sensorID = read8(BMX280_REGISTER_CHIPID);          // zuerst gelesen
if (_sensorID != BMP280_SENSOR_ID && ...) return false;
write8(BMX280_REGISTER_SOFTRESET, 0xB6);            // Reset erst danach
```

Die Kennung wird **vor** dem Soft-Reset gelesen und dann festgehalten. Statt
`0x60` (BME280) kam `0x58` (BMP280) zurück – ein gültiger Wert, also lief die
Initialisierung durch. Die beiden Kennungen unterscheiden sich in drei Bits, nicht
in einem: Das spricht gegen eine einzelne Störung auf der Leitung und für einen
Chip, der insgesamt nicht sauber arbeitete.

**Stufe 3 – gar keine Messung.** Zuletzt lieferten auch Temperatur und Druck NaN,
die Werteseite zeigte nur noch `-`.

## Warum es kein Softwarefehler ist

Der entscheidende Hinweis ist, **womit** der Sensor zurückkam:

| Art des Neustarts | Wirkung |
|---|---|
| Software-Neustart (OTA, `/reset`) | keine |
| Trennen der Versorgung | behoben |

Ein Software-Reset des ESP8266 schaltet die 3,3 V am Sensor nicht ab, der Chip
behält seinen Zustand. Der Soft-Reset in `init()` setzt nur Register zurück, nicht
die Versorgung. Nur ein echtes Ab- und Anschalten hat geholfen – das grenzt die
Ursache auf die Stromversorgung des Sensors ein.

Am 11.10.2026 ließ sich dasselbe Bild auf einen schadhaften Crimp-Kontakt der
VCC-Leitung zurückführen; gemessen wurden dort 0,3 bis 2,5 V statt 3,3 V. Ein
unterversorgter BME280 zieht sich über die Schutzdioden an SDA und SCL Strom aus
den Pull-ups. Das reicht für ein Adress-ACK und für Lesezugriffe, nicht für eine
Messung oder für verlässliche Registerinhalte.

## Vorgehen bei Wiederauftreten

1. **Spannung direkt am Sensormodul messen**, nicht am Mikrocontroller. Am besten
   während der SDS011-Lüfter anläuft, weil der zusätzlich Strom zieht.
2. Erst danach Software, Bustakt oder Messreihenfolge betrachten. Am 11.10. waren
   Versuche mit drei Messpositionen, vier Bustakten (100/50/25/10 kHz) und der
   Signalqualität sämtlich überflüssig.
3. Nach einer Reparatur die Versorgung **trennen**, nicht nur neu starten – sonst
   bleibt eine falsch erkannte Chip-Kennung bis zum nächsten Stromausfall bestehen.

## Was die Firmware inzwischen abfängt

**Fehlwerte gehen nicht mehr an die openSenseMap.** Bis zum 19.10.2026 las die
openSenseMap-Strecke die globalen `last_value_*` ungeprüft und veröffentlichte
dadurch −128,00 °C, −1,00 % und −1,00 Pa als Messwerte. Die Werte sind dort für
13:34 bis 14:15 weiterhin zu sehen. Seitdem prüft `addMeasured()` gegen die
Fehlwerte, und ein ausgefallener Sensor hinterlässt eine Lücke statt falscher
Zahlen. Der Datensatz für sensor.community und InfluxDB hatte dieses Problem nie,
dort werden Werte nur im Erfolgsfall eingetragen.

## Bereinigung veroeffentlichter Fehlwerte

Die bereits hochgeladenen Werte bleiben stehen, auch wenn die Firmware sie
inzwischen verwirft. Auf der openSenseMap waren das:

```
FgS 20 (.25)   3 x 1416 Werte   17.10.2026 13:45 - 18.10.2026 14:36 UTC
HaH 10 (.92)   3 x   35 Werte   19.10.2026 11:34 - 12:15 UTC
```

Betroffen waren jeweils Temperatur, Luftfeuchte und Luftdruck des BME280; DHT22,
Feinstaub, Bodenfeuchte und Pumpenstatus derselben Zeitraeume waren in Ordnung
und mussten erhalten bleiben. Entfernt am 20.10.2026 mit
`opensensemap-messwerte-loeschen.ps1`, das die Zeitfenster und Sensor-IDe
festhaelt.

Zu beachten: Der Box-Schluessel genuegt dafuer nicht, er darf ausschliesslich
Messwerte einliefern (die Schnittstelle antwortet sonst mit HTTP 403). Das
Loeschen verlangt eine Anmeldung am Konto.

**Nicht abgefangen:** Die Chip-Kennung wird weiterhin nur beim Start gelesen.
Erholt sich der Sensor im Betrieb, bleibt die Luftfeuchte bis zum nächsten
Neustart abgeschaltet. Eine Wiederholung der Erkennung nach mehreren
fehlgeschlagenen Messungen wäre möglich, ist aber nicht umgesetzt.
