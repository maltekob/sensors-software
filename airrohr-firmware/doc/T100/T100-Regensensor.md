# T100 — Regensensor (Vorschlag vom 24.10.2026)

> **Zurückgestellt am 24.10.2026.** Malte: vorerst kein Regensensor. Der
> Vorschlag bleibt als Grundlage stehen. Im Verdrahtungsplan der Bodenfeuchte
> (`claude/T100-Bodenfeuchte-Verdrahtung.html`) ist kein Regenkanal vorgesehen;
> `Y4`…`Y7` und die vier Reserveadern je LAN-Kabel bleiben frei.

Malte am 24.10.: Der Balkon ist zum Teil überdacht, **die Blumenkästen mit den
Feuchtesensoren und die Verteilerdosen nicht**. Regen soll erfasst werden und —
zusammen mit Temperatur, Bodenfeuchte und Luftfeuchte — in die Bewertung der
Bewässerung eingehen. Die Abtastung über den Multiplexer wird in die Firmware
eingebaut.

## Empfehlung

**Hydreon RG-15** (optischer Regenmesser) auf der Verteilerdose, angebunden über
einen **Impulszähler mit R-2R-Leiter** in der Dose, ausgelesen auf **`Y7`**.
Ein Sensor für beide Etagen, auf dem Balkon mit dem freiesten Himmel.

**Warum Menge und nicht Nässe:** Die Bewertung braucht die Frage „wie viel
Prozent Bodenfeuchte bringt ein Millimeter Regen in diesem Kasten?". Das geht
nur mit einem Wert in mm. Die Regenplatte (FC-37/YL-83), von der am 11.10. die
Rede war, kennt nur nass/trocken und trocknet in ihrem eigenen Takt ab.

| | Hydreon RG-15 | Kippwaage Misol WH-SP-RG | Regenplatte FC-37 |
|---|---|---|---|
| misst | Niederschlag, **0,2 mm** je Impuls | Niederschlag, **0,3 mm** je Impuls | nass / trocken |
| Prinzip | optisch, keine beweglichen Teile | Wippe mit Reedkontakt | Widerstand zwischen Leiterbahnen |
| Versorgung | J1: 5…16 V (Anleitung SW 1.000; Produktseite nennt 5…35 V), **0,11 mA trocken, 2…4 mA bei Regen** | keine | 3,3 V |
| Ausgang | Open Collector, Wippen-Emulation; RS232 mit 3,3-V-Pegel (hier ungenutzt) | Reedkontakt | analog + Komparator |
| Montage | tennisballgroß, **auf die Dose** | 150 × 60 × 94 mm, mit Wasserwaage ausrichten, ans Geländer | auf die Dose |
| Pflege | Linse abwischen; Linse laut Hersteller nach 7…10 Jahren tauschen | Trichter: Laub, Blütenblätter, Insekten | Platte korrodiert, Verschleißteil |
| Frost | misst unter 0 °C nicht | friert ein | — |
| Preis | 99 $ für 1–2 Stück (Hersteller) | Ersatzteil, ~20…30 € | ~2 € |

**Die Kippwaage ist die Sparvariante mit identischer Anbindung** — dieselbe
Zählerschaltung, nur ohne 5 V. Die Wahl lässt sich also auch später noch ändern.
Für den RG-15 spricht der Standort: kein Trichter, der sich zwischen
Blumenkästen zusetzt, kein Ausrichten, klein genug für die Dose.

## Anbindung

```
          Verteilerdose (Balkon)                                     T100
                                    3,3 V aus dem Wago
                                         │
 RG-15 OUT ──1 kΩ──┬──► CLK  CD4040B  Q1…Q3 ──► R-2R ──── weiß-blau ─────────────────► Y7
                   │
            100 kΩ nach 3,3 V
            100 nF nach GND

 RG-15 V+  ◄───────────────────────────────────────── weiß-braun ◄──── +5 V am 5-V-Netzteil
 RG-15 GND ─┬─ Zähler-GND ─ R-2R-GND ──────────────── weiß-orange ───► Masse-Schiene am Mux
```

