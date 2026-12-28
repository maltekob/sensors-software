# T100 — Verdrahtungsplan (Stand 24.10.2026 abends — LAN-Farben neu, `-X7` 3-polig, Abgleich mit dem Foto; geprüft gegen v13.7i; nachgezogen 22.12.2026: ein LAN-Kabel, Wellrohr, Tischprobe)

> **Geändert am 28.12.2026, am eingebauten Ventilkasten durch Durchpusten geprüft.**
> Diese Zuordnung gilt vor allen älteren Angaben in diesem Dokument:
>
> | Bereich | Pin | Relais | Ader | Ventil und Schlauch | Ziel |
> |---|---|---|---|---|---|
> | 1 | `D7` | 2 (`NO2`) | schwarz | oben rechts | 1. OG |
> | 2 | `D5` | 1 (`NO1`) | rot | oben links | 2. OG |
>
> Getauscht wurde nur in der Firmware (`ext_def.h`). Die Verdrahtung in der
> Elektronikbox ist unverändert. **Keine Ventiladern mehr tauschen.** DHT22 und
> DS18B20 sind gesperrt, weil `D7` das Ventil von Bereich 1 steuert.

> **Stand 22.12.2026 — gilt vor allem Älteren unten.** So ist es gebaut und
> am 21.12. in der Tischprobe geprüft:
> * **Ein LAN-Kabel für beide Etagen** („LAN-Kabel zum 2. OG“): die
>   einfarbigen Adern gehören zum 1. OG, die weiß-gestreiften zum 2. OG (§ 6).
>   Im Ventilkasten zweigen orange, braun, blau, grün über vier Wagos 221-412
>   auf ein zweites LAN-Stück zur Verteilerdose 1. OG ab.
> * **`W17`/`W18` entfallen:** orange und weiß-orange gehen ohne Lötstelle
>   direkt auf `-X7` Pol 2 und 3, etwa 15 cm ab `CLMP_3K`. Unten am
>   Multiplexer ein 8-poliges Gehäuse über Pos 4…11.
> * **Wellrohr 18 mm** statt Schutzschlauch NW17, darin LAN-Kabel und
>   Ventilkabel; Stopfen links oben auf ø 15–16 gebohrt (§ 8).
> * **Ventil-Dose = Ventilkasten**, Öffnungen nach Foto vom 21.12. (§ 8).
>   Ventilkabel gebaut: weiß, 3 × 0,3 mm², rot Bereich 1, schwarz Bereich 2,
>   gelb 12 V minus.
> * **Tischprobe 21.12. bestanden** (§ 11): Rohwerte in Luft 773 / 780 / 776 /
>   769 an `Y0`…`Y3`, Relais schalten, Verteilerdosen ohne Kurzschluss. Offen:
>   Schritte 8/8a, 9, Werte in Wasser und der gültige Bereich der Rohwerte in
>   der Firmware (steht auf 100…500, in Luft kommen ≈ 775).
>
> Ader für Ader: `T100-Netzliste.md`, Nachtrag 21.12. Stand und Arbeitsplan:
> `T100-Projektstand.md`.

> **Geändert am 24.10., abends:** LAN-Kabel GND braun, +3,3 V orange, Signale
> blau und grün, weiß-gestreift = Reserve (§ 6). In der T100 sind die Zuleitungen
> `W17`/`W18` zu `-X7` rot, `W16` grün; `-X7` ist ein Wago 221, 3-polig, in der 230-V-Kammer (§ 8). Die Einspeisung am Relais
> liegt an `COM2` (§ 7). Kabelplan, Nachtrag 24.10., viertens.

> **Geändert am 24.10.:** Kein Filter mehr an `Y0`…`Y3` und kein eigener
> Pull-down an `D8` — im T100 ist kein Platz (Kabelplan, Nachtrag 24.10.).
> Dafür zwei Messungen vor dem Einbau (§ 11, Schritt 3a) und eine Prüfung
> der Rohwerte bei offenem Ventil (§ 11, Schritt 8b).
>
> **Ebenfalls 24.10.:** `-X7` (+3,3 V der Bodensensoren) liegt in der
> **230-V-Kammer** — so seit dem 11.10. im Modell. § 8, § 11 und § 12 sind
> nachgezogen.
>
> **Abgleich 24.10.:** Strangtabelle, Farbregel, Doppelkontakte und Kodierung
> in § 4, die Relaisklemmen in § 7 und die Wege in § 8 stehen jetzt auf dem
> Stand der Netzliste. Ältere Beschreibungen der Wege von BME280 und SDS011
> (§ 5, § 5a) sind als überholt markiert.

> **Geändert am 09.10.:** Das Doppelrelais ist um 180° gedreht (Schraubklemmen
> nach −x, Steuerleiste nach +x), weil der Kragen der Aderendhülsen rund 6,5 mm
> aus dem Klemmblock ragt und vor der Trennwand nur 7,1 mm waren. **`-X3` ist
> dabei ersatzlos entfallen** — der Rückleiter zur Ventil-Dose geht direkt unter
> die Minusschraube von `-T1`; `-X7` stand danach allein im Feld `WAGO_M` —
> **seit 11.10. in der 230-V-Kammer** (§ 8). **Die beiden
> NodeMCU-Leisten sind vertauscht**: das Board ist mit der Unterseite nach oben
> eingebaut, die `D`-Leiste liegt im Norden, die `A0`-Leiste im Süden. Alles dazu im Kabelplan, Nachtrag 09.10. (zweitens).

Elektrische Ergänzung zur Mechanik. Am 21.09. Zeile für Zeile gegen die
Quellen in `claude/quelle-v137/` nachgeprüft (`etage13.scad`,
`wanne13.scad`, `rost.scad`).

**Was die Prüfung geändert hat:**

1. **Der Multiplexer ragt seit v13.5b durch die Etage** (Platine z 21…40
   statt bis 29,0). Er wird von oben gesteckt, die LAN-Adern müssen also
   nach oben — der alte Satz „die LAN-Adern müssen gar nicht nach oben"
   ist hinfällig (§ 6, § 8).
2. **`A0` liegt auf der anderen Stiftleiste des NodeMCU als `D0`/`D6`/`D8`.**
   Strang A war als ein Stecker geplant und muss zwei werden; dasselbe
   Problem hat Strang D mit `VIN` (§ 4).
3. **JST-XH ist 2,50 mm, die Stiftleisten sind 2,54 mm.** Für alles, was
   auf eine Stiftleiste gesteckt wird, gehört Dupont 2,54 (§ 4).
4. **Das Wago-Feld links neben dem Relais steht seit v13.5k im Modell**
   (graviert, `WAGO_M` x −63,4…−45,0 / y −30,0…−11,9) — aber 0,15 mm
   schmaler als der gemessene Wago (§ 8).
5. **Die Etagendurchtritte sind andere geworden**: statt drei jetzt zwei
   plus das offene Feld `MCU_FREI` über dem NodeMCU (§ 8).
6. **Alle Gehäusestopfen müssen raus** — auch die sechs unbenutzten.
   Damit ist die Kabeleinführung offen (§ 12).

**Grundlage ist die Firmware**, nicht eine Annahme: Projekt
`C:\Users\Malte Kob\Documents\GitHub\sensors-software\airrohr-firmware`.
Pins aus `ext_def.h` Z. 104–243, Logik aus `airrohr-firmware.ino`
(`fetchSensorSoil()` ab Z. 3975, Pumpen-Init ab Z. 6892).

Aktiv laut `ext_def.h`: **SDS011**, **BME280**, **Bodenfeuchte**; kein
Display, kein DHT22, kein GPS.

Orientierung wie in der Mechanik: rechts = +x (230 V), links = −x
(MCU/Relais/Multiplexer), oben = +y, unten = −y.

## Die Bauteile, die feststehen

| Teil | Typ | Was daraus folgt |
|---|---|---|
| Doppelventil | Magnetventil 12 V, 1 Eingang / **2 Ausgänge**, stromlos geschlossen (ASIN B07FSM6TF2), **27,4 Ω je Spule** (gemessen) | 0,44 A und 5,3 W je Spule → **dreipoliges Kabel**: Spule 1, Spule 2, gemeinsamer Rückleiter |
| Netzteil 12 V | **`YODEE-1201000`** LED-Treiber, 12 V / **12 W = 1 A** DC, ca. 40 × 40 × 20 mm, **Schraubklemmen** `L`/`N` und `−`/`+` auf einer Längsseite, Schutzklasse II (am Bauteil abgelesen 03.10.; die Bestellung lief über ASIN B0G3ZYWJN2) | reicht mit Reserve, § 10. Die Tasche `PSU12` ist 50 × 40 × 20 — das Netzteil ist rund 10 mm kürzer, also Spiel in x: beim Einbau an die 230-V-Seite (+x) schieben, Klemmenseite nach −x |
| Relaismodul | MakerMind 2-Kanal, **3 V**, Low-Level-Trigger, Arbeitskontakt 10 A, Schraubklemmen (ASIN B0DBZMJ6HK) | **kein 5-V-Zweig für die Relais**, kein JD-VCC-Thema; `Vcc` kommt vom `3V3`-Pin des NodeMCU (§ 7) |
| Pumpe | Zisternenpumpe mit Druckschalter, schaltet bei Last selbst ein | die Relais schalten **nur die Ventile**, kein 230-V-Kontakt, der Einbausatz bleibt wie er ist |
| Sensoren | 4 × HW-390 kapazitiv, **2 je Bereich** — Bereich 1 = Balkon 1. OG, Bereich 2 = Balkon 2. OG | Firmware-Feld „Anzahl Sensoren Bereich 1;Bereich 2" = `2;2`; seit 20.12. **ein LAN-Kabel für beide Etagen** (§ 6) |

---

## 1. Die drei Stromkreise

| Kreis | Quelle | Verbraucher |
|---|---|---|
| 230 V~ | Zuleitung unten rechts | 12-V-Netzteil, 5-V-Netzteil (über Wago L / Wago N) |
| 12 V= | 12-V-Netzteil | Ventilspule 1, Ventilspule 2 — über die Relaiskontakte |
| 5 V= | 5-V-Netzteil | NodeMCU `VIN`, SDS011 Pin 3 |
| 3,3 V= | Regler auf dem NodeMCU | BME280, 74HC4051, 4 Bodenfeuchtesensoren **und die Relaisspulen** (entschieden 03.10., § 7) |

**Die 12-V-Masse bleibt von der Kleinspannungsmasse getrennt.** Der
Relaiskontakt ist potentialfrei; eine Verbindung der Massen bringt nichts und
holt sich nur die Schaltstöße der Ventile in die Messmasse — und A0
entscheidet über die Bewässerung.

---

## 2. 230-V-Seite (Kammer, +x)

Weg: Klemme `CLMP_NET` (57 / −15,8, unten rechts) → Mantelkabel in die
Zugentlastung → **in der Klemme abmanteln** → zwei Adern senkrecht durch den
Etagenschlitz in die Kammer → Wago L → Wago N.

> **Vorsicht mit den alten Koordinaten.** Die Zahlen für Tülle, `NET_SLOT`
> und die Wago-Lage in `T100-Einbausatz-Entwurf.md` stammen aus v11, als die
> 230-V-Seite noch auf **−x** lag. Seit v13.4 ist gespiegelt: Netz rechts
> (+x, Zuleitung unten rechts), MCU/Relais/Multiplexer links (−x). Maßgeblich
> ist `quelle-v137/`, nicht der alte Entwurf.

| Ader | Wago | von dort an |
|---|---|---|
| L (braun) | Wago L, 3-polig | 12-V-Trafo, 5-V-Netzteil |
| N (blau) | Wago N, 3-polig | 12-V-Trafo, 5-V-Netzteil |

Kein Schutzleiter — Kunststoffdose, Netzteile Schutzklasse II, alles danach
SELV. Bringt die Zuleitung einen grüngelben Leiter mit: in der Klemme
isoliert kappen, nicht auflegen.

