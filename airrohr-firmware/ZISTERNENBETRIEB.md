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

### 2. Wirksamkeitsprüfung jedes Bewässerungslaufs

Beim Einschalten der Pumpe wird die Bodenfeuchte der trockensten Zone
festgehalten. Nach Ablauf der Einsickerzeit — mindestens 60 Sekunden, sonst die
eingestellte Sickerpause — wird erneut gemessen und die Differenz bewertet.

Dabei werden **zwei Fehlerbilder unterschieden**, weil sie unterschiedliche
Ursachen und unterschiedliche Folgen haben:

| Ergebnis | Bedingung | Bedeutung | Folge |
|---|---|---|---|
| **Wirksam** | Anstieg ≥ `pump_effect_min_percent` | Bewässerung erreicht den Boden | Trockenlaufkonto wird genullt, eine bestehende Sperre aufgehoben |
| **Anstieg zu gering** | 0,5 % ≤ Anstieg < Sollwert | Wasser fließt, aber zu wenig — verstopfter Tropfer, zu kurze Laufzeit, zu tief sitzender Sensor | **Nur Warnung.** Die Pumpe fördert und ist dabei gekühlt, also nicht gefährdet |
| **Kein Anstieg** | Anstieg < 0,5 % | Es kommt nichts an — leere Zisterne, unterbrochene Leitung, defekte Pumpe | **Warnung und Trockenlaufkonto erhöhen.** Nur dieser Fall führt zur Sperre |

Die Schwelle von 0,5 Prozentpunkten (`PUMP_EFFECT_NOISE_PERCENT`) trennt einen
echten Anstieg vom Rauschen des ESP-ADC.

Diese Unterscheidung ist der Kern der Absicherung: Ein zu geringer Anstieg ist ein
Wartungshinweis, kein Notfall. Kein Anstieg bedeutet Trockenlauf und gefährdet die
Pumpe binnen Minuten — nur hier wird gesperrt. Würde man beide Fälle gleich
behandeln, würde eine funktionierende, nur etwas schwache Bewässerung irgendwann
abgeschaltet und die Pflanzen vertrockneten unbemerkt.

Überschreitet die aufsummierte Laufzeit ohne jeden Anstieg `pump_dry_run_minutes`,
wird die Zone gesperrt. Die Sperre hebt sich selbst auf, sobald wieder ein
ausreichender Anstieg gemessen wird — etwa nachdem Regen die Zisterne gefüllt hat.

**Wo die Warnung erscheint:**

- *Serielle Ausgabe und `/serial`* — mit vollständigen Zahlen, etwa:
  `Pumpe Bereich 1: 60 s gepumpt, Feuchte 48.2 % auf 48.4 % (Differenz 0.2 %)
  - WARNUNG: kein Feuchteanstieg. Zisterne leer, Leitung unterbrochen oder Pumpe defekt?`
- *Werteseite* — als Zusatz hinter dem Pumpenstatus:
  `aus (zwischen Schwellen) | WARNUNG: kein Feuchteanstieg - kommt Wasser an?`
- *`/data.json` und die APIs* — als `pump_effect` bzw. `pump_effect_2`:
  `0` = unbekannt, `1` = wirksam, `2` = Anstieg zu gering, `3` = kein Anstieg.
  Ohne dieses Feld wäre eine erfolglose Bewässerung aus der Ferne nicht erkennbar,
  denn `pump_state` zeigt nur, dass die Pumpe lief — nicht, ob Wasser ankam.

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
| `pump_effect_min_percent` | 3 | geforderter Feuchteanstieg je Bewässerungslauf in Prozentpunkten |

Die Vorgaben sind bewusst defensiv gewählt. Für eine 3000-l-Zisterne und zwei
Balkonkästen sind 30 Minuten Tagesbudget bei einer 2000-l/h-Pumpe bereits rund
1000 Liter — in der Praxis eher zu viel als zu wenig.

## Was weiterhin offen ist

**Gültiger Bereich der Rohwerte vor dem Betrieb einstellen.** Rohwerte außerhalb
von `soil_wet_raw_value` … `soil_dry_raw_value` werden verworfen; dann steht die
Automatik auf „aus (Bodenfeuchte ungültig)“ und gießt nicht. Die Vorgabe ist
500 (trocken) / 200 (nass). Bei der Tischprobe am 21.12.2026 lieferten die vier
HW-390 an 3,3 V in der T100 in Luft 769 … 780 — alle über dem Trockenwert, also
ungültig. Der Fehler ist sicher (es wird nicht gegossen), aber die Bewässerung
läuft so nie an. Beide Werte nach der Messung in Luft und in Wasser setzen: knapp
unter dem Wasserwert bis knapp über dem Luftwert. Verdrahtung und Messwerte:
`doc/T100/LIESMICH.md`.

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