**Warum ein Zähler in der Dose:** Der RG-15 liefert Impulse, der Multiplexer
wird aber abgefragt, nicht per Interrupt gelesen — ein Impuls zwischen zwei
Abfragen wäre verloren. Der CD4040B hält den Stand fest, die R-2R-Leiter macht
aus den untersten drei Bits eine Spannung mit acht Stufen, die Firmware liest
nur die Differenz. Nebenbei:

* Über 20 m läuft ein **Pegel mit 360 mV Stufenabstand**, kein Impuls —
  Schaltstöße der Ventile im selben Schutzschlauch zählen nicht mit.
* Der Zähler **zählt weiter, während der ESP neu startet** oder per OTA
  geflasht wird.
* `D9`/`D10` bleiben frei. Der einzige andere Weg wäre ein Interrupt auf
  `GPIO3` (RX) — das kollidiert beim Flashen mit dem USB-Seriell-Wandler, und
  der Impuls liefe ungeschützt 20 m neben den Ventilleitungen.

### Adern im LAN-Kabel des Balkons mit Regensensor

| Ader | Funktion | Mux / Klemme |
|---|---|---|
| blau | Signal Bodensensor A | `Y0` bzw. `Y2` |
| grün | Signal Bodensensor B | `Y1` bzw. `Y3` |
| braun | GND Bodensensoren | wie bisher |
| orange | +3,3 V | wie bisher |
| weiß-grün | Temperatur Balkon (falls verbaut) | `Y5` bzw. `Y6` |
| **weiß-braun** | **+5 V nur für den RG-15** | J1 `V+` |
| **weiß-blau** | **Zählerpegel** | **`Y7`**, direkt (Eingangsfilter seit 24.10. gestrichen) |
| **weiß-orange** | **GND des Regenzweigs** | Masse-Schiene am Mux, **nicht** in der Dose mit GND verbinden |

> **Farben seit dem 24.10. abends** (Malte): einfarbig = Funktion, weiß-gestreift
> = Reserve. Die Belegung oben ist darauf umgestellt; vorher lagen die
> Bodensensoren auf den gestreiften Adern.

**Damit ist dieses Kabel voll**, sobald auch der Temperatursensor kommt.
Soll an diesem Balkon später ein dritter Bodensensor dazu, gibt zuerst
`weiß-orange` nach; der Regenzweig hängt dann an der gemeinsamen Masse. Der
Preis ist bezifferbar: der RG-15 zieht bei Regen 2…4 mA statt 0,11 mA, auf
20 m AWG24 (1,7 Ω) sind das rund 7 mV — **gut 2 ADC-Zähler Versatz auf beiden
Bodensensoren, genau im Takt des Regens**. Klein, aber für eine
Regen-Boden-Korrelation genau das falsche Artefakt.

**5 V nie an den Zähler oder einen Mux-Eingang.** Pull-up und CD4040B hängen
an 3,3 V, die 5 V gehen nur an J1 des RG-15. Abgegriffen werden sie **direkt
am 5-V-Netzteil** — der `VIN`-Kontakt ist schon doppelt gekrimpt, mehr als zwei
Adern je Dupont-Kontakt gehen nicht (Verdrahtungsplan § 4).

**Nicht über J2 Pin 8 mit 3,3 V versorgen.** Laut Hersteller muss diese
Speisung sehr stabil sein, sonst gibt es Fehlimpulse, und Überspannung an
diesem Pin zerstört das Gerät. Die 3,3 V am Ende von 20 m Kabel sind das nicht.

### Zählerschaltung