**Korrigiert am 03.10. am Bauteil:** Das 12-V-Netzteil hat **Schraubklemmen,
keine Litzen** — zwei in die Gehäuseoberseite eingelassene Blöcke, Raster
5,08, Schrauben von oben: rot `L`/`N`, grün `−`/`+`, beide auf **derselben
Längsseite**. Eine Zugentlastung für Litzen braucht es damit nicht mehr.

Netzseitig gehen zwei **0,75-mm²-Adern** (`W9`, H05V-K, Aderendhülse 0,75/8) von
den Wagos in die `L`/`N`-Klemme. Sekundär geht **plus** (`W2`, gelb) durch den
unteren Giebelschlitz bei y −30 nach links an `COM1`; **minus** geht als `W6`
`−12V` (blau) direkt von der Minusschraube zur Ventil-Dose — seit dem 09.10.
ohne Wago (§ 8).

Die Tasche `PSU12` misst 50 × 40 × 20, das Netzteil rund 40 × 40 × 20: es
passt mit etwa 10 mm Spiel in x. **An die +x-Seite schieben** (bis x 56,
damit `NET_SLOT` frei bleibt) und die **Klemmenseite nach −x** drehen: dann
liegt `L`/`N` (am +y-Ende) nah an den Wagos und `−`/`+` (am −y-Ende) nah am
Schlitz y −30, und vor der Trennwand bleiben rund 10 mm für die vier Adern.
Weil die Führungsstege nur in y führen, braucht das 10 mm Spiel in x einen
Anschlag oder einen Kabelbinder — sonst wandert das Netzteil.

---

## 3. NodeMCU — verbindliche Pinbelegung

| Pin | GPIO | Firmware-Name | Geht an | Bemerkung |
|---|---|---|---|---|
| `D1` | 5 | `PM_SERIAL_RX` | SDS011 Pin 7 (TXD) | SoftSerial, 9600 Bd |
| `D2` | 4 | `PM_SERIAL_TX` | SDS011 Pin 6 (RXD) | |
| `D3` | 0 | `I2C_PIN_SDA` | BME280 `SDA` | beim Boot HIGH (Pull-up auf dem BME-Board) |
| `D4` | 2 | `I2C_PIN_SCL` | BME280 `SCL` | beim Boot HIGH, zugleich blaue LED |
| `D5` | 14 | `PUMP_1_PIN` | Relais `IN1` | **active low**: LOW = Ventil Bereich 1 auf |
| `D7` | 13 | `PUMP_2_PIN` | Relais `IN2` | **active low**; belegt den DHT22/OneWire-Pin |
| `D0` | 16 | `SOIL_MUX_S0_PIN` | 74HC4051 `S0` | |
| `D6` | 12 | `SOIL_MUX_S1_PIN` | 74HC4051 `S1` | |
| `D8` | 15 | `SOIL_MUX_S2_PIN` | 74HC4051 `S2` | **muss beim Boot LOW sein** — das macht der Pull-down auf der NodeMCU-Platine (≈ 12 kΩ, vor dem Einbau messen, § 11 Schritt 3a); kein eigener Widerstand, nie Pull-up |
| `A0` | ADC | `SOIL_PIN` | 74HC4051 `Z` | max. 3,2 V über den Bordteiler |
| `VIN` | — | — | +5 V vom Netzteil | |
| `3V3` | — | — | BME280, 4051, Sensoren | |
| `GND` (2×) | — | — | Masse-Schiene | |

Frei bleiben `D9`/`D10` (UART0) und `RST`. Bei `2;2` bleibt `S2` (`D8`)
dauerhaft LOW — die vier Kanäle brauchen nur `S0` und `S1`. Trotzdem
anschließen: die Firmware setzt alle drei, und die Erweiterung auf acht
Sensoren soll später keine Lötarbeit sein.

**`D7` ist die Abhängigkeit, die man im Kopf behalten muss:**
`second_pump_available()` (Z. 439) gibt Bereich 2 nur frei, solange
`dht_read` **nicht** gesetzt ist. DHT22 also nie aktivieren.

### Welche NodeMCU-Bauform — das entscheidet über die Versorgungspins

Die Signalpins `D0`…`D8` und `A0` liegen bei allen 30-poligen ESP8266-Boards
gleich. Unterschiedlich ist nur, was auf den beiden Plätzen neben `A0`
sitzt — und genau davon hängt ab, wie viele Doppelkontakte die
Kleinspannungsverteilung braucht (§ 4).

| Bauform | Leiste 1 (Seite `A0`) | Leiste 2 (Seite `D0`) | Summe `3V3` / `GND` |
|---|---|---|---|
| **V2 „Amica"** (schmal, CP2102) | `A0`, 2 × `RSV`, SD3…CLK, `GND`, `3V3`, `EN`, `RST`, `GND`, `VIN` | `D0`…`D8`, `RX`, `TX`, 2 × `3V3`, 2 × `GND` | 3 / **4** |
| **V3 „LoLin"** (breit, CH340) | wie V2, aber statt der beiden `RSV`: **`VU`** (5 V vom USB) und ein weiterer **`G`** | gleich | 3 / **5** |
| **V1.0 / ESP-12E-Devkit** | wie V2 | gleich | 3 / 4 |

**Die Einbaulage ist entschieden:** USB-Buchse auf der **−x-Seite**, Bauteile
nach oben. Damit liegt **Leiste 1** (`A0`, `VIN`) auf der **Nordseite**
(y ≈ 31,5, zum Multiplexer) und **Leiste 2** (`D0`…`D8`) auf der
**Südseite** (y ≈ 2,5, zum Relais). `A0` und `D0` zählen jeweils vom
+x-Ende. Die x-Lage jedes Pins steht in § 8 des Kabelplans.

**Der Plan in § 4 ist für den ungünstigsten Fall gerechnet** — vier
GND-Pins, also V2. Auf einem V3 ist ein GND-Pin mehr vorhanden; dort kann
einer der vier Doppelkontakte entfallen, am besten der mit Strang B
(Relaismasse), damit die Schaltströme einen eigenen Pin bekommen.

**Zwei Minuten am Board, bevor gecrimpt wird:** die Pins beider Leisten
abzählen und beschriften; `GND`-Pins mit dem Durchgangsprüfer gegen den
Masseanschluss der USB-Buchse verifizieren. Die Aufdrucke sind bei
Nachbauten nicht immer richtig.

> **`VU` ist kein Ersatz für `VIN`.** Auf dem V3 liegt `VU` direkt am
> 5-V-Zweig der USB-Buchse. Speist man dort ein, schiebt man Strom in den
> USB-Port zurück, sobald jemand zum Flashen ansteckt. Das 5-V-Netzteil
> gehört an `VIN`, und beim Flashen wird es abgezogen (§ 9).

---

## 4. Steckerplan — Flachbandkabel und selbst gecrimpte Stecker

Alles in der Dose wird steckbar: **Dupont 2,54 mm**, Kontakte selbst
gecrimpt aus zehnadrigem **Rainbow-Flachbandkabel AWG28**. Zange: Engineer
PA-09 oder SN-28B. Jeder Kontakt bekommt einen Zugtest, bevor er ins
Gehäuse einrastet.

> **Nicht JST-XH.** XH hat **2,50 mm** Raster, die Stiftleisten von
> NodeMCU, BME280, Multiplexer und Relaismodul haben **2,54 mm**. Bei zwei
> Polen sind das 0,04 mm und egal, bei fünf schon 0,16 mm — dann sitzt der
> letzte Kontakt schief auf dem Stift. XH ist ein Draht-an-Platine-System
> mit eigener Buchse auf der Leiterplatte; hier gibt es nur Stiftleisten,
> und dazu gehört Dupont. Dupont-Gehäuse rasten nicht: jeden Stecker mit
> einem Tropfen Heißkleber am Gehäusekragen sichern oder mit einem
> Kabelbinder an der nächsten Kante niederhalten.

**Farbregel** — sie gilt seit dem 10.10. **nur noch für A1, A2, E und G**. Der
Strang zum BME280, die Relaissteuerung (10.10.) und die Relaisklemmen (11.10.)
haben eigene Farben, und rot heißt am BME280 3,3 V. Beim Bauen nach der
Strangtabelle gehen, nicht nach der Farbe:

| Farbe | Funktion |
|---|---|
| rot | +5 V |
| orange | +3,3 V |
| schwarz | GND |
| braun / gelb / grün / blau / violett / grau / weiß | Signale, Reihenfolge je Strang unten |

| Strang | Pole | von | nach | Belegung (Pin 1 → n) |
|---|---|---|---|---|
| **A1** Analogader `W10` | 2, `A0`-Leiste Pos 1/2 | NodeMCU, `A0`-Leiste (Süd) | 74HC4051 oben | gelb `A0`→`Z` · schwarz `G`→`VEE` · Brücke schwarz `E`→`GD` |
| **A2** Kanalwahl `W11` | 3 + 4 + 4, `D`-Leiste | NodeMCU, `D`-Leiste (Nord) | 74HC4051 oben | grün `D0`→`S0` · orange `3V3 a`→`VCC` · schwarz `GND a`→`GD` · blau `D6`→`S1` · violett `D8`→`S2` |
| **B** Relais `W12` | `D`-Leiste 8…11 + 14/15 | NodeMCU, `D`-Leiste | Relais-Steuerleiste | grau `D5`→`In1` · violett `D7`→`In2` · weiß `3V3 b`→`Vcc` · blau `GND b`→`Gnd` (eigener Kontakt) |
| **C** BME280 `W13` | 4, `D`-Leiste Pos 4…7 | NodeMCU, `D`-Leiste | BME280 | orange `D3`→`SDA` · gelb `D4`→`SCL` · rot `3V3 a`→`VIN` · braun `GND a`→`GND` |
| **D** SDS011 `W14` | `D`-Leiste 1…3 + `A0`-Leiste 14/15 | SDS011, Originalkabel | NodeMCU | alle weiß mit Markierung: `TXD`→`D1` · `RXD`→`D2` · `GND`→`G` · `5 V`→`VIN` |
| **E** 5-V-Einspeisung `W4` | `A0`-Leiste 14/15 | Netzteil 5 V (gelötet) | NodeMCU `VIN`/`G` | rot · schwarz |
| **G** Sensorversorgung `W16` | `D`-Leiste 14/15 | NodeMCU `3V3 b` | `-X7` Pol 1, 230-V-Kammer — quer über den NodeMCU | **grün** (wie gebaut) |
| ~~Zuleitungen `W17` / `W18`~~ | — | **entfallen 21.12.** | LAN orange → `-X7` Pol 2, LAN weiß-orange → Pol 3, direkt | — |
| **F** Feldklemmen | — | LAN-Kabel | Wagos, dann A1/A2 | keine Steckverbindung, siehe § 6 |

> **Warum A in zwei Stecker zerfällt.** Der NodeMCU hat zwei Stiftleisten
> zu je 15 Polen, und die Aufteilung ist bei jedem ESP8266-NodeMCU
> dieselbe:
>
> * **Leiste 1**: `A0`, RSV, SD3…CLK, GND, `3V3`, EN, RST, GND, **`VIN`**
> * **Leiste 2**: `D0`, `D1`, `D2`, `D3`, `D4`, `3V3`, GND, `D5`, `D6`,
>   `D7`, `D8`, RX, TX, GND, `3V3`
>
> `A0` und `VIN` sitzen also **gegenüber** von `D0`…`D8`. Ein Strang A
> über sechs Pole gibt es nicht. Aus demselben Grund holt sich der SDS011
> seine 5 V nicht am `VIN`-Pin, sondern an der 5-V-Verteilung — sonst
> müsste Strang D über beide Leisten greifen, und der ganze Sensorstrom
> liefe zusätzlich über einen Steckkontakt der Platine.

### Sternpunkte durch Doppelkrimpung — keine Verteilerklemmen

Drei Verbraucher brauchen 3,3 V und sieben eine Masse; auf Leiste 2 gibt es
davon je zwei Pins. Statt Verteilerklemmen auf die Etage zu setzen (für die
es keinen Platz gibt), werden **zwei Adern in einen Kontakt gekrimpt**. Ein
Dupont-Kontakt ist für AWG22–28 spezifiziert; zwei AWG28 sind zusammen
0,16 mm², also etwa AWG25 — mitten im Bereich, und die Isolationsflügel
schließen über zwei Mänteln von je rund 0,85 mm noch sauber.

