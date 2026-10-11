# Bewässerung aus einer Zisterne — Absicherung der Pumpensteuerung

Diese Fork erweitert die airRohr-Firmware um eine zweizonige Bewässerung und härtet
die Pumpensteuerung für den **unbeaufsichtigten Dauerbetrieb aus einem begrenzten
Wasservorrat** ab.

Alle sicherheitsrelevanten Stellen im Code sind mit `[ZISTERNE-KRITISCH]` markiert:

```
grep -n "ZISTERNE-KRITISCH" airrohr-firmware.ino airrohr-cfg.h
```

## Warum diese Änderungen nötig waren

Die ursprüngliche Pumpensteuerung war für den Betrieb am Wasserhahn gedacht. Zwei
Annahmen dieser Logik treffen bei einer Zisterne nicht zu:

1. **Wasser ist unbegrenzt verfügbar.** Das Stundenbudget begrenzte den Durchfluss,
   füllte sich aber jede Stunde bedingungslos wieder auf. Bei leerer Zisterne
   bedeutete das rund 48 Minuten Trockenlauf pro Tag, unbegrenzt viele Tage.
2. **Trockenlauf ist unkritisch.** Eine Tauchpumpe ohne Wasserkühlung wird dabei
   binnen Minuten zerstört.

Hinzu kamen mehrere Pfade, auf denen eine Pumpe unbegrenzt eingeschaltet blieb.

## Die Änderungen

### 1. Relaisausgänge im sicheren Zustand ab der ersten Codezeile

`pinMode(PUMP_*_PIN, OUTPUT)` stand bisher am **Ende** von `setup()` — nach
`connectWifi()`, das bei fehlendem WLAN im AP-Konfigurationsmodus bis zu zehn
Minuten blockiert. Bis dahin lag der Relaiseingang offen, und ein Low-aktives
Relaismodul kann dabei anziehen.

Beide Pumpenausgänge werden jetzt als Allererstes in `setup()` auf HIGH (aus)
getrieben, noch vor dem Laden der Konfiguration.

### 2. Wirkungskontrolle gegen Trockenlauf

Die Steuerung prüft jetzt, ob die Bewässerung überhaupt wirkt. Steigt die
Bodenfeuchte der trockensten Zone nicht um mindestens `PUMP_DRY_RUN_GAIN_PERCENT`
(3 Prozentpunkte) an, während die Pumpe läuft, summiert sich die Laufzeit auf.
Überschreitet sie `pump_dry_run_minutes`, wird die Zone gesperrt.

Die Sperre hebt sich selbst auf, sobald wieder ein Feuchteanstieg messbar ist —
etwa nachdem die Zisterne durch Regen nachgefüllt wurde.

Auf der Werteseite erscheint dann: `GESPERRT (keine Feuchtezunahme - Zisterne leer?)`

### 3. Tagesbudget als harte Grenze

`pump_auto_runtime_24h` wurde bisher gezählt und angezeigt, aber **nie ausgewertet**.
Neu ist `pump_auto_max_minutes_24h` als durchgesetzte Obergrenze, inklusive des
gerade laufenden Bursts — ohne diesen Anteil könnte eine einzelne lange Laufzeit
das Budget beliebig überschreiten.

### 4. Zwangsabschaltung im Handbetrieb

Der Handbetrieb (`pump_manual = 1`) löschte `pump_auto_active` und entzog sich damit
**sämtlichen** Laufzeitgrenzen. Da der Wert zudem persistent in `config.json` liegt
und `setup()` das Relais beim Booten wieder anzieht, war „Pumpe an" ein dauerhafter
Gerätezustand, der jeden Stromausfall überlebte.

Neu ist `pump_manual_max_minutes`. Die Prüfung läuft in
`update_automatic_pump_limits()` und damit unabhängig von der Bodenfeuchtemessung —
sie greift auch, wenn `soil_read` abgeschaltet ist.

### 5. Pinkonflikt zwischen Pumpe 2 und DS18B20

`second_pump_available()` prüfte nur `!cfg::dht_read`. `ONEWIRE_PIN` liegt aber
ebenfalls auf **D7** (`ext_def.h`). Ein aktivierter DS18B20 — naheliegend für die
Wassertemperatur in der Zisterne — hätte den Relaisausgang bitbangt. Die Funktion
prüft jetzt zusätzlich `!cfg::ds18b20_read`.

### 6. Sperren schalten aktiv ab

Beide neuen Sperren stehen als eigene Zweige **vor** der Einschaltbedingung und
rufen `stop_pump()` auf. Würde man sie nur in der Einschaltbedingung prüfen, liefe
eine bereits laufende Pumpe weiter, weil die nachfolgenden Zweige den Zustand
unverändert lassen.

## Neue Konfigurationswerte

Alle drei stehen im Webinterface unter *Konfiguration*. **`0` schaltet die jeweilige
Funktion ab** und stellt das vorherige Verhalten wieder her.

| Parameter | Vorgabe | Bedeutung |
|---|---|---|
| `pump_auto_max_minutes_24h` | 30 | Tagesbudget je Pumpe in Minuten |
| `pump_manual_max_minutes` | 15 | Zwangsabschaltung im Handbetrieb |
| `pump_dry_run_minutes` | 5 | Pumpenlaufzeit ohne Feuchteanstieg bis zur Sperre |

Die Vorgaben sind bewusst defensiv gewählt. Für eine 3000-l-Zisterne und zwei
Balkonkästen sind 30 Minuten Tagesbudget bei einer 2000-l/h-Pumpe bereits rund
1000 Liter — in der Praxis eher zu viel als zu wenig.

## Was weiterhin offen ist

**Die Sperren liegen im RAM und überleben keinen Neustart.** Ein Brownout durch den
Einschaltstrom der Pumpe setzt Stundenbudget, Tagesbudget und Trockenlaufsperre
zurück. Eine Persistierung in `config.json` wäre möglich, erhöht aber die
Schreibzyklen auf dem SPIFFS.

**Softwareseitiger Trockenlaufschutz bleibt eine Hilfskonstruktion.** Er erkennt den
leeren Behälter erst, nachdem die Pumpe bereits minutenlang trocken gelaufen ist.
Zuverlässig schützt nur ein **Schwimmerschalter in der Zisterne**, der die Pumpe
hardwareseitig vom Strom trennt. Die hier ergänzten Grenzen begrenzen den Schaden,
sie verhindern ihn nicht.

**`loop()` kann minutenlang blockieren.** `update_automatic_pump_limits()` läuft nur
am Schleifenanfang. Bei WLAN-Ausfall laufen die HTTP-Timeouts des Sendezyklus
durch, und in dieser Zeit greift keine Abschaltgrenze. Ein unabhängiger
Hardware-Watchdog oder eine Zeitschaltuhr in der Pumpenzuleitung wäre die saubere
Antwort darauf.