| Teil | Wert / Anschluss |
|---|---|
| **CD4040B** (DIP-16) | 12-Bit-Binärzähler, **Schmitt-Trigger am Takteingang**, zählt auf der **fallenden Flanke**. `VDD` Pin 16 an 3,3 V, `VSS` Pin 8 an GND, `RESET` Pin 11 an GND |
| Entprellung | 100 kΩ von `CLK` (Pin 10) nach 3,3 V · 100 nF von `CLK` nach GND · 1 kΩ von `CLK` zum Ausgang des RG-15 |
| R-2R-Leiter, 3 Bit | **8 × 100 kΩ**: je 100 kΩ von `Q1` (Pin 9), `Q2` (Pin 7), `Q3` (Pin 6) auf ihren Knoten, 100 kΩ vom LSB-Knoten nach GND; zwischen den Knoten je 2 × 100 kΩ parallel (= 50 kΩ). Ausgang am `Q3`-Knoten → `blau` |
| Abblock | 100 nF zwischen Pin 16 und Pin 8 |

Pinbelegung vor dem Löten am Datenblatt gegenprüfen. Aufbau auf einem Stück
Lochraster neben den Wagos; Teile rund 2 €.

**Entprellung:** Das Schließen entlädt die 100 nF über 1 kΩ in 0,1 ms. Prellt
der Kontakt, lädt der Kondensator mit 10 ms Zeitkonstante kaum nach — keine
zweite Flanke. Nach dem Öffnen braucht der Eingang rund 11 ms bis über die
Schaltschwelle. Gezählt wird damit alles ab rund 0,2 ms Impulsdauer, bis etwa
50 Hz; der RG-15 bringt bei 300 mm/h 0,4 Hz. Dieselbe Beschaltung entprellt
auch den Reedkontakt der Kippwaage.

### Pegel

* 3 Bit → 8 Stufen, ohne Last 3,3 V / 8 = 412 mV je Stufe.
* Die Leiter hat 50 kΩ Innenwiderstand, der `A0` des NodeMCU belastet mit rund
  320 kΩ (Bordteiler 220 k / 100 k). Alle Stufen schrumpfen um denselben
  Faktor 0,86, die Abstände bleiben gleich → **≈ 356 mV ≈ 114 ADC-Zähler je
  Stufe**, höchste Stufe ≈ 800 Zähler.
* Ohne Eingangsfilter (gestrichen 24.10.) bleibt nur die Kabelkapazität, rund
  2 nF an 50 kΩ: τ ≈ 0,1 ms. Die 5 ms Wartezeit der Firmware nach dem
  Umschalten sind rund 50 τ.
* **Überlauf:** acht Impulse zwischen zwei Abfragen sind 1,6 mm. Bei Abfrage
  alle 10 s sind das 576 mm/h — keine Grenze. Wird `Y7` nur im Sendeintervall
  gelesen (145 s), sind es 40 mm/h, das reißt ein Gewitterguss. **Dann 4 Bit**
  (`Q4`, Pin 5, R-2R um eine Stufe verlängert): 16 Stufen à ~57 Zähler, 80 mm/h.

## Firmware

Skizze, alle 10 s, unabhängig vom Sendeintervall:

```cpp
select_mux(7); delay(5);
int a = analogRead(A0); delay(20); int b = analogRead(A0);
int la = (a + RAIN_STEP / 2) / RAIN_STEP;
int lb = (b + RAIN_STEP / 2) / RAIN_STEP;
if (la == lb) {                       // nie mitteln: eine Flanke zwischen
  if (rain_last_level < 0)            // zwei Lesungen ergäbe eine Zwischenstufe
    rain_last_level = la;
  rain_pulses += (la - rain_last_level + 8) & 7;   // 4 Bit: + 16, & 15
  rain_last_level = la;
}
```

* `RAIN_STEP` ≈ 114, bei der Inbetriebnahme bestimmt (Schritt 2).
* `rain_last_level` im **RTC-Speicher** halten — dann gehen auch Impulse
  während eines Neustarts nicht verloren (nur bei Stromausfall, und dann steht
  ohnehin alles).
* Abgeleitet: `rain_mm_total` (Impulse × 0,2), Summen über 10 min / 1 h / 24 h
  aus einem Ringpuffer mit 5-min-Fächern (288 Byte für 24 h), Zeitpunkt des
  letzten Impulses.
* Alles als zusätzliche Felder in den Datensatz — dort entsteht auch die
  Korrelation mit den PM-Werten.

## Logik