**Höchstens zwei Adern je Kontakt.** Drei wären rechnerisch noch im Bereich,
aber die Isolationskrimpung greift dann nicht mehr — und genau sie ist die
Zugentlastung.

**Gültige Belegung (Netzliste § 4, abgeglichen 24.10.)** — sieben
Doppelkontakte, davon einer als Zwillings-Aderendhülse an der Relaisklemme:

| Kontakt | führt |
|---|---|
| `A0`-Leiste Pos 1 `A0` | **einzeln** — `W10` `SOIL-AN` |
| `A0`-Leiste Pos 2 `G` | **einzeln** — Rückweg von `A0` (`W10` `GND`) |
| `A0`-Leiste Pos 14 `G` | 2 Adern — `W4` `GND` + `W14` `GND` |
| `A0`-Leiste Pos 15 `VIN` | 2 Adern — `W4` `+5V` + `W14` `+5V` |
| `D`-Leiste Pos 6 `3V3 a` | 2 Adern — `W11` (Mux-`VCC`) + `W13` (BME) |
| `D`-Leiste Pos 7 `GND a` | 2 Adern — `W11` + `W13` |
| `D`-Leiste Pos 14 `GND b` | **einzeln** — Relaismasse `W12`, Schaltstrom bleibt allein |
| `D`-Leiste Pos 15 `3V3 b` | 2 Adern — `W12` (Relais-`Vcc`) + `W16` (Bodensensoren, `-X7`) |
| Mux oben Pos 6 `GD` | 2 Adern — `W11` `GND` + Brücke `E`→`GD` aus `W10` |
| Relais `COM2` (Schraube) | 2 Adern — `W2` + `W3`, Zwillings-Aderendhülse (Foto 24.10.) |

> **Stand 03.10., überholt:** Bis zum 09.10. lag die Sensorversorgung `W16`
> auf Pos 10/11 der `A0`-Leiste, und es waren vier Doppelkontakte.

> **`VU` auf Position 3 der Nordleiste bleibt unbelegt.** Beim V3 liegt dort
> der 5-V-Zweig der USB-Buchse; eingespeist schiebt man Strom in den
> USB-Port zurück.

**Die alte Fassung (vier Doppelkontakte auf dem V2-Layout) ist damit
erledigt.** Sollte doch ein V2 „Amica" verbaut werden, gilt sie wieder:
dort sitzen auf Position 2 und 3 zwei `RSV`, und Strang A1 braucht zwei
Einzelkontakte oder ein zehnpoliges Gehäuse.

Damit entfallen die Verteilerklemmen für 3,3 V, GND und 5 V ersatzlos, und
mit ihnen der Strang E als eigenes Kabel: das 5-V-Netzteil geht direkt auf
`VIN`. Übrig bleiben die fünf Wagos aus § 8 — und die haben alle ihren Platz.

Drei Bedingungen:

* **Der Analogrückweg bleibt allein auf seinem Pin.** `A0` misst gegen
  Masse; teilt sich dieser Rückweg einen Kontakt mit der Relaisspule, misst
  man deren Schaltstrom mit. Auf Leiste 1 sitzt neben `A0` ohnehin ein
  eigener `GND`.
* **Die Netzteilader muss dünn sein.** Sie endet jetzt in einem
  Dupont-Kontakt; 0,5 mm² passt dort nicht hinein. AWG28 reicht: 440 mA über
  140 mm sind 26 mV Abfall.
* **Jeden Doppelkontakt einzeln ziehen prüfen.** Beide Adern gleich lang
  abisolieren, leicht verdrillen, zusammen einführen. Der häufigste Fehler
  ist, dass eine beim Krimpen zurückrutscht und nur mitgeklemmt aussieht.

**Kodierung:** Seit dem 10.10. hat kein Gehäuse mehr als fünf Pole, und die
Gehäuse sitzen auf festen Leistenpositionen (`D`-Leiste 1…3, 4…7, 8…11, 14/15;
`A0`-Leiste 1/2, 14/15) — jedes passt nur an seinen Platz, weil die Nachbarn
lückenlos anstoßen. Das 5-polige Gehäuse mit leerem Pin 3 für C entfällt; C
ist das 4-polige auf Pos 4…7. Beide Enden jedes Strangs mit A…G beschriften
(Schrumpfschlauch-Etikett).

**Was nicht ins Flachbandkabel gehört:** die 12-V-Lastseite (Ventilspulen,
0,3…0,5 A) und alles, was 230 V führt. AWG28 hat 0,08 mm² — für Signale und
die 3,3-V-Versorgung reichlich, für die Ventile zu wenig. Von den
Relais-Schraubklemmen zur Ventilklemme mit **0,5 mm² Litze**.

Der SDS011 bringt seine 7-polige Buchse mit; sein Kabel auf Länge kürzen und
darauf Strang D crimpen. Pinfolge am Sensor siehe § 5.

---

## 5. SDS011 (7-polige Buchse)

| SDS-Pin | Funktion | Ziel |
|---|---|---|
| 1 | n.c. | frei |
| 2 | PM2.5 (PWM) | frei |
| 3 | 5 V | +5 V |
| 4 | PM10 (PWM) | frei |
| 5 | GND | Masse |
| 6 | RXD | `D2` |
| 7 | TXD | `D1` |

**Korrigiert am 22.09.** (`T100-v1314-Sensorlage.md`): die Buchse sitzt auf
der **Oberseite** der Platine, XH 7-polig mit Raster 2,50, bei
**x −34,20…−25,40 / y 14,50…34,60 / z 9,50…15,50**, Steckrichtung **−x**.
Die frühere Angabe (y −23,5…−30,5) war falsch.

Freie Steckweite seit Rost v13.14: **18,5 mm**, begrenzt von der Innenwand
der Kabelklemme `CLMP_3K` bei x ≈ −52,7. Das Kabel geht also nach −x bis vor
die Klemme und von dort **senkrecht nach oben durch den linken Durchtritt**
(x −63,3…−49 / y 13,4…20,6) — nicht nach unten links. Der Weg ist damit kurz
und liegt neben den LAN-Kabeln.

> **Überholt am 13.10.:** Die vier SDS011-Adern steigen jetzt **in `MCU_FREI`**
> auf, zwischen MCU-Platine und Multiplexer — durch den linken Durchtritt
> liefen sie über die Westkante der MCU-Platine. Wege und Längen im Kabelplan,
> Nachtrag 13.10., fünftens.

## 5a. BME280 (I²C, 0x76)

`VIN` an **3,3 V** (nicht 5 V), `GND`, `SCL`→`D4`, `SDA`→`D3`; `CSB` und
`SDO` frei lassen. Stiftleiste zur Gehäusemitte (−x), wie auf dem Bund
graviert.

> **Wohin die Adern abgehen — nachgelesen in `bme13.scad` am 03.10.** Die
> Platine steht **senkrecht im Fenster**, in der x-z-Ebene: x 47,4…60,6,
> z 15,4…25,6, Platinenfläche bei y 7,4…10,9. Die vierpolige Winkelleiste
> sitzt an der **−x-Schmalkante** (dort sind 5,5 mm bis zur Verjüngung des
> Kanals, auf der Wandseite wären es 1,9 mm), und **die Stifte treten quer
> zur Platinenfläche aus, also nach −y** — aus dem Fenster heraus in den
> Gehäuseraum. Der Dupont-Stecker wird damit **von −y aufgesteckt** und
> steht bei x ≈ 44…47 / z ≈ 16…25 unter dem Bund.
>
> Strang C verlässt den Stecker also bei y ≈ −12 und läuft von dort nach
> −y und −x — nicht, wie früher gezeichnet, oben aus dem Kanal heraus.

> **Der längste Weg in der Dose.** Der BME sitzt im Zuluftkanal bei
> x 47,65…61,55 / y 1…10, also **unter dem Boden der 230-V-Kammer** — und
> dort gibt es bewusst keinen Durchbruch nach oben. Strang C muss deshalb
> unter der Etage außen herum: von der Stiftleiste nach −x bis vor die
> Sensorkante (x 35,4), dann nach −y am Sensor vorbei (bei y < 10 ist der
> Korridor frei, das Zuluftrohr liegt bei y 12…20), über den Längssteg bei
> y −17,5 hinweg auf das untere Rahmenband und nach −x bis zum Durchtritt
> x −62…−44 / y −38…−30. Rund 150 mm, gemeinsam mit dem SDS011-Kabel.
> Für I²C mit 100 kHz und den Pull-ups auf dem Modul unkritisch, aber
> **beim Einbau zuerst legen** — danach kommt man dort nicht mehr hin.

> **Überholt am 11.10.:** Der Strang geht jetzt **über die +y-Kante** — vom
> Stecker nach Norden, im Korridor x 31…36,4 auf z 27 unter der Etage, Aufstieg
> am Westende von `MCU_FREI` neben dem Multiplexer. 245…255 mm statt rund
> 290 mm. Kabelplan, Nachtrag 11.10., fünftens. **Zuerst legen** gilt weiter.

---

## 6. Multiplexer, LAN-Kabel und die Verteilerdose im Beet

**Neue Lage seit v13.5b.** Das Board WCMCU-3051 steht hochkant bei
**x −39,5…−9,5 / y 44**, Platine **z 21,0…40,0** — es **ragt durch die
Etage** (Plattenoberkante 32,5) und steht oben 7,5 mm frei. Geführt wird es
unten von zwei 4,4 mm dicken Schienen in der Wanne (x −43,0…−38,6 und
−10,4…−6,0, Oberkante 34,2) und oben von der Öffnung `MCU_FREI`
(x −58,0…−8,5 / y 34,0…46,7) in der Etage.

**Gesteckt wird also von oben**, auf der Seite der Etage, auf der auch der
NodeMCU liegt. Die alte Fassung dieses Plans ging noch von der Lage aus
v13.4 aus (x −19,5 / y 42, Oberkante z 29,0 unter der Etage) — das gilt
nicht mehr.

| 4051 | Ziel |
|---|---|
| `Vcc` | 3,3 V (Strang A2) |
| `GND`, `VEE` | Masse (A1 **und** A2) |
| `E`/`INH` | **fest auf GND** |
| `S0` / `S1` / `S2` | `D0` / `D6` / `D8` (Strang A2) |
| `Z` | `A0` (Strang A1) |
| `Y0`…`Y3` | Sensor 1…4 |
| `Y4`…`Y7` | frei für die Erweiterung |

**Zonenzuordnung ist reine Kanalreihenfolge** (die ersten
`soil_zone_1_sensor_count` Kanäle sind Bereich 1). Bei `2;2`:

| Kanal | Bereich | Ort | Ventil |
|---|---|---|---|
| `Y0`, `Y1` | 1 | Balkon 1. OG, LAN-Adern blau und grün | Relais 1 (`D5`) |
| `Y2`, `Y3` | 2 | Balkon 2. OG, LAN-Adern weiß-blau und weiß-grün | Relais 2 (`D7`) |

Die Reihenfolge ist zwingend: **das 1. OG muss auf `Y0`/`Y1`, das 2. OG auf
`Y2`/`Y3`.** Vertauscht man die beiden am Mux, gießt das Ventil des 1. OG
nach der Feuchte des 2. OG. In der Tischprobe am 21.12. geprüft.

### Seit 20.12.: ein LAN-Kabel für beide Etagen

Die Verteilerdosen sind Y-Verteiler mit drei Einführungen; durch die Dose
1. OG kann das Kabel deshalb nicht durchlaufen. Ein LAN-Kabel geht aus der Box
im Wellrohr bis in den Ventilkasten. Dort gehen die vier einfarbigen Adern
über vier Wagos 221-412 auf ein **zweites LAN-Stück** (4,2 m) zur Dose 1. OG;
die weiß-gestreiften laufen ohne Klemmstelle weiter zur Dose 2. OG.

