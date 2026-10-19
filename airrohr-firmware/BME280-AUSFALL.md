# BME280: Ausfall durch blockierten I2C-Bus

Beobachtet an beiden Geräten: `192.168.178.25` vom 17.10.2026 15:45 bis 18.10.2026
16:35, und `192.168.178.92` am 19.10.2026 von 13:34 bis 14:15. Dieses Dokument hält
Verlauf und Beweislage fest, damit die Fehlersuche beim nächsten Mal nicht erneut in
die falsche Richtung läuft.

> **Hinweis zur Entstehung.** Die erste Fassung dieses Dokuments nannte eine
> unzureichende Versorgungsspannung als Ursache. Das war falsch und wurde am
> 20.10.2026 berichtigt, nachdem ausdrücklich darauf hingewiesen wurde, dass an der
> Hardware nichts verändert worden war. Die Beweisführung dafür steht unten.

## Kurzfassung

Der I2C-Bus blockiert: SDA bleibt auf Masse liegen. Der Mikrocontroller liest
daraufhin **lauter Nullen** und hält das für gültige Daten — denn auf dem I2C-Bus
ist die Bestätigung eines Bytes ebenfalls ein Low auf SDA. Es wird also kein Fehler
gemeldet. Die Kompensationsrechnung macht aus lauter Nullen rund **−141 °C**, und
dieser Wert bleibt bis auf die letzte Stelle konstant.

Die Firmware besitzt eine Entsperrroutine, rief sie aber nur bei `NaN` auf. Lauter
Nullen sind kein `NaN`, also lief sie nie an — der Fehler hielt sich tagelang.
Seit dem 20.10.2026 ist das behoben, das Gerät heilt sich binnen eines Messzyklus
selbst.

## Die Beweisführung

### Im Moment des Ausfalls geschah nichts

Werte aus der lokalen InfluxDB für `.25` am 17.10.2026:

```
Zeit      T_BME      p_BME       T_DHT   samples   max_micro   signal
15:43:22  23,96      100760,47   22,8    626268    20240       -67
15:44:25  24,06      100756,00   22,9    647892    20129       -68
15:45:27  -141,86    59151,16    23,0    625843    20179       -67   <== Umschlag
15:46:30  -141,86    59151,16    23,0    626781    20139       -68
15:47:32  -141,86    59151,16    23,1    626433    20204       -67
```

- **Kein Neustart** — `samples` läuft ohne Rücksetzung weiter.
- **Keine Lücke** — die Messungen kommen unverändert alle 63 s.
- **Kein blockierter Hauptlauf** — `max_micro` bleibt bei rund 20.100 µs. Am selben
  Tag gab es zuvor Ausreißer bis 62.892 µs **ohne** jede Folge.
- **Kein Netzereignis** — der Empfangspegel bleibt bei −67/−68 dBm.
- **Der DHT22 misst ungestört weiter** (22,8 → 23,1 °C). Er hängt an D7, nicht am
  I2C-Bus.
- **Der Umschlag erfolgt in einer einzigen Messung** und ist danach bis auf die
  letzte Stelle konstant.

### Lauter Nullen ergeben genau diesen Wert

Die Kompensationsformel des Bosch-Datenblatts, gerechnet über drei verschiedene
Kalibriersätze, weil die Konstanten des Exemplars nicht auslesbar sind:

| Inhalt der Datenregister | ergibt |
|---|---|
| `0x000000` alle Bytes null | **−138,74 bis −142,23 °C** |
| `0x800000` Rücksetzwert | +1481 bis +2497 °C |
| `0xFFFFFF` alle Bytes eins | +705 bis +5213 °C |

Gemessen wurde **−141,86 °C**. Nur der erste Fall kommt überhaupt in die Nähe; die
beiden anderen liegen um Größenordnungen daneben. Die Datenregister wurden also als
lauter Nullen gelesen. Nachrechnen lässt sich das mit `scratchpad/bme280_rohwert.py`
aus der Sitzung vom 20.10.2026.

### Ein Software-Neustart hat geholfen

`.25` wurde am 18.10.2026 um 16:35 durch einen gewöhnlichen Neustart wieder gesund —
ohne Eingriff an der Hardware. Bei zu geringer Versorgungsspannung hätte das nichts
bewirkt. Genau dieses Argument hatte die erste Fassung in die falsche Richtung
gedeutet, weil dort nur `.92` betrachtet wurde.

### Warum der Fehler tagelang anhielt

Die Entsperrroutine tut das Richtige — neun Taktimpulse, STOP-Bedingung, dann
`Wire.begin()`. Sie wurde aber nur an einer einzigen Stelle aufgerufen:

```c
if (isnan(t) || isnan(p))    // <- nur hier
{
    i2c_bus_entsperren();
    ...
}
```