Grundsatz: **die Bodenfeuchte löst aus, Regen schiebt auf — zeitlich begrenzt.**
Ein defekter Regensensor kann das Gießen verzögern, aber nie verhindern.

| `PumpAutoReason` | Bedingung | Wirkung |
|---|---|---|
| `REGEN_AKTIV` | Impuls in den letzten 15 min | kein neuer Gießstoß |
| `REGEN_NACHLAUF` | Regen in den letzten 3 h, und die erwartete Wirkung reicht über die Schwelle (unten) | Aufschub, höchstens 3 h nach dem letzten Impuls |
| `FROST` | BME280 < 4 °C | keine Bewässerung — der RG-15 misst unter 0 °C ohnehin nicht |
| `REGEN_UNPLAUSIBEL` | Aufschub durch Regen > 12 h innerhalb 24 h, während die Bodenfeuchte weiter fällt | Regenkanal ignorieren, Warnung auf der Statusseite |

### Regenwirksamkeit — hier geht die Korrelation in die Entscheidung ein

Je Zone ein Lernwert

    k = Anstieg der Bodenfeuchte (%) / Regenmenge (mm)

aus jedem Ereignis ab 2 mm: Feuchte im Mittel der 30 min vor dem ersten Impuls
gegen das Maximum innerhalb 3 h nach dem letzten. Gespeichert wird der Median
der letzten fünf Ereignisse.

Damit wird der Nachlauf eine Vorhersage statt einer Pauschale:

* **Feuchte + k × Regen der letzten 3 h ≥ `soil_low_percentage`** → warten,
  der Regen ist unterwegs zum Sensor.
* **darunter** → jetzt gießen, der Regen reicht nicht.
* **k nahe null** (Laubdach, Kasten unter Überstand) → Nachlauf für diese Zone
  aus, der Regen kommt dort nicht an.

**Größenordnung zur Kontrolle:** 1 mm Regen sind 1 l/m², auf 20 cm Substrat
verteilt 0,5 Vol-%. Die Prozentskala des HW-390 ist nicht volumetrisch, aber k
sollte in dieser Gegend liegen. Deutlich mehr heißt: der Kasten bekommt Wasser
von woanders (Traufe, Geländer); deutlich weniger: Laub oder Überstand.

Temperatur und Luftfeuchte steuern nicht. Sie gehen über die Austrocknungsrate
je Zone in die Diagnose ein (VPD gegen %/h).

## Montage

* RG-15 auf einem kleinen gedruckten Halter auf der Verteilerdose, **Linse
  waagerecht nach oben**, über dem Laub der Kästen.
* **Außerhalb der Tropfkante des Dachs.** Was vom Überstand tropft, misst der
  RG-15 als Wolkenbruch.
* Abstand zur Hauswand, damit kein Spritzwasser von der Fassade ankommt.
* Anschlussleitung durch eine **M12-Verschraubung** in die Dose.

## Inbetriebnahme

1. RG-15: DIP-Schalter auf **mm** und **niedrige Auflösung** (0,2 mm je Impuls).
2. Zähler **vor** dem Anschließen des Sensors: den Impulseingang achtmal mit
   einem Draht kurz nach GND tippen, die acht Rohwerte notieren →
   `RAIN_STEP`. Den Überlauf 7 → 0 dabei mitprüfen.
3. Sensor anschließen, Wasser auf die Linse tropfen: Impulse müssen kommen,
   `rain_mm_total` zählt.
4. **Drei bis vier Wochen nur loggen**, Veto aus. Daraus die ersten k-Werte.
5. Dann `REGEN_AKTIV` und `REGEN_NACHLAUF` scharf stellen.

## Gerät .25 — ohne Multiplexer (Nachtrag 24.10.)

Malte: An .25 ist kein Multiplexer verbaut, nur ein Bodenfeuchtesensor, der
direkt an `A0` hängt.

**Dort ist es einfacher als am T100.** Ohne Multiplexer sind dessen drei
Wahlleitungen frei, und der Impuls kann direkt auf einen interruptfähigen Pin.
Zähler und R-2R-Leiter entfallen.