| Ader | Funktion | in der Box | weiter |
|---|---|---|---|
| **blau** | Signal Sensor 1. OG links | `Y0` (Pos 8) | Abzweig → zweites LAN-Stück → Dose 1. OG |
| **grün** | Signal Sensor 1. OG Mitte | `Y1` (Pos 7) | wie blau |
| **braun** | Masse 1. OG | `GND` (Pos 9) | wie blau |
| **orange** | +3,3 V 1. OG | `-X7` Pol 2, direkt | wie blau |
| **weiß-blau** | Signal Sensor Mittelbalkon | `Y2` (Pos 6) | → Dose 2. OG |
| **weiß-grün** | Signal Sensor Fensterkasten links | `Y3` (Pos 5) | → Dose 2. OG |
| **weiß-braun** | Masse 2. OG | `VEE` (Pos 11) | → Dose 2. OG |
| **weiß-orange** | +3,3 V 2. OG | `-X7` Pol 3, direkt | → Dose 2. OG |

Alle acht Adern sind belegt, Reserve gibt es im Kabel nicht mehr. Die Massen
der beiden Etagen treffen sich nur am Multiplexer (Pos 9 und Pos 11 sind über
die Pad-Brücke derselbe Netzpunkt); auf den Balkonen nirgends verbinden.
Eine Erweiterung auf mehr Sensoren braucht deshalb ein zweites Kabel oder
eine gemeinsame Masse je Etage — erst entscheiden, wenn es so weit ist.

### Bis 20.12.: zwei LAN-Kabel, je Etage eines (überholt, als Verlauf)

Je Kabel zwei Sensoren: 2 Signaladern, dazu Versorgung und Masse. Von acht
Adern sind also sechs frei — **Masse und Versorgung dürfen und sollen
mehrfach belegt werden.** Parallele Adern derselben Funktion sind
unproblematisch, sie halbieren den Widerstand. Besser noch: die Paarstruktur
nutzen, damit jede Signalader ihren Rückweg in der eigenen Verdrillung hat.

| Paar | Ader | Funktion | Kanal Kabel 1 | Kanal Kabel 2 |
|---|---|---|---|---|
| blau | **blau** | Signal Sensor A | `Y0` | `Y2` |
| grün | **grün** | Signal Sensor B | `Y1` | `Y3` |
| braun | **braun** | **GND**, einzige Masseader des Kabels | `GND` Pos 9 | `VEE` Pos 11 |
| orange | **orange** | **+3,3 V**, einzige Versorgungsader — in der T100 weiter als `W17` / `W18` (rot) | `-X7` | `-X7` |
| alle vier | weiß-blau, weiß-grün, weiß-braun, weiß-orange | Reserve — bei Erweiterung Signal | — | — |

**Farben seit dem 24.10. (Malte):** die einfarbigen Adern tragen Funktion,
die weiß-gestreiften sind Reserve. braun ist GND und orange 3,3 V — angelehnt an
schwarz und rot in der T100. Jede Signalader liegt damit mit einer
Reserveader im Paar, nicht mehr mit ihrem Rückleiter; bei einem
Gleichspannungssignal, alle 10 s gelesen, ist das zweitrangig.

Seit dem 07.10. führt jedes Kabel **eine** Versorgungs- und **eine** Masseader;
in der Verteilerdose werden die beiden Sensoren dort zusammengelegt. Vier Adern
je Kabel bleiben damit Reserve. In der T100 gehen die Masseadern direkt auf den
Multiplexer, die Versorgungsadern über die roten Zuleitungen `W17`/`W18` auf `-X7`.

**Nicht 5 V, sondern 3,3 V.** Der HW-390 gibt eine Spannung nahe seiner
Versorgung aus; bei 5 V kämen bis 4,5 V an `A0` an, der verträgt 3,2 V. Mit
5 V bräuchte jeder Kanal einen Teiler am Mux-Eingang — überflüssige Bauteile
für einen Vorteil, den es nicht gibt: 2 × 5 mA über 20 m AWG24 fallen 18 mV
ab, die Doppelbelegung drückt das auf 9 mV.

**Sechs Masseadern, ein Sternpunkt.** Alle GND-Adern beider Kabel treffen
sich nur an einer Stelle — an der Masse-Schiene neben dem Multiplexer. Die
Massen der beiden Kabel **nirgends sonst verbinden**, insbesondere nicht auf
den Balkonen, sonst läuft eine Schleife über zwei Etagen.

**Am Mux-Eingang kein Filter** (gestrichen 24.10., im T100 ist kein Platz).
Die Signaladern gehen direkt auf `Y0`…`Y3`. Die Firmware wartet nach dem
Umschalten 5 ms; springen die Rohwerte bei offenem Ventil (§ 11, Schritt 8b),
wird 16-fach gemittelt oder der Median aus 5 genommen. Gegen eine Spitze aus
dem Kabel schützt nichts mehr den Multiplexer — dafür liegt ein vorbereitetes
Ersatzboard bereit (Kabelliste § 5).

Erweiterung auf drei oder vier Sensoren je Etage: dann werden weiß-gestreifte
Reserveadern (zuerst `weiß-blau` und `weiß-grün`) zu Signaladern (`Y4`…`Y7`);
Versorgung und Masse bleiben, wo sie sind. Nur Umklemmen in den Wagos, kein
neues Kabel.

### Verteilerdosen — eine je Balkon

| Punkt | Ausführung |
|---|---|
| Dose | **Y-Verteiler mit drei Einführungen** (vorhanden), keine Verschraubung nach oben, am besten liegend; Dose 1. OG innen am linken Geländer vor dem hinteren Seitenkasten, Dose 2. OG am linken Ende der Kästen des Mittelbalkons |
| Klemmen (Stand 20.12.) | +3,3 V und GND je 221-413 (LAN-Ader + 2 Sensoren), die beiden Signale je 221-412 (LAN-Ader + gelb) |
| Sensorleitungen | schwarzes Kabel, Adern **rot +3,3 V, schwarz GND, gelb Signal**; zugeschnitten 0,80 / 10,00 / 3,05 / 3,40 m |
| Sensoren | HW-390: Adern an die Stifte gelötet, Klarlack auf Schnittkanten, Loch und Lötstellen, Schrumpfschlauch mit Innenkleber 7 cm bis zur weißen Linie; kein Silikon |
| Farben | Dose 1. OG: LAN orange + 2 × rot auf +3,3 V, LAN braun + 2 × schwarz auf GND, LAN blau bzw. grün + gelb auf das Signal; Dose 2. OG ebenso mit weiß-orange, weiß-braun, weiß-blau, weiß-grün |
| LAN-Kabel | für außen zertifiziert; ab dem Ventilkasten mit dünnen schwarzen UV-Kabelbindern am Silikonschlauch, vor jeder Dose eine Tropfschlaufe |

Das **dreipolige Ventilkabel** geht **durch dieselbe obere linke Gummitülle
wie das LAN-Kabel** (Wandöffnung −64,3 / +17), senkrecht übereinander in
`CLMP_3K` — Entscheidung vom 04.10., bestätigt 20.12. Die frühere Fassung, es durch die eigene
Ventil-Durchführung der Dose (Rinne ø 6,1) zu führen, gilt nicht mehr; der
Weg steht vollständig in § 8.

Geplant war **3 × 0,5 mm², ohne grüngelbe Ader**, Außen-ø ≤ 5,5 mm. **Gebaut
(20.12.) ist das vorhandene weiße Kabel 3 × 0,3 mm²** (5 m): rot an `NO1`
(Bereich 1. OG), schwarz an `NO2` (Bereich 2. OG), gelb an die Minusschraube
von `-T1`, Aderendhülsen 0,34 mm². Es läuft im **Wellrohr 18 mm** zusammen mit
dem LAN-Kabel (§ 8) — UV-Festigkeit ist keine Anforderung.

Es endet nach rund **2,85 m** im **Ventilkasten**; dort sitzen die Wagos
Bereich 1 und Bereich 2 (je 221-413) und Rückleiter (221-415), beide Spulen
und die beiden Freilaufdioden (Ring an die geschaltete Klemme). **Die
Rückleiter beider Spulen werden dort zusammengelegt**, nicht einzeln
zurückgeführt. Abfall mit dem gebauten Kabel: ≈ 0,25 V, wenn beide Ventile
offen sind — weit über der Anzugsgrenze von 10,2 V. Die Zahlen darunter
gelten für die alte Planung.

Spannungsabfall bei 1,5 m, 3 × 0,5 mm²: **46 mV** für ein Ventil, **69 mV**
wenn beide zugleich offen sind (der gemeinsame Rückleiter führt dann den
doppelten Strom). Vier Adern mit getrennten Rückleitern sparten davon 23 mV —
siehe § 10, warum das nichts bringt und was dagegen spricht.

---

## 7. Relaismodul 3 V und die Spulenstromquelle

**Festgestellt am 03.10. am Foto der Etage mit eingebauten Elementen:**
BESTEP „2 Relay Module" mit zwei
**JQC3F-03VDC-C** (10 A 250 VAC / 10 A 30 VDC). Steuerleiste 4-polig,
gerade, Stifte nach oben, Aufdruck in dieser Reihenfolge:

| Pos | Pin | Ziel |
|---|---|---|
| 1 | `Vcc` | 3,3 V — **Quelle siehe unten** |
| 2 | `In1` | `D5` |
| 3 | `In2` | `D7` |
| 4 | `Gnd` | Masse, **eigener Kontakt** auf Pos 14 der Südleiste |

**Kein Optokoppler, kein `JD-VCC`-Jumper** — auf der Platine sitzen nur die
beiden Treiberstufen mit Kanal-LEDs und eine Betriebs-LED. Steuermasse und
Spulenmasse sind damit dieselbe, und der Spulenstrom läuft durch den
`Gnd`-Kontakt der Steuerleiste. Deshalb bekommt er seit dem 03.10. einen
eigenen Dupont-Kontakt (§ 4).

Low-Level-Trigger und 3-V-Spulen passen direkt zum NodeMCU — kein
Pegelwandler, kein JD-VCC-Jumper.

> **Entschieden am 03.10.: `Vcc` kommt vom `3V3`-Pin des NodeMCU.**
> Der Spulenstrom wird als unkritisch angenommen; **`-A5` entfällt**, und
> damit auch der 5-V-Zweig für die Relais. Strang B hängt komplett an der
> Südleiste: `3V3` auf Pos 15, `GND` auf Pos 14 — beide als **eigener
> Kontakt**, der Schaltstrom teilt sich keinen Crimp (§ 4).
>
> **Zwei Dinge gehören trotzdem dazu**, weil sie nichts kosten:
>
> 1. **100 µF direkt am Modul** zwischen `Vcc` und `Gnd`. Der Anzugsstrom
>    ist eine kurze Spitze; der Elko nimmt sie dem Regler ab.
> 2. **Woran man es merken würde, falls die Annahme nicht trägt:** der ESP
>    startet beim Anziehen eines Ventils neu (Brownout-Reset), oder das
>    WLAN bricht im selben Moment ab. Tritt das auf, ist die Lösung ein
>    kleines AMS1117-3,3- oder Mini-360-Modul aus den 5 V, mit `Vcc` daran
>    und gemeinsamer Masse — der Kabelbaum ändert sich dafür nicht, nur die
>    orange Ader von `W12` wird umgehängt.
>
> Das verbaute Relais ist ein `JQC3F-03VDC-C`, also ein Leistungstyp in
> SRD-Bauform; wer die Zahl doch wissen will, misst den Spulenwiderstand mit
> dem Ohmmeter an den beiden Spulenpins.

**Je 10 kΩ von `IN1`/`IN2` nach 3,3 V.** Zwischen Reset und `setup()` sind die
Ausgänge hochohmig; ohne Pull-up kann ein Ventil beim Booten oder Flashen
kurz öffnen.

### Lastseite — beide Kontakte direkt an +12 V

Klemmenreihenfolge je Block (am Teil abgelesen, 11.10.): **oben `NO`, Mitte
`COM`, unten `NC`**. Die Einspeisung liegt jeweils am mittleren Anschluss; die
Zwillingshülse mit `W2` und `W3` steckt an `COM2` (Foto 24.10.).