Bei lauter Nullen ist das Ergebnis nicht `NaN`, sondern −141,86. Die Bedingung traf
also nie zu, und das Gerät veröffentlichte über einen Tag Unsinn, ohne je einen
Fehler zu melden.

### Was den Bus blockiert

Der ESP8266 taktet I2C in Software. Wird die Übertragung mitten in einem Byte durch
WLAN oder SDK unterbrochen, verliert der Slave den Tritt und hält SDA fest, bis er
die fehlenden Takte bekommt. Dass SDA auf D3 liegt — zugleich GPIO0 und damit
Boot-Pin — macht die Leitung nicht unempfindlicher. Ein Auslöser an der Hardware ist
dafür nicht nötig; beide Ausfälle traten ohne jede Veränderung am Aufbau auf.

## Abgrenzung: der Vorfall vom 11.10.2026

Am 11.10.2026 wurde an `.92` ein **anderes** Fehlerbild beobachtet: Der Sensor
antwortete auf seine Adresse und lieferte die Chip-Kennung, nahm aber keine
Registerschreibzugriffe an. Dort wurden am Sensormodul 0,3 bis 2,5 V statt 3,3 V
gemessen und ein schadhafter Crimp-Kontakt gefunden. Das war tatsächlich eine
Versorgungsfrage.

Die beiden Bilder lassen sich unterscheiden:

| | Versorgung (11.10.) | Busblockade (17.–19.10.) |
|---|---|---|
| Chip-Kennung | wird korrekt gelesen | 0x00 oder gestört |
| Messwerte | fehlen oder `NaN` | konstant ≈ −141 °C |
| Spannung am Modul | messbar zu niedrig | normal |
| Software-Neustart | hilft nicht | hilft |

## Vorgehen bei Wiederauftreten

1. **Den Wert ansehen.** Rund −141 °C bei gleichzeitig konstantem Druck und 100 %
   Feuchte ist die Signatur der Busblockade. Seit dem 20.10.2026 sollte sie gar
   nicht mehr auftreten, weil die Plausibilitätsprüfung die Entsperrung auslöst.
   Tritt sie dennoch auf, greift die Entsperrung nicht — dann dort suchen.
2. **Fehlen die Werte ganz oder stehen auf `NaN`**, zuerst die Spannung direkt am
   Sensormodul messen, am besten während der SDS011-Lüfter anläuft.
3. Bustakt, Messreihenfolge und Signalqualität erst ganz zuletzt. Am 11.10. waren
   Versuche mit drei Messpositionen und vier Bustakten (100/50/25/10 kHz) sämtlich
   überflüssig.

## Was die Firmware inzwischen abfängt

**Unplausible Werte lösen die Entsperrung aus.** `bmx280_verwerfe_unplausible()`
prüft gegen den Messbereich des Datenblatts (−40…85 °C, 300…1100 hPa, 0…100 %) und
setzt Ausreißer auf `NaN`. Damit greift der Zweig, der zuvor nie erreicht wurde:
Die nächste Messung entsperrt den Bus und misst erneut. Das Gerät heilt sich binnen
eines Messzyklus selbst, statt tagelang falsche Werte zu senden.

**Fehlwerte gehen nicht mehr an die openSenseMap.** Bis zum 19.10.2026 las die
openSenseMap-Strecke die globalen `last_value_*` ungeprüft und veröffentlichte
−128,00 °C, −1,00 % und −1,00 Pa als Messwerte. Seitdem prüft `addMeasured()`
dagegen, und ein ausgefallener Sensor hinterlässt eine Lücke statt falscher Zahlen.
Der Datensatz für sensor.community und InfluxDB hatte dieses Problem nie, dort
werden Werte nur im Erfolgsfall eingetragen.

**Nicht abgefangen:** Die Chip-Kennung wird weiterhin nur beim Start gelesen. Las
der Bus beim Hochlauf gestört, bleibt eine falsche Erkennung bis zum nächsten
Neustart bestehen — auf `.92` wurde am 19.10. ein BMP280 erkannt und die Luftfeuchte
dadurch abgeschaltet. Warum dort `0x58` statt `0x00` oder `0x60` zurückkam, ist
nicht geklärt; der Bus war zu diesem Zeitpunkt offenbar gestört, aber nicht
vollständig blockiert. Eine Wiederholung der Erkennung nach mehreren
fehlgeschlagenen Messungen wäre möglich, ist aber nicht umgesetzt.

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

Zu beachten: Der Box-Schlüssel genügt dafür nicht, er darf ausschließlich Messwerte
einliefern (die Schnittstelle antwortet sonst mit HTTP 403). Das Löschen verlangt
eine Anmeldung am Konto.