| Pin | taugt? |
|---|---|
| `D0` (GPIO16) | nein — GPIO16 kann keinen Interrupt |
| `D8` (GPIO15) | nein — muss beim Booten LOW sein; der Pull-up für den Open-Collector-Ausgang hielte ihn HIGH, der ESP startet nicht |
| **`D6` (GPIO12)** | **ja** — interruptfähig, keine Bootbedingung |

**Vor dem Bau prüfen, was an .25 sonst an `D6` hängt.**

### Beschaltung

* RG-15 `OUT` → 1 kΩ → `D6`; 10 kΩ von `D6` nach 3,3 V.
* Liegt mehr als ein paar Meter Leitung dazwischen: zusätzlich 100 nF von `D6`
  nach GND (τ = 1 ms).
* RG-15 `V+` an 5 V (`VIN`), `GND` an GND.
* Kippwaage statt RG-15: Reedkontakt zwischen `D6` (über die 1 kΩ) und GND,
  sonst gleich, keine Versorgung.

### Firmware

* **Die Mux-Pins dürfen nicht als Ausgang gesetzt werden, wenn kein
  Multiplexer verbaut ist.** Heute setzt die Firmware alle drei
  (Verdrahtungsplan § 3). Ein auf HIGH getriebener `D6` gegen einen
  durchschaltenden Open-Collector misst nichts und arbeitet gegen den
  Transistor; die 1 kΩ begrenzen das auf 3,3 mA. Richtig ist ein Konfigschalter
  „Multiplexer vorhanden".
* Zählen im Interrupt auf die fallende Flanke, mit 50 ms Sperrzeit nach jedem
  Impuls — entprellt den Reedkontakt und schluckt Störspitzen. Der RG-15
  kommt bei 300 mm/h auf einen Impuls alle 2,4 s.

```cpp
volatile uint32_t rain_pulses  = 0;
volatile uint32_t rain_last_ms = 0;

void IRAM_ATTR rainISR() {
  uint32_t now = millis();
  if (now - rain_last_ms > 50) { rain_pulses++; rain_last_ms = now; }
}

// in setup(), nur wenn kein Multiplexer konfiguriert ist:
pinMode(12, INPUT);   // externer 10-kΩ-Pull-up
attachInterrupt(digitalPinToInterrupt(12), rainISR, FALLING);
```

* Impulse während eines Neustarts gehen verloren — bei einem OTA-Update im
  Regen ein paar Zehntelmillimeter.
* Logik wie oben, mit einer Zone.

### Oder ganz ohne Hardware

Steht .25 unter demselben Himmel wie das T100, kann es die Regenwerte über das
WLAN holen: die airrohr-Firmware liefert ihre Messwerte als `/data.json`. Dann
misst einer, und beide entscheiden. Ein eigener Sensor lohnt nur, wenn der
Kasten an .25 anders liegt — Garten statt Balkon, anderer Überstand.

## Offen

* Bezugsquelle in Deutschland und Endpreis (Hersteller: 99 $ für 1–2 Stück).
* Pulsdauer der Wippen-Emulation steht nicht im Datenblatt — die Entprellung
  zählt alles ab rund 0,2 ms; am Gerät mit dem Oszilloskop bestätigen.
* Lese-Intervall für `Y7` in der Firmware festlegen (alle 10 s → 3 Bit reicht;
  nur im Sendeintervall → 4 Bit).
* Temperatursensor je Balkon (`Y5`/`Y6`, Ader `grün`) — Typ noch offen.
* .25: Belegung von `D6` prüfen; eigener Sensor oder Werte vom T100.

## Quellen

* Hydreon RG-15, Produktseite: https://rainsensors.com/products/rg-15/
* Hydreon RG-15, Anleitung SW 1.000: https://rainsensors.com/wp-content/uploads/sites/3/2020/07/rg-15_instructions_sw_1.000.pdf
* Misol WH-SP-RG, Handbuch: https://manuals.plus/asin/B00QDMBXUA
* TI CD4040B: https://www.ti.com/product/CD4040B