| Kontakt | Beschaltung | Ader |
|---|---|---|
| `COM1` | Drahtbrücke von `COM2` | `W3` **gelb** |
| `COM2` | +12 V vom Netzteil | `W2` **gelb** + `W3` — Zwillings-Aderendhülse (Foto 24.10.) |
| `NO1` | Ventilspule 1 | `W6` `VALVE-1` **rot** |
| `NO2` | Ventilspule 2 | `W6` `VALVE-2` schwarz |
| `NC1`, `NC2` | frei | — |
| gemeinsamer Rückleiter | 12-V-Minus, direkt an der Minusschraube von `-T1` | `W6` `−12V` blau |

**Entschieden: keine Verriegelung.** Beide Bereiche schalten unabhängig; das
Netzteil trägt auch den ungünstigsten Fall (§ 10).

> **Wie oft öffnen wirklich beide?** Selten. Die Balkone trocknen
> unterschiedlich schnell aus, ihre Gieß-Zyklen laufen also versetzt, und
> innerhalb eines Zyklus ist das Ventil nur eine von sechs Minuten offen
> (1 Minute gießen, 5 Minuten Sickerpause). Ausgeschlossen ist es nicht —
> die Firmware prüft jeden Bereich für sich gegen dieselbe Schwelle
> `soil_low_percentage` (58 %), nicht die Bereiche gegeneinander, und nach
> einem heißen Tag liegen beide darunter. **Für die Auslegung ist die Frage
> erledigt:** beide Fälle sind abgedeckt, der Trafo trägt auch den
> Überschneidungsfall (§ 10).
>
> **Falls der Trafo bei zwei offenen Ventilen doch einbricht** (Schritt 7 der
> Inbetriebnahme), gibt es zwei Wege, und der Vorzug liegt bei der Software:
>
> * **Im Code**, rund zehn Zeilen in `control_pump()`: Bereich 2 nicht
>   einschalten, solange `PUMP_STATE[0]` gesetzt ist, mit eigenem
>   `PumpAutoReason` für die Statusseite. Die Automatik-Buchhaltung läuft
>   dann gar nicht erst an, es wird also keine Laufzeit verbucht, die es
>   nicht gab. Aushungern kann Bereich 2 nicht: Bereich 1 gießt höchstens
>   `pump_auto_burst_minutes` am Stück und ist danach fünf Minuten in der
>   Sickerpause.
> * **In der Verdrahtung**, ein Draht: `COM 2` nicht an `COM 1`, sondern an
>   **`NC 1`** — dann kann Relais 2 nur durchschalten, solange Relais 1
>   abgefallen ist. Das Modul braucht dafür `NC`-Klemmen, und die Firmware
>   merkt nichts davon.

* **Freilaufdiode 1N4007 direkt am Ventil**, je Spule eine, Kathode an +12 V.
  Ohne sie brennen die Kontakte, und der Abschaltimpuls läuft über 20 m
  Leitung zurück in die Dose.
* ~~**470 µF / 25 V am 12-V-Ausgang**~~ — **vorerst nicht eingebaut**
  (08.10., § 10); Schritt 8 der Inbetriebnahme entscheidet.

---

## 8. Klemmen, Wagos und Durchführungen

Nachgelesen in `quelle-v137/wanne13.scad` und `etage13.scad` — das gilt:

| Leitung | ø | Klemme in der Wanne |
|---|---|---|
| 230 V, ein Kabel | 8,6 | `CLMP_NET` (57 / −15,8) — unten rechts, Schlitz 8,6 breit, 2 Rippen |
| LAN-Kabel zum 2. OG und Ventilkabel (seit 20.12.) | Schlitz 7,6 breit | `CLMP_3K` (−57 / 16,5) — **beide senkrecht übereinander in einer Klemme**, eine Gehäuseöffnung |

Seit dem 20.12. sind es zwei Kabel: 6,8 + 5,5 = **12,3 mm** in einem Schlitz,
der von z 8,0 bis 29,3 reicht (21,3 mm). Bis dahin waren es drei
(6,8 + 6,8 + 5,5 = 19,1 mm, 2,2 mm Reserve). In der Breite ist 7,6 gegen
ø 6,8 knapp, aber das ist Absicht: der Kabelbinder soll den Stapel
zusammenziehen.

| Öffnung in der Etage | Lage | Größe | wofür |
|---|---|---|---|
| `DURCH` links | x −63,3…−49,0 / y 13,4…20,6 | 14,3 × 7,2 | **SDS011-Kabel**; liegt direkt über `CLMP_3K`. Die 3,3-V-Versorgung der Bodensensoren geht seit 11.10. nicht mehr hier, sondern durch `MCU_FREI` und den oberen Giebelschlitz in die Kammer |
| `DURCH` unten links | x −62,0…−44,0 / y −38,0…−30,0 | 18,0 × 8,0 | **Ventiladern** nach oben; der BME280-Strang steigt seit 11.10. in `MCU_FREI` auf |
| `MCU_FREI` | x −58,0…−8,5 / y 34,0…46,7 | 49,5 × 12,7 | der Multiplexer, dazu seit 11./13.10. der BME280-Strang (Westende), die SDS011-Adern und am Ostende die beiden 3,3-V-Adern des LAN-Kabels (orange, weiß-orange; seit 21.12. direkt, bis dahin `W17`/`W18`); die LAN-Signal- und Masseadern bleiben unten |
| `NET_SLOT` | x 56,0…61,4 / y −18,5…−11,0 | 5,4 × 7,5 | die zwei 230-V-Adern in die Kammer |
| DC durch die Trennwand | oberer Giebelschlitz y 8…24, unterer y −38…−22 | Giebel 16 × 14 | **oben:** die 3,3-V-Adern zu `-X7` · **unten:** 5 V (`W4`) und 12 V (`W2`) |

Die Öffnung „oben, 20,5 × 8,5" aus der alten Fassung gibt es nicht mehr —
seit v13.5c ist daraus das große Feld `MCU_FREI` geworden.

Die beiden DC-Schlitze: der **untere** (y −30) liegt neben den Sekundärklemmen
beider Netzteile und führt seit dem 11.10. 5 V und 12 V nach links; der
**obere** (y 16) gehört seither allein den 3,3-V-Adern zu `-X7` in der
Kammer. Je Klemme zwei Kabelbinder.

### Die vier Wege, in Reihenfolge des Einbaus

| Leitung | Weg |
|---|---|
| 230 V | Wandöffnung (64,3 / −17) → `CLMP_NET` → in der Klemme abmanteln → `NET_SLOT` → Wago L / N |
| 5 V | Netzteil in der Kammer → **unterer** Giebelschlitz (seit 11.10.) → östlich am Relais-Steckergehäuse hoch, über die Relaisblöcke → Strang E an `VIN`/`G` der `A0`-Leiste |
| 12 V | Netzteil in der Kammer, `+` → unterer Giebelschlitz (y −30) → südlich an den Klemmblöcken vorbei → `COM1`. `−` geht als `W6` direkt zur Ventil-Dose |
| Ventil (3-adrig) | Wandöffnung (−64,3 / +17) → `CLMP_3K` → **unter der Etage nach −y** entlang des linken Rahmens, dabei **unter dem Abluftrohr hindurch**: zwischen y −8 und −24 muss die Mantelachse auf **z ≤ 7,7** bleiben, das Kabel liegt dort praktisch auf dem Rost → `DURCH` unten links → `NO1`, `NO2`; der Rückleiter an die Minusschraube von `-T1` |
| SDS011 | XH-Buchse oben auf der Platine (x −34,2 / y 14,5…34,6 / z 9,5…15,5) → unter der Etage → **Aufstieg in `MCU_FREI`** (seit 13.10.) → Strang D |
| BME280 | Stecker nach −y → an der **+y-Kante** nach Westen, Korridor x 31…36,4 auf z 27 → **Aufstieg am Westende von `MCU_FREI`** (seit 11.10.) → Strang C (§ 5a) |
| LAN-Kabel (seit 20./21.12.) | `CLMP_3K`, ab dort ≈ 15 cm Mantel ab → **sechs Adern unter der Etage nach +y** an der Blechdose vorbei zur **unteren Mux-Reihe**, ein 8-poliges Gehäuse über Pos 4…11: `Y0`…`Y3` (blau, grün, weiß-blau, weiß-grün) sowie `GND` (Pos 9, braun) und `VEE` (Pos 11, weiß-braun). Die zwei **Versorgungsadern** (orange, weiß-orange) steigen **direkt** am Ostende des Multiplexers in `MCU_FREI` auf, laufen schräg über das Ostende des NodeMCU zum **oberen Giebelschlitz** der Trennwand und in der 230-V-Kammer zu `-X7` Pol 2 und 3 (Weg vom 13.10.; `W17`/`W18` entfallen) |

> **Korrigiert am 03.10.** Hier stand, die sechs Adern müssten nach oben
> durch `MCU_FREI`. Das gilt nur für die Stränge A1/A2, die **vom NodeMCU**
> kommen. Die Mux-Platine reicht von z 21 bis 40 und steckt damit mit der
> unteren Reihe **unter** der Etage — die vier LAN-Signaladern bleiben
> unten. Nach oben muss aus diesem Eck nur `W16` (3,3 V und GND vom
> NodeMCU zu den Mini-Wagos), und das durch `DURCH` links.
>
> **Überholt:** `W16` ist seit dem 07.10. einadrig und kommt seit dem 09.10.
> von der `D`-Leiste Pos 15; seit dem 11.10. geht er durch den oberen
> Giebelschlitz zu `-X7` Pol 1 in der 230-V-Kammer.

Die beiden Wege unter der Etage kreuzen sich nicht: der eine läuft nach −y,
der andere nach +y, beide am linken Rahmen. Die Ecken sind dort frei — das
Rost ist ab |x| 43,8 und |y| 22,5 ausgeschnitten (`EKL`), es bleibt nur der
7-mm-Klotz der Dose bei x −61,6…−53,2 / y 22…31,8, an dem das LAN-Bündel
innen vorbeigeht.

### Fünf Wagos — und nur drei neue

**+12 V braucht keinen Wago.** Die Trafoader geht in `COM 1`, von dort eine
Drahtbrücke nach `COM 2`, die beiden Ventiladern in `NO 1` und `NO 2` — alles
Schraubklemmen auf dem Modul. Übrig bleibt der Minus-Sternpunkt.

| Wago | Typ | belegte Pole | Ort |
|---|---|---|---|
| **L** | 3-polig | Netz L · 12-V-Trafo · 5-V-Netzteil | 230-V-Kammer, Halter vorhanden (`PW` x 14,8 / y 28,25) |
| **N** | 3-polig | Netz N · 12-V-Trafo · 5-V-Netzteil | zweiter Halter (x 35,0 / y 28,25) |
| ~~**12 V −**~~ | — | **entfallen 09.10.** | der Ventil-Rückleiter geht direkt unter die Minusschraube von `-T1` |
| **+3,3 V** `-X7` | **Wago 221, 3-polig** | Pol 1 `W16` von Pos 15 der `D`-Leiste (**grün**, wie gebaut) · Pol 2 LAN orange (1. OG) · Pol 3 LAN weiß-orange (2. OG), seit 21.12. direkt. Kein Isolierschlauch | **230-V-Kammer**, wie im 3D-Modell |
| ~~GND~~ | — | **entfallen 07.10.** | die beiden orangen Adern gehen direkt auf `-A2` Pos 9 und Pos 11 |

**Der Puffer-Elko entfällt vorerst** (Entscheidung 08.10., § 10). Falls er
kommt: Minus als zweite Ader unter die Minusschraube von `-T1`, Plus an `COM1` (seit 24.10.; `COM2` trägt die Einspeisung),
beide mit Zwillings-Aderendhülse. *Der Rest dieses Absatzes ist Stand 08.10.:*
`-X3` bleibt trotzdem 3-polig: Pol 3 ist die Reserve für sein Minus, das Plus käme an
`COM 2`. Im Feld `WAGO_M` (18,4 × 18,1 mm) ist Platz für **zwei 3-polige Wagos
übereinander** — einer ist `-X3`, der zweite Platz bleibt frei. Beim Stapeln
sind die Hebel des unteren verdeckt, also keinen festkleben, sondern mit
Kabelbinder oder Schaumklebeband festlegen.

Kleinspannung braucht sonst keine Klemmen: 3,3 V und 5 V werden in den
Steckern verteilt (§ 4).

### Wohin ohne Halter — mit den Maßen aus v13.7

Die 230-V-Kammer ist voll: das Wago-Feld reicht nach `KI` nur von x 4 bis
45,8, die beiden vorhandenen Wagos (je 18,55 × 18,1 × 8,15, gemessen am
14.09.) liegen bei x 5,5…24,1 und 25,7…44,3. Dort kommt nichts mehr hinein
— und 12 V hat in der Netzkammer ohnehin nichts verloren.

> **Seit 11.10. gilt das nur für die Grundfläche.** `-X7` (3,3 V) sitzt in der
> Kammer — ein **3-poliger Wago 221**, wie im 3D-Modell. Erst `-X1`/`-X2` klemmen, dann `-X7` setzen; die
> 3,3-V-Adern von den Netzadern weg fixieren.

**Das Feld links neben dem Relais steht seit v13.5k im Modell:**
`WAGO_M = x −63,4…−45,0 / y −30,0…−11,9`, 0,6 mm tief graviert, bewusst
ohne Halter. Es ist laut Quelltext das einzige zusammenhängende freie Feld
auf der Etage (0,0 mm² Struktur darauf), und seit v13.5m ist es auch
vollständig von Platte unterlegt (333,04 von 333,04 mm²) — die alte
Einschränkung wegen der Stopfenfreistellung in der Ecke ist mit
`stopfen_frei()` entfallen.

> **Ein Maß stimmt nicht:** das Feld ist **18,4 mm** breit, der gemessene
> Wago **18,55**. Ein 3-poliger Wago in Originalgröße steht also 0,15 mm
> über und stößt an die Kante der Relaisplatine (x −45,5); gedreht hilft
> nicht, in y sind es 18,1 gegen 18,1, also null Luft.
> **Deshalb dort ein Mini-Wago** (221-2413, rund 8 mm breit): der 12-V-Kreis
> führt 0,44 A, das ist für die Mini-Baureihe nichts, und im Feld bleibt
> Platz für einen zweiten. Wer den großen behalten will, muss das Feld auf
> 19,0 × 18,5 aufziehen (0,4 mm Luft wie bei `CLP` üblich) — dafür müsste
> das Relais 1 mm nach +x, zur Trennwand hin sind noch 3,5 mm frei.

Nach oben ist an dieser Stelle Platz: bis zur Deckelunterseite bleiben
mindestens 12,5 mm, ein Wago ist 8,15 hoch. **Unter die Platinen geht
nichts** — Plattenoberkante 32,5, Unterkante NodeMCU 37,0, Unterkante
Relais nur **34,5** (vier 2-mm-Pads).

~~Der Mini-Wago der LAN-Versorgung bleibt unter der Etage~~ — **seit dem 09.10. steht er oben im Feld `WAGO_M`, seit der Relaisdrehung dort allein; unter der Etage sitzt keine Klemme mehr. Seit dem 11.10. liegt er in der 230-V-Kammer.** Der folgende Absatz beschreibt den alten Stand: gleich
hinter der Klemme `CLMP_3K`. Dort werden **Versorgung und Masse**
zusammengeführt — vier Adern je Wago plus der Abgang zum NodeMCU (`W16`).

> **Entschieden am 03.10.: die vier Signaladern werden direkt gecrimpt.**
> Sie sind AWG24 **massiv** und gehen **ohne Zwischenklemme** an die untere
> Reihe des Multiplexers (`Y0`…`Y3`, z ≈ 22, unter der Etage). Vier weitere
> Mini-Wagos haben dort keinen Platz: der einzige freie Streifen
> x −42…−35 / y −22…0 ist 7 mm breit, vier 221-2411 brauchen rund 34 mm.
>
> Damit das starre Stück nicht als Hebel wirkt:
>
> 1. **Kabelbinder unmittelbar hinter `CLMP_3K`**, durch die Rippen der
>    Klemme — das ist die Zugentlastung, nicht der Steckkontakt.
> 2. Je Ader rund **20 mm Serviceschleife**, locker gelegt, nicht gespannt.
> 3. **Isolationskrimpung sorgfältig schließen.** Bei massivem Draht hält
>    nur sie zuverlässig; die Leiterkrimpung federt nicht nach.
> 4. Jeden der vier Kontakte nach dem Crimpen **einzeln ziehen**.
> 5. Beim Ausbau **am Gehäuse ziehen, nie an der Ader** — massiver Draht
>    bricht an der Krimpstelle.
>
> Der Dupont-Kontakt ist für AWG22–28 spezifiziert, 0,2 mm² massiv liegt
> mitten darin. Nur nicht mehrfach hin- und herbiegen: einmal legen, dann
> liegen lassen.

> **Korrigiert am 03.10. — das Abluftrohr steht genau dort.** Der Satz, das
> linke Rahmenband sei von y −22,5 bis y +10 frei, galt für die Platte und
> das Rost, nicht für den Raum darunter. Das **Abluft-Innenteil** (ø 20,
> Achse y −17 / z 20,5, von x −29,6 bis −70,3, oben auf z 29,3 abgeflacht)
> belegt in diesem Band **y −27…−7 über die volle Länge**. Darunter bleiben
> am tiefsten Punkt nur **7,5 mm** (z 3…10,5) — genug für Adern, zu wenig
> für eine Klemme.
>
> Was wirklich frei ist, gerechnet gegen `luft13.scad`:
>
> | Bereich | frei | passt |
> |---|---|---|
> | hinter `CLMP_3K`, y −6…+12, **ab z 8** (über der Schraubaufnahme) | 22 × 18 × 21 mm | der Mini-Wago, einlagig |
> | dasselbe, aber z 3…8 | durch die Schraubaufnahme (−57 / −2,5) ø 7,4 unterbrochen | nichts |
> | unter der Abluft, y −27…−8 | 22 × 19 × **7** mm | nur Adern |
> | südlich der Abluft, y −46…−29 | 26 × 17 × 26 mm | ja, aber dort liegt der Durchtritt `DURCH` unten |
>
> *(Stand 03.10., überholt — seit 11.10. in der 230-V-Kammer.)*
> **`-X7` sitzt deshalb bei x −63…−50 / y −6…+10,6, z 8,0…16,2**,
> Leitereinführung nach **+y**, zur Klemme hin. Kleinster Abstand zur Rohrwand
> der Abluft: **9,0 mm**, darüber bleiben 13,3 mm bis zur Etage.
>
> **Bis zum 07.10. waren es zwei gestapelte 221-2415** bei x −63…−42,
> `-X8` (GND) auf z 8,0…16,2 und `-X7` (3,3 V) darüber auf z 19,0…27,2 — damals mit
> 1,0 mm zur Rohrwand und 4,6 mm bis zur Etage. Das war die engste Stelle des
> ganzen Aufbaus; siehe Kabelplan, Nachtrag 07.10.

Platz ist dort, aber nicht beliebig: zwischen Rostoberkante (z 3) und
Etagenunterkante (29,5) sind 26,5 mm, und das linke Rahmenband
x −63,6…−51,6 ist nur **nördlich von y −7** über die volle Höhe frei —
südlich davon steht das Abluftrohr. Der Etagenpfosten bei (−57 / −2,5)
reicht als Schraubaufnahme der Dose bis z 7,8.

Halten ohne Halter, in dieser Reihenfolge:

1. **Kabelbinder** — unten durch die Rippen von `CLMP_3K`, oben durch den
   Durchtritt x −62…−44 / y −38…−30, der ohnehin für das Ventilkabel da ist.
2. Doppelseitiges Schaumklebeband auf die Etagenplatte.
3. Notfalls eine Lasche aus dem Reststück Flachbandkabel.

Lose liegen lassen ist keine Option: die Dose hängt senkrecht an der Wand,
ein loser Wago wandert bis zur nächsten Schraube.

---

### Gehäusedurchführungen — die zehn Stopfen sind die Dichtungen (05.10.)

**Entschieden:** alle zehn Gummistopfen der Dose bleiben drin und übernehmen
die Abdichtung. Die früher geplanten gedruckten Blindstopfen und
Einführungsplatten entfallen damit.

Es sind **zehn**, nicht acht — frühere Fassungen dieses Plans haben die beiden
Luft-Durchbrüche nicht mitgezählt, weil dort die gedruckten Wandstutzen sitzen
und keine Kabel:

| Lage | Durchbrüche | belegt mit |
|---|---|---|
| Schmalseiten, y ±17, z 20,5 | 4 | Zuluft-Stutzen · Abluft-Stutzen · 230 V · Wellrohr 18 mm mit LAN- und Ventilkabel (seit 20.12.) |
| Längsseiten, x −34 / 0 / +34, y ±47,2 | 6 | blind |

**Bohrung je Stopfen.** Der Stopfen ist ø 26; was gebohrt wird, bestimmt die
verbleibende Gummiwand:

| Durchbruch | Bohrung | Gummiwand |
|---|---|---|
| −64,3 / +17 | **ø 15–16** für das Wellrohr 18 mm (Rillengrund ≈ 15), gebohrt 22.12., ein zweiter als Reserve; bis 20.12. geplant ø 21 für NW17 | ≈ 5 mm |
| +64,3 / −17 | ø 8,6 für das 230-V-Kabel | 8,7 mm |
| ±64,3 / ∓17 (Luft) | **ø 20** um den Wandstutzen | 3,0 mm |
| sechs Längsseiten | keine | — |

Die beiden Luftdurchbrüche gewinnen dadurch zum ersten Mal eine Dichtung: der
Wandstutzen steht dort bisher mit rund 3 mm Luft ringsum in der Öffnung, und
nichts schließt sie. **Außendurchmesser am gedruckten Stutzen nachmessen,
bevor gebohrt wird.**

**Die Nase muss ab.** Jeder Stopfen ragt `PLUG_P` = 3,50 mm nach innen, und die
Etage ist seit v13.5m genau darauf gebaut, dass **keiner** drinsteckt —
`stopfen_frei()` wurde ersatzlos gestrichen, die Platte ist seither rundum
geschlossen. Durchgerechnet gegen Platte, Kammerwand, Multiplexer-Schienen und
Kabelklemmen:

| Stopfen | Etagenplatte | Mux-Schiene | Kabelklemme |
|---|---|---|---|
| −64,3 / +17 (Schlauch) | 71 mm³ | — | 190 mm³ `CLMP_3K` |
| −64,3 / −17 (Abluft) | 124 mm³ | — | — |
| +64,3 / −17 (230 V) | 113 mm³ | — | 212 mm³ `CLMP_NET` |
| +64,3 / +17 (Zuluft) | 124 mm³ | — | — |
| −34 / −47,2 · 0 / −47,2 · +34 / −47,2 | je 124 mm³ | — | — |
| **−34 / +47,2** | 0 | **346 mm³** | — |
| **0 / +47,2** | 123 mm³ | **293 mm³** | — |
| +34 / +47,2 | 124 mm³ | — | — |

Der Regelfall ist eine Kappe: die Etagenplatte liegt 9,0 mm über der
Stopfenachse (z 20,5), der Scheitel 4,0 mm darüber. Betroffen sind die inneren
2,78 mm — davor beginnt die Platte 0,72 mm hinter dem Kragen.

Die zwei Ausreißer auf der oberen Längsseite sind etwas anderes: dort stehen
die **Multiplexer-Schienen** (y 40,5…47,5, Oberkante z 34,2) unmittelbar vor
dem Durchbruch. Das ist keine Kappe oben, sondern ein Biss quer durch die
Mitte.

> **Der einfachste Schnitt erledigt alle zehn auf einmal: die inneren 3,5 mm
> bündig mit der Gehäuseinnenwand abschneiden.** Sämtliche Zahlen oben liegen
> vollständig in dieser Nase. Der Dichtsitz liegt am Kragen und in der
> Wandstärke, nicht in der Nase. **Vorher am echten Stopfen prüfen, ob die Nase
> die Rastlippe trägt** — wenn ja, fällt er nach dem Schnitt heraus, und es
> bleibt beim Abflachen: 4 mm vom Scheitel über die inneren 3 mm, bei den zwei
> Stopfen an den Mux-Schienen zusätzlich eine 4,4 mm breite Kerbe über die
> volle Höhe.

### Der Schutzschlauch zwischen den Gehäusen

> **Überholt seit 20.12.:** Zwischen Box und Ventilkasten liegt das **Wellrohr
> 18 mm** (weiß, innen 14,5 mm), darin nur LAN-Kabel und Ventilkabel.
> Box und Ventilkasten hängen gleich hoch, das Wellrohr läuft 0,2 m darunter
> waagerecht; an der Hausecke, dem tiefsten Punkt, bekommt es unten ein
> **Ablaufloch ø 3–4 mm**. Die Rohrenden werden innen in Box und Ventilkasten
> mit neutral vernetzendem Silikon geschlossen. An der Box geht es seitlich
> links oben hinein und außen gleich nach unten; eine Kopp-Klemmschelle M20
> hält es 3–5 cm unter der Einführung. Einzelheiten: Werkstatt-Zeichnung 5
> der 3D-Ansicht. Der folgende Abschnitt ist Verlauf.

**Alle drei Feldkabel laufen von der oberen linken Tülle bis in die Ventil-Dose
in einem gemeinsamen Schutzschlauch** (Variante B, entschieden 05.10.). Das
löst drei Dinge auf einmal: die Tülle dichtet auf einem glatten runden Rohr
statt auf drei Mänteln mit Zwickeln dazwischen, die UV-Forderung an das
Ventilkabel entfällt, und die Kabel sind mechanisch geschützt.

| | |
|---|---|
| Kabelbündel | 6,8 + 6,8 + 5,5 → Umkreis **ø 13,9 mm**, Querschnitt 96,4 mm² |
| **Schlauch NW17** | innen 17,0 · außen 21,2 → **42 % Füllgrad**, 2,4 mm Gummiwand |
| Wellrohr M20 | innen 15,8 · außen 20,0 → 49 %, 3,0 mm — geht auch, zieht sich schwerer |
| Wellrohr M25 | innen 20,4 · außen 25,0 → 29 %, aber nur **0,5 mm** Gummiwand — das ist eine Passung, keine Dichtung |

**NW17 ist die Wahl.** Über 1,5 m gerade Strecke lassen sich drei Kabel bei
42 % Füllgrad ohne Ziehdraht einschieben.

**Ein Schlauch ist keine Dichtung, sondern ein Kanal.** Deshalb gilt:

* Das T100 ist das **hohe, dichte** Ende, die Ventil-Dose das **tiefe,
  ablaufende**. Der Schlauch fällt durchgehend vom T100 zur Ventil-Dose, ohne
  Sack, in dem Wasser stehen bleiben kann.
* Die Ventil-Dose bekommt am tiefsten Punkt ihres Bodens eine
  **Ablaufbohrung ø 3…4**. Die Luftsäule im Schlauch atmet mit der Temperatur;
  was kondensiert, muss nach unten weg — nicht in die Dose mit den 230 V.
* Kein dichter Schlauch zwischen zwei dichten Gehäusen. Genau dann wird er zum
  Trichter.

### Die Ventil-Dose

> **Stand 21.12. (Foto des Ventilkastens):** oben und unten je drei, links
> und rechts je zwei Öffnungen. Silikonschlauch 1. OG oben links,
> Silikonschlauch 2. OG oben rechts, die Mitte oben bleibt zu; LAN-Kabel zum
> 2. OG an der rechten Seite oben, außen mit Tropfschlaufe; zweites
> LAN-Stück unten links; Wellrohr unten rechts; Zulauf unten Mitte. Innen die
> Ventil-Wagos mit den Dioden oben in der Mitte, die vier Abzweig-Wagos an der
> rechten Wand. Membranen mit dem Cutter klein öffnen, die beiden oberen
> Durchführungen nach der Dichtprobe mit Silikon. Werkstatt-Zeichnung 3. Die
> Tabelle darunter ist der Stand vom 05.10.

Lage der Anschlüsse, festgelegt am 05.10.:

| Seite | was |
|---|---|
| **rechts** | Schutzschlauch NW17 mit den drei Kabeln aus dem T100 |
| **unten** | Wasseranschluss (Zulauf) |
| **oben** | Abgang zu den Ventilen und weiter zu den Balkonen |
| zweite Verschraubung | **LAN 1 und LAN 2 wieder hinaus**, nach oben zu den Verteilerdosen — durchgehend, ohne Klemmstelle |
| Boden, tiefster Punkt | Ablaufbohrung ø 3…4 |

Innen: `-X17` Bereich 1, `-X18` Bereich 2, `-X19` gemeinsamer Rückleiter (je
ein Wago 221-2413), dazu beide Spulen und die beiden Freilaufdioden 1N4007.

> **Elektrik nach oben, Wasser nach unten.** Zulauf unten und Abgang oben
> heißt, die Rohrführung belegt die Mitte. Die drei Wagos und die Dioden
> gehören darüber an die Oberseite der Dose — tropft eine Verschraubung, fällt
> das Wasser unter ihnen vorbei zur Ablaufbohrung.

Die beiden LAN-Kabel werden durch diesen Weg rund **1,5 m länger**. Da sie
ohnehin am Bau gemessen werden, ändert das an der Liste nichts.

---

## 9. Fallen, die Zeit kosten

1. **`D8` (GPIO15) muss beim Einschalten LOW sein.** Das hält der Pull-down
   auf der NodeMCU-Platine; ein eigener Widerstand entfällt seit dem 24.10.
   Hat das Mux-Board an `S2` einen Pull-up, bootet der ESP nicht — **beide
   Messungen vor dem Einbau**, § 11 Schritt 3a.
1a. **`VEE` des Multiplexers liegt ab Werk nicht auf Masse.** Die Pad-Brücke
   am rechten Platinenrand ist offen (gemessen 06.10.). Ohne Brücke schalten
   die Analogschalter nicht sauber durch, und der Fehler sieht aus wie ein
   defekter Sensor. **Lötklecks auf die Pad-Brücke** am rechten
   Platinenrand — am 07.10. nachgemessen, die Pads liegen direkt an `GND` und
   `VEE`. Vor dem Einlöten der Stiftleisten schließen, danach durchklingeln:
   seit dem Umbau vom 07.10. führt diese Brücke einen der beiden
   Sensor-Rückströme.
2. **`A0` verträgt 3,2 V** — 4051 und Sensoren an 3,3 V, nie an 5 V.
3. **USB und 5-V-Netzteil nicht gleichzeitig.** Zum Flashen Strang E abziehen
   (dafür ist er steckbar).
4. **`D3` (GPIO0) hängt am SDA.** Zieht etwas die Leitung beim Booten auf
   Masse, startet der ESP in den Flash-Modus. Nur das BME280 an I²C.
5. `D0` (GPIO16) ist beim Boot kurz HIGH — der Mux wählt dann Kanal 1. Ohne
   Folge, vor jedem Lesen wird neu geschaltet.
6. **Beide Bereiche können gleichzeitig öffnen.** Die Firmware entscheidet je
   Zone unabhängig; es gibt keine Verriegelung.
7. **Reihenfolge beim Einbau ist nicht beliebig.** Die Leitungen von BME280
   und SDS011 laufen unter der Etage quer durch die Dose (§ 5a). Sie
   müssen liegen, **bevor** die Etage aufgeschraubt wird — danach kommt man
   an das untere Rahmenband nicht mehr heran, ohne alles wieder zu lösen.
8. **Dupont-Gehäuse rasten nicht.** Jeder Stecker auf einer Stiftleiste
   bekommt eine Sicherung (§ 4), sonst zieht ihn die erste Leitung ab, die
   beim Deckelschließen streift.

---

## 10. Strombilanz — und der enge Punkt

| Kreis | Verbraucher | Summe | vorhanden |
|---|---|---|---|
| 5 V | NodeMCU ≈ 80 mA (WLAN-Spitze 170), SDS011 ≈ 70 mA (Anlauf 100) | ≈ 150…270 mA | 5-V-Netzteil 3 W ≈ 600 mA — passt |
| 3,3 V (NodeMCU-Regler) | BME280 1 mA, 4051 < 1 mA, 4 Sensoren 20 mA, **Relaisspule(n)** | ≈ 25 mA + Spulen | als unkritisch angenommen, § 7 |
| 12 V | 2 Ventilspulen à 27,4 Ω | **0,81…0,88 A** | **12 W = 1,0 A** — passt |

### Das 12-V-Netzteil: gerechnet mit 27,4 Ω

Je Spule 0,438 A und 5,26 W, beide zusammen 0,876 A = 10,5 W direkt am
Netzteil. Das Ventilkabel senkt den Strom und die Spulenspannung — und der
**gemeinsame Rückleiter führt bei zwei offenen Ventilen den doppelten
Strom**, das ist der Preis des dreipoligen Kabels:

| Kabellänge (3 × 0,5 mm²) | ein Ventil | beide, Summe | Spannung an der Spule |
|---|---|---|---|
| 0 m (direkt) | 0,438 A | 0,876 A | 12,00 V |
| **1,5 m — gebaut** | **0,436 A** | **0,871 A** | **11,93 V** |
| 10 m | 0,427 A | 0,844 A | 11,56 V |
| 20 m | 0,417 A | 0,814 A | 11,15 V |
| 30 m | 0,407 A | 0,786 A | 10,76 V |

> **Gebaut wird die zweite Zeile.** Die Ventil-Dose steht rund 1,5 m neben der
> T100-Dose (04.10.). Die langen Strecken stehen nur noch da, um zu zeigen, wo
> die Grenze läge.

**Ergebnis: der gekaufte Trafo reicht, auch wenn beide Ventile öffnen.**
Ungünstigster Fall sind 88 % der Nennleistung — und das nur bei kurzem
Kabel, kalten Spulen und beiden Bereichen zugleich. Warm gelaufen steigt der
Kupferwiderstand um rund ein Fünftel, der Strom sinkt entsprechend. Dazu die
Einschaltdauer: die Firmware lässt je Bereich voreingestellt **2 Minuten pro
Stunde** zu, rund 3 % — thermisch unkritisch auch im geschlossenen Gehäuse.

Zu prüfen bleibt genau eine Messung: bei zwei offenen Ventilen die Spannung
an den Relaiskontakten. Bleibt sie über 11,5 V, ist die Sache erledigt.

Ab etwa 30 m Leitung wird nicht der Trafo zum Problem, sondern die
Spulenspannung: unter ~10,2 V (85 % von 12 V) zieht das Ventil nicht mehr
sicher an. Dann 0,75 mm² nehmen oder je Ventil einen eigenen Rückleiter
(vieradriges Kabel) — dann fällt der doppelte Rückstrom weg. **Bei den
gebauten 1,5 m greift das nicht:** der doppelte Rückstrom kostet dort 23 mV.
Gegen die vierte Ader spricht ohnehin die Klemme — mit getrennten Rückleitern
bräuchte die damalige Klemme `-X3` vier Pole (seit 09.10. entfallen; heute
wäre es eine dritte Ader unter der Minusschraube von `-T1`, und die nimmt nur
zwei).

Der zweite Trafo aus dem Doppelpack ist die **Reserve**, kein zweites
Netzteil parallel: zwei Schaltnetzteile auf einen Kreis gehören nicht
zusammen.

**Nachtrag zum Einschaltverhalten:** eine Gleichstromspule hat keinen
Einschaltstoß — der Strom steigt mit L/R an, er überschreitet den Endwert
nie. Der Puffer am 12-V-Ausgang (220…470 µF) fängt also nur den Lastsprung
für die Regelung des Trafos ab; das wirklich Wichtige an der Lastseite ist
die **Freilaufdiode beim Abschalten**.

> **Entschieden am 08.10.: der Puffer-Elko wird zunächst nicht eingebaut.**
> `-C1` und `W5` entfallen damit. Ob er gebraucht wird, entscheidet **Schritt 8
> der Inbetriebnahme** — bleibt die Spannung an den Relaiskontakten bei zwei
> offenen Ventilen über 11,5 V, hat er nie etwas zu tun. Deshalb dort
> sorgfältig messen, **bevor der Kammerdeckel kommt**: nachrüsten heißt, die
> Dose noch einmal zu öffnen.
>
> Nachgerüstet wird er so (seit 09.10., `-X3` ist entfallen): **Minus** als
> zweite Ader unter die Minusschraube von `-T1`, **Plus** an `COM1` (`COM2` trägt
> seit dem 24.10. die Einspeisung) — an beiden
> Stellen eine Zwillings-Aderendhülse.
>
> Der **100-µF-Elko am Relaismodul** ist davon nicht betroffen — er sitzt am
> 3,3-V-Zweig (§ 7).

---

## 11. Inbetriebnahme

> **Tischprobe 21.12. — bestanden.** Erledigt: Schritte 4 und 5 (geflasht,
> `2;2`), 6 in Luft (Rohwerte 773 / 780 / 776 / 769 an `Y0`…`Y3`, jeder Sensor
> am richtigen Kanal) und 7 ohne Wasser (beide Relais schalten), dazu die
> Kurzschlussprobe in beiden Verteilerdosen. Nachgebessert: die Relaismasse
> (blau, `D`-Leiste Pos 14) war nicht eingerastet, die grüne LED flackerte beim
> Anfassen; der lila Draht `S2` war lose und ist neu gecrimpt. **Offen für
> den Einbau:** 6 in Wasser, 7a, 8/8a, 8b, 9 und der gültige Bereich der
> Rohwerte in der Firmware — er steht auf 100…500, in Luft kommen ≈ 775; von
> knapp unter dem Wasserwert bis knapp über dem Luftwert einstellen.

1. Ohne 230 V: Durchgang L/N prüfen, DC-Seite offen. **Am Relaismodul die
   drei Schrauben je Block zuordnen** — Aufdruck lesen oder durchklingeln:
   `COM` gegen `NC` muss im Ruhezustand Durchgang haben, `COM` gegen `NO`
   nicht. Vertauscht man `COM` und `NO`, liegt das Ventil dauerhaft an
   12 V.
2. 230 V an, beide Netzteile im Leerlauf messen (5,0 V / 12,0 V), wieder aus.
3. Leitungen von BME280 und SDS011 unter der Etage legen, die beiden
   3,3-V-Adern des LAN-Kabels (orange, weiß-orange) direkt am Ostende des
   Multiplexers in `MCU_FREI` nach oben führen (seit 21.12., ohne `W17`/`W18`),
   dann erst die Etage aufschrauben (§ 9.7).
3a. **Zwei Messungen, ohne Spannung, Stränge noch nicht gesteckt** (seit dem
   24.10. gibt es keinen eigenen Pull-down an `D8`):
   * NodeMCU `D8` gegen `GND` (`D`-Leiste Pos 11 gegen Pos 7, rote Spitze an
     `D8`): **≈ 10…12 kΩ.** Offen → 10 kΩ von `S2` nach `GD` auf die Rückseite
     der Mux-Platine (Kabelplan, Nachtrag 24.10.).
   * Mux-Board `S2` gegen `VCC` (obere Reihe Pos 2 gegen Pos 7), in beiden
     Richtungen: **offen.** Unter ~100 kΩ in beiden Richtungen ist ein Pull-up
     — auslöten, sonst bootet der ESP nicht.
4. Stränge A1, A2, B, C, D stecken, Strang E noch nicht. NodeMCU über USB
   flashen. Startet er danach nicht, zuerst `D8` prüfen (Schritt 3a).
5. Web-UI: „Anzahl Sensoren Bereich 1;Bereich 2" = `2;2`, beide Pumpen auf `0`.
6. Rohwerte je Kanal notieren — Sensor in trockener Erde und in Wasser →
   `soil_dry_raw_value` / `soil_wet_raw_value`. Jeden Sensor einzeln
   anfassen: so fällt eine vertauschte Ader in der Verteilerdose sofort auf
   — und vor allem, ob die beiden Etagen vertauscht sind (`Y0`/`Y1` müssen
   der 1. OG sein).
7. **Ventilkasten bestücken** (Dioden und Wagos seit 20.12. drin; Öffnungen
   nach § 8, Stand 21.12.) — drei Wagos, beide Spulen, beide Freilaufdioden
   (Kathode an die geschaltete Klemme), die Rückleiter beider Spulen auf den
   Rückleiter-Wago; **Elektrik oben, Wasserführung darunter**. Dann Bereich 1
   auf `1` (Hand-Ein): Klacken, Pumpe läuft an, Wasser kommt. Zurück auf `2`
   (Auto). Dasselbe für Bereich 2.
7a. **Dichtprobe unter Druck**, bevor der Deckel draufkommt: Wasser an, beide
   Bereiche nacheinander öffnen, alle Verschraubungen der Ventil-Dose trocken
   abtasten.
8. **Beide Bereiche auf `1`** und dabei die Spannung an den Relaiskontakten
   messen: über 11,5 V muss sie bleiben. Bricht sie ein oder taktet der
   Trafo, greift die Notlösung aus § 7 (`COM 2` an `NC 1`).
   **Das ist zugleich die Entscheidung über den Puffer-Elko** (§ 10): bleibt
   die Spannung stehen, wird er nicht gebraucht.
   Bricht sie ein, jetzt nachrüsten — **bevor der Kammerdeckel kommt**.
8a. **Beim Anziehen auf den ESP achten.** Startet er neu oder bricht das
   WLAN im selben Moment ab, trägt die Annahme aus § 7 nicht und `Vcc`
   braucht doch einen eigenen Regler. Sonst ist auch dieser Punkt erledigt.
8b. **Rohwerte bei offenem Ventil** — ersetzt die Prüfung, die früher das
   Eingangsfilter übernahm. Sensoren in der Erde, je Kanal eine Minute
   Rohwerte mit beiden Ventilen zu, dann mit Bereich 1 auf `1`, dann mit
   Bereich 2 auf `1`; dabei auch im Moment des Klackens hinsehen. Der
   Mittelwert darf sich um **höchstens 2 % des Bereichs trocken–nass aus
   Schritt 6** verschieben, und kein Einzelwert darf beim Schalten springen.
   Sonst: Firmware 16-fach mitteln oder Median aus 5, und den Sternpunkt
   prüfen (Pos 9 und Pos 11 der unteren Mux-Reihe, § 6).
9. Reset und Netz-Aus/Ein im Trockenen, mehrmals: beide Ventile müssen zu
   bleiben, und der ESP muss **jedes Mal** starten (Boot-Bedingung `D8`).
   **Dabei müssen beide Bereiche auf `0` oder `2` stehen.** Die Firmware
   speichert `pump_manual`; steht ein Bereich auf `1`, legt `setup()` den Pin
   nach dem Neustart wieder auf LOW und das Ventil öffnet erneut — der Test
   beweist dann nichts.
10. Erst danach Kammerdeckel und Gehäusedeckel. Vorher nachsehen: `-X7` (3-polig) sitzt
   fest in der Kammer, kein blankes Leiterende steht außerhalb
   einer Klemme, die 3,3-V-Adern sind von den Netzadern weg fixiert.

---

## 12. Offen

* **Firmware, gültiger Bereich der Rohwerte** (seit 21.12.): steht auf
  100…500, die Sensoren liefern in Luft ≈ 775. Am Einbauort nach den Werten
  in Luft und Wasser einstellen, sonst gilt trockene Erde als ungültig und es
  wird nicht gegossen (§ 11).
* ~~Die Kabeleinführung hat kein Teil.~~ **Entschieden am 05.10.: die zehn
  Gummistopfen der Dose sind die Dichtungen** — gebohrt auf das jeweilige
  Maß, Nase innen bündig abgeschnitten. Gedruckte Blindstopfen und
  Einführungsplatten entfallen damit ersatzlos. Tabellen, Bohrmaße und die
  Kollisionsrechnung stehen in § 8.

  **Was daran noch zu messen ist**, mit der Schieblehre in fünf Minuten:
  1. **lichte Weite und Wandstärke der Durchbrüche** — ø 26 ist das Maß des
     Stopfens aus dem Modell, nicht gemessen;
  2. **ob die 3,5-mm-Nase die Rastlippe trägt.** Wenn ja, darf sie nicht ganz
     weg, dann wird nur abgeflacht (§ 8);
  3. **Außendurchmesser des gedruckten Wandstutzens** — die Bohrung ø 20 für
     die beiden Luftstopfen hängt daran.

* ~~Spulenstrom des Relaismoduls — die letzte offene Zahl.~~ **Erledigt
  03.10.:** als unkritisch angenommen, `Vcc` kommt vom `3V3`-Pin des
  NodeMCU, `-A5` entfällt (§ 7). Der Rückweg steht dort beschrieben, falls
  sich die Annahme im Betrieb nicht hält.
* **5-V-Netzteil.** Die Tasche im Einbausatz ist `PSU5 = 25 × 12 × 18 mm`
  (bei x 22,0 / y −34,1) — ein 3-W-Modul mit typisch 600 mA. Bedarf: 310 mA
  mit einem angezogenen Relais, 440 mA mit beiden. Beides passt; ein
  1-A-Modul passt dafür **nicht** in die Tasche, wer eines will, muss sie
  ändern.
* ~~Der LED-Trafo hat keine Klemmen, nur Litzen~~ — **erledigt 03.10.**: er
  hat Schraubklemmen (§ 2), eine Zugentlastung entfällt.
* ~~**Wago-Feld `WAGO_M` um 0,6 mm aufziehen**~~ — **entfällt seit 11.10.:**
  im Feld liegt kein Wago mehr, `-X7` ist in der 230-V-Kammer.
* **Neu am 03.10., aus dem realistischen 3D-Modell** (Zahlen und
  Lösungsvorschläge in § 11 des Kabelplans):
  1. ~~Das 12-V-Netzteil ist 50 mm lang, der Spalt zur Trennwand 2,0 mm.~~
     **Falsch — zurückgenommen am 03.10.** `PSU12 = [50,40,20]` ist die
     **Tasche**, nicht das Bauteil; dass das Netzteil rund 40 × 40 × 20 misst,
     steht seit jeher in der Bauteiltabelle oben und in § 2. Es bleiben rund
     10 mm vor der Trennwand, der Engpass hat nie existiert.
  2. Die **Relais-Schraubklemmen** sitzen an der **+x-Kante** und stehen rund
     5 mm vor der Trennwand (Foto 03.10.). Die Adern werden vor dem Einsetzen
     angeschraubt (Kabelplan § 11.2).
  3. ~~Die beiden Mini-Wagos passen nur übereinander ins linke Rahmenband.~~
     **Erledigt 09.10.:** unter der Etage sitzt gar keine Klemme mehr —
     `-X7` und `-X3` stehen übereinander im Feld `WAGO_M` neben dem
     Doppelrelais, Stapel 21,6 mm hoch mit 7,9 mm Luft zum Deckel.
     **Stand 11.10.:** `-X3` entfiel am 09.10., `-X7` liegt in der
     230-V-Kammer.
  4. Der **Steckraum der unteren Mux-Reihe** hat 1,0 mm Luft zur Blechdose.
  5. ~~Auf der Nordleiste liegen `A0` und `GND` (a) neun Raster auseinander.~~
     **Erledigt 03.10.:** der V3 hat auf Position 2 ein `G`, Strang A1 ist
     ein 2-poliges Gehäuse auf Pos 1/2.

* Alle Koordinaten in diesem Plan sind am 21.09. gegen `quelle-v137/`
  geprüft. Die früher übernommenen v11-Maße (gespiegelte Anordnung) sind
  ersetzt.
