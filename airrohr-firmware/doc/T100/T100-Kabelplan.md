# T100 — Kabelplan (Stand 24.10.2026 abends — LAN-Farben neu, `-X7` 3-polig, Abgleich mit dem Foto; Nachtrag 21.12.)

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

> **Geändert am 21.12.** (Malte): **`W17`/`W18` entfallen**, die beiden
> 3,3-V-Adern des LAN-Kabels gehen wieder direkt in `-X7` (Pol 2 und 3), wie im
> Stand vom 24.10. nachmittags. **Untere Mux-Reihe: ein 8-poliges Gehäuse über
> Pos 4…11** statt 5 + 2. Seit dem 20.12. kommt nur ein LAN-Kabel in die Box.
> Nachtrag 21.12. ganz am Ende; wo Tabellen oben noch `W7`/`W8` und
> `W17`/`W18` nennen, gilt er.

> **Geändert am 24.10., abends:** LAN-Farben nach Malte (GND braun, 3,3 V
> orange, Signale blau und grün, weiß-gestreift = Reserve); nach dem Foto der
> gebauten T100: `-X7` ist ein Wago 221, 3-polig, in der 230-V-Kammer, die Zuleitungen daran sind rot
> (neu `W17`/`W18`), `W16` ist grün, die Einspeisung am Relais liegt an `COM2`.
> Nachtrag 24.10., viertens, ganz am Ende.

> **Geändert am 24.10.:** `-R3` (Pull-down an `D8`) und die Eingangsfilter
> `-R4`…`-R7` / `-C2`…`-C5` sind **gestrichen** — im T100 ist kein Platz.
> Begründung, Ersatz und die zwei Messungen vor dem Einbau: Nachtrag 24.10.
> ganz am Ende.
>
> **Ebenfalls 24.10.:** `-X7` (+3,3 V der Bodensensoren) sitzt in der
> **230-V-Kammer**, 3-polig, wie seit dem 11.10. im Modell. Alle Stellen, die ihn noch auf oder unter der Etage zeigten, sind
> nachgezogen — Nachtrag 24.10., zweitens, ganz am Ende.

> **Welches Kabel ist welches.** Ab dem 10.10. steht in allen Übersichten und im
> 3D-Modell der Klarname. Das Kurzzeichen bleibt, was es ist: der **Aufdruck auf
> dem Kabel**. Ältere Abschnitte dieses Dokuments nennen noch die Kurzzeichen —
> diese Tabelle übersetzt sie.
>
> | Kabel | Aufdruck | von → nach |
> |---|---|---|
> | **Zuleitung 230 V** | `W1` | Gehäusewand → Wago L und Wago N |
> | **12-V-Einspeisung** | `W2` | 12-V-Netzteil → Relais COM1, nur noch die Plusader |
> | **Drahtbrücke am Relais** | `W3` | Relais COM1 → Relais COM2 |
> | **Strang E — 5-V-Einspeisung** | `W4` | 5-V-Netzteil → NodeMCU VIN und GND |
> | **Ventilkabel zur Ventil-Dose** | `W6` | Relais-Schraubklemmen und 12-V-Netzteil → Ventil-Dose, rund 1,5 m |
> | **LAN 1. OG** | `W7` | Verteilerdose 1. OG → Multiplexer Y0/Y1/GND und über `W17` an `-X7` |
> | **LAN 2. OG** | `W8` | Verteilerdose 2. OG → Multiplexer Y2/Y3/VEE und über `W18` an `-X7` |
> | **Primärleitungen der Netzteile** | `W9` | Wago L und Wago N → 12-V- und 5-V-Netzteil |
> | **Strang A1 — Analogader** | `W10` | NodeMCU A0 und GND → Multiplexer Z und VEE |
> | **Strang A2 — Kanalwahl** | `W11` | NodeMCU D0 / D6 / D8 / 3V3 / GND → Multiplexer S0 / S1 / S2 / VCC / GND |
> | **Strang B — Relaissteuerung** | `W12` | NodeMCU D5 / D7 / 3V3 / GND → Relais-Steuerleiste |
> | **Strang C — I²C zum BME280** | `W13` | NodeMCU D3 / D4 / 3V3 / GND → BME280 im Zuluftkanal |
> | **Strang D — Feinstaubsensor** | `W14` | SDS011 → NodeMCU, beide Leisten |
> | **Stichleitung Sensorversorgung** | `W16` | NodeMCU D-Leiste Pos 15 (3V3) → `-X7`, 3,3 V der Bodensensoren |
> | **3,3-V-Zuleitung LAN 1. OG** | `W17` | Übergang an der LAN-Ader → `-X7` |
> | **3,3-V-Zuleitung LAN 2. OG** | `W18` | Übergang an der LAN-Ader → `-X7` |
> | **Sensorleitung** | `W20` | Verteilerdose 1. OG → Bodenfeuchtesensor 1 |
> | **Sensorleitung** | `W21` | Verteilerdose 1. OG → Bodenfeuchtesensor 2 |
> | **Sensorleitung** | `W22` | Verteilerdose 2. OG → Bodenfeuchtesensor 3 |
> | **Sensorleitung** | `W23` | Verteilerdose 2. OG → Bodenfeuchtesensor 4 |
>
> Und die Betriebsmittel: `-A1` NodeMCU V3 · `-A2` Multiplexer 74HC4051 ·
> `-A3` BME280 · `-A4` Feinstaubsensor SDS011 · `-K1` Doppelrelais ·
> `-T1` 12-V-Netzteil · `-T2` 5-V-Netzteil · `-X1` Wago L (230 V) ·
> `-X2` Wago N (230 V) · `-X7` Wago 3,3 V (3-polig, 230-V-Kammer).

> **Lesehilfe zu „Nordleiste" und „Südleiste".** Beide Wörter bezeichnen in
> diesem Dokument durchgehend **dieselbe Leiste wie am 03.10. festgelegt**:
> „Südleiste" = die Leiste mit `D0`…`D8`, „Nordleiste" = die mit `A0` und
> `VIN`. **Wo sie im Gehäuse liegen, ist seit dem 09.10. getauscht** — die
> `D`-Leiste liegt jetzt im Norden (zum Multiplexer), die `A0`-Leiste im Süden
> (zum Relais). Ältere Abschnitte behalten die alten Namen; wo eine
> Himmelsrichtung gemeint ist, steht sie seit dem 09.10. ausgeschrieben.
> Begründung im Nachtrag ganz am Ende.

Benennungssystem für Montage und Fehlersuche: jedes Bauteil ein Kürzel
(BMK), jedes Kabel eine Nummer, jede Ader einen Signalnamen. Die
Übersichtszeichnung dazu liegt als `T100-Kabelplan.html` vor.
Begleitdokumente: `claude/T100-Verdrahtungsplan.md` (warum),
`claude/T100-Kabelliste.md` (was zu fertigen ist).

## 1. Betriebsmittel

| BMK | Bauteil | Ort | Anschlüsse |
|---|---|---|---|
| `-A1` | NodeMCU (ESP8266), 30-polig | Etage links, Platine x −56…2 / y 1…33 | Leiste 1: `A0`, `VIN`, 2 × `GND`, `3V3` · Leiste 2: `D0`…`D8`, 2 × `3V3`, 2 × `GND` — **Bauform prüfen, siehe § 6** |
| `-A2` | Multiplexer **WCMCU-4051** (74HC4051D) | hochkant x −39,5…−9,5 / y 44, z 21…40, ragt durch die Etage; Chip zur Gehäusemitte, `E` in −x | oben 8-polig `E S2 S1 S0 Z GD VCC VEE`, unten 11-polig `Y7`…`Y0` `GND` `VCC` `VEE` — **abgelesen 06.10.** |
| `-A3` | BME280 | Zuluftkanal, x 47,65…61,55 / y 1…10 | `VIN`, `GND`, `SCL`, `SDA` |
| `-A4` | SDS011 | Wanne, XH-Buchse x −34,2 / y 14,5…34,6 / z 9,5…15,5 | Pin 3 = 5 V, 5 = GND, 6 = RXD, 7 = TXD |
| `-K1` | Doppelrelais 2-Kanal 3 V, Low-Level-Trigger | Etage, Platine x −45,5…−1,5 / y −44,5…−1,5; **seit 09.10. um 180° gedreht**: Schraubklemmen nach −x, Steuerleiste nach +x | `IN1`, `IN2`, `VCC`, `GND` · `COM1`/`NO1`, `COM2`/`NO2` |
| `-T1` | Netzteil 230 V → 12 V, 12 W | 230-V-Kammer, Tasche (31 / −4,55) | L, N · +12 V, −12 V (blanke Litzen) |
| `-T2` | Netzteil 230 V → 5 V, 3 W | 230-V-Kammer, Tasche (22 / −34,1) | L, N · +5 V, GND |
| ~~`-C1`~~ | Elko 470 µF / 25 V | **entfällt vorerst (08.10.)** | nur falls Schritt 8 es verlangt: + an `COM1` (seit 24.10.; `COM2` trägt die Einspeisung), − als zweite Ader unter die Minusschraube von `-T1` (Zwillingshülse) |
| `-W0` | **Schutzschlauch NW17** (innen 17,0 / außen 21,2) | T100 obere linke Tülle → Ventil-Dose rechts | führt `W6`, `W7`, `W8` auf rund 1,5 m |
| `-X17`…`-X19` | Wago 221-2413 in der **Ventil-Dose** | ca. 1,5 m von der T100-Dose | `-X17` Bereich 1 · `-X18` Bereich 2 · `-X19` gemeinsamer Rückleiter |
| `-V1`, `-V2` | Freilaufdiode 1N4007 | **in der Ventil-Dose**, an `-X17` bzw. `-X18` | Kathode an die geschaltete Klemme |
| `-Y1`, `-Y2` | Ventilspulen des Doppelventils, je 27,4 Ω | in der Ventil-Dose | je zwei Anschlüsse; die Rückleiter dort zusammengelegt |
| `-B1`…`-B4` | Bodenfeuchtesensoren HW-390 | `-B1`/`-B2` Balkon 1. OG, `-B3`/`-B4` Balkon 2. OG | VCC, GND, AOUT |
| `-R1`, `-R2` | 10 kΩ Pull-up | `-K1`:`IN1`/`IN2` nach 3,3 V | — |
| ~~`-R3`~~ | 10 kΩ Pull-down | **entfällt (24.10.)** | `D8` hält der Pull-down auf der NodeMCU-Platine LOW — vor dem Einbau messen (Nachtrag 24.10.) |
| ~~`-R4`…`-R7`, `-C2`…`-C5`~~ | 1 kΩ in Reihe, 10 nF nach GND | **entfällt (24.10.)**, kein Platz im T100 | `Y0`…`Y3` direkt; Prüfung mit offenem Ventil, Rückfall in der Firmware (Nachtrag 24.10.) |

## 2. Kabel

| Kabel | von | nach | Adern und Signale | Typ / Länge (mm) |
|---|---|---|---|---|
| `W1` | Zuleitung, Klemme `CLMP_NET` | `-X1` / `-X2`, je Pol 1 | `L` braun, `N` blau | vorhanden, 125 / 95 |
| `W9` | `-X1` / `-X2`, Pol 2 und 3 | `-T1` und `-T2`, primär | 2 × `L` braun, 2 × `N` blau | **0,75 mm² H05V-K**, 60 / 65 / 85 / 105; am `-T1` Aderendhülse 0,75/8 |
| `W2` | `-T1` sekundär `+` | `-K1:COM2` (Zwillingshülse mit `W3`) | `+12V` **gelb** — **einadrig** | 0,5 mm², 120, unterer Giebelschlitz, südlich am Relais vorbei |
| `W3` | `-K1:COM2` | `-K1:COM1` | `+12V` **gelb** | 0,5 mm², messen |
| `W4` | `-T2` sekundär (gelötet) | `-A1` **`A0`-Leiste** Pos 15 `VIN`, Pos 14 `GND` | `+5V` rot, `GND` schwarz | **AWG28**, 105 / 100, unterer Giebelschlitz |
| ~~`W5`~~ | `-C1` | — | — | **entfällt mit `-C1`** |
| `W6` | `-K1:NO1`, `-K1:NO2`, **`-T1` Minusschraube** | `-X17`, `-X18`, `-X19` (Ventil-Dose) | `VALVE-1` **rot**, `VALVE-2` schwarz, `−12V` blau | 3 × 0,5, ø ≤ 5,5, **im Schlauch `-W0`** — rund 1,5 m + innen 60 / 65 / 135 |
| `W7` | `-X9` / `-X10` (1. OG) | `-A2` unten Pos 8 `Y0`, 7 `Y1`, 9 `GND` · `+3V3` über `W17` an `-X7` | `SOIL-1` **blau**, `SOIL-2` **grün**, `GND` **braun**, `+3V3` **orange**; die vier weiß-gestreiften Adern bleiben Reserve | CAT, im Schlauch — messen; innen 70 / 65 / 70 / 60 |
| `W8` | `-X11` / `-X12` (2. OG) | `-A2` unten Pos 6 `Y2`, 5 `Y3`, 11 `VEE` · `+3V3` über `W18` an `-X7` | `SOIL-3` blau, `SOIL-4` grün, `GND` braun, `+3V3` orange — Belegung wie `W7` | CAT, im Schlauch — messen; innen 65 / 60 / 75 / 60 |
| `W10` | `-A1` **`A0`-Leiste** (Süd) Pos 1 `A0`, Pos 2 `G` | `-A2` oben Pos 5 `Z`, Pos 8 `VEE`; Brücke Pos 1 `E` → Pos 6 `GD` | `SOIL-AN` gelb, `GND` schwarz, Brücke schwarz | AWG28, 2-pol, 75 / 70 / 60 |
| `W11` | `-A1` **`D`-Leiste** (Nord) Pos 1 `D0`, 9 `D6`, 11 `D8`, 6 `3V3 a`, 7 `GND a` | `-A2` oben Pos 4 `S0`, 3 `S1`, 2 `S2`, 7 `VCC`, 6 `GD` | `MUX-S0` grün, `MUX-S1` blau, `MUX-S2` violett, `+3V3` orange, `GND` schwarz | AWG28, je 60 |
| `W12` | `-A1` `D`-Leiste Pos 8 `D5`, 10 `D7`, 15 `3V3 b`, 14 `GND b` | `-K1`: `In1`, `In2`, `Vcc`, `Gnd` | `PUMP-1` grau, `PUMP-2` violett, `+3V3` weiß, `GND` blau | AWG28, 100 / 100 / 115 / 110 |
| `W13` | `-A1` `D`-Leiste Pos 4 `D3`, 5 `D4`, 6 `3V3 a`, 7 `GND a` | `-A3`: `SDA`, `SCL`, `VIN`, `GND` | `I2C-SDA` orange, `I2C-SCL` gelb, `+3V3` rot, `GND` braun | AWG28, 4-pol, 255 / 250 / 250 / 245 |
| `W14` | `-A4`, Originalkabel gekürzt: Buchse Pos 1 `TXD`, 2 `RXD`, 3 `GND`, 5 `5 V` | `-A1` `D`-Leiste Pos 2 `D1`, 3 `D2` · `A0`-Leiste Pos 14 `GND`, 15 `VIN` | `PM-RX`, `PM-TX`, `GND`, `+5V` — alle weiß, mit Markierung | 125 / 125 / 120 / 120 |
| `W16` | `-A1` **`D`-Leiste** Pos 15 (`3V3 b`), Nordseite | `-X7` Pol 1 (230-V-Kammer), quer über den NodeMCU | `+3V3` **grün** (wie gebaut) | AWG28, 1-adrig, 125 |
| `W17` | Übergang an der LAN-Ader `W7` `+3V3`, kurz hinter `CLMP_3K` | `-X7` Pol 2 | `+3V3` **rot** | Litze, 155; durch `MCU_FREI` und den oberen Giebelschlitz |
| `W18` | Übergang an der LAN-Ader `W8` `+3V3` | `-X7` Pol 3 | `+3V3` **rot** | Litze, 145; wie `W17` |
| `W20`…`W23` | `-X9`…`-X12` | `-B1`…`-B4` | `+3V3`, `GND`, `SOIL-n` | 3-adrig flexibel, ≤ 2 m |

`W15` und `W19` bleiben frei — Lücken für Nachträge, damit bestehende Etiketten
gültig bleiben. `W17`/`W18` sind am 24.10. vergeben worden (rote 3,3-V-Zuleitungen). **Die Längen sind die Schnittlängen der Netzliste** (abgeglichen
24.10.); bei Abweichungen gilt die Netzliste. **`W9` ist am 03.10. vergeben worden**: die vier Primäradern von den
Wagos zu den beiden Netzteilen waren bisher in keinem Kabel geführt.

## 3. Signale

| Signal | Quelle | Ziel | über | Bedeutung |
|---|---|---|---|---|
| `SOIL-AN` | `-A2:Z` | `-A1:A0` | `W10` | analoger Messwert des gewählten Kanals, max. 3,2 V |
| `MUX-S0/S1/S2` | `-A1:D0`, `D6`, `D8` | `-A2:S0`, `S1`, `S2` | `W11` | Kanalwahl binär; `D8` beim Boot LOW (Pull-down auf `-A1`) |
| `SOIL-1`…`SOIL-4` | `-B1`…`-B4` | `-A2:Y0`…`Y3` | `W7`, `W8` | `Y0`/`Y1` = Bereich 1 (1. OG), `Y2`/`Y3` = Bereich 2 (2. OG) |
| `I2C-SDA` / `I2C-SCL` | `-A1:D3` / `D4` | `-A3` | `W13` | beide beim Boot HIGH, Pull-ups auf dem Modul |
| `PM-RX` | `-A4:TXD` (Pin 7) | `-A1:D1` | `W14` | SoftSerial 9600 Bd |
| `PM-TX` | `-A1:D2` | `-A4:RXD` (Pin 6) | `W14` | SoftSerial 9600 Bd |
| `PUMP-1` / `PUMP-2` | `-A1:D5` / `D7` | `-K1:IN1` / `IN2` | `W12` | active low, Pull-up gegen Öffnen beim Reset |
| `VALVE-1` / `VALVE-2` | `-K1:NO1` / `NO2` | `-X17` / `-X18` → `-Y1` / `-Y2` | `W6` | geschaltete +12 V, 0,44 A je Spule |
| `+12V` / `−12V` | `-T1` | `-K1:COM` · Minus direkt an die Ventil-Dose | `W2`, `W6` | eigener Kreis, **nicht** mit `GND` verbinden |
| `+5V` | `-T2` | `-A1:VIN`, `-A4` | `W4`, `W14` | 310…440 mA; beide Adern teilen sich den `VIN`-Kontakt |
| `+3V3` | `-A1`, Pins `3V3` der Leiste 2 | `-A2`, `-A3`, `-B1`…`-B4`, ggf. `-K1` | `W11`, `W13`, `W16`, `W17`, `W18`, `W7`, `W8` | Sensoren nur 3,3 V — `A0` verträgt 3,2 V |
| `GND` | `-A1`, Pins `GND` beider Leisten | alles außer dem 12-V-Kreis | alle | Verteilung durch Doppelkrimpung, Analogrückweg auf eigenem Pin |
| `L` / `N` | Zuleitung | `-T1`, `-T2` | `W1` | kein PE, Schutzklasse II |

## 4. Klemmen

| Klemme | Typ | Pole | Ort |
|---|---|---|---|
| `-X1` | Wago 3-polig | `W1:L` · `-T1:L` · `-T2:L` | 230-V-Kammer, Halter (14,8 / 28,25) |
| `-X2` | Wago 3-polig | `W1:N` · `-T1:N` · `-T2:N` | Halter (35,0 / 28,25) |
| ~~`-X3`~~ | — | **entfallen 09.10.** | der `W6`-Rückleiter geht direkt unter die Minusschraube von `-T1` |
| `-X7` | Wago **221, 3-polig** | Pol 1 `W16` **grün** · Pol 2 `W17` · Pol 3 `W18` rot | **230-V-Kammer**, wie im 3D-Modell (11./13.10.), ohne Isolierschlauch |
| ~~`-X8`~~ | — | **entfallen 07.10.** | die GND-Adern gehen direkt auf `-A2` Pos 9 und Pos 11 |
| `-X9` / `-X11` | Wago 221-2415 | `+3V3` aus dem LAN-Kabel + 2 Sensoren | Verteilerdose 1. OG / 2. OG |
| `-X10` / `-X12` | Wago 221-2415 | `GND` aus dem LAN-Kabel + 2 Sensoren | Verteilerdose 1. OG / 2. OG |
| `-X13`…`-X16` | Wago 221-2411 | je **eine Signalader des LAN-Kabels + `AOUT` eines Sensors** | je Sensor einer, in der Verteilerdose |

**`-X4`, `-X5` und `-X6` entfallen.** 3,3 V, GND und 5 V werden nicht über
Klemmen verteilt, sondern durch **Doppelkrimpung** an den Pins von `-A1`:
zwei AWG28-Adern in einem Dupont-Kontakt sind 0,16 mm², also etwa AWG25.
Welcher Pin welche zwei Adern führt, steht in § 4 des Verdrahtungsplans.
Damit bleiben nur zwei Klemmenstellen, die wirklich eine brauchen:
`-X1`/`-X2` für 230 V und `-X7` für die starren LAN-Adern — seit dem 11.10.
liegen alle drei in der 230-V-Kammer. Im 12-V-Kreis ist
seit dem 09.10. keine mehr nötig — der Rückleiter zur Ventil-Dose geht direkt
unter die Minusschraube von `-T1`.

## 5. Beschriftung

Beide Enden jedes Kabels mit der `W`-Nummer etikettieren
(Schrumpfschlauch-Etikett), bei den Feldkabeln zusätzlich das Ziel
(`W7 → 1. OG`). Die Aderfarben folgten ursprünglich einer Hausregel —
**rot = 5 V, orange = 3,3 V, schwarz = GND** —, die aber seit dem 10.10. nicht
mehr überall gilt: siehe den Nachtrag „Aderfarben am BME280 und am Relais"
ganz am Ende.

## 6. Bauform des NodeMCU

**Entschieden durch das Foto vom 03.10.: es ist ein V3 „LoLin"** — Aufdruck
`Nodemcu V3` und `Install CH340G driver` auf der Platinenunterseite, Maß
58 × 31, also genau die Bauform, für die der Einbausatz (`MCU = [58,32]`)
gerechnet ist. Die Leisten sind bereits verlötet, und die **Stifte zeigen nach oben** —
am 03.10. von Malte am Board bestätigt. Damit ist die Forderung aus § 9
erfüllt: gesteckt wird von oben, unter der Platine bleiben die 4,5 mm frei.
Auf dem Foto liegt die Platine nur mit der Unterseite nach oben; eingebaut
wird sie gewendet.

Signalpins liegen bei allen 30-poligen ESP8266-Boards gleich. Unterschiedlich
ist nur, was neben `A0` sitzt — und davon hängt ab, wie viele Doppelkontakte
gebraucht werden.

| Bauform | Platz 2 und 3 der Leiste 1 | `3V3` / `GND` gesamt | Doppelkontakte |
|---|---|---|---|
| **V2 „Amica"** (schmal, CP2102) | 2 × `RSV` (nicht belegt) | 3 / 4 | 4 |
| **V3 „LoLin"** (breit, CH340) — **verbaut** | `G` (Pos 2) und `VU` (Pos 3) | 3 / **5** | **4**, siehe unten |
| **V1.0 / ESP-12E-Devkit** | 2 × `RSV` | 3 / 4 | 4 |

**Der Plan rechnet jetzt mit dem V3.** Die beiden zusätzlichen Pins sind
genau die, auf die es ankommt:

* `G` auf **Position 2**, direkt neben `A0` → Strang A1 ist ein schlichtes
  2-poliges Gehäuse auf Pos 1/2. Die frühere Krücke (zehnpoliges Gehäuse mit
  acht leeren Kammern, weil `A0` und `GND` beim V2 neun Raster auseinander
  liegen) entfällt.
* `G` auf **Position 10**, direkt neben `3V3` auf Position 11 → Strang G
  (Versorgung der Bodensensoren) wandert dorthin. Dadurch wird der Kontakt
  Pos 14 der Südleiste frei für die **Relaismasse allein** — der Spulenstrom
  teilt sich keinen Kontakt mehr mit der Sensorversorgung.

Damit sinkt die Zahl der Doppelkontakte von sechs auf **vier**.
`VU` (Pos 3) bleibt unbelegt.

**Vor dem Crimpen zwei Minuten am Board:** Pins beider Leisten abzählen und
beschriften, `GND` mit dem Durchgangsprüfer gegen die Masse der USB-Buchse
verifizieren. Aufdrucke stimmen bei Nachbauten nicht immer.

> **`VU` ist kein Ersatz für `VIN`.** Auf dem V3 liegt `VU` direkt am
> 5-V-Zweig der USB-Buchse — dort eingespeist, schiebt man Strom in den
> USB-Port zurück, sobald jemand zum Flashen ansteckt. Das Netzteil gehört
> an `VIN`, und beim Flashen wird `W4` abgezogen.

## 7. 3D-Modell zur Ansicht

Zwei Dateien, beide Ursprung = Dosenmitte, Einheit mm, gleiche Orientierung
wie die SCAD-Quellen. Lassen sich zusammen mit
`T100_v137i_PRUEFMODELL_rost-im-gehaeuse.3mf` laden.

| Datei | Inhalt |
|---|---|
| `T100-Bauteile-und-Kabel.3mf` | 30 Objekte, Hüllkörper und Kabel als einfache Rohre — schnelle Übersicht |
| `T100-Bauteile-und-Kabel-realistisch.3mf` | **159 Objekte** (Stand 10.10., neunte Fassung): 54 Adern und Mäntel, 53 Bauteile und Struktur, **9 Steckergehäuse als offene Schale mit Kammern plus 9 Objekte mit den Crimpkontakten**, 33 Kontaktmarker, **10 Bündelringe**. Jede Ader einzeln in ihrer Aderfarbe, runde Biegungen, Mäntel der drei Feldkabel |

**Enthalten in der realistischen Fassung:** Etagenplatte mit den vier
Öffnungen, Halter, Stege, Pfosten und Schraubkanäle, die Wände der
230-V-Kammer mit den beiden Giebelschlitzen, die beiden Kabelklemmen,
`-A1`…`-A4`, `-K1`, `-T1`, `-T2`, `-X1`, `-X2`, `-X7` mit
Stiftleisten und Dupont-Gehäusen in der am 03.10. festgelegten Richtung,
dazu alle Adern der Kabel `W1`…`W16` einschließlich der vier
Primärverbindungen von den Wagos zu den beiden Netzteilen. Jedes Objekt
trägt seinen Namen (`W11 · MUX-S0 (grün)`) und ist einzeln ein- und
ausblendbar.

**Seit der neunten Fassung (10.10.):** Die Dupont-Gehäuse sind keine
geschlossenen Quader mehr, sondern **offene Schalen mit Kammern im 2,54er
Raster**; in jeder belegten Kammer steht ein **Crimpkontakt** in Gold.
Schale und Kontakte sind getrennte Objekte, die Schale lässt sich also
ausblenden. Dazu zehn **Bündelringe** in Dunkelgrau, die zeigen, welche
Adern ein gemeinsames Bündel bilden und wo es abbiegt. Einzelheiten im
Nachtrag vom 10.10. ganz am Ende.

**Seit der dritten Fassung auch enthalten:** **Zuluft- und Abluft-Innenteil**
aus `luft13.scad` samt BME-Sitz, und der BME280 in seiner wirklichen Lage
nach `bme13.scad` (senkrecht im Fenster, Winkelleiste an der −x-Kante, Stifte
nach −y). Ohne die beiden Luftteile war der Raum unter der Etage im Modell
viel zu großzügig.

**Nicht enthalten:** Wanne, Rost, Gehäuse, Deckel, Verteilerdosen und
Ventil. Die drei Feldkabel enden 6 mm vor der Gehäusewand.

**Dazu die Werkstattzeichnung `T100-Kabelsatz.html`** — alle 19 Kabel nebeneinander,
jedes mit seinen Steckverbindern in Klarnamen, Polnummern, Aderfarben, **Schnittlänge
je Ader** und der **Anschlussart je Ende** (gecrimpt, Aderendhülse, abisoliert,
gelötet). Zeichnung, Netzliste und Prüfung entstehen aus derselben Datei und können
nicht voneinander abweichen; **die Schnittlängen sind aus diesem 3D-Modell gerechnet**
— verlegte Länge plus 25 mm für Serviceschleife und Abisolieren, aufgerundet auf 5 mm,
mindestens 60 mm.

**Geprüft:** XML-Struktur, Dreiecksindizes und maschinell gegen
Durchdringungen — **null Treffer**: keine Ader läuft durch ein Bauteil,
durch die Etagenplatte, durch die Trennwand oder **durch eines der beiden
Luftrohre**, und kein Bauteil durchdringt ein anderes. Die zweite Fassung enthält zusätzlich die
Klemmenblöcke beider Netzteile, die Steuerleiste des Relais an ihrer
wirklichen Kante und `W9`. ~~`-X3` als Mini-Wago~~ — die Klemme ist am
09.10. entfallen.

**Annahmen, die beim Ansehen zu prüfen sind:**

* **Relais und Netzteil sind im Modell nachgezogen** (Foto 03.10.):
  Schraubklemmen an der +x-Kante mit dem Mund nach +x, Steuerleiste
  `Vcc In1 In2 Gnd` an der −x-Kante mit Stiften nach oben; das 12-V-Netzteil
  40 × 40 × 20 bei x 16…56 mit beiden Klemmen auf der −x-Seite.
  ~~Beim Multiplexer bleibt es eine Annahme.~~ **Am 06.10. am Board
  abgelesen** (Foto): oben 8-polig `E S2 S1 S0 Z GD VCC VEE`, unten
  **11-polig** `Y7 Y6 Y5 Y4 Y3 Y2 Y1 Y0 GND VCC VEE`, `E` in −x. Die alte
  Annahme `Z E VEE GND VCC S2 S1 S0` war falsch sortiert und die untere
  Reihe zu kurz angenommen. Siehe § 10.
* Die Hüllkörper sind **Außenmaße ohne Lötstellen und Steckerüberstand**.
* ~~`-C1` liegt waagerecht (ø 10 × 15) bei x −63…−48 / y −6~~ — **entfällt vorerst**; die Fläche bleibt dafür frei. Beide Drähte lägen am
  +x-Ende; das war die einzige zusammenhängende freie Fläche zwischen dem
  damaligen `-X3`, dem Relais und dem Trennsteg. Die 2 mm Rückzug gegenüber der ersten
  Fassung schaffen Luft für das Dupont-Gehäuse der Relais-Steuerleiste, das
  die Platinenkante um rund 1 mm nach −x überragt.
* ~~`-X3` ist im Modell ein Mini-Wago am −x-Ende des Feldes `WAGO_M`~~ —
  **entfallen am 09.10.** Im Feld `WAGO_M` stand danach allein `-X7`
  (221-2413, 13 × 16,6 × 8,2, z 32,5…40,7). **Seit 11.10. ist das Feld leer** —
  `-X7` liegt in der 230-V-Kammer auf `-X1`/`-X2`.

## 8. Pinlagen am NodeMCU

> **Am 09.10. korrigiert — hier stand es verkehrt herum.** Der Absatz ging von
> „Bauteile nach oben" aus. **Das Board ist aber mit der Unterseite nach oben
> eingebaut**: die Stiftleisten sind auf der Bauteilseite verlötet, die langen
> Stifte ragen auf der Unterseite heraus, und unter der Platine sind nur
> 4,5 mm. Nur so lässt sich von oben stecken. Damit sind **Nord- und
> Südleiste vertauscht**.

Mit der USB-Buchse auf der **−x-Seite** und der **Unterseite nach oben** liegt
die Leiste mit `D0`…`D8` auf der **Nordseite** (y ≈ 31,75, zum Multiplexer
hin), die Leiste mit `A0` und `VIN` auf der **Südseite** (y ≈ 2,25, zum Relais
hin). Innerhalb der Leisten zählt `A0` bzw. `D0` unverändert vom **+x-Ende**
aus — beim Wenden um die Längsachse bleiben die x-Lagen stehen.

**Oben links liegt damit `G`/`3V3`** (D-Leiste Pos 14/15), **unten links
`G`/`VIN`** (A0-Leiste Pos 14/15). Die 5-V-Einspeisung `W4` geht nach wie vor
auf `VIN` — nur eben unten links, nicht oben links.

Rastermaß 2,54, 15 Pole, auf die Platinenmitte x −27 gerechnet:
x = −9,22 − 2,54 · n.

| Pos | `A0`-Leiste · **Süd** (V3) | x | | Pos | `D`-Leiste · **Nord** | x |
|---|---|---|---|---|---|---|
| 1 | `A0` | −9,2 | | 1 | `D0` | −9,2 |
| 2 | `G` | −11,8 | | 2 | `D1` | −11,8 |
| 3 | `VU` *(frei)* | −14,3 | | 3 | `D2` | −14,3 |
| 4…9 | `S3`…`SK` *(frei)* | −16,8…−29,5 | | 4 | `D3` | −16,8 |
| 10 | `G` | −32,1 | | 5 | `D4` | −19,4 |
| 11 | `3V3` | −34,6 | | 6 | `3V3` (a) | −21,9 |
| 12 | `EN` *(frei)* | −37,2 | | 7 | `GND` (a) | −24,5 |
| 13 | `RST` *(frei)* | −39,7 | | 8 | `D5` | −27,0 |
| 14 | `G` | −42,2 | | 9 | `D6` | −29,5 |
| 15 | `VIN` | −44,8 | | 10 | `D7` | −32,1 |
| | | | | 11 | `D8` | −34,6 |
| | | | | 12/13 | `RX`/`TX` *(frei)* | −37,2 / −39,7 |
| | | | | 14 | `G` (b) | −42,2 |
| | | | | 15 | `3V3` (b) | −44,8 |

Was daraus folgt:

* **`W11` wird kurz** (60 statt 80…90 mm je Ader): `D0`…`D8` liegen jetzt
  **im Norden**, direkt gegenüber dem Multiplexer. Der Strang läuft nicht mehr
  über die Platine, sondern 10 mm hinüber.
* **`W10` muss über die Platine.** `A0` sitzt jetzt am +x-Ende der `A0`-Leiste
  **im Süden**, der Multiplexer steht im Norden. Das geht quer über die Platine — **die ist
  oberhalb blank**, seit das Board gewendet eingebaut ist: ESP-Modul und
  Antenne liegen darunter. Der alte Hinweis „nicht über das ESP-Modul" ist
  damit gegenstandslos.
* **`W12` wird länger** (100…115 statt 75…85 mm): `D5`, `D7` und die
  Versorgung auf Pos 14/15 liegen jetzt im Norden, das Relais im Süden.
* **`W13` und `W14`:** `D1`…`D4` liegen am +x-Ende der `D`-Leiste, beide
  Kabel kommen aber von der −x-Seite. Seit dem Leistentausch ist `W13` mit
  235…250 mm je Ader das längste im Gehäuse, `W14` mit 90…115 mm kürzer
  als vorher.
* **`W4` läuft an der Nordkante entlang** zum `VIN` bei x −44,8 — vom
  Trennwandschlitz bei y 16 aus über die Platine nach Nordwesten, 160 mm.
* **`W16` wird länger** (80 statt 60 mm): Pos 15 der `D`-Leiste liegt jetzt **im Norden**, `-X7` im Süden. ~~`W16` sitzt seit dem 03.10. auf der Nordleiste~~ — **seit 09.10. auf der `D`-Leiste Pos 15**, doppelt gekrimpt neben `W12`. Der alte Stand war: Nordleiste (Pos 10/11, x −32,1 und
  −34,6) statt auf der Südleiste. Der Weg zum Durchtritt `DURCH` links wird
  dadurch rund 10 mm länger, dafür bleibt die Relaismasse allein auf ihrem
  Kontakt.
* `W12` wird sehr kurz: `D5` und `D7` liegen bei x −27,0 / −32,1, die
  Platine des Relais beginnt 4 mm südlich.

> **Die Stifte zeigen nach oben, die Bauteile nach unten.** Unter der
> Platine sind zwischen Plattenoberkante 32,5 und Platinenunterkante 37,0 nur
> 4,5 mm; ein Stiftüberstand von 6 mm passt dort nicht, und gesteckt werden
> könnte ohnehin nichts. Weil die Leisten auf der Bauteilseite verlötet sind,
> heißt das: **das Board liegt mit der Unterseite nach oben**. Das ESP-Modul
> (3 mm) und die USB-Buchse ragen dann nach unten in den 4,5-mm-Spalt und
> lassen **1,5 mm** über der Platte — unter dem Modul steht dort kein Steg. Das Prüfmodell des Einbausatzes rechnet ebenfalls mit
> Stiften nach oben (kleinste Luft nach oben 6,8 mm). Das verbaute Board ist
> so gelötet.

Die x-Werte sind aus dem Raster gerechnet, nicht gemessen — beim ersten
Board mit der Schieblehre gegenprüfen.

## 9. Stiftleisten — Richtung und Steckraum

**Festgelegt am 03.10.:** NodeMCU-Leisten nach **oben (+z)**, Multiplexer
**untere Reihe gerade nach innen (−y)**, **obere Reihe abgewinkelt mit den
Stiften nach oben (+z)**.

Beim NodeMCU ist das genau die nötige Lage — unter der Platine sind nur
4,5 mm, gesteckt wird von oben mit freiem Raum bis zum Gehäusedeckel.

Beim Multiplexer steht die Platine senkrecht bei y 43,2…44,8; die beiden
Reihen liegen an den Längskanten der 19 mm hohen Platine. Mit geraden
Leisten wäre es an der oberen Reihe zu eng geworden:

| Reihe | z | Steckraum in −y, gerade | begrenzt durch |
|---|---|---|---|
| untere | ≈ 22 | **16,2 mm** | Blechdose des SDS011, y 27 |
| obere | ≈ 39 | **10,2 mm** | Nordkante des NodeMCU, y 33 |

Ein Dupont-Gehäuse baut entlang der Steckachse rund 14,7 mm — für die obere
Reihe reicht das nicht. **Deshalb dort eine abgewinkelte Leiste.** Das
Stiftfeld liegt dann bei y 39,8…42,3 und zeigt nach oben; ein Gehäuse von
oben reicht bis z ≈ 53,7, die Deckelunterseite liegt in diesem Bereich
(|x| < 48, |y| < 39) bei 61,3 — **7,6 mm Luft**. Die Nordkante des NodeMCU
ist 7 mm entfernt und wird nicht mehr berührt.

> **Beim Löten auf die Richtung achten.** Die Winkelleiste wird in eine
> senkrecht stehende Platine gelötet; um 180° gedreht zeigen die Stifte nach
> **unten** in die Etage. Vor dem Löten trocken einstecken und hinsehen.

**Einbaurichtung der Platine bleibt: `Y`-Reihe nach unten.** Dort kommen die
vier LAN-Signaladern von unten an, und die gerade Leiste hat mit 16,2 gegen
14,7 mm **1,5 mm Reserve** — knapp, aber ausreichend. Wer mehr Luft will,
nimmt auch dort eine Winkelleiste, dann mit den Stiften nach **unten**:
unter der Platine sind bis zum Rost 18 mm frei.

**Folge für die Montage:** die untere Reihe wird gesteckt, **bevor** die
Etage aufgeschraubt wird. Die obere Reihe danach, von oben — sie ist durch
die Öffnung `MCU_FREI` frei zugänglich.

## 10. Pinzahl der Steckleisten und Gehäuse

### Multiplexer

Die übliche 74HC4051-Platine trägt **2 × 8**: auf der einen Längsseite
`Y0`…`Y7`, auf der anderen `VCC`, `GND`, `VEE`, `Z`, `E`, `S0`, `S1`, `S2`.

**Abgelesen am 06.10.** am Board `WCMCU-4051`, Einbaulage: Chip zur
Gehäuseinnenseite, `E` in −x (x −33,4), obere Reihe unter dem Deckel.

| Reihe | Pole | Belegung von −x nach +x |
|---|---|---|
| oben, abgewinkelt | **8** | `E` `S2` `S1` `S0` `Z` `GD` `VCC` `VEE` |
| unten, gerade | **11** | `Y7` `Y6` `Y5` `Y4` `Y3` `Y2` `Y1` `Y0` `GND` `VCC` `VEE` |

Gehäuse dazu: **oben eines mit acht Polen** über die ganze Reihe — alle acht Pole
werden gebraucht, und ein durchgehendes Stück lässt sich nicht um eine Position
versetzt stecken, was bei benachbarten Stiften ohne Kodierung der wahrscheinlichste
Fehler wäre.

**Unten ebenfalls ein 8-poliges, über Position 4…11** (geändert am 09.10., siehe
Nachtrag). Von den elf Polen sind nur sechs belegt — `Y3` `Y2` `Y1` `Y0` auf Pos 5…8,
`GND` auf 9 und `VEE` auf 11 —, und sie liegen alle am +x-Ende. Ein Gehäuse über
Pos 4…11 deckt sie ab und endet **bündig an der +x-Platinenkante**, hat also auf
dieser Seite seinen Anschlag. Frei bleiben die Kammern über `Y4` (Pos 4) und `VCC`
(Pos 10); `Y5`…`Y7` bleiben für die Erweiterung offen zugänglich.

> **`VEE` liegt nicht auf Masse.** Die Pad-Brücke am rechten Platinenrand ist
> offen (gemessen 06.10.). Abhilfe: eine **Drahtbrücke auf dem Board zwischen
> `GND` (Pos 9) und `VEE` (Pos 11) der unteren Reihe** — 5,08 mm auseinander,
> vor dem Einlöten der Stiftleiste setzen. Im Stecker ist kein Platz dafür:
> `GD` führt schon die Masse von `W11` und die Brücke nach `E`, und mehr als
> zwei Adern je Kontakt gibt es nicht.
>
> Zwei Messungen davor: `VEE` gegen `GND` (nach der Brücke 0 Ω) und `GD` oben
> gegen `GND` unten (sollte derselbe Netzpunkt sein — ist er es nicht, gehört
> die Brücke statt dessen zwischen `GD` und `VEE` der oberen Reihe).

Die Brücke **`E` an `GD`** liegt im oberen Gehäuse und überspannt fünf
Rastmaße (12,7 mm) von Position 1 auf Position 6.

### NodeMCU

Serienmäßig **2 × 15**; wer selbst lötet, nimmt zwei 15-polige Leisten.
Entscheidend ist, welche Pins belegt sind:

| Leiste | belegte Positionen | Gehäuse |
|---|---|---|
| **Süd** (`D0`…`D8`) | 1…11 durchgehend, dazu 14 und 15 | **ein 8-poliges** über Position 1…8 **+ ein 3-poliges** über 9…11 **+ ein 2-poliges** über 14/15 |
| **Nord** (V3) | 1/2 (`A0`, `G`), 10/11 (`G`, `3V3`), 14/15 (`G`, `VIN`) | **drei 2-polige Gehäuse** |

> **Beim V3 ist die Nordleiste einfach.** `A0` und `G` liegen nebeneinander
> (Pos 1/2), ebenso `G` und `3V3` (Pos 10/11) und `G` und `VIN` (Pos 14/15) —
> drei kleine zweipolige Gehäuse, jedes eindeutig positioniert. Nur bei einem
> V2 „Amica" lägen `A0` und der nächste `GND` neun Raster auseinander; dort
> bräuchte Strang A1 zwei Einzelkontakte oder ein zehnpoliges Gehäuse mit
> acht leeren Kammern.

**Warum ein großes Gehäuse auf der Südleiste.** Die benötigten Pins sind
dort ineinander verzahnt: `D0` gehört zum Multiplexer, `D1`/`D2` zum
SDS011, `D3`/`D4` zum BME, `D5`/`D7` zum Relais, `D6`/`D8` wieder zum
Multiplexer — dazwischen `3V3` und `GND`. Einzelne Gehäuse je Strang ließen
sich daraus nicht bilden, ohne fremde Pins zu überdecken. Position 1…11 muss
also an einem Stück belegt werden, `RX`/`TX` (Position 12/13) bleiben für das
Flashen frei.

**11-polige Dupont-Gehäuse gibt es nicht zu kaufen** (09.10.). Daraus werden
**8-polig auf Pos 1…8 plus 3-polig auf Pos 9…11**. Das 8-polige schlägt an der
+x-Platinenkante an und sitzt damit eindeutig; das 3-polige schließt daran an.
Haben die Gehäuse seitlich Schwalbenschwanz (Nut auf der einen, Feder auf der
anderen Seite), lassen sie sich zu einem durchgehenden 11er koppeln — dann ist
der Verbund dasselbe Teil wie zuvor und wird in einem Zug abgezogen.

Die Adern verlassen dieses Gehäuse in vier Richtungen — die Beschriftung
gehört damit an die **Bündel**, nicht an den Stecker. Wer es lieber
getrennt hat, nimmt 1-polige Gehäuse je Ader; dann sind es dreizehn
Einzelstecker, die man verwechseln kann.

**Damit entfällt die Kodierung über den leeren Pin 3** bei Strang C — sie
war nötig, solange B, C und D je ein eigenes 4-poliges Gehäuse bekommen
sollten.

### Die übrigen Platinen

| Platine | Leiste | Gehäuse |
|---|---|---|
| Relaismodul | 4-polig vorhanden, Aufdruck `Vcc` `In1` `In2` `Gnd` | **4-polig** |
| BME280 | 4- oder 6-polige Ausführung | **4-polig** über `VIN`, `GND`, `SCL`, `SDA` — bei der 6-poligen sind das die ersten vier |
| SDS011 | XH 7-polig, Buchse auf der Platine | Kabel liegt bei, nur kürzen |

**Summe Kontakte:** Südleiste 13, Nordleiste 4, Multiplexer oben 8, Multiplexer
unten 6, Relais 4, BME 4 — **39**, plus Verschnitt also 50 einkalkulieren. Sie
verteilen sich auf **neun Gehäuse**: 3 × 8-polig, 1 × 3-polig, 2 × 4-polig,
3 × 2-polig. *(Die früher hier stehenden Teilsummen „Nordleiste 6" und „Mux unten 4"
waren seit dem Umbau vom 07.10. falsch; die Gesamtzahl stimmte.)*

---

## 11. Befunde aus Modell und Foto (03.10.)

Beim maßhaltigen 3D-Aufbau sind vier Stellen aufgefallen. **Die erste war
ein Lesefehler von mir** (§ 11.1): ich hatte die Taschenmaße aus der SCAD-
Quelle für die Bauteilmaße genommen, obwohl die echten Maße im
Verdrahtungsplan stehen. **Vorher in der eigenen Bauteiltabelle nachsehen,
nicht in den Halterungen.**

Ein Foto der Etage mit den eingebauten Elementen vom 03.10. hat die zweite
geklärt und nebenbei die Bauform des NodeMCU, die Anschlüsse des Netzteils
und die Reihenfolge der Relais-Steuerleiste (§ 6, § 8, § 10). Weil die Teile
dort eingebaut sind und nicht nur hingelegt, sind die Einbaulagen von
Netzteil, Relais und Wagos damit **festgestellt, nicht mehr angenommen**.

> **Der NodeMCU ist geklärt.** Auf dem Foto liegt er mit der Unterseite nach
> oben — Aufdruck `Nodemcu V3`, die vier Lötaugen der USB-Buchse. Eingebaut
> wird er gewendet; **die Stifte zeigen dann nach oben** (am Board bestätigt,
> 03.10.). Gesteckt wird also von oben, unter der Platine bleiben die 4,5 mm
> frei, und die Pinbelegung aus § 8 gilt unverändert.

### 1. Das 12-V-Netzteil — mein Fehler, zurückgenommen

**Hier stand, das Netzteil sei 50 mm lang und es blieben nur 2,0 mm bis zur
Trennwand. Das war falsch.** `PSU12 = [50,40,20]` in `etage13.scad` ist die
**Tasche**, nicht das Bauteil. Dass das Netzteil rund **40 × 40 × 20 mm**
misst, steht seit jeher in der Bauteiltabelle des Verdrahtungsplans und noch
einmal in dessen § 2 („der Trafo rund 40 × 40 × 20: er passt mit etwa 10 mm
Spiel in x"). Es bleiben rund **10 mm** vor der Trennwand — der Engpass hat
nie existiert, und die drei Auswege, die hier standen, sind gegenstandslos.

**Was am Bauteil wirklich neu war** (Foto vom 03.10.):

| | |
|---|---|
| Typ | **`YODEE-1201000`**, „LED Driver Power Supply" |
| Daten | Eingang 100–240 Vac / 0,2 A, Ausgang **12 V ⎓ 1,0 A, 12 W max**, Schutzklasse II, Ta 40 °C / Tc 70 °C |
| Anschlüsse | **Schraubklemmen, keine Litzen** — rot `L`/`N`, grün `−`/`+`, Raster 5,08, in die Gehäuseoberseite eingelassen, Schrauben von oben, **beide auf derselben Längsseite** |

Die Angabe „Drahtanschlüsse / blanke Litzen" im Verdrahtungsplan war aus der
Artikelbeschreibung übernommen und stimmt nicht; § 2 und § 12 dort sind
korrigiert. Praktisch ist das die bessere Nachricht: eine Zugentlastung für
Litzen entfällt, und der Draht wird von oben eingelegt statt seitlich
eingefädelt.

**Einbaulage:** Netzteil an das +x-Ende (bis x 56, damit `NET_SLOT` frei
bleibt), **Klemmenseite nach −x** — so liegt es auf dem Foto. Dann ist
`L`/`N` (am +y-Ende) nah an den Wagos und `−`/`+` (am −y-Ende) nah am
DC-Schlitz y −30. Weil die Führungsstege nur in y führen, braucht das Spiel
in x einen Anschlag oder einen Kabelbinder.

### 2. Die Relais-Schraubklemmen — Lage jetzt bekannt

Verbaut ist ein **BESTEP „2 Relay Module"** mit zwei **JQC3F-03VDC-C**
(10 A 250 VAC / 10 A 30 VDC). Vom Foto abgelesen:

| Merkmal | Befund |
|---|---|
| Platine | rund 44 × 43 mm — `RELAY = [44,43]` stimmt |
| Steuerleiste | 4-polig, **gerade, Stifte nach oben**, an **einer Längskante**, Reihenfolge `Vcc In1 In2 Gnd` |
| Schraubklemmen | 2 × 3-polig an der **gegenüberliegenden** Kante, Klemmenmund nach außen, Schrauben von oben |
| Optokoppler | **keiner**, auch kein `JD-VCC`-Jumper |

Die frühere Annahme „Schraubklemmen an der −y-Kante, Stiftleiste an der
+y-Kante" war falsch: beide sitzen an den **x-Kanten**, einander gegenüber.
Weil die Platine 44 × 43 misst und die Eckhalter mit 0,15 mm Luft gebaut
sind, lässt sie sich **nicht um 90° drehen** — es bleibt die Wahl, welche
Kante nach +x zeigt.

> **Überholt am 09.10.:** Hier stand „so ist es eingebaut: Klemmen nach +x —
> und das ist auch die richtige Wahl von beiden". Die Rechnung darunter ging
> von einer **blanken Ader** aus. Mit einer Aderendhülse, deren Kragen rund
> 6,5 mm aus dem Klemmblock ragt, reichen die 7,1 mm bis zur Trennwand nicht.
> Das Relais ist deshalb **um 180° gedreht**; siehe den Nachtrag am Ende.
> Der Absatz bleibt als Begründung dafür stehen, warum es nicht die
> 90°-Drehung geworden ist.

Der damalige Stand war:

* Die Steuerleiste zeigt dann nach −x; ihr Dupont-Gehäuse wird **von oben**
  gesteckt und braucht seitlich nichts — es sitzt bei x ≈ −45…−40 und bleibt
  damit gerade noch neben dem Wago-Feld `WAGO_M` (ab x −45,0).
* Die Klemmenmünder liegen bei x ≈ −3, also **rund 5 mm** vor der Trennwand.
  Das reicht nicht, um eine 0,5-mm²-Ader im eingebauten Zustand einzufädeln,
  wohl aber, um die vier Adern **vor dem Einsetzen** anzuschrauben und das
  Modul dann senkrecht in die Eckhalter zu setzen. Die Adern laufen danach
  in dem 5-mm-Spalt senkrecht nach oben — vier Adern ø 2,1 nebeneinander
  passen dort bequem, Platz nach oben ist bis zum Deckel.
* Der DC-Schlitz der Trennwand bei y −30 zeigt genau auf `COM 1`: der
  +12-V-Weg wird dadurch sehr kurz.

Die Alternative (Klemmen nach −x) scheidet aus: dort stünde das Wago-Feld
`WAGO_M` 1 mm vor dem Klemmenmund.

**Welche der drei Schrauben je Block `NO`, `COM` und `NC` ist, ändert am
Kabelbaum nichts** — alle vier Adern sind gleich lang, gleich gefärbt und
haben keinen Stecker. Es ist eine Frage der Inbetriebnahme: durchklingeln,
`COM`–`NC` hat im Ruhezustand Durchgang, `COM`–`NO` nicht.

### 2a. Spulenstrom — entschieden: unkritisch

**`Vcc` des Relaismoduls kommt vom `3V3`-Pin des NodeMCU; `-A5` entfällt.**
Der Spulenstrom wird als unkritisch angenommen (Malte, 03.10.). Damit hängt
Strang B komplett an der Südleiste, `3V3` auf Pos 15 und `GND` auf Pos 14,
beide als eigener Kontakt.

Dazu gehören zwei Kleinigkeiten, die nichts kosten: **100 µF direkt am Modul**
zwischen `Vcc` und `Gnd`, und ein Blick bei der Inbetriebnahme — startet der
ESP beim Anziehen eines Ventils neu oder bricht das WLAN ab, trägt die
Annahme nicht. Der Rückweg ist klein: ein AMS1117-3,3-Modul aus den 5 V, und
nur die orange Ader von `W12` wird umgehängt. **Am Kabelbaum ändert sich
dadurch nichts.**

### 3. Die Mini-Wagos und das Abluftrohr

Zwei Befunde, der zweite hebt den ersten fast auf.

**Erstens:** ein 221-2415 ist rund 21 × 16,6 × 8,2 mm — Katalogmaß, nicht
gemessen; beim großen 221-413 wich das gemessene Maß (18,55 × 18,1 × 8,15
am 14.09.) vom Katalog ab, also beim Eintreffen nachmessen. Nebeneinander
passen sie im linken Rahmenband nicht.

**Zweitens, gerechnet am 03.10. gegen `luft13.scad`:** das **Abluft-Innenteil**
steht genau in diesem Band. Rohr ø 20, Achse y −17 / z 20,5, von x −29,6
(Sensorauslass) bis x −70,3 (Wanddurchbruch), oben auf z 29,3 abgeflacht. Es
belegt damit **y −27…−7 über die ganze Länge des Bandes**. Der Satz in § 8
des Verdrahtungsplans, das Band sei „von y −22,5 bis y +10 leer", galt für
Platte und Rost — nicht für den Raum darunter. **Er ist korrigiert.**

Was tatsächlich frei ist (1-mm-Raster, gegen Abluft, SDS011, `CLMP_3K`,
Schraubaufnahme, Multiplexer und Wanne gerechnet):

| Bereich | größter freier Quader | passt |
|---|---|---|
| hinter `CLMP_3K`, y −6…+12, **ab z 8** | 22 × 18 × 21 mm | der Mini-Wago, einlagig |
| unter der Abluft, y −27…−8 | 22 × 19 × **7** mm | nur Adern |
| südlich der Abluft, y −46…−29 | 26 × 17 × 26 mm | ja — aber dort liegt `DURCH` unten |
| Ecke x −52…−35, y 2…14 | 17 × 12 × 19,5 mm | zu flach in y |

**Entschieden und im Modell umgesetzt** (Stand 03.10., überholt — seit 11.10.
liegt `-X7` in der 230-V-Kammer): `-X7` (221-2413) bei
**x −63…−50 / y −6…+10,6, z 8,0…16,2**, Leitereinführung nach **+y**, zur
Klemme hin. Er liegt damit **über** der Schraubaufnahme der Dose bei
(−57 / −2,5), die bis z 7,8 reicht, und **neben** dem Abluftrohr: kleinster
Abstand zur Rohrwand **9,0 mm**, darüber 13,3 mm bis zur Etage. Befestigt wird
wie in § 8 beschrieben — Schaumklebeband an der Etagenunterseite, Kabelbinder
durch den Durchtritt.

> Bis zum 07.10. standen hier zwei gestapelte 221-2415 bei x −63…−42, `-X8`
> (GND) auf z 8,0…16,2 und `-X7` darüber auf z 19,0…27,2, mit 1,0 mm zur
> Rohrwand. Siehe den Nachtrag 07.10. am Ende.

**Das Ventilkabel muss unter dem Rohr hindurch.** Zwischen y −8 und −24
bleiben unter der Rohrwand nur 7,5…8,8 mm; die Achse des 5,5-mm-Mantels darf
dort höchstens auf **z 7,7** liegen, das Kabel liegt also praktisch auf dem
Rost. Im Modell ist es so gelegt.

### 4. Der Steckraum der unteren Mux-Reihe ist ausgereizt

Das Dupont-Gehäuse baut 14,7 mm und reicht damit von der Leiste (y 40,7)
bis **y 26,0**. Die Blechdose des SDS011 beginnt bei y 27 — **1,0 mm
Luft**. Das geht, aber nur mit einem Gehäuse in Normalhöhe; ein Gehäuse mit
Zugentlastung passt dort nicht.

### Entschieden am 03.10.

**Die vier Signaladern der LAN-Kabel werden direkt gecrimpt** — massiv AWG24,
ohne Zwischenklemme in die Dupont-Kontakte der unteren Mux-Reihe. Begründung
und die fünf Regeln dazu stehen in § 8 des Verdrahtungsplans und in
`T100-Netzliste.md`.

**Was danach noch offen ist**, nach dem Foto nur noch dreierlei, alles mit
Schieblehre oder Ohmmeter in wenigen Minuten zu erledigen:

**Für den Kabelbaum ist damit nichts mehr offen.** Zwei Punkte sind in die
Inbetriebnahme gewandert (§ 11 des Verdrahtungsplans), weil sie nur die
letzte Anschlussminute betreffen: die Zuordnung `NO`/`COM`/`NC` je
Klemmenblock (durchklingeln, Schritt 1) und die Kontrolle, ob der ESP beim
Anziehen eines Ventils durchhält (Schritt 8a).

**Erledigt am 03.10.:** Einbaulagen von Netzteil, Relais und Wagos (Foto der
bestückten Etage), Bauform des NodeMCU (V3 „LoLin"), Richtung seiner
Stiftleisten (nach oben), Reihenfolge der Relais-Steuerleiste
(`Vcc In1 In2 Gnd`), und das Crimpen der starren LAN-Signaladern.

### Nebenbei im Modell geändert

* `-X3` ist belegt mit Pol 1 (x −60,3) = `W6`-Rückleiter, Pol 2 (−54,1) =
  `-T1`:−12 V, Pol 3 (−47,9) **frei** — Reserve für `-C1`:−, falls nachgerüstet.
* **Falls `-C1` nachgerüstet wird, kommt er an `COM2`, nicht an `COM1`.** Sonst säßen in `COM1` drei
  Adern (Trafo, Drahtbrücke, Elko); so sind es überall zwei.
* `W6` und `W13` teilen sich den Durchtritt x −62…−44 / y −38…−30, `W14`
  teilten sich den Durchtritt x −63,3…−49 / y 13,4…20,6. Seit dem 09.10. geht dort nur noch `W14` durch; `W16` läuft ganz oberhalb der Etage.

---

## 12. Entschieden am 04.10. — alle Feldkabel durch die obere linke Tülle

Malte am 04.10.: **die beiden LAN-Kabel und das Ventilkabel gehen gemeinsam
durch die obere linke Gummitülle.** Damit ist der Weg aus § 8 des
Verdrahtungsplans der gültige; der Satz in § 6, das Ventilkabel gehe durch
die eigene Ventil-Durchführung der Dose (Rinne ø 6,1), ist erledigt.

### Was daraus folgt

**Das Ventilkabel ist kurz.** Zwischen T100-Dose und Ventil-Dose liegen rund
**1,5 m** — nicht die 20 m, mit denen § 10 des Verdrahtungsplans gerechnet
hat. Der Spannungsabfall ist damit kein Thema mehr:

| 3 × 0,5 mm², 1,5 m | ein Ventil | beide offen |
|---|---|---|
| gemeinsamer Rückleiter | 46 mV | **69 mV** |
| getrennte Rückleiter (4-adrig) | 46 mV | 46 mV |

Auch wenn Schritt 8 der Inbetriebnahme nur die geforderten 11,5 V an den
Relaiskontakten zeigt, kommen an der Spule noch 11,43 V an. Die Anzugsgrenze
liegt bei 10,2 V.

**Drei Adern, nicht vier.** Die beiden Spulenrückleiter werden in der
Ventil-Dose zusammengelegt. Den Ausschlag gab nicht die Elektrik, sondern
die Klemme: mit getrennten Rückleitern bräuchte `-X3` vier Pole (Netzteil −,
Elko −, Rückleiter 1, Rückleiter 2). Die Mini-Baureihe 221-24xx gibt es nur
mit 2, 3 und 5 Polen, ein 221-2415 ist **21,0 mm** breit — das markierte Feld
auf der Etage misst **18,4 × 18,1 mm**. Es passt nicht, auch nicht gedreht.
Mit drei Adern bleibt es beim 221-2413 mit 13,0 mm, so wie graviert und
modelliert.

**Der Querschnitt sinkt auf 0,5 mm².** Damit bleibt der Außendurchmesser bei
ø 5,5 und der Stapel in `CLMP_3K` bei 6,8 + 6,8 + 5,5 = 19,1 mm von 21,3 —
2,2 mm Reserve. Mit 0,75 mm² (ø 6,8) wären es 20,4 mm und 0,9 mm Reserve,
ohne jeden Gewinn.

### Die Ventil-Dose

Neu als eigenes Betriebsmittel (§ 1). Darin:

| | |
|---|---|
| `-X17` | Wago 221-2413 — `W6`:`VALVE-1` + Spulenader Bereich 1 |
| `-X18` | Wago 221-2413 — `W6`:`VALVE-2` + Spulenader Bereich 2 |
| `-X19` | Wago 221-2413 — `W6`:`−12V` + **beide** Spulenrückleiter |
| `-V1`, `-V2` | 1N4007 je Spule, Kathode an die geschaltete Klemme |

Die Freilaufdioden gehören hierher, nicht ins T100-Gehäuse: sie müssen
unmittelbar an der Spule liegen.

### Was dadurch offen wird

**Drei Kabel durch eine Tülle.** Als Bündel brauchen sie einen Umkreis von
**ø 13,9 mm**; der Blindstopfen der Dose ist ø 26, die lichte Weite der
Membran ist **nachzumessen** (Datenblatt war von hier nicht erreichbar).
Die Weite ist nicht das Problem, die Dichtung ist es: eine Membran dichtet
sauber um **einen** Mantel, drei nebeneinander lassen an den Zwickeln offen.
Zu wählen ist zwischen Mehrfach-Tülle, M25-Verschraubung mit
Dreiloch-Einsatz und Membran plus Silikon. Damit wird § 12 des
Verdrahtungsplans („die Kabeleinführung hat kein Teil") konkret.


### Nachtrag 05.10. — Schutzschlauch, Stopfen und die Lage der Ventil-Dose

**Alle drei Feldkabel laufen in einem gemeinsamen Schutzschlauch** von der
oberen linken Tülle bis in die Ventil-Dose. Das war der fehlende Baustein: die
Tülle dichtet damit auf einem glatten runden Rohr statt auf drei Mänteln mit
Zwickeln dazwischen.

| | |
|---|---|
| Kabelbündel | Umkreis ø 13,9 mm, Querschnitt 96,4 mm² |
| **NW17** — innen 17,0 / außen 21,2 | 42 % Füllgrad, 2,4 mm Gummiwand im ø-26-Stopfen |
| Wellrohr M20 — 15,8 / 20,0 | 49 %, 3,0 mm — geht auch, zieht sich schwerer |
| Wellrohr M25 — 20,4 / 25,0 | 29 %, aber nur 0,5 mm Gummiwand: Passung statt Dichtung |

**Die zehn Gummistopfen der Dose sind die Dichtungen** — gedruckte
Blindstopfen und Einführungsplatten entfallen. Es sind zehn, nicht acht: vier
auf den Schmalseiten (Zuluft, Abluft, 230 V, Schlauch) und sechs blinde auf den
Längsseiten. Bohrmaße ø 21 / ø 8,6 / ø 20, die Nase innen bündig weg — die
Rechnung dazu steht in § 8 des Verdrahtungsplans. Die beiden Luftdurchbrüche
bekommen damit zum ersten Mal überhaupt eine Dichtung.

**Die Ventil-Dose**, festgelegt am 05.10.:

| Seite | was |
|---|---|
| rechts | Schutzschlauch `-W0` mit `W6`, `W7`, `W8` |
| unten | Wasseranschluss (Zulauf) |
| oben | Abgang zu den Ventilen, weiter zu den Balkonen |
| zweite Verschraubung | `W7` und `W8` wieder hinaus, nach oben — durchgehend, ohne Klemmstelle |
| Boden | Ablaufbohrung ø 3…4 am tiefsten Punkt |

Der Schlauch fällt durchgehend vom T100 zur Ventil-Dose. Das T100 ist das hohe
dichte Ende, die Ventil-Dose das tiefe ablaufende — ein beidseitig dichter
Schlauch zwischen zwei dichten Gehäusen wäre ein Trichter. Die Wagos und die
Dioden sitzen **oben** in der Dose, über der Wasserführung.

`W7` und `W8` werden durch diesen Weg rund 1,5 m länger; beide stehen ohnehin
auf „nachmessen".


### Nachtrag 07.10. — ein Mini-Wago statt zwei

Die beiden gestapelten 221-2415 hinter `CLMP_3K` hatten 1,0 mm Luft zur Rohrwand
der Abluft und keinen Halter. Sie waren die Sternpunkte der Sensorversorgung: je
vier Adern aus den LAN-Kabeln plus eine Stichleitung vom NodeMCU.

Zwei Änderungen lösen das:

1. **In jeder Verteilerdose liegen Versorgung und Masse der beiden Sensoren auf
   je einer Ader statt auf zweien.** Dort kostet das nichts — dieselbe Wago, eine
   Ader weniger. Jedes LAN-Kabel führt damit 1 × `+3V3` (braun) und 1 × `GND`
   (orange); grün, weiß-braun und das blaue Paar werden Reserve.
2. **Die untere Mux-Reihe hat drei freie Pole genau dort, wo die LAN-Adern
   ankommen** — `GND` (Pos 9), `VCC` (Pos 10) und `VEE` (Pos 11), und nach dem
   Lötklecks auf der Pad-Brücke sind Pos 9 und Pos 11 derselbe Netzpunkt.

| | vorher | jetzt |
|---|---|---|
| Masse der Sensoren | `-X8`, 221-2415 | direkt auf `-A2` Pos 9 (`GND`) und Pos 11 (`VEE`) |
| 3,3 V der Sensoren | `-X7`, 221-2415 | `-X7`, **221-2413** |
| Speisung | `W16` vom NodeMCU, 2-adrig, 95 mm | `W16` von `-A2` Pos 10 (`VCC`), 1-adrig, 75 mm |
| Nordleiste Pos 10/11 | 2-poliges Gehäuse | **frei**, Gehäuse entfällt |

**Doppelbelegung wäre dort nicht zulässig gewesen:** zwei massive AWG24 in einem
Dupont-Kontakt sind 0,41 mm², das Fenster endet bei AWG22 = 0,33 mm². Deshalb
bekommen beide GND-Adern eigene Kontakte.

| Platz hinter `CLMP_3K` | Maße | Luft in x | Luft in z |
|---|---|---|---|
| vorher, 2 × 221-2415 gestapelt | 21 × 16,6 × 16,4 | **1,0 mm** | 4,6 mm |
| jetzt, 1 × 221-2413 einlagig | 13 × 16,6 × 8,2 | **9,0 mm** | 12,8 mm |

**Der Preis:** der Sensorstrom (4 × 5 mA) läuft über `W11` mit — 0,31 mV über
70 mm AWG28, ein Zehntel eines ADC-Zählers. Der halbierte Querschnitt in der
LAN-Strecke kostet bei 20 m rund 2,6 Zähler. Beides konstante Offsets, die
Schritt 6 der Inbetriebnahme mitkalibriert. Und von den beiden Signaladern hat
nur noch eine ihren Paarpartner als Rückleiter; zeigt sich ein Kanal unruhig,
liegt die passende Ader noch als Reserve im Kabel.

An der unteren Mux-Reihe sind damit sechs von sieben Adern massiv; nur `W16` auf
`VCC` ist flexibles AWG28.


### Nachtrag 08.10. — der Puffer-Elko bleibt vorerst draußen

`-C1` und `W5` entfallen. § 10 des Verdrahtungsplans sagt es selbst: eine
Gleichstromspule hat keinen Einschaltstoß, der Strom steigt mit L/R an und
überschreitet den Endwert nie. Der Puffer fängt nur den **Lastsprung für die
Regelung des Netzteils** ab — und ob die überhaupt nachgibt, misst **Schritt 8
der Inbetriebnahme**: bei zwei offenen Ventilen die Spannung an den
Relaiskontakten. Bleibt sie über 11,5 V, wird der Elko nie gebraucht.

| | |
|---|---|
| Adern | 65 → **63** |
| Doppelkontakte | sieben → **sechs** |
| `COM2` | führt nur noch `W3` — eine Zwillings-Aderendhülse weniger |
| `-X3` | bleibt **3-polig**, Pol 3 ist die Reserve für das Minus des Elkos |
| frei auf der Etage | x −63…−48 / y −6, 10 × 15 mm |

Im gravierten Feld `WAGO_M` (18,4 × 18,1 mm) neben dem Doppelrelais ist Platz
für **zwei 3-polige Wagos übereinander**. Einer davon ist `-X3`; der zweite
Platz bleibt frei. Gestapelt reichen beide bis z 54,1, es bleiben rund 8 mm bis
zum Gehäusedeckel. **Beim Stapeln sind die Hebel des unteren verdeckt** — er
lässt sich nur öffnen, wenn der obere abgehoben wird; also keinen von beiden
festkleben, sondern mit Kabelbinder oder Schaumklebeband festlegen.

**Nachrüsten, falls Schritt 8 es verlangt:** Minus in Pol 3 von `-X3`, Plus an
`COM2` — dort liegt dann `W3` daneben, also eine Zwillings-Aderendhülse. Der
Preis ist, dass die Dose dafür noch einmal auf muss; deshalb Schritt 8
sorgfältig messen, bevor der Kammerdeckel kommt.

Der **100-µF-Elko am Relaismodul** bleibt — der sitzt am 3,3-V-Zweig.


### Nachtrag 09.10. — beide Wagos über dem Doppelrelais

> **Überholt noch am selben Tag.** Das Relais ist inzwischen um 180° gedreht und
> `-X3` ganz entfallen; im Feld `WAGO_M` steht nur noch `-X7`. Der Abschnitt
> bleibt stehen, weil die Wegführung von `W13` und der LAN-Versorgungsadern
> daraus stammt und weiter gilt. Siehe den Nachtrag ganz am Ende.

Unter der Etage sitzt keine Klemme mehr. `-X7` ist aus dem Raum hinter
`CLMP_3K` in das gravierte Feld `WAGO_M` gewandert und steht dort mit `-X3`
übereinander.

| | |
|---|---|
| `-X7` | **unten**, z 32,5…43,3 — wird einmal bestückt und nie wieder geöffnet |
| `-X3` | **oben**, z 43,3…54,1 — Pol 3 ist die Reserve für den Puffer-Elko |
| Grundfläche | 13,0 × 16,6 mm im Feld 18,4 × 18,1 — 5,4 mm Luft in x, 1,5 mm in y |
| Höhe | Stapel 21,6 mm, Gehäusedeckel bei z 62,0 — **7,9 mm Luft** |

Die Reihenfolge ist kein Zufall: der obere Wago verdeckt die Hebel des unteren,
also liegt der unten, der fertig bestückt wird.

**Drei Leitungen ändern sich:**

* Die beiden **Versorgungsadern der LAN-Kabel** laufen am linken Rahmen nach −y,
  unter dem Abluftrohr hindurch zusammen mit dem Ventilkabel, und durch `DURCH`
  unten links nach oben in `-X7`. 115 statt 60 mm, aber auf einem Weg, den es
  ohnehin gibt.
* **`W16`** kommt von **Pos 15 der `D`-Leiste** (`3V3 b`), doppelt gekrimpt neben
  `W12`. Zwei AWG28 sind 0,16 mm² und liegen gut im Fenster AWG22–28. 60 mm.
* **`W13` musste ausweichen.** Der Strang zum BME280 lief oberhalb der Etage
  genau dort, wo jetzt der Stapel steht — und der reicht bis z 54,1, es geht
  weder daneben noch darüber. Die Route ist 2,5 mm nach +x gerückt; westlichster
  Punkt der vier Adern ist x −48,0, der Stapel endet bei −50,4.

Nachgerechnet: keine fremde Ader kreuzt den Grundriss des Stapels, kein Bauteil
steht im Weg.


### Nachtrag 09.10. — Steckergehäuse, weil es keine 11-poligen gibt

Zwei Stellen brauchten rechnerisch elf Kammern: die Südleiste des NodeMCU
(`D0`…`D8` spannen Pos 1…11 durchgehend) und die untere Reihe des Multiplexers.
**11-polige Dupont-Gehäuse sind nicht zu beschaffen.**

| Stelle | vorher | jetzt |
|---|---|---|
| NodeMCU Süd, Pos 1…11 | ein 11-poliges | **8-polig Pos 1…8 + 3-polig Pos 9…11** |
| NodeMCU Süd, Pos 14/15 | 2-polig | **unverändert 2-polig** |
| Multiplexer unten | ein 11-poliges über Pos 1…11 | **8-polig über Pos 4…11** |
| Gehäuse gesamt | acht | **neun** |
| Crimpkontakte | 39 | **39, unverändert** |

Beim Multiplexer ist es kein Verlust: belegt sind nur `Y3` `Y2` `Y1` `Y0` (Pos 5…8),
`GND` (9) und `VEE` (11). Ein 8-poliges über Pos 4…11 deckt alle sechs ab und endet
**bündig an der +x-Kante** der Platine — der Anschlag, der beim durchgehenden Gehäuse
der Grund für die volle Länge war, bleibt auf dieser Seite erhalten. Leer bleiben die
Kammern über `Y4` und `VCC`.

An der Südleiste schlägt das 8-polige an der +x-Kante an (dem Ende gegenüber der
USB-Buchse); das 3-polige schließt daran an. **Haben die Gehäuse seitlich Nut und
Feder, zusammenstecken** — dann ist der Verbund mechanisch dasselbe Teil wie das
frühere 11-polige. Wenn nicht: beim Stecken am +x-Ende ausrichten und die Grenze
zwischen Pos 8 und 9 markieren.

#### Warum nicht 10 + 5

Naheliegend wäre gewesen, die ganze 15-polige Südleiste mit **10-polig auf Pos 1…10
und 5-polig auf Pos 11…15** zu belegen: beide Gehäuse hätten je eine Platinenkante
als Anschlag, die leeren Kammern lägen über `RX`/`TX`, und das bisherige 2-polige
wäre mit aufgegangen — acht Gehäuse statt neun.

**Am Modell gerechnet kollidiert das.** Die Lücke bei Pos 12/13 ist nicht leer: dort
laufen die Adern von `W13` (BME-Strang) und `W14` (SDS011) über die Leiste hinweg
nach +x zu ihren Kontakten auf Pos 2…5. Ein Gehäuse, das die Lücke schließt, steht
quer in diesem Weg.

| Raum x −41,0…−35,9 / y −0,4…4,9 / z 41,1…55,8 | was hindurchläuft |
|---|---|
| `W13` | `+3V3`, `GND`, `I2C-SCL` |
| `W14` | `PM-RX`, `PM-TX`, `GND` |
| `W12` | `GND` (streift die Oberkante) |

Sieben Adern umzulegen — über das Gehäuse hinweg bei z ≈ 57 mit 4 mm Luft zum
Deckel, oder nördlich über die ESP-Antenne — wäre der Preis für ein eingespartes
Gehäuse gewesen. **Die Lücke bei `RX`/`TX` bleibt deshalb offen.**

#### Was dabei noch aufgefallen ist

* Im Modell stand noch ein **2-poliges Gehäuse auf Nordleiste Pos 10/11**, obwohl
  dort seit dem Umbau vom 07.10. nichts mehr angeschlossen ist. Entfernt.
* Die Teilsummen unter § 10 („Nordleiste 6, Mux unten 4") waren seit demselben
  Umbau falsch — richtig sind 4 und 6. Die Gesamtzahl 39 stimmte.
* **XH-Gehäuse scheiden aus.** JST-XH und JST-SYP haben 2,50 mm Raster, alle Leisten
  im Aufbau 2,54 mm. Über acht Pole sind das 0,28 mm Versatz, über elf 0,40 mm; bei
  0,64 mm Stiftdicke in einer rund 0,8 mm weiten Kontaktöffnung klemmt es ab etwa
  0,15 mm. Die vorhandenen XH-Crimpkontakte passen dagegen in Dupont-Gehäuse. Der
  einzige echte XH-Steckplatz im Aufbau ist die 7-polige Buchse des SDS011, für die
  das Originalkabel beiliegt.

**Nachgerechnet gegen den Stand vom 08.10.: keine neue Durchdringung.** Die Adern,
die einen Gehäusekörper schneiden, sind dieselben wie vorher — es sind die, die in
dem jeweiligen Gehäuse enden.


### Nachtrag 09.10., zweitens — das Doppelrelais um 180° gedreht

**Der Anlass sind die Aderendhülsen.** Malte hat sechs rote Hülsen in die
Schraubklemmen gesteckt und fotografiert: der Kunststoffkragen ragt rund
**6,5 mm** aus dem Klemmblock, und dahinter muss die Ader noch biegen. Mit den
Klemmen nach +x waren bis zur Trennwand **7,1 mm** — die Hülse passt gerade
hinein, die Biegung nicht mehr. § 11.2 hatte das übersehen, weil dort mit
blanker Ader gerechnet war.

| Lage | Luft vor dem Klemmenmund | passt in die Eckhalter |
|---|---|---|
| Klemmen nach +x (bis 08.10.) | 7,1 mm bis zur Trennwand | ja |
| **Klemmen nach −x (180°, jetzt)** | **20,3 mm** bis zur Dosenwand, wo `-X7` nicht davorsteht | **ja** |
| Klemmen nach −y (90°) | 1,5 mm bis zum Plattenrand | **nein** — 0,70 mm zu breit |
| Klemmen nach +y (90°) | 2,0 mm bis zur NodeMCU-Kante | **nein** — 0,70 mm zu breit |

Die 90°-Drehung scheidet zweimal aus: die Platine wäre dann 43 × 44 mm in
einer lichten Weite von 44,30 × 43,30 — zwei Eckklötze müssten abgearbeitet
werden —, und vor den Klemmen bliebe weniger Platz als vorher. **Die
180°-Drehung passt dagegen ohne jede Nacharbeit**, weil die Platine dabei
denselben Umriss behält.

### Was jetzt wo sitzt

| | vorher | jetzt |
|---|---|---|
| Schraubklemmen | +x, Mund bei x −3,1 | **−x, Mund bei x −43,9** |
| Steuerleiste `Vcc In1 In2 Gnd` | −x, x −44,2 | **+x, x −2,8**, Reihenfolge von +y: `Gnd In2 In1 Vcc` |
| `-X3` (−12 V) | Feld `WAGO_M`, 3-polig | **entfallen** — siehe unten |
| `-X7` (3,3 V) | auf `-X3` gestapelt | **allein im Feld `WAGO_M`**, z 32,5…40,7 |

**`-X3` entfällt ganz.** Er sollte zunächst nur in die Kammer wandern, weil er
unmittelbar an der Sekundärklemme von `-T1` hängt — und die steht dort ohnehin.
Dann blieben aber genau zwei Adern an ihm: das Netzteilminus und der Rückleiter
zur Ventil-Dose. Eine zweipolige Klemme zwischen zwei Adern ist eine
Verlängerung. Sein eigentlicher Zweck, ein werkzeugloser Trennpunkt für die
Ventil-Dose, war mit dem Umzug ohnehin weg: für den Hebel muss der Kammerdeckel
herunter, und dann liegt die Netzteilschraube gleich daneben.

**Der Rückleiter geht jetzt direkt unter die Minusschraube von `-T1`**, mit
derselben Aderendhülse. `W2` schrumpft auf die eine Plusader. Der Weg dorthin
führt durch den **DC-Schlitz der Trennwand bei y −30**, nicht durch `NET_SLOT` —
die Trennwand hat für Kleinspannung ihre beiden eigenen Schlitze (y 16 und
y −30); `NET_SLOT` ist der Bodendurchbruch für 230 V und bleibt den beiden
Netzadern vorbehalten.

| | |
|---|---|
| Adern | 63 → **62** |
| Schnittlängen im Gehäuse | 4775 → **4720 mm** |
| Klemmen auf der Etage | nur noch `-X7` |

**Falls der Puffer-Elko doch gebraucht wird** (Schritt 8 der Inbetriebnahme):
sein Minus kommt als zweite Ader unter dieselbe Minusschraube, also eine
Zwillings-Aderendhülse 2 × 0,5 — dieselbe Lösung wie an `COM2`. Die Schraube ist
damit voll; eine dritte Ader käme nicht mehr unter.

### Die Kabellängen — fast ein Nullsummenspiel

| Ader | vorher | jetzt | |
|---|---|---|---|
| `W6` `VALVE-1` | 135 mm | **60 mm** | `NO1` liegt jetzt fast über dem Durchtritt |
| `W6` `VALVE-2` | 120 mm | **70 mm** | |
| `W6` `−12V` | 70 mm | **135 mm** | quer durch die Dose bis an die Minusschraube von `-T1` |
| `W2` `+12V` | 70 mm | **115 mm** | südlich am Relais vorbei nach `COM1` |
| `W2` `−12V` | 125 mm | **entfällt** | mit `-X3` |
| `W12`, vier Adern | 60…65 mm | **75…85 mm** | die Steuerleiste ist von der Südleiste weggerückt |
| **Summe** | 4775 mm, 63 Adern | **4720 mm, 62 Adern** | **−55 mm** |

Was das Ventilkabel an den beiden Schaltadern gewinnt, verliert es am
Rückleiter; `W2` verliert seine Minusader ganz. Übrig bleiben die vier
`W12`-Adern, die wirklich länger werden — und unterm Strich 55 mm weniger Draht
als vor der Drehung.

**Zwei Wege sind neu:**

* **`W2` `+12V`** läuft vom DC-Schlitz (y −30) nach −y auf y ≈ −43, dann
  **südlich an den Klemmblöcken vorbei** (die reichen bis y −37) nach −x und
  von links in `COM1`. Über die Relaisblöcke hinweg ginge es auch, aber dann
  läge sie beim Ausbau des Moduls im Weg.
* **`W12`** läuft von der `D`-Leiste **diagonal über die beiden Relaisblöcke**
  (Oberkante z 51,1) bei z ≈ 55 zur Steuerleiste. Bis zum Gehäusedeckel sind
  dort 6 mm.

### Der eine Engpass, der bleibt

> **Erledigt am 11.10.:** `-X7` ist aus `WAGO_M` in die 230-V-Kammer gewandert;
> vor allen sechs Relaisklemmen sind jetzt 20,3 mm frei.

`-X7` steht im Feld `WAGO_M` und damit vor einem Teil der Klemmenreihe:

| Klemme | y | belegt mit | Luft vor dem Mund |
|---|---|---|---|
| `NO1` | −33,8 | `W6` `VALVE-1` | **20,3 mm** |
| `COM1` | −28,7 | `W2` `+12V` + `W3` — Zwillingshülse | **6,5 mm** |
| `NC1` | −23,5 | frei | 6,5 mm |
| `NO2` | −16,7 | `W6` `VALVE-2` | **6,5 mm** |
| `COM2` | −11,6 | `W3` `+12V` | **20,3 mm** |
| `NC2` | −6,6 | frei | 20,3 mm |

6,5 mm ist genau die Kragenlänge — auf Kante. **Es gibt aber einen Ausweg nach
oben:** `-X7` reicht nur bis z 40,7, der Klemmblock geht von z 36,1 bis 47,1.
Liegt die Klemmenbohrung über z 41, läuft die Hülse über `-X7` hinweg und die
6,5 mm sind unerheblich. **Das ist mit der Schieblehre in einer Minute geklärt:
Höhe der Bohrungsmitte über der Platine messen.**

Reicht es nicht, hilft nur, `-X7` aus `WAGO_M` herauszunehmen — unter die Etage
hinter `CLMP_3K`, wo er bis zum 09.10. stand (freier Quader 22 × 18 × 21 ab
z 8,0). Dann haben alle sechs Klemmen 20,3 mm.

> **`COM1` liegt in jedem Fall in der Mitte seines Blocks** und damit im
> Schatten von `-X7`, gleich welche der drei Schrauben `NO`, `COM` und `NC` ist.
> Ausgerechnet dort sitzt die Zwillings-Aderendhülse mit zwei Adern 0,5 mm².

### Nebenbei am Modell geprüft

* Der Durchtritt `DURCH` unten (x −62…−44 / y −38…−30) führt jetzt beide
  Ventiladern **und** den Rückleiter; die Routen sind so gelegt, dass alle drei
  mit ihrem Bündelversatz innerhalb der Öffnung bleiben.
* **`W1` `L` streifte die +x-Kante des 12-V-Netzteils** um 0,8 mm — ein alter
  Modellfehler, kein Befund dieser Änderung. Der Strang ist 0,8 mm nach +x
  gerückt.
* `W4` und die beiden `L`-Adern von `W9` waren zwischenzeitlich über `-X3`
  gelegt worden; mit dessen Wegfall ist die Kammer dort wieder frei. Die
  Routen bleiben, wie sie sind — sie laufen jetzt hoch und kurz.
* **Keine Ader durchdringt ein Bauteil**, keine kreuzt die Etagenplatte
  außerhalb eines Durchtritts.

### Was am gebauten Teil nachzumessen ist

1. **Höhe der Klemmenbohrung** über der Relaisplatine — entscheidet über die
   6,5 mm vor `COM1` und `NO2` (siehe oben).
2. **Die Minusschraube von `-T1`.** Ob dort schon etwas steckt und ob eine
   Aderendhülse 0,5/8 hineinpasst — die Klemme des LED-Treibers ist dafür
   ausgelegt, aber hinsehen kostet nichts. *(Die Platzfrage um `-X3` in der
   Kammer hat sich mit seinem Wegfall erledigt.)*
3. `NO`/`COM`/`NC` je Klemmenblock durchklingeln — wie bisher Schritt 1 der
   Inbetriebnahme, jetzt aber auch für die Platzfrage oben relevant.


### Nachtrag 09.10., drittens — die beiden NodeMCU-Leisten waren vertauscht

**Malte am Board:** oben links liegt `3V3` und `GND` an, nicht 5 V. Der Plan
hatte dort `VIN` vorgesehen.

**Die Ursache ist die Einbaulage, nicht die Belegung.** Auf dem Foto der
Platinenoberseite steht die Standardreihenfolge: `A0`-Leiste
`A0 G VU S3 S2 S1 SC S0 SK G 3V3 EN RST G VIN`, `D`-Leiste
`D0 D1 D2 D3 D4 3V3 G D5 D6 D7 D8 RX TX G 3V3`. Nur die `D`-Leiste endet mit
`G` und `3V3`; die `A0`-Leiste endet mit `G` und `VIN`.

Und: **die Stiftleisten sind auf der Bauteilseite verlötet.** Die langen
Stifte ragen auf der Unterseite heraus. Unter der Platine sind 4,5 mm —
gesteckt werden kann nur von oben, also muss die Unterseite nach oben. Damit
ist das Board um die Längsachse gewendet, die USB-Buchse bleibt auf −x, und
**Nord- und Südleiste tauschen**.

| | Plan bis 08.10. | verbaut |
|---|---|---|
| Nord (y 31,75, zum Multiplexer) | `A0`…`VIN` | **`D0`…`D8`**, links `G`/`3V3` |
| Süd (y 2,25, zum Relais) | `D0`…`D8` | **`A0`…`VIN`**, links `G`/`VIN` |

**Die Belegung selbst war und ist richtig.** `W4` `+5V` und `W14` `+5V` liegen
auf `VIN`, `W12` und `W16` auf `3V3`. Es ändert sich nur, wo im Raum welcher
Pin sitzt — und damit jede Länge und jede Route am NodeMCU.

### Was die sieben Stränge jetzt kostet

| | vorher | jetzt | |
|---|---|---|---|
| `W11` Multiplexer-Kanalwahl | 395 mm | **300 mm** | liegt dem Mux jetzt direkt gegenüber, 60 mm je Ader |
| `W14` Feinstaubsensor | 460 mm | **415 mm** | das `PM`-Paar hat es jetzt kürzer |
| `W4` 5-V-Einspeisung | 270 mm | 270 mm | gleich lang, anderer Weg |
| `W10` Analogader | 195 mm | 200 mm | `A0` liegt jetzt im Süden, der Weg quert die Platine |
| `W16` Sensorversorgung | 60 mm | **80 mm** | Pos 15 im Norden, `-X7` im Süden |
| `W13` I²C zum BME280 | 890 mm | **970 mm** | von unten links hinauf in den Norden |
| `W12` Relaissteuerung | 330 mm | **435 mm** | vom Norden quer über das Relais |
| **Summe im Gehäuse** | 4720 mm | **4790 mm** | **+70 mm** |
| *nach der Pol-Korrektur unten* | | *4815 mm* | *+25 mm* |

Was `W11` gewinnt, verliert `W12` — die beiden haben die Plätze getauscht.
Unterm Strich 70 mm mehr, verteilt auf 22 Adern.

**Zwei Wege sind neu:**

* **`W10`** quert die NodeMCU-Platine von `A0` (Süd, x −9,2) nach Norden zum
  Multiplexer. Die Platine ist oberhalb blank — ESP-Modul und Antenne liegen
  seit der gewendeten Lage darunter. Der frühere Hinweis „nicht über das
  ESP-Modul, dort sitzt die Antenne" greift nicht mehr.
* **`W13`** steigt nach dem unteren Durchtritt **westlich an den
  Relaisklemmen vorbei** (die reichen bis z 47,1) auf z 57 und läuft dann über
  das Gehäuse der A0-Leiste (bis z 55,8) hinweg nach Norden.

`W14` ist dabei in vier Einzeladern aufgelöst worden: das `PM`-Paar geht nach
Norden auf `D1`/`D2`, Versorgung und Masse nach Süden auf Pos 14/15. Alle vier
liegen weiterhin im Durchtritt links (14,3 × 7,2 mm), auf y 15…20 verteilt.

### Was dabei noch aufgefallen ist

* **`W10` `GND` lag im Modell auf Pos 10 statt Pos 2.** Die Netzliste hatte
  seit dem 03.10. Pos 2 (`G` direkt neben `A0`, der Grund für das 2-polige
  Gehäuse); das Modell war nie nachgezogen worden. Korrigiert — die Ader wird
  dadurch 5 mm kürzer.
* **Das ESP-Modul saß im Modell an der falschen Stelle** (x −50…−30, also
  neben der USB-Buchse). Nach dem Foto sitzt es am Ende **gegenüber** dem USB,
  bei x −26…−8, die Antenne rechts davon. Für die Kabelführung ist das jetzt
  ohne Belang, weil beide unter der Platine liegen.
* **Unter der Platine wird es eng.** ESP-Modul und USB-Buchse ragen 3 mm nach
  unten in den 4,5-mm-Spalt: **1,5 mm über der Platte**. Nachgerechnet: unter
  dem Modul (x −26…−8 / y 6…28) steht kein Steg und kein Halter. Beim
  Einsetzen trotzdem hinsehen.

**Geprüft nach dem Umbau:** alle 22 Aderenden sitzen am Pin, den die Netzliste
nennt; keine Ader durchdringt ein Bauteil; keine kreuzt die Etagenplatte
außerhalb eines Durchtritts; höchster Punkt z 59,0 bei 3,0 mm Luft zum Deckel.

### Was am Board zu prüfen bleibt

Die Kontrolle aus § 6 ist damit teilweise erledigt, der Rest steht noch aus:
**`GND` mit dem Durchgangsprüfer gegen die Masse der USB-Buchse verifizieren**
und bei angestecktem USB an den beiden äußersten linken Pins messen — oben
3,30 V (`3V3`), unten 4,6…5,0 V (`VIN`). Zeigt es umgekehrt, liegt das Board
anders herum als hier gerechnet.


### Nachtrag 09.10., zuletzt — Kontaktmarker im Modell

Damit im 3MF erkennbar ist, **wo eine Ader ankommt** und **welche Kontakte
doppelt belegt sind**, sitzen jetzt Kugeln an den Stellen, an denen beim Bau
etwas schiefgehen kann. Jede ist ein eigenes Objekt mit sprechendem Namen,
also im Slicer anklickbar und einzeln ausblendbar.

| | Anzahl | Größe | Farbe | Name im Modell |
|---|---|---|---|---|
| **Doppelkontakte** | 7 | ø 3,6 mm | Magenta | `‼ DOPPELKONTAKT A1S11 Pin 6 (3V3 a) ← W11 +3V3 + W13 +3V3` |
| Wago-Pole, Schraubklemmen, Lötpads | 20 | ø 2,2 mm | Aderfarbe | `· X7 Pin 3 (Pol 3) ← W16 +3V3` |
| untere Mux-Reihe (massive AWG24) | 6 | ø 2,2 mm | Aderfarbe | `· A2U Pin 8 (Y0) ← W7 SOIL-1` |

Die untere Multiplexer-Reihe ist dazugekommen, weil dort sechs **massive**
AWG24 aus den LAN-Kabeln in Crimpkontakten liegen — dafür gelten eigene
Regeln (§ 8 des Verdrahtungsplans).

**Die Adern bleiben maßstabsgetreu** (AWG28 ø 1,0, die 0,5-mm²-Adern ø 2,1).
Nur so bleibt die Durchdringungsprüfung aussagekräftig; die Marker sind von ihr
ausgenommen, weil sie absichtlich am Bauteil sitzen.

### Was die Marker gleich aufgedeckt haben

Die Marker werden auf die **berechnete** Kontaktlage gesetzt, und das Skript
prüft, wie weit das Ende der zugehörigen Ader davon entfernt liegt. Drei
Befunde über 2,5 mm:

| Stelle | Befund | behoben |
|---|---|---|
| `-X1` und `-X2`, alle sechs Pole | die Adern endeten 6…7 mm daneben — `W1` lag auf Pol 2 statt Pol 1, `W9` entsprechend verschoben | Pol-Funktionen `x1p()`/`x2p()` eingeführt, alle sechs Enden auf ihren Pol gelegt |
| `-T1S` Pin 1 und 2 | in der Markertabelle waren `+12 V` und `−12 V` vertauscht — im Modell liegt `+12 V` auf der −y-Schraube | Tabelle korrigiert |
| `A2O` Pin 6 | Fehlalarm: die Brücke `E` an `GD` trägt ihre Aderfarbe nicht im Objektnamen | Namensfilter gelockert |

Die sechs Adern zu den 230-V-Wagos werden durch die Pol-Korrektur zusammen
**25 mm länger**: `W1` 105 → 110 und 90 → 95 mm, `W9` 65 → 70, 85 → 90 und
100 → 105 mm. Summe im Gehäuse damit **4815 mm**.

**Nach dem Umbau geprüft:** keine Ader verfehlt ihren Sollkontakt um mehr als
2,5 mm, keine durchdringt ein Bauteil, keine kreuzt die Etagenplatte außerhalb
eines Durchtritts.


### Nachtrag 09.10., achte Fassung — senkrechte Austritte, keine Durchdringung

Jede Ader verlässt ihren Steckverbinder jetzt **zuerst gerade**, in der
Richtung, in die das Gehäuse oder der Klemmenmund zeigt, und biegt erst danach
ab. Das hält sie aus den Gehäusekörpern heraus und zeigt im Modell, wo sie
wirklich ansetzt.

| Steckverbinder | Austritt | Länge |
|---|---|---|
| Dupont-Gehäuse am NodeMCU | **nach oben** (+z) | 3,5 mm — der Deckel liegt bei z 61,3 |
| Multiplexer, obere Reihe (Winkelleiste) | nach oben | 4,0 mm |
| Multiplexer, untere Reihe | nach −y | **1,2 mm** — siehe unten |
| BME280 (Winkelleiste) | nach −y | 4,0 mm |
| Relais-Steuerleiste | nach oben | 4,0 mm |
| Relais-Schraubklemmen | nach −x | **4,0 mm** — vor `COM1`/`NO2` steht `-X7` |
| Klemmen der Netzteile | nach −x | 5,0 mm |
| Lötpads des 5-V-Netzteils | nach −x / +y | 4,0 mm |
| Wagos `-X1`, `-X2`, `-X7` | in Einführrichtung | 1,9 bzw. 4,0 mm |

### Zwei Stellen geben nicht mehr her

**Die untere Mux-Reihe: 1,2 mm.** Zwischen ihrem Gehäuseende (y 29,0) und der
Blechdose des SDS011 (ab y 27) sind **2,0 mm**. Die sechs Adern steigen in
diesem Spalt senkrecht hoch — drei auf z 21,2, drei auf z 23,8 — statt davor
zu schwenken. Enger geht es nicht; § 11.4 hatte diese Enge schon benannt.

**Die 230-V-Wagos: 1,9 mm.** Zwischen ihrer Einführung (y 19,2) und dem
12-V-Netzteil (bis y 15,45) sind **3,75 mm**. Die sechs Adern von `W1` und `W9`
laufen in diesem Spalt auf Mittellinie y 17,3; bei ø 2,6 bleiben beidseits
0,55 mm. `W1` liegt dabei **tiefer** (z 34,2) als `W9` (z 36,5), sonst käme man
dort nicht aneinander vorbei.

### Was dafür umgelegt werden musste

| Strang | vorher | jetzt |
|---|---|---|
| `W13` | stieg im Korridor zwischen Relaisplatine (x −45,5) und `-X7` (x −50,4) | steigt **westlich an `-X7` vorbei** (südlich y −30 ist der Wago nicht) und quert ihn oberhalb z 43,3 |
| `W12` | kreuzte `W13` über der Platine | sinkt auf z 57,2…57,5, `W13` fliegt bei z 58,6…59,4 an |
| `W14` | lag auf `W13`s Spur | fliegt bei y 38,6…40,0 und z 59,6…59,8 an |
| `W1` | lag auf `W9`s Höhe im Spalt | liegt 2,3 mm tiefer |
| `W7`/`W8` | teilten eine Spur zum Multiplexer | in z getrennt, 2,6 mm auseinander |

Der schmale Korridor neben dem Relais gehört damit allein `W2`, `W3` und `W6`.
Die beiden 12-V-Adern im DC-Schlitz (y −30, 16 mm breit) sind auf y −32,5 und
y −27,5 auseinandergezogen.

### Geprüft

| | vorher | jetzt |
|---|---|---|
| Ader durchdringt ein Bauteil | — | **0** |
| Ader durchdringt eine Ader **eines anderen Kabels** | 99 | **0** |
| Ader berührt eine Ader **desselben Kabels** | 48 | 21, engste 0,05 mm |
| höchster Punkt | z 59,0 | z 60,4 — Deckel 61,3 bzw. 62,0 |
| Schnittlängen im Gehäuse | 4815 mm | **5030 mm** |

Die 21 verbliebenen Berührungen liegen alle **innerhalb eines Kabels**: vier
Adern eines Flachbandstrangs, die im Bündel aneinanderliegen. Das ist kein
Befund, sondern ein Bündel.

**215 mm mehr Draht** sind der Preis: `W13` läuft den Umweg um `-X7`
(275…285 statt 235…250 mm je Ader), und jeder Austrittsstutzen kostet seine
3,5 bis 5 mm. Dafür zeigt das Modell jetzt, wo jede Ader ansetzt, und keine
läuft mehr durch ein Gehäuse.

---

### Nachtrag 10.10. — Steckergehäuse und Bündelringe im Modell

Bis zur achten Fassung war ein Dupont-Gehäuse im 3MF ein geschlossener
Quader: man sah, **dass** dort ein Stecker sitzt, aber nicht, **wie viele
Kammern** er hat, **welche davon belegt** sind und **wo die Ader ansetzt**.
Dasselbe bei den Strängen — sechzig Adern in Aderfarbe, aber nichts sagte,
welche davon ein gemeinsames Bündel bilden.

Jetzt zeigt das Modell beides.

**Die neun Gehäuse sind offene Schalen mit Kammern.** Boden und Außenwände
0,55 mm dick, dazwischen für jede Kammer eine Trennwand im 2,54er Raster,
oben offen. Damit sieht man von schräg oben in den Stecker hinein und zählt
die Kammern ab. In jeder **belegten** Kammer steht ein **Crimpkontakt** in
Gold, 6 mm tief, 0,9 mm stark — und zwar nur dort: eine Kammer ohne Kontakt
ist eine Kammer, in die beim Bau nichts hineinkommt. Welche belegt ist, kommt
aus `netz.py`, nicht aus einer Zeichenannahme.

Die Zählrichtung ist dabei die Falle, über die ich beim Bauen gestolpert
wäre: **am NodeMCU zählt Pos 1 vom +x-Ende**, die Kammern des Gehäuses laufen
also rückwärts durch das Feld. Die fünf NodeMCU-Gehäuse sind deshalb mit
`schritt = −1` erzeugt, die vier übrigen mit `+1`.

| Objekt | Objekt mit den Kontakten |
|---|---|
| `-A1 Gehaeuse 8-pol D-Leiste Pos 1..8 (D0..D4, 3V3a, GNDa, D5) — Teil 1, dunkel` | `-A1 Kontakte 8-pol …` |
| `-A1 Gehaeuse 3-pol D-Leiste Pos 9..11 (D6, D7, D8) — Teil 2, hell` | `-A1 Kontakte 3-pol …` |
| `-A1 Gehaeuse 2-pol D-Leiste Pos 14/15 (G, 3V3)` | `-A1 Kontakte 2-pol …` |
| `-A1 Gehaeuse 2-pol A0-Leiste Pos 1/2 (A0, G)` | `-A1 Kontakte 2-pol …` |
| `-A1 Gehaeuse 2-pol A0-Leiste Pos 14/15 (G, VIN)` | `-A1 Kontakte 2-pol …` |
| `-A2 Gehaeuse oben 8-pol (E S2 S1 S0 Z GD VCC VEE)` | `-A2 Kontakte oben 8-pol …` |
| `-A2 Gehaeuse unten 8-pol Pos 4..11 (Y4 leer .. VEE)` | `-A2 Kontakte unten 8-pol …` |
| `-A3 Gehaeuse 4-pol (VIN GND SCL SDA)` | `-A3 Kontakte 4-pol …` |
| `-K1 Gehaeuse 4-pol (Vcc In1 In2 Gnd)` | `-K1 Kontakte 4-pol …` |

Gehäuse und Kontakte sind **getrennte Objekte**, damit sich die Schale
ausblenden lässt und der Blick auf die Kontakte frei wird. Die Außenmaße
stimmen mit dem Katalogmaß überein: 8-polig 20,3 mm, 3-polig 7,6 mm,
2-polig 5,1 mm, 4-polig 10,2 mm.

**Die Bündelringe** sind zehn Objekte in Dunkelgrau, die wie Kabelbinder um
die Stränge liegen — überall dort, wo ein Bündel aus mehr als einer Ader
besteht, im Abstand von mindestens 9 mm. Sie beantworten beim Ansehen genau
die Frage, die beim Bauen zählt: *welche Adern laufen hier zusammen und
wohin biegt das Bündel ab.*

| Objekt | Adern |
|---|---|
| `W1 · Buendelringe (2 Adern)` | L, N aus dem Netzkabel |
| `W4 · Buendelringe (2 Adern)` | +5 V, GND vom 5-V-Netzteil |
| `W10 · Buendelringe (2 Adern)` | SOIL-AN, +3V3 |
| `W11 · Buendelringe (5 Adern)` | die vier Mux-Steuerleitungen und GND |
| `W12 · Buendelringe (4 Adern)` | PUMP-1, PUMP-2, +3V3, GND zum Relais |
| `W13 · Buendelringe (4 Adern)` | SDA, SCL, +3V3, GND zum BME280 |
| `W7 · Buendelringe Signaladern (3 Adern)` | SOIL-1, SOIL-2, GND |
| `W7 · Buendelringe Reserve (4 Adern)` | die vier zurückgeschnittenen Adern |
| `W8 · Buendelringe Signaladern (3 Adern)` | SOIL-3, SOIL-4, GND |
| `W8 · Buendelringe Reserve (4 Adern)` | die vier zurückgeschnittenen Adern |

`W7` und `W8` haben je zwei Bündel — Signaladern und Reserve laufen getrennt
weg. Die Namen sagen jetzt welches, vorher unterschieden sie sich nur durch
die Aderzahl in der Klammer.

**Zwei Dinge musste ich dafür geradeziehen:**

Der Ring war zunächst ein **Vollkreis** um die Strangachse, mit dem Halbmesser
der halben Bündelbreite. Die Adern liegen aber als **flaches Bändchen**
nebeneinander, nicht als runder Zopf — ein Vollkreis ragte deshalb bis 3,5 mm
über das Bündel hinaus. Über der D-Leiste, wo `W13` bei z 60,1 anfliegt,
**stieß er durch den Deckel** (z 63,1 bei Deckel 61,3). Der Ring ist jetzt
**oval**: breit in der Richtung, in der die Adern nebeneinanderliegen, quer
dazu nur eine Aderdicke. Höchster Punkt im Modell jetzt **z 60,58** — 0,7 mm
unter dem Deckel.

Zweitens stand die Ringebene vorher schief zum Bündel, weil sie aus der
**örtlichen** Segmentrichtung hergeleitet wurde, die Adern aber nach der
**Gesamtrichtung** des Strangs ausgelegt werden. Der Ring bekommt die
Spreizrichtung jetzt übergeben und richtet sich danach aus.

### Stand der Prüfung

| | 09.10. | 10.10. |
|---|---|---|
| Objekte im Modell | 140 | **159** |
| Ader durchdringt ein Bauteil | 0 | **0** |
| Ader durchdringt eine Ader eines anderen Kabels | 0 | **0** |
| Ader berührt eine Ader desselben Kabels | 21 | 21, engste 0,05 mm |
| höchster Punkt | z 60,4 | **z 60,6** — Deckel 61,3 bzw. 62,0 |
| Schnittlängen im Gehäuse | 5030 mm | **5030 mm** — unverändert |

Die Ringe sind Beiwerk und aus beiden Prüfungen ausgenommen (sie liegen
absichtlich an den Adern an), die Kontaktmarker wie bisher auch. Die
Aderführung selbst hat sich nicht geändert — die Schnittlängen in Netzliste
und Werkstattzeichnung bleiben, wie sie am 09.10. gerechnet wurden.

### Nachtrag 10.10., zweitens — die beiden D-Leisten-Gehäuse sahen aus wie eines

**Befund, von Malte gemeldet und am Modell nachgemessen.** Das 8-polige
Gehäuse endet bei x −28,27, das 3-polige fing bei **exakt derselben Zahl**
an. Ein Dupont-Gehäuse im 2,54er Raster misst n × 2,54, also 20,32 bzw.
7,62 mm — zwei davon stoßen rechnerisch **nahtlos** aneinander. Im Modell
verschmolzen sie zu einem durchgehenden Körper von x −35,89 bis −7,95, und
das sind 27,94 mm = **11 × 2,54**. Es sah also genau nach dem 11-poligen
Gehäuse aus, das es nicht gibt und um dessentwillen die Aufteilung
überhaupt entstanden ist.

**Zwei Änderungen, damit die Trennung nicht nur in der Netzliste steht:**

* **0,25 mm Luft** zwischen beiden Schalen — 0,125 mm Untermaß je Ende. Das
  ist keine Zugabe zugunsten der Darstellung, sondern das reale Untermaß
  handelsüblicher Gehäuse: sie sind etwas schmaler als n × 2,54, sonst ließen
  sie sich nicht aneinanderreihen. Die **Kontakte bleiben unverändert auf der
  Pinmitte** — zurückgenommen wird nur die Schale.
* **Zweiter Grauton** für das 3-polige (`#9aa7b0` statt `#59656f`). 0,25 mm
  sind beim Hineinzoomen zu sehen, aber nicht auf den ersten Blick; die
  Farbe ist es. Der helle Ton heißt in diesem Modell durchgehend: *dieses
  Gehäuse stößt an ein anderes.*

Die Objektnamen tragen den Zusatz `— Teil 1, dunkel` bzw. `— Teil 2, hell`,
damit auch im Objektbaum des Slicers zwei Teile stehen und nicht zwei Zeilen,
die dasselbe meinen könnten.

| | vorher | jetzt |
|---|---|---|
| 8-polig, Breite | 20,32 mm | **20,07 mm**, x −28,145 … −8,075 |
| 3-polig, Breite | 7,62 mm | **7,37 mm**, x −35,765 … −28,395 |
| Spalt dazwischen | 0,00 mm | **0,25 mm** |
| Kontaktlage | auf Pinmitte | auf Pinmitte, unverändert |

Die Lücke bei Pos 12/13 (RX/TX, unbelegt) ist mit 4,8 mm ohnehin sichtbar
gewesen; die beiden 2-poligen auf der A0-Leiste stehen frei und bleiben im
dunklen Ton. Prüfung unverändert: **null Durchdringungen**, Schnittlängen
**5030 mm**.

---

### Nachtrag 10.10., drittens — die Adern am MCU und am Multiplexer waren verknickt

**Befund.** Ich habe den Biegeradius jeder Ader entlang der Kurve gemessen,
die wirklich im 3MF steht (Umkreis dreier aufeinanderfolgender Punkte).
Ergebnis vor der Korrektur: **48 von 50 Adern unter 3 mm Biegeradius, die
engsten bei 0,06 mm.** Das ist kein enger Bogen mehr, das ist eine Schlaufe.

Drei Ursachen, alle in der Kurvenmathematik, keine in der Führung:

**1. Die Interpolation war uniform parametrisiert.** Uniformes Catmull-Rom
überschwingt, sobald benachbarte Stützpunkte sehr verschieden weit
auseinanderliegen — genau der Fall am Austrittsstutzen, wo auf 3,5 mm ein
20-mm-Schritt folgt. Es legt dort Schlaufen. Die **zentripetale** Fassung
(α = 0,5) kann das nachweislich nicht: sie ist frei von Schlaufen und
Spitzen. Das allein brachte den kleinsten Radius von 0,06 auf 0,49 mm.

**2. Ecken wurden gar nicht verrundet.** Jetzt wird jede Ecke durch einen
**echten Kreisbogen** ersetzt, mit Stützpunkten alle 18°, sodass der Radius
wirklich im Modell steht. Zielradius 2,5 mm für 1,0-mm-Litze, 2 × Aderdicke
für die dickeren, bei 6 mm gedeckelt. Wo der Platz nicht reicht — am kurzen
Austrittsstutzen —, wird der Bogen enger, bleibt aber ein Bogen. Dabei wird
nie der ganze Stutzen aufgebraucht: ein gerades Stück bleibt senkrecht aus
dem Gehäuse stehen, so wie am 09.10. festgelegt.

**3. Im Bündel wurde jede Ader einzeln verrundet.** Dann bekommt die innere
Ader in der Kurve denselben Radius wie die äußere statt eines um ihren
Versatz kleineren — und alle laufen in jeder Biegung zusammen. Bei `W13`
waren das **0,17 mm Achsabstand bei 1,6 mm Soll**. Jetzt wird der
**gemeinsame Weg einmal verrundet** und die Adern legen sich parallel
darauf; im Bündel steht der Sollabstand jetzt überall.

Dazu ein Entrümpelungsschritt, der aus jedem Weg herausnimmt, was keine
Führung ist, sondern Rest älterer Fassungen: Punkte, die hinter das
Stutzenende zurückfallen (`W13` hatte am BME-Ende einen Rückläufer von
2,8 mm), und Mikrosprünge unter 1,6 mm — am Anflug auf die D-Leiste stand
eine Zickzack-Treppe von 1,3 mm Amplitude auf 2 mm Länge, Rest aus der Zeit
vor den Austrittsstutzen.

**Zwei Dinge sind mir dabei um die Ohren geflogen**, beide am ersten Lauf
sichtbar geworden und behoben: Die Rückläufer-Regel war zu scharf gefasst
und hat bei `W7`/`W8` den halben Weg gelöscht, sodass die Ader quer an der
SDS011-Dose vorbeizog (0,4 mm hinein). Und sehr spitze Winkel ließen den
Kreismittelpunkt ins Unendliche laufen; solche Stellen bleiben jetzt
unverrundet.

### Stand der Prüfung

| | 09.10. | 10.10. |
|---|---|---|
| kleinster Biegeradius im ganzen Modell | **0,06 mm** | **0,38 mm** (`W1`, 230 V) |
| kleinster Biegeradius am MCU und Multiplexer | 0,07 mm | **0,69 mm** |
| Adern unter 1,0 mm Biegeradius | 48 von 50 | **13 von 50** |
| Ader durchdringt ein Bauteil | 0 | **0** |
| Ader durchdringt eine Ader **eines anderen Kabels** | 0 | **0** |
| Ader berührt eine Ader **desselben Kabels** | 21 | 22, engste 0,10 mm |
| Schnittlängen im Gehäuse | 5030 mm | **4845 mm** |
| Objekte / Dreiecke | 159 / 114 004 | 159 / 126 300 |

**185 mm weniger Draht**, weil ein Bogen die Ecke abschneidet.

**Was nicht ganz weggeht.** Die 22 Berührungen liegen alle innerhalb eines
Kabels — Adern eines Bündels, die aneinanderliegen. Dort, wo vier Adern aus
gestapelten Kontakten am BME280 in die nebeneinanderliegende Spreizung des
Bündels übergehen (`W13` bei x −41), kreuzen sie sich einmal; das tut das
wirkliche Kabel auch. Die 13 Adern unter 1,0 mm Biegeradius sind eine
**Platzgrenze, keine Nachlässigkeit**: zwischen Gehäuseoberkante z 55,8 und
Deckel z 61,3 sind 5,5 mm, davon gehen 3,5 mm für den senkrechten Austritt
ab — mehr Radius als rund 1,5 mm passt dort nicht hinein, ohne dass die
Ader den Deckel berührt.

Die beiden engsten Stellen im ganzen Modell liegen **nicht** am MCU, sondern
bei `W1` am Wago-Einstieg (x 56, Radius 0,38 mm bei 2,1 mm Aderdicke). Das
ist der nächste Punkt, den man sich ansehen müsste.

---

### Nachtrag 10.10., viertens — kleinere Gehäuse, Klarnamen, fünf stille Durchdringungen

Drei Dinge auf einmal, auf Maltes Ansage: klare Bezeichnungen, gut steckbare
Gehäuse, alle Fehler beheben.

#### Die Gehäuse: höchstens fünf Pole

Ein achtpoliges Dupont-Gehäuse muss mit acht Kontakten gleichzeitig angesetzt
werden. Es verkantet, und beim Nachdrücken knickt der äußerste Kontakt um. Mit
vier oder fünf Polen lässt sich jedes Gehäuse mit zwei Fingern gerade aufsetzen.
Aus neun Gehäusen werden damit zwölf.

| Pole | Platine, Leiste | Positionen | Kammern |
|---|---|---|---|
| **3-polig** | NodeMCU, D-Leiste (Norden) | 1…3 | D0 D1 D2 — Kanalwahl S0 und das Paar zum Feinstaubsensor |
| **4-polig** | NodeMCU, D-Leiste (Norden) | 4…7 | D3 D4 · 3V3 a · GND a — der vollstaendige Strang zum BME280 |
| **4-polig** | NodeMCU, D-Leiste (Norden) | 8…11 | D5 D6 D7 D8 — Pumpen und Kanalwahl S1/S2 |
| **2-polig** | NodeMCU, D-Leiste (Norden) | 14/15 | GND b · 3V3 b — Versorgung Relais und Bodensensoren |
| **2-polig** | NodeMCU, A0-Leiste (Süden) | 1/2 | A0 · GND |
| **2-polig** | NodeMCU, A0-Leiste (Süden) | 14/15 | GND · VIN |
| **4-polig** | Multiplexer, obere Reihe | 1…4 | E S2 S1 S0 — Freigabe und Kanalwahl |
| **4-polig** | Multiplexer, obere Reihe | 5…8 | Z GD VCC VEE — Messausgang und Versorgung |
| **5-polig** | Multiplexer, untere Reihe | 5…9 | Y3 Y2 Y1 Y0 GND — die vier Bodensensoren und ihre Masse |
| **2-polig** | Multiplexer, untere Reihe | 10/11 | VCC leer · VEE |
| **4-polig** | Doppelrelais, Steuerleiste | 1…4 | Vcc In1 In2 Gnd |
| **4-polig** | BME280, Winkelleiste | 1…4 | VIN GND SCL SDA |

**Wo es geht, folgt die Teilung dem Strang.** Das mittlere Gehäuse der
NodeMCU-Südleiste (Pos 4…7) trägt genau den vollständigen Strang zum BME280 —
`SDA`, `SCL`, `3V3`, `GND`. Wer den Sensor tauscht, zieht ein Gehäuse. Weiter
geht die Strangtreue nicht, und das liegt nicht an der Aufteilung, sondern an
der Pinbelegung: der Strang zur Kanalwahl sitzt auf 1, 6, 7, 9 und 11, der zur
Relaissteuerung auf 8, 10, 14 und 15 — beide über die ganze Leiste verteilt,
weil `3V3` und `GND` am NodeMCU fest auf 6/7 und 14/15 liegen und I²C auf
`D3`/`D4` muss. Auf 6, 7 und 15 stecken ohnehin zwei Stränge im selben
Crimpkontakt; die trennt kein Gehäuse.

Die naheliegende Alternative 10 + 5 wäre schlechter: sie überbaut `RX`/`TX`
(Pos 12/13) — die einzigen freien Pins, die zum seriellen Flashen bleiben — und
ein 10-poliges Gehäuse ist 25,4 mm breit, also 5 mm mehr Sperrzone für die
Adern, die darüber hinwegmüssen.

#### Fünf Durchdringungen, die keine Prüfung gesehen hat

Beim Durchrechnen der Aufteilung ist eine Lücke in meiner eigenen Prüfung
aufgefallen: sie nimmt eine Ader von **allen** Körpern des Betriebsmittels aus,
an dem sie endet. Am NodeMCU mit fünf Gehäusen heißt das, eine Ader der
A0-Leiste darf ungeprüft durch die Gehäuse der D-Leiste laufen. Gegen das
wirkliche Schalenmaterial geprüft — die Schale besteht aus einzelnen Boxen, das
lässt sich exakt rechnen — standen fünf echte Durchdringungen im Modell:

| Ader | lief durch |
|---|---|
| Analogader, `GND` und `SOIL-AN` | Gehäuse der D-Leiste |
| Kanalwahl, `MUX-S1` | Gehäuse der D-Leiste |
| 12-V-Einspeisung, `+12V` | Steckergehäuse der Relais-Steuerleiste |
| Ventilkabel, Rückleiter `-12V` | Steckergehäuse der Relais-Steuerleiste |

Alle behoben: die beiden Stränge queren die Südleiste jetzt **über** der
Gehäuseoberkante (55,8 statt darunter), die beiden Starkstromadern laufen
südlich am Relais-Gehäuse vorbei. Die Prüfung läuft ab sofort bei jedem Lauf
zusätzlich gegen jedes Gehäuse einzeln.

Dazu kam eine Kreuzung, die durch das Höherlegen erst entstand: die Kanalwahl
und der Strang zum BME280 lagen über der Leiste 0,53 mm auseinander statt
1,00 mm. Über dem Gehäuse sind bis zum Deckel 5,5 mm — Platz für zwei Lagen.
`MUX-S1` und `MUX-S2` treten deshalb mit verkürztem Stutzen (1,6 statt 3,5 mm)
aus und laufen auf 57,4 unter dem Strang zum BME280 (59,4) hindurch; `MUX-S0`
geht nördlich an dessen Abstieg vorbei. Abstand jetzt 1,40 mm.

#### Klarnamen

In den Übersichten, in der Netzliste und **im 3D-Modell** steht jetzt der
Klarname: „Strang C — I²C zum BME280 · I2C-SDA (gelb)" statt „W13 · I2C-SDA".
Das Kurzzeichen bleibt der Aufdruck auf dem Kabel und steht in der Übersicht in
einer eigenen Spalte. Die Prüfskripte erkennen die Zuordnung über eine Tabelle
statt über das Namenspräfix.

### Stand der Prüfung

| | 09.10. | 10.10., elfte Fassung |
|---|---|---|
| Gehäuse | 9, größtes 8-polig (20,3 mm) | **12, größtes 5-polig (12,5 mm)** |
| Ader durchdringt ein Bauteil | 0 | **0** |
| Ader durchdringt ein Steckergehäuse | 5, ungeprüft | **0**, jetzt geprüft |
| Ader durchdringt eine Ader eines anderen Kabels | 0 | **0** |
| kleinster Biegeradius am MCU und Multiplexer | 0,07 mm | 0,69 mm |
| Schnittlängen im Gehäuse | 5030 mm | **4855 mm** |

---

### Nachtrag 10.10., fünftens — Aderfarben am BME280 und am Relais

Von Malte festgelegt, Modell und Dokumente sind nachgezogen.

| Strang C — I²C zum BME280 | vorher | jetzt |
|---|---|---|
| `+3V3` | orange | **rot** |
| `GND` | schwarz | **braun** |
| `I2C-SCL` | grün | **gelb** |
| `I2C-SDA` | gelb | **orange** |

| Strang B — Relaissteuerung | vorher | jetzt |
|---|---|---|
| `+3V3` (`Vcc`) | orange | **weiß** |
| `PUMP-1` (`In1`) | grau | grau |
| `PUMP-2` (`In2`) | weiß | **lila (violett)** |
| `GND` (`Gnd`) | schwarz | **blau** |

**Das bricht die Hausregel, und das ist eine Fehlerquelle beim Bauen.** Bisher
galt im ganzen Satz: rot = 5 V, orange = 3,3 V, schwarz = GND. Jetzt bedeutet

* **rot** an der A0-Leiste 5 V, am BME280 aber 3,3 V;
* **orange** am Multiplexer 3,3 V, am BME280 aber das Datensignal `SDA`;
* **GND** ist dreimal verschieden gefärbt: schwarz an Multiplexer und
  Feinstaubsensor, braun am BME280, blau am Relais.

Dazu kommt, dass **braun** im Satz ohnehin schon doppelt belegt ist: 230-V-`L`
an `-X1` und 3,3 V an `-X7`. Beim Bauen also nach der Kabelkarte gehen, nicht
nach der Farbe — die Zeichnung `T100-Kabelsatz.html` zeigt für jede Ader Farbe,
Signal und beide Pole zusammen.

**Zwei Doppelkontakte führen jetzt zwei verschiedene Farben:**

| Kontakt | führt |
|---|---|
| D-Leiste Pos 6 (`3V3 a`) | Kanalwahl `+3V3` orange **+** BME280 `+3V3` rot |
| D-Leiste Pos 7 (`GND a`) | Kanalwahl `GND` schwarz **+** BME280 `GND` braun |
| D-Leiste Pos 15 (`3V3 b`) | Relais `+3V3` weiß **+** Sensorversorgung `+3V3` orange |

Das ist elektrisch derselbe Punkt — zwei Adern in einem Crimpkontakt —, sieht
beim Bauen aber nach einem Fehler aus. Es ist keiner.

**Die Farbregel-Prüfung** in `netz.py` nimmt die beiden Stränge jetzt aus, so
wie sie die Mantelkabel schon immer ausgenommen hat: dort gibt das Kabel die
Farbe vor, hier das Bauteil. Neu dazugekommen ist eine Prüfung, die
**Modellfarbe gegen Netzlistenfarbe** hält — die beiden standen bisher an zwei
Stellen und hätten auseinanderlaufen können, ohne dass es auffällt.

---

### Nachtrag 10.10., sechstens — Leitungscodes am Feinstaubsensor

Von Malte festgelegt. Die vier Adern des SDS011-Kabels bekommen zusätzlich zur
Farbe eine Markierung:

| SDS011-Pin | Ader | Farbe | Muster | im Klartext |
|---|---|---|---|---|
| `5 V` | `+5V` | rot | `- --- - ---` | kurz, lang, kurz, lang |
| `GND` | `GND` | schwarz | `+ + +` | drei Kreuze |
| `RXD` | `PM-TX` | braun | `. . . .` | vier Punkte, **eng** |
| `TXD` | `PM-RX` | gelb | `.   .   .   .` | vier Punkte, **weit** |

**`RXD` hängt an `PM-TX`, nicht an `PM-RX`** — seriell wird gekreuzt: was der
NodeMCU sendet, empfängt der Sensor. Das ist die Stelle, an der man sich beim
Markieren vergreift.

**Die beiden Punktmuster unterscheiden sich nur im Abstand.** Deshalb steht in
Netzliste und Zeichnung neben dem Muster immer der Klartext — ein Muster, das
beim Drucken oder Kopieren seine Leerzeichen verliert, wäre sonst mehrdeutig.

#### Erledigt: die Zählrichtung am Stecker

**Die Zählung ist am Sensor abgelesen** — an der Buchse des SDS011 selbst, nicht
aus einem Datenblatt übernommen. Dort ist `TXD` die 1 und `RXD` die 2. Die
Netzliste führt die Buchse `-A4` seit dem 10.10. in dieser Richtung:

| Pin hier | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| | `TXD` | `RXD` | `GND` | PM10 | `5 V` | PM2.5 | n.c. |
| Datenblatt-Pin | 7 | 6 | 5 | 4 | 3 | 2 | 1 |

Das übliche Datenblatt zählt von der anderen Seite (1 n.c., 2 PM2.5, 3 5 V,
4 PM10, 5 GND, 6 RXD, 7 TXD). **Umrechnung: Datenblatt = 8 − Nummer hier.**
Die Belegung ist in beiden Lesarten dieselbe, nur die Nummern laufen
andersherum — es ändert sich nichts an der Verdrahtung, nur die Zahlen in den
Listen stimmen jetzt mit dem überein, was am Bauteil steht.

Damit sind auch die unbelegten Pins umnummeriert: früher 1, 2 und 4, jetzt
**4, 6 und 7** — die beiden PWM-Ausgänge und `n.c.`

Das ist nach dem NodeMCU-Leistentausch vom 09.10. das zweite Mal, dass eine
Annahme aus der Literatur gegen das abgelesene Bauteil verloren hat. Die Regel
dahinter steht jetzt fest: **was am Bauteil abgelesen ist, gewinnt.**

---

### Nachtrag 10.10., siebtens — die vier SDS011-Adern sind alle weiß

Von Malte am Kabel abgelesen. Das Originalkabel des Feinstaubsensors hat
**vier weiße Adern**; was sie unterscheidet, ist allein die **blaue
Markierung**. Die bisher eingetragenen Farben gelb, braun, schwarz und rot
waren eine Annahme und sind damit hinfällig.

| SDS011-Pin | Ader | Farbe | Markierung blau | im Klartext |
|---|---|---|---|---|
| `5 V` | `+5V` | weiß | `- --- - ---` | kurz, lang, kurz, lang |
| `GND` | `GND` | weiß | `+ + +` | drei Kreuze |
| `RXD` | `PM-TX` | weiß | `. . . .` | vier Punkte, **eng** |
| `TXD` | `PM-RX` | weiß | `.   .   .   .` | vier Punkte, **weit** |

**Im 3D-Modell steht die Markierung jetzt wirklich drin** — als eigenes Objekt
je Ader, blaue Ringe im Muster des Codes, aufgetragen an **beiden Enden**,
damit sich die Ader an jeder Seite zuordnen lässt. Wo die Ader dafür zu kurz
ist, sitzt eine Marke mittig; das betrifft `+5V` mit 64 mm, denn das längste
Muster braucht allein 24 mm.

| Ader | Länge | Muster | Marken |
|---|---|---|---|
| `PM-TX` | 101 mm | 13,6 mm | zwei |
| `PM-RX` | 94 mm | 23,2 mm | zwei |
| `GND` | 68 mm | 14,4 mm | zwei |
| `+5V` | 64 mm | 23,8 mm | **eine, mittig** |

**Damit ist die Farbregel für dieses Kabel endgültig außer Kraft** — sie war
es für den Strang zum BME280 und die Relaissteuerung schon seit heute früh.
Was bleibt: rot = 5 V, orange = 3,3 V, schwarz = GND gilt noch für die
5-V-Einspeisung, die Analogader und die Kanalwahl. Überall sonst gibt das
Kabel oder das Bauteil die Farbe vor, und beim Feinstaubsensor gibt sie gar
nichts vor.

Die Prüfung nimmt die Markierungsringe wie die Bündelringe aus — sie liegen
absichtlich auf der Ader.

---

### Nachtrag 11.10., erstens — der Mini-Wago zieht in die 230-V-Kammer, **über** die beiden 230-V-Wagos

Von Malte entschieden: `-X7`, die dreipolige Mini-Wago-Klemme 221-2413 für
die 3,3 V der Bodensensoren, stand bisher **westlich auf der Etagenplatte**
und saß dort den Schraubklemmen des Doppelrelais im Weg — zwischen Wagokante
x −50,4 und Klemmenmund x −43,9 lagen nur 6,5 mm, und dort müssen
Aderendhülsen und Adern hin.

Der erste Versuch, sie **östlich neben Wago N** in die Kammer zu stellen, war
falsch, und Malte hat es gesehen: **die Innenkontur der Kammer springt bei
x 45,8 auf y 22 zurück.** Was dort bei y 24…40,6 stand, lag im Wandbereich.
Platz ist in der Kammer nur noch **über den beiden 230-V-Wagos**.

| | alt (Etage) | neu (Kammer) |
|---|---|---|
| Lage x | −63,4 … −50,4 | **18,0 … 31,0** (über der Fuge zwischen `-X1` und `-X2`) |
| Lage y | −30,0 … −13,4 | **19,6 … 36,2** |
| Unterkante z | 32,5 | **43,5** |
| Oberkante Körper | 40,7 | 51,7 |
| Oberkante Hebel | 43,3 | **54,3** |
| Klemmenmund | y −30,0, nach −y | **y 19,6, nach −y, auf z 47,6** |
| Teilung der Pole | 4,33 mm | 4,33 mm (x 20,17 / 24,50 / 28,83) |

**Die Höhe ist von Malte am 11.10. bestätigt — kein neuer Druck nötig.**

* Nach oben bleiben **0,2 mm** bis zum Kammerdeckel (z 54,5), gerechnet mit
  8,2 mm Körper plus 2,6 mm Hebel der 221-2413. Passt.
* Nach unten bleiben **0,25 mm** bis zu den geschlossenen Hebeln der
  230-V-Wagos (z 43,25). Der Mini-Wago liegt also **auf den Hebeln auf**,
  nicht auf den Gehäusen. Eine gedruckte Brücke dafür ist **nicht
  vorgesehen** — er wird gesetzt, nicht befestigt. Der Einbausatz bleibt
  unverändert; die Änderung vom 11.10. betrifft nur die Verdrahtung.
* **Reihenfolge beim Bau:** erst die sechs 230-V-Adern in `-X1` und `-X2`
  klemmen, dann `-X7` auflegen. Mit `-X7` an Ort und Stelle sind die Hebel
  von `-X1` Pol 3 und `-X2` Pol 1 nicht mehr erreichbar.

**Drei Adern müssen seither einen neuen Weg nehmen** — die beiden
Versorgungsadern der LAN-Kabel und die Stichleitung vom NodeMCU. Alle drei
gehen nach **Osten**, durch den **oberen Giebelschlitz der Trennwand**
(x 2…4, y 8…24, z 32,5…46,5):

| Ader | von | nach | Länge |
|---|---|---|---|
| LAN 1. OG · `+3V3` braun | Mantelende LAN-Kabel | `-X7` Pol 1 (x 20,17) | 114 mm |
| LAN 2. OG · `+3V3` braun | Mantelende LAN-Kabel | `-X7` Pol 2 (x 24,50) | 113 mm |
| Stichleitung `+3V3` orange | Südleiste Pos 15 | `-X7` Pol 3 (x 28,83) | 109 mm |

Westlich der Trennwand laufen alle drei **nördlich am NodeMCU vorbei**: die
Platine endet bei y 33, das Multiplexer-Gehäuse beginnt bei y 38,4 — dazwischen
bleibt ein Korridor von gut fünf Millimetern, und unter der Platine (Unterkante
z 37,0) ist bei z 34,5 noch Luft. Quer über die Platine ging es nicht: dort
steht das ESP-12-Modul (z 34,0…37,0).

In der Kammer steigen die drei bei **x 6,6…7,4** senkrecht hoch — westlich
davon ist die Kammer bis zum Deckel frei, östlich endet die 230-V-Ader `L`
an `-X1` Pol 1 (x 8,62). Oben laufen sie auf z 47,6 / 48,8 / 50,0 nach Osten,
über alles hinweg, und sinken erst am eigenen Pol auf z 47,6 ab.

### Nachtrag 11.10., zweitens — der Spalt in der Kammer wird gestapelt

Zwischen dem **12-V-Netzteil** (es endet bei y 15,4) und den **Wago-Klemmen**
(sie beginnen bei y 19,2) bleibt ein Spalt von **3,8 mm**. Nebeneinander
passen die Adern dort nicht — die beiden 230-V-Adern allein wären mit 2,6 mm
Durchmesser und Zwischenraum schon 4,2 mm breit. Sie laufen deshalb
**übereinander**, jede auf ihrer eigenen Höhe:

| Höhe z | Ader | Ø | Weg |
|---|---|---|---|
| 34,0 | Zuleitung 230 V · `N` | 2,6 | von Osten bis `-X2` Pol 1 |
| 37,0 | Zuleitung 230 V · `L` | 2,6 | von Osten bis `-X1` Pol 1 |
| 39,6 | Primärleitung `N` an `-T1` | 2,1 | von `-X2` Pol 2 nach Westen |
| 41,8 | Primärleitung `L` an `-T2` | 2,1 | von `-X1` Pol 3 nach Westen |
| 44,0 | Primärleitung `N` an `-T2` | 2,1 | von `-X2` Pol 3 nach Westen |
| 47,6 / 48,8 / 50,0 | die drei 3,3-V-Adern | 1,0 | von Westen zum Mini-Wago |

Die vierte Primärleitung (`L` an `-T1`) steigt direkt an ihrem Wago-Pol
(x 14,8) hoch und braucht keine eigene Spur. Jede Ader sinkt **erst kurz vor
ihrer Klemme** auf deren Höhe ab.

**Drei Befunde aus dem Modell, die den Weg bestimmt haben:**

Erstens, die **90-Grad-Wende** der 230-V-Adern aus der Nord-Süd-Führung in
den Spalt braucht bei 2,6 mm Aderdurchmesser rund **5 mm Biegeradius**. Gibt
man sie als einfachen Knickpunkt an, legt die Glättung den Bogen quer durch
die **Nordostecke des 12-V-Netzteils**. Der Viertelkreis steht jetzt
ausgeschrieben im Modell, östlich von x 56 — neben dem Netzteil, nicht in ihm.

Zweitens, die beiden LAN-Versorgungsadern liefen auf der Schräge zum Schlitz
**ineinander**: ihr seitlicher Versatz lag fast parallel zum Weg, sodass von
2,6 mm Abstand nur 0,22 mm senkrecht übrig blieben. Sie laufen jetzt den
ganzen Weg **übereinander** (1,2 mm Höhenversatz) statt nebeneinander.

Drittens, im Steigrohr brauchen die drei 3,3-V-Adern **eigene Spuren**: bei
gleichem y lagen sie exakt aufeinander. Sie steigen jetzt auf y 14,4 / 16,4 /
18,4 hoch und fächern oben auf y 16,2 / 17,35 / 18,5 auf.

### Nachtrag 11.10., drittens — die Belegung am Doppelrelais

Von Malte am Teil abgelesen. Die Schraubklemmen stehen in der Reihenfolge
**oben NO, Mitte COM, unten NC**, und die Adern haben die Farben, die am
Relais schon liegen:

| Klemme | Lage | Ader | Farbe neu | Farbe alt |
|---|---|---|---|---|
| `COM1` | Mitte, Block 1 | 12 V vom Trafo | **gelb** | rot |
| `COM1` → `COM2` | Brücke | 12 V | **gelb** | rot |
| `NO1` | oben, Block 1 | `VALVE-1` | **rot** | braun |
| `NO2` | oben, Block 2 | `VALVE-2` | schwarz | schwarz |

Damit schaltet jedes Relais über **NO** — im Ruhezustand ist das Ventil
stromlos zu. Die Farbregel (rot = 5 V, orange = 3,3 V, schwarz = GND) ist für
die Relaisklemmen außer Kraft gesetzt; die Prüfung trägt `W2`, `W3` und `W6`
jetzt in ihrer Ausnahmeliste.

### Nachtrag 11.10., viertens — Prüfstand nach dem Umbau

| Prüfung | Ergebnis |
|---|---|
| Objekte im 3MF | 168 |
| Paket, XML, Meshes | ohne Befund |
| Adern durch Bauteilkörper | **keine** |
| Adern durch Steckergehäuse-Material | **keine** |
| Aderkreuzungen zwischen verschiedenen Kabeln | **keine** |
| Berührungen innerhalb je eines Kabels | 23 |
| Aderfarben Modell gegen Netzliste | keine Abweichung |
| Höchster Punkt im Gehäuse | z 60,8 (Deckel 61,3) |
| Höchster Punkt in der Kammer | z 54,3 (Kammerdeckel 54,5) |
| Summe der verlegten Adern | 3333 mm |

Die Zahl der Objekte ist von 169 auf 168 gefallen: die beiden 230-V-Adern
sind kein Bündel mehr, also entfällt ihr Bündelring.

**Der Einbausatz bleibt unverändert.** Die Änderung vom 11.10. betrifft nur
die Verdrahtung — es ist kein Druckteil neu zu machen, auch keine Brücke
unter dem Mini-Wago. Stand der Druckteile weiterhin v13.7i, siehe
`claude/T100-v13-Stand-Druckteile.md` und `claude/T100-offene-Punkte.md`.

---

### Nachtrag 11.10., fünftens — der BME-Strang geht über die +y-Kante

Von Malte entschieden: der Strang zum BME280 nimmt nicht mehr den langen Weg
über Süden und die Westkante, sondern geht **direkt vom Sensor** — der im
Quadranten +x/+y sitzt — an der **+y-Kante** entlang und steigt **neben dem
Multiplexer** durch die Etage auf.

| Ader | Länge alt | Länge neu |
|---|---|---|
| `I2C-SDA` orange | 293 mm | **221 mm** |
| `I2C-SCL` gelb | 290 mm | **218 mm** |
| `+3V3` rot | 291 mm | **219 mm** |
| `GND` braun | 283 mm | **211 mm** |

**Drei Zwangspunkte haben den Weg bestimmt:**

Erstens, der Stecker des BME zeigt nach **−y** (Klemmenmund y −11,7). Der
Strang tritt also bei y −15,7 aus und dreht erst dahinter nach Norden.

Zweitens, das **Zuluftteil** (x 36,4…64,3 / y 7…27) versperrt den direkten
Weg nach +y. Der Strang läuft westlich daran vorbei, im Korridor
**x 31…36,4** zwischen Blechdose (bis x 31) und Zuluftteil, und dort auf
**z 27** — über dem SDS011-Stutzen (bis z 23,5) und unter der Etage
(ab z 29,5). Der Korridor ist nur 5,4 mm breit; das Bändchen aus vier Adern
misst bei 1,3 mm Teilung schon 4,9 mm, mehr Teilung geht dort nicht.

Drittens, durch die Etage geht es im Durchbruch **MCU_FREI** (x −58…−8,5 /
y 34…46,7), und zwar an dessen **Westende** bei x −52,5 / y 39,5 — also neben
dem Multiplexer, dessen Platine erst bei x −39,5 beginnt.

**Am Ostende (x −11) ist kein Platz.** Dort liegen schon die beiden
SDS011-Adern `PM-TX` (y 41,2 / z 60,1) und `PM-RX` (y 38,4 / z 58,7) sowie die
Analogader. Zwischen ihnen und dem Deckel (z 61,3) bleibt für ein viertes
Bändchen von 4,9 mm Breite nichts übrig — drei Versuche dort haben jedes Mal
0,1…0,6 mm Durchdringung gegen `PM-TX` ergeben. Oberhalb der Etage läuft der
Strang deshalb auf **z 59,2** nach Osten, südlich an `PM-TX` vorbei, und fächert
westlich der Pins auf die alte Anflughöhe 59,4 auf.

> **Merkposten für den Bau:** die Bündelringe stehen bis 2,3 mm über der
> Achse, weil das Bändchen auf diesem Weg schräg steht (der Strang steigt von
> z 26,5 auf 59,4). Deshalb liegt die obere Spur bei 59,2 und nicht höher.

### Nachtrag 11.10., sechstens — die 5-V-Versorgung durch den unteren Durchbruch

Von Malte entschieden: der 5-V-Strang geht durch den **unteren** Giebelschlitz
der Trennwand (y −38…−22, z 32,5…46,5), nicht mehr durch den oberen bei
y 8…24. Der Schlitz liegt direkt neben der Sekundärklemme des 5-V-Netzteils
(Klemmenmund x 9,5 / y −34 und −32).

| Ader | Länge alt | Länge neu |
|---|---|---|
| `+5V` rot | 129 mm | **76 mm** |
| `GND` schwarz | 127 mm | **74 mm** |

Im Schlitz liegt der Strang auf **z 45,3** — vier Millimeter über dem
12-V-Strang `W2`, der denselben Durchbruch bei z 41 benutzt. Westlich der
Trennwand steigt er **östlich des Relais-Steckergehäuses** hoch (es steht bei
x −5,4…−0,2 / y −37,4…−27,2 und reicht bis z 53,3; die Relaisblöcke daneben
bis z 51,1) und läuft dann auf z 52,4…56,4 diagonal über die Blöcke hinweg,
unter `W12`, das dort auf z 54…56,9 liegt.

**Nebeneffekt:** der obere Giebelschlitz gehört jetzt allein den drei
3,3-V-Adern zum Mini-Wago.

### Prüfstand nach den beiden Umlegungen

| Prüfung | Ergebnis |
|---|---|
| Objekte im 3MF | 168 |
| Paket, XML, Meshes | ohne Befund |
| Adern durch Bauteilkörper | **keine** |
| Adern durch Steckergehäuse-Material | **keine** |
| Aderkreuzungen zwischen verschiedenen Kabeln | **keine** |
| Berührungen innerhalb je eines Kabels | 20 |
| Aderfarben Modell gegen Netzliste | keine Abweichung |
| Höchster Punkt | z 60,8 (Deckel 61,3) |
| Summe der verlegten Adern | **3168 mm** (vorher 3333) |

---

### Nachtrag 13.10., erstens — die 3,3-V-Adern gehen über die Platine

Von Malte: am **USB-Anschluss** ist kein Platz. ~~Die Buchse sitzt am Ostende der
gewendeten Platine unten~~ — **falsch, siehe Nachtrag 13.10., fünftens:** die
Buchse sitzt am **West**ende, unter der Platine. Neuer Weg für alle drei:

| Ader | Weg | Länge |
|---|---|---|
| LAN 1. OG · `+3V3` braun | Nordkorridor (z 33,2) → Steigrohr bei x −10,6 neben dem Multiplexer → **oben auf z 57,0** nach Osten → über dem Ostende der Platine hinunter → Schlitz auf z 40,0 | 132 mm |
| LAN 2. OG · `+3V3` braun | Nordkorridor (z 34,4) → Steigrohr bei x −12,2 → **oben auf z 58,6** → hinunter → Schlitz auf z 42,2 | 129 mm |
| Stichleitung `+3V3` orange | vom Pin nordwestlich um das 2-pol-Gehäuse → **Korridor y 36,4 / z 50** zwischen den Steckergehäusen von MCU und Multiplexer → hinunter → Schlitz auf z 44,4 | 97 mm |

Über dem Ostende der Platine bleiben alle drei auf **z ≥ 40**.

Die Stichleitung läuft **nicht** oben mit den beiden LAN-Adern. Oberhalb der
Steckergehäuse liegt dort der Kanalwahl-Strang zum Multiplexer (z 55,4…59,3)
— eine Spur auf z 57,9 hätte ihn an sieben Stellen gestreift. Im Korridor
darunter, wo sie schon vor dem 11.10. lag, ist sie frei.

### Nachtrag 13.10., zweitens — der Mini-Wago ist um 90° gedreht

Von Malte: **90° nach rechts**, die Anschlüsse zeigen jetzt nach **links (−x)**.

| | bis 11.10. | ab 13.10. |
|---|---|---|
| Lage x | 18,0 … 31,0 | **18,0 … 34,6** |
| Lage y | 19,6 … 36,2 | **22,0 … 35,0** |
| Höhe | z 43,5 … 54,3 | unverändert |
| Klemmenmund | y 19,6, nach −y | **x 18,0, nach −x** |
| Pole | x 20,17 / 24,50 / 28,83 | **y 24,17 / 28,50 / 32,83** |

Er liegt weiter über der Fuge zwischen Wago L und Wago N, jetzt **ganz** auf
deren Grundfläche (y 19,2…37,3). Die drei Adern kommen aus dem Schlitz,
steigen westlich von Wago L auf z 47,6 und fächern im Flug über den
230-V-Wagos auf ihre drei Pole auf — jede auf der Höhe ihres Pols, ohne sich
zu kreuzen.

**Nebeneffekt:** der Spalt zwischen 12-V-Netzteil und Wagos ist die drei
3,3-V-Adern los. Dort liegen jetzt nur noch die Netzadern und die
Primärleitungen.

### Nachtrag 13.10., drittens — Korrektur: 230 V `L` lag in den Klemmenstutzen

**Fehler aus dem Umbau vom 11.10.** Die Netzader `L` lag im Spalt auf z 37,0 —
genau in der Ebene der Klemmenmünder (z 36,5) — und lief damit durch die
Austrittsstutzen aller vier Primärleitungen an `-X1` Pol 2/3 und `-X2` Pol 2/3.
Die Standardprüfung hat das nicht gemeldet, weil sie 7,5 mm um **jeden**
Aderendpunkt ausspart.

Neue Stapelung im Spalt:

| Höhe z | Ader |
|---|---|
| 33,8 | 230 V `N` — unter den Klemmenmündern |
| 36,5 | *Klemmenmünder und Austrittsstutzen* |
| 39,6 / 41,8 / 44,0 | Primärleitungen, steigen am eigenen Pol auf |
| **46,5…47,6** | 230 V `L` — **über** allen Primärleitungen, sinkt erst westlich von x 12 auf die Klemme |

`L` wird dadurch 96 statt 84 mm lang.

Derselbe Prüfmangel hat einen zweiten Fehler vom 11.10. versteckt: der
BME-Strang lief oben bei x −46…−41 **über** die Pins 14/15 der Südleiste, aus
denen die Relaissteuerung und die Stichleitung senkrecht bis z 59,3 aufsteigen.
Er geht jetzt nach dem Aufstieg zuerst am Westrand nach Süden bis y 27 und
nimmt dann den alten Anflug.

### Nachtrag 13.10., viertens — strenge Kreuzungsprüfung, Befund

Neu ist `kreuz2.py`: es spart nur noch den Umkreis von Kontakten aus, an denen
**beide** Adern enden (Doppelkrimpung, gemeinsame Klemme). Ergebnis:

| Prüfung | Kreuzungen zwischen verschiedenen Kabeln |
|---|---|
| Standard (7,5 mm um jeden Endpunkt frei) | **0** |
| streng (nur gemeinsame Kontakte frei) | **37** |

Alle 37 liegen in den Anschlussfächern, und **keine betrifft die heute
verlegten Wege**:

| Bereich | Anzahl |
|---|---|
| Steckerfeld Südleiste / Multiplexer oben (z ≥ 54) | 22 |
| LAN-Signaladern am Multiplexer, unter der Etage | 11 |
| Schraubklemmen am Relais (12 V, Ventiladern, Brücke) | 2 |
| Steckerfeld Nordleiste | 2 |

Dort laufen Adern von 1,0 mm aus Pins mit 2,54 mm Teilung auseinander; im
echten Aufbau liegen sie aneinander. **Offen:** ob diese Fächer im Modell
entzerrt werden sollen.

### Prüfstand 13.10.

| Prüfung | Ergebnis |
|---|---|
| Objekte im 3MF | 168 |
| Paket, XML, Meshes | ohne Befund |
| Adern durch Bauteilkörper | **keine** |
| Adern durch Steckergehäuse-Material | **keine** |
| Kreuzungen zwischen Kabeln, Standard | **keine** |
| Kreuzungen zwischen Kabeln, streng | 37, alle in Anschlussfächern |
| Aderfarben Modell gegen Netzliste | keine Abweichung |
| Höchster Punkt | z 60,8 (Deckel 61,3) |
| Summe der verlegten Adern | **3228 mm** (vorher 3168) |

---

### Nachtrag 13.10., fünftens — keine Ader mehr durch die MCU-Platine

Von Malte: **3,3-V-Leitungen und Feinstaubleitungen durchdringen die
MCU-Platine.** Führung wie bei den anderen Leitungen neben MCU und
Multiplexer.

**Warum die Prüfung das nicht gemeldet hat.** Sie nahm eine Ader von *allen*
Körpern des Bauteils aus, an dem sie endet. Die vier SDS011-Adern enden am
NodeMCU — also war für sie die ganze NodeMCU-Platine ungeprüft. Die
Etagenplatte und ihre Halter hat sie überhaupt nicht geprüft. Gemessen ohne
diese Ausnahmen:

| Ader | lief durch | Stelle |
|---|---|---|
| SDS011 `PM-RX`, `PM-TX`, `GND` | **MCU-Platine**, Westkante | x −56…−51, y 12…22 |
| SDS011 `GND`, `+5V` | Rand der **USB-Buchse** | x −58,5…−54, y 12…22 |
| LAN 1. OG / 2. OG `+3V3` | **Etagenplatte** (dort ist kein Durchbruch) | x −46…−41, y 16…25 |

**Die USB-Buchse sitzt am Westende**, unter der Platine (x −58,5…−54 /
y 12…22 / z 34,0…37,3) — genau in der Lücke zwischen den beiden Blöcken der
MCU-Nut. Meine Angabe im ersten Nachtrag von heute war falsch.

**Neue Führung — alle Aufstiege im Durchbruch MCU_FREI** (x −58…−8,5 /
y 34…46,7), also zwischen MCU-Platine (Nordkante y 33) und Multiplexer, wie
der BME-Strang:

| Ader | Aufstieg | Weg unter der Etage | oben | Länge |
|---|---|---|---|---|
| SDS011 `PM-RX` | x −50,0 / y 43,6, westlich der Multiplexer-Platine | vom Stecker sofort auf z 15…18, über GND/+5V hinweg, unter dem BME-Strang (z 26,5) hindurch | alte Spur y 38,4 | 99 mm |
| SDS011 `PM-TX` | x −48,2 / y 44,0 | wie PM-RX | alte Spur y 41,2 | 99 mm |
| SDS011 `GND` | x −55,6 / y 37,0, ganz im Westen | tief, z 12,5…14,5 | am Westrand nach Süden, auf z 44…47 **über** Nut-Blöcke (bis 41,7) und USB-Buchse hinweg, von oben auf die Nordleiste | 92 mm |
| SDS011 `+5V` | x −57,0 / y 35,8 | wie GND | wie GND, außen daneben | 94 mm |
| LAN 1. OG `+3V3` | x −10,2 / y 42,2, Ostende des Multiplexers | z 18…20: über dem SDS011-Stecker, unter der unteren Multiplexer-Reihe (ab 19,9) und dem BME-Strang | schräg über das Ostende der Platine zum Giebelschlitz | 127 mm |
| LAN 2. OG `+3V3` | x −11,6 / y 42,1 | z 28,4: über unterer Multiplexer-Reihe und BME-Strang | wie LAN 1. OG | 119 mm |

Die Stichleitung (Südleiste → Mini-Wago) lief schon oberhalb und bleibt.

**Die Prüfung ist erweitert** (`pruef.streng()`): Ausnahmen gelten nur noch
für die Steckteile, in denen eine Ader wirklich steckt (Gehäuse, Kontakte,
Stifte, Klemmen, Stecker); die Etagenplatte wird mit ihren Durchbrüchen
geprüft, die Halter aus ihrer Definition. Ergebnis im Bereich MCU,
Multiplexer, USB-Buchse, Etagenplatte und MCU-Nut: **0 Befunde.**

### Nachtrag 13.10., sechstens — was die erweiterte Prüfung sonst findet

Außerhalb des MCU-Bereichs meldet die erweiterte Prüfung Befunde, die **älter
als heute** sind und von der alten Prüfung verdeckt waren. **Noch nicht
behoben** — erst Rückfrage:

| Befund | Ort | Ursache |
|---|---|---|
| **Netzteil-Steg** gegen beide 230-V-Adern und alle vier Primärleitungen | Steg y 16,8…18,8, z bis 37,5 bzw. 38,5 — genau im „Spalt" zwischen 12-V-Netzteil und Wagos | Der Halte­steg des 12-V-Netzteils steht vor den Klemmenmündern von Wago L und Wago N (y 19,2, z 36,5). Der Spalt ist unten **kein** freier Spalt. |
| Primärleitungen `N` an −T1 und −T2 | Westseite des 12-V-Netzteils, x 16…19 | streifen das Netzteil; die Klemme −T2 Pol 2 (x 18) liegt im 3,5-mm-Spalt zwischen 12-V- und 5-V-Netzteil |
| 12-V-Leiter `+12V` und `−12V` | Eckhalter des Relais | laufen auf z 39…42 über die Eckhalter (bis z 40,5) |

### Prüfstand 13.10., abends

| Prüfung | Ergebnis |
|---|---|
| Objekte im 3MF | 168 |
| Adern durch MCU-Platine, USB, ESP, Etagenplatte, MCU-Nut, Multiplexer | **keine** |
| Adern durch Bauteilkörper (Standard) | keine |
| Kreuzungen zwischen Kabeln, Standard | **keine** |
| Kreuzungen zwischen Kabeln, streng | 31 (vorher 37), alle in Anschlussfächern |
| erweiterte Körperprüfung, außerhalb MCU | 12 Befunde, siehe sechstens |
| Höchster Punkt | z 60,8 (Deckel 61,3) |
| Summe der verlegten Adern | 3272 mm |

---

### Nachtrag 24.10. — Eingangsfilter und Pull-down an `D8` entfallen

Für die sieben Bauteile ist im T100 kein Platz (Befund am Gehäuse, 24.10.);
an der unteren Mux-Reihe bleiben 1…2 mm bis zur Blechdose des SDS011
(Nachtrag 09.10., achte Fassung). In die Verteilerdosen auf den
Balkonen zu gehen, nützt nichts — ein Filter wirkt nur am Ende der Leitung, und
die Einstreuung sammeln die rund 20 m LAN-Kabel **nach** der Verteilerdose ein,
vor allem auf den 1,5 m im Schutzschlauch neben den Ventilleitungen `W6`.

**Gestrichen**

| BMK | war | Aufgabe | stattdessen |
|---|---|---|---|
| ~~`-R3`~~ | 10 kΩ von `D8` nach GND | hält GPIO15 beim Einschalten LOW | der Pull-down **auf der NodeMCU-Platine** (≈ 12 kΩ) — **messen** |
| ~~`-R4`…`-R7`~~ | 1 kΩ in Reihe vor `Y0`…`Y3` | begrenzt den Strom in die Schutzdioden des 74HC4051, wenn aus dem Kabel eine Spitze kommt | kein Bauteil — ein **vorbereitetes Ersatz-Mux-Board** liegt bereit |
| ~~`-C2`…`-C5`~~ | 10 nF nach GND an `Y0`…`Y3` | glättet Einstreuung, τ = 10 µs | Firmware: nach dem Umschalten 5 ms warten (bleibt); **nur wenn Schritt 8b es verlangt** 16-fach mitteln oder Median aus 5 |

**Warum das vertretbar ist**

* Die Sensoren liefern eine Gleichspannung, die sich in Stunden ändert. Was
  ein Filter mit 10 µs wegnimmt, nimmt eine Mittelung über 16 Messungen
  genauso weg — sie kostet wenige Millisekunden und keinen Platz.
* `A0` selbst ist durch den Bordteiler 220 kΩ / 100 kΩ geschützt. Gefährdet
  ist nur der Multiplexer, und der ist ein gestecktes Modul für wenige Euro:
  Stecker ab, Ersatz drauf, fertig. Das Ersatzboard wird **vorher**
  vorbereitet — beide Stiftleisten eingelötet, **Lötklecks auf die Pad-Brücke
  `GND`–`VEE`** —, sonst ist der Tausch eine Lötarbeit am Balkon.
* Die braune 3,3-V-Ader kommt ohnehin ungeschützt aus demselben Kabel ins
  Gehäuse; der Vorwiderstand hätte nur die Signalseite abgesichert.

**Zwei Messungen vor dem Einbau** — ohne Spannung, Stränge noch nicht
gesteckt (Verdrahtungsplan § 11, Schritt 3a):

| Messung | wo | erwartet | wenn nicht |
|---|---|---|---|
| `D8` gegen `GND` | `-A1`, `D`-Leiste Pos 11 gegen Pos 7 — **rote Spitze an `D8`** | ≈ 10…12 kΩ | kein Pull-down auf dem Board → `-R3` doch setzen: 10 kΩ liegend auf der Rückseite der Mux-Platine zwischen `S2` (oben Pos 2) und `GD` (oben Pos 6) — 10,16 mm, das Rastermaß eines ¼-W-Widerstands; Platz dahinter vorher messen |
| `S2` gegen `VCC` | `-A2`, obere Reihe Pos 2 gegen Pos 7 — **in beiden Richtungen** | offen (MΩ) | unter ~100 kΩ in **beiden** Richtungen ist ein Pull-up auf dem Board → auslöten, sonst bootet der ESP nicht. Ein niedriger Wert nur in einer Richtung ist die Schutzdiode im Chip und harmlos |

**Zwei Prüfungen im Betrieb** (Verdrahtungsplan § 11):

* **Boot** (Schritt 9): Netz-Aus/Ein mehrmals mit gestecktem Strang A2 — der
  ESP muss jedes Mal starten.
* **Rohwerte bei offenem Ventil** (Schritt 8b): Mittelwert je Kanal mit beiden
  Ventilen zu und mit Bereich 1 bzw. 2 offen vergleichen, dazu beim Klacken
  selbst hinsehen. Erlaubt sind **höchstens 2 % des in Schritt 6 gemessenen
  Bereichs trocken–nass**; Einzelwerte dürfen beim Schalten nicht springen.
  Sonst die Firmware-Mittelung einschalten und den Sternpunkt prüfen (Pos 9
  und Pos 11 der unteren Mux-Reihe, Massen der Etagen sonst nirgends
  verbunden).

**Geändert**

| Dokument | Stelle |
|---|---|
| Kabelplan | § 1 (`-R3`, `-R4`…`-R7`, `-C2`…`-C5` gestrichen), § 3 (`MUX-S2`), dieser Nachtrag |
| Kabelliste | § 5 Material: Filterteile und dritter 10-kΩ-Widerstand gestrichen, Ersatz-Mux-Board neu |
| Verdrahtungsplan | § 3 (`D8`), § 6 (Mux-Eingang), § 9 Punkt 1, § 11 Schritte 3a, 4, 8b, 9 |
| Verdrahtungsgrafik `T100-Bodenfeuchte-Verdrahtung.html` | Filterblock und `-R3` entfernt, Prüfliste ergänzt |

**Noch mit Filter beschrieben, bewusst nicht geändert:**
`T100-Sensorstrang-Varianten.md` (Erweiterung auf `Y4`…`Y7`) und
`T100-Regensensor.md` (Zähler an `Y7`, rechnet mit 10 nF). Beides ist
zurückgestellt; kommt eine der Erweiterungen, wird der Eingang dort neu
bewertet.

---

### Nachtrag 24.10., zweitens — `-X7` sitzt in der 230-V-Kammer, alle Unterlagen nachgezogen

> **Typ, Farben und Pole am Abend nach dem Foto korrigiert** — Nachtrag 24.10.,
> viertens. Die Tabellen hier sind der Stand vom Nachmittag.

Malte am 24.10.: **+3,3 V in die 230-V-Kammer** — so, wie es seit dem
Nachtrag 11.10. (erstens) und der Drehung vom 13.10. (zweitens) im Modell
steht. Netzliste, Kabelliste, Verdrahtungsplan und die Kabelsatz-Zeichnung
zeigten `-X7` noch auf der Etage im Feld `WAGO_M` oder unter der Etage
hinter `CLMP_3K`. Diese Stellen sind jetzt nachgezogen; ältere Nachträge
bleiben als Verlauf stehen und sind, wo sie wie ein gültiger Stand klingen,
als überholt markiert.

**Gültiger Stand**

| | |
|---|---|
| Klemme | `-X7`, Wago **221-2413** (Mini, 3-polig) |
| Ort | **230-V-Kammer, über der Fuge zwischen Wago L (`-X1`) und Wago N (`-X2`)** — er liegt auf deren geschlossenen Hebeln (0,25 mm Luft), wird gesetzt, nicht befestigt |
| Lage | x 18,0…34,6 / y 22,0…35,0 / z 43,5…54,3 — 0,2 mm bis zum Kammerdeckel |
| Klemmenmund | x 18,0, nach −x |
| Feld `WAGO_M` auf der Etage | **leer** |
| Einbausatz | unverändert, kein neues Druckteil |

| Pol | y | Ader | Schnittlänge | Weg |
|---|---|---|---|---|
| 1 | 24,17 | LAN 1. OG `W7` · `+3V3` braun | innen **155 mm** | am Ostende des Multiplexers in `MCU_FREI` nach oben, schräg über das Ostende des NodeMCU zum oberen Giebelschlitz |
| 2 | 28,50 | LAN 2. OG `W8` · `+3V3` braun | innen **145 mm** | wie Pol 1 |
| 3 | 32,83 | Stichleitung `W16` · `+3V3` orange, von `D`-Leiste Pos 15 (`3V3 b`) | **125 mm** | Korridor y 36,4 / z 50 zwischen den Steckergehäusen von MCU und Multiplexer, dann zum Giebelschlitz |

Alle drei gehen durch den **oberen Giebelschlitz der Trennwand**
(x 2…4, y 8…24, z 32,5…46,5), steigen westlich von Wago L auf z 47,6 und
fächern über den 230-V-Wagos auf ihre Pole auf, ohne sich zu kreuzen.

**Beim Bau**

1. Erst die sechs 230-V-Adern in `-X1` und `-X2` klemmen, **dann** `-X7`
   auflegen — mit `-X7` an Ort und Stelle sind die Hebel von `-X1` Pol 3 und
   `-X2` Pol 1 nicht mehr erreichbar.
2. 10 mm abisolieren, kein blankes Leiterende außerhalb der Klemme.
3. Die drei 3,3-V-Adern mit Kabelbinder von den Netzadern weg fixieren.

> **Offen, zu entscheiden:** Die drei Adern sind 3,3-V-Leitungen (LAN-Ader
> AWG24, Flachband AWG28) und liegen jetzt im selben Raum wie 230 V. Ihre
> Isolierung ist nicht für Netzspannung ausgelegt. Vorschlag: jede Ader vom
> Giebelschlitz bis kurz vor die Klemme in einen Isolierschlauch führen.
> **Entfällt (24.10., abends):** nicht nötig und passt nicht in die Kammer.
> Nicht umgesetzt — erst Rückfrage.

**Geändert am 24.10.**

| Datei | Stellen |
|---|---|
| `T100-Kabelplan.md` | Kopf, Klarnamen-Tabelle (`W7`, `W8`, Betriebsmittel), § 4 Klemmen, § 7, „Der eine Engpass, der bleibt", dieser Nachtrag |
| `T100-Netzliste.md` | Kopf, Übersicht `W7`/`W8`, die drei Zielpole von `W7`, `W8`, `W16`, Überholt-Vermerke 03.10./09.10., § 7 Bau-Reihenfolge, Nachtrag 24.10. |
| `T100-Kabelliste.md` | Kopf, `W16`, `W7`/`W8`, Aderbelegung braun, § 4, § 5 Material, § 6 Reihenfolge |
| `T100-Verdrahtungsplan.md` | Kopf, § 8 (Leitungswege, Etagendurchtritte, Wago-Tabelle, Kammer, alte Lage), § 11 Schritt 3 und 10, § 12 |
| `T100-Kabelsatz.html` | Übersicht und Karten `W7`, `W8`, `W16` (Ziel und Länge), Hinweis „Platz unter der Etage", Bau-Reihenfolge 4, 6, 7 |
| `T100-Bodenfeuchte-Verdrahtung.html` | offener Punkt „Netzliste nachziehen" erledigt |

Die Reste zu `-X3` und die alten Längen der Kabelsatz-Zeichnung sind im
Abgleich desselben Tages erledigt — Nachtrag 24.10., drittens.

---

### Nachtrag 24.10., drittens — alle Pläne und Listen mit der Netzliste abgeglichen

Malte am 24.10.: **vor dem Ablegen alle Pläne und Listen aktualisieren.**
Maßstab ist die Netzliste — sie ist die Quelle für die Kabelsatz-Zeichnung und
die Prüfung, und der Prüfstand vom 13.10. meldet „Aderfarben Modell gegen
Netzliste: keine Abweichung". Was die anderen Unterlagen noch anders zeigten:

| Unterlage | war | jetzt |
|---|---|---|
| Kabelplan § 2 | Längen und Farben vom 03.–10.10. (`W2` rot, `W12`/`W13` alte Farben, `W13` 5-polig, 280 mm …) | Schnittlängen und Farben der Netzliste, Pins mit Leistenposition |
| Kabelliste § 1, § 2 | Strangtabellen vom 03.10., `W2`− auf einen 12-V-Wago, `W4` 2 × 160 mm | Netzliste; `W2`− als entfallen markiert |
| Kabelliste § 5 | 3 × 8-polig, 2 × 4-polig … (Stand 09.10.) | 1 × 5-, 6 × 4-, 1 × 3-, 4 × 2-polig (Stand 10.10.) |
| Kabelliste § 5 | zwei Zwillingshülsen, 12 Aderendhülsen 0,5 | eine Zwillingshülse (`COM1`) + zwei nur für den Elko, 0,5/8 und 0,75/8 getrennt |
| Kabelsatz-Zeichnung | Längen vom 10.10., `W2`/`W3` rot, `VALVE-1` braun | Längen und Farben der Netzliste |
| Verdrahtungsplan § 4 | Farbregel „für alle Stränge", Strangtabelle und Doppelkontakte vom 03.10., C mit 5-poligem Gehäuse | Strangtabelle und sieben Doppelkontakte nach der Netzliste, Farbregel nur noch für A1, A2, E, G |
| Verdrahtungsplan § 7 | Relaisklemmen ohne Farben | Reihenfolge NO/COM/NC und Farben vom 11.10. |
| Verdrahtungsplan § 8 | 5 V durch den oberen Schlitz, 12 V über einen Wago, BME und SDS011 durch die alten Durchtritte | Wege vom 11.10. und 13.10. |
| Verdrahtungsplan § 2, § 10, § 11 | `-X3` als Reserve für den Elko | Elko-Minus unter die Minusschraube von `-T1` |
| Netzliste § 3, § 6 | Zwillingshülsen an `COM1` **und** `COM2`; zwei verschmolzene Tabellenzeilen mit `-X3` | nur `COM1`; Tabelle bereinigt |
| Ventil-Dose | `VALVE-1` braun | rot |
| Regensensor, Sensorstrang-Varianten | Filter 1 kΩ / 10 nF am Mux-Eingang | ohne Filter |

**Ein Befund, der eine Angabe ändert:** `W9` ist laut Netzliste **0,75 mm²**
H05V-K, am 12-V-Netzteil stand aber eine Aderendhülse **0,5/8** — die passt auf
0,75 mm² nicht. Jetzt steht dort **0,75/8**, in Netzliste, Kabelliste,
Kabelplan, Verdrahtungsplan und Zeichnung. Am 5-V-Netzteil wird `W9` gelötet,
dort ändert sich nichts.

Die Zeichnung `T100-Kabelsatz.html` ist von Hand abgeglichen, nicht neu
erzeugt; das Skript dazu liegt nicht im Projekt.

**Abgelegt** im Repository `sensors-software`, Ordner
`airrohr-firmware/doc/T100/`, lokal committet. Die älteren Kopien in
`Claude outputs/` (von git ignoriert) sind durch die neuen Fassungen ersetzt.

---

### Nachtrag 24.10., viertens — LAN-Farben neu und Abgleich mit dem Foto der gebauten T100

Malte am 24.10., abends, mit einem Foto der verdrahteten T100:

> In der T100 sind 3,3-V-Leitungen rot, GND schwarz und Signale gelb oder
> anders einfarbig. Bei den LAN-Kabeln sollten daher GND braun und 3,3 V orange
> und die Signale der Sensoren blau und grün sein. Die gemischten Leitungen
> können Reserve sein. — Nicht alle Farben können der Konvention folgen.

**LAN-Kabel `W7` / `W8`**

| Ader | bis heute | jetzt |
|---|---|---|
| Signal Sensor A (`Y0` / `Y2`) | weiß-orange | **blau** |
| Signal Sensor B (`Y1` / `Y3`) | weiß-grün | **grün** |
| GND (`GND` Pos 9 / `VEE` Pos 11) | orange | **braun** |
| +3,3 V | braun | **orange**, kurz hinter `CLMP_3K` Übergang auf `W17` / `W18` (rot) |
| Reserve | grün, weiß-braun, blau, weiß-blau | **weiß-orange, weiß-grün, weiß-braun, weiß-blau** |

Die Erweiterung auf mehr Sensoren oder einen Regensensor nimmt künftig die
weiß-gestreiften Adern. **In der Verteilerdose bedeuten braun und blau jetzt
Verschiedenes:** im LAN-Kabel GND bzw. Signal, in der Sensorleitung VCC bzw.
GND. Zusammen kommen orange + braun auf +3,3 V, braun + blau auf GND, blau bzw.
grün + schwarz auf das Signal.

**Aus dem Foto übernommen**

| | Plan bis heute | Foto |
|---|---|---|
| `-X7` | Mini-Wago 221-2413, 3-polig, auf den Hebeln von `-X1`/`-X2` | **Wago 221, 5-polig**, rechts neben dem 12-V-Netzteil, **vier rote Adern**, Pol 1 frei — **nur Testaufbau**; es bleibt beim 3-poligen in der 230-V-Kammer |
| 3,3-V-Adern an `-X7` | `W16` orange, LAN-Adern braun direkt | **rot**, nur `W16` **grün** → die LAN-Versorgung über neue rote Zuleitungen `W17` (1. OG) und `W18` (2. OG) |
| Einspeisung am Relais | `W2` an `COM1`, Brücke nach `COM2` | **`W2` und `W3` in einer Zwillingshülse an `COM2`**, Brücke nach `COM1` — die Einspeisung liegt jeweils am mittleren Anschluss |
| Ventilausgänge | `NO1` rot, `NO2` schwarz | unverändert |
| Relaissteuerung `W12` | `Vcc` weiß, `In1` grau, `In2` violett, `Gnd` blau | bestätigt |
| BME280 `W13` | 3,3 V rot, GND braun, SDA orange, SCL gelb | bestätigt |
| Kanalwahl `W11` | S0 grün, S1 blau, S2 violett | bestätigt |
| SDS011 `W14` | weiß mit blauer Markierung | bestätigt |
| 12 V `W2`/`W3` | gelb | bestätigt |
| 5 V `W4` | rot / schwarz | bestätigt |

**`-X7`, Belegung in den Unterlagen:** Wago 221, **3-polig**, in der
230-V-Kammer wie im 3D-Modell —
Pol 1 `W16` (grün), Pol 2 `W17`, Pol 3 `W18`. Alle Pole sind verbunden — welche Ader
auf welchem Pol liegt, ist elektrisch gleich.

**Geklärt (Malte, 24.10.):** Die vier roten Adern auf dem Foto sind ein
**Testaufbau** — sie kommen testweise einzeln von den 3,3-V-Anschlüssen der vier
Feuchtesensoren. Endgültig braucht es je LAN-Kabel nur eine Ader (`W17`,
`W18`); die Verteilerdosen fassen je zwei Sensoren zusammen. Gespeist wird `-X7`
über eine **grüne Ader** an Pol 1, die quer über den NodeMCU zum oberen linken
3V3-Pin läuft — das ist `W16` an der `D`-Leiste Pos 15 (`3V3 b`, Doppelkontakt
mit `W12`). **`-X7` ist ein 3-poliger Wago in der 230-V-Kammer:** Pol 1 `W16` grün,
Pol 2 `W17`, Pol 3 `W18`. Der 5-polige auf dem Foto war nur für den Test.

**Entschieden (Malte, 24.10.):** kein Schrumpf- oder Isolierschlauch auf den
3,3-V-Adern in der 230-V-Kammer — nicht nötig und passt nicht mehr in die
Kammer. Es bleibt bei: kein blankes Leiterende außerhalb der Klemme, Adern
von den Netzadern weg fixieren.

**Ein Puffer-Elko**, falls Schritt 8 ihn doch verlangt, käme jetzt mit dem Plus
an `COM1` (dort liegt nur `W3`) und mit dem Minus unter die Minusschraube von
`-T1`.

**Offen, am Teil nachzutragen**

1. ~~Die vierte rote Ader an `-X7`~~ — **geklärt:** Testaufbau, siehe oben.
2. ~~Der Übergang orange → rot an den LAN-Adern~~ — **entfällt (21.12.):** die
   orangen LAN-Adern gehen direkt in `-X7`, siehe Nachtrag 21.12.
3. ~~Lage von `-X7`~~ — **geklärt:** 3-polig in der 230-V-Kammer, wie im
   3D-Modell; dort ist nichts nachzuziehen.
4. ~~Isolierschlauch für die 3,3-V-Adern in der 230-V-Kammer~~ — **entfällt** (Malte, 24.10.).

**Geändert:** Netzliste, Kabelliste, Kabelplan, Verdrahtungsplan,
Kabelsatz-Zeichnung (neue Karten `W17`, `W18`), Verdrahtungsplan der
Bodenfeuchte (Grafik und A3-PDF), Regensensor, Sensorstrang-Varianten.

---

### Nachtrag 21.12. — 3,3 V ohne Übergang, ein Gehäuse unten am Multiplexer

Malte am 21.12., vor dem Anschließen der LAN-Adern in der Box:

**Ein LAN-Kabel statt zwei.** Seit dem 20.12. führt nur ein LAN-Kabel aus der
Box (im Wellrohr bis in den Ventilkasten, dort Abzweig 1. OG auf ein zweites
LAN-Stück; `T100-Projektstand.md` § 3.2). In der Box liegen alle acht Adern
dieses Kabels auf: blau `Y0`, grün `Y1`, weiß-blau `Y2`, weiß-grün `Y3`,
braun `GND` (Pos 9), weiß-braun `VEE` (Pos 11), orange und weiß-orange an
`-X7`.

**`W17`/`W18` entfallen.** Orange (+3,3 V 1. OG) geht direkt auf `-X7` Pol 2,
weiß-orange (+3,3 V 2. OG) auf Pol 3, ohne Übergang — das ist der Weg vom
24.10. nachmittags (Nachtrag 24.10., zweitens): am Ostende des Multiplexers in
`MCU_FREI` nach oben, zum oberen Giebelschlitz, in der Kammer auf z 47,6 zum
Pol. Länge ≈ 150 mm ab `CLMP_3K` (die Schnittlängen von `W17`/`W18` waren 155
und 145 mm, Nachtrag 24.10., zweitens); am Box-Ende dafür ≈ 15 cm Mantel
abziehen und die übrigen sechs Adern kürzen. Pol 1 bleibt `W16` grün. Damit
fallen zwei Lötstellen weg, und der offene Punkt „Übergang orange → rot“ ist
erledigt.

> **Korrigiert am 21.12. abends:** Hier stand ≈ 220 mm und ≈ 23 cm Mantel.
> Das war doppelt gerechnet; richtig sind etwa 15 cm. Tischprobe am 21.12.
> bestanden (`T100-Projektstand.md` § 2).

**Unten am Multiplexer ein 8-poliges Gehäuse über Pos 4…11**, wie in der
Fassung vom 09.10. Die Regel „höchstens fünf Pole“ vom 10.10. (achtpolige
verkanten beim Aufsetzen) trifft hier kaum: nur sechs Kammern sind belegt,
`Y4` (Pos 4) und `VCC` (Pos 10) bleiben leer. Dafür endet das Gehäuse bündig
an der +x-Kante und kann nicht um einen Platz versetzt gesteckt werden, was
beim 5-poligen über Pos 5…9 ohne Anschlag möglich war. Gehäuse gesamt 11.
Steckraum unverändert: 14,7 mm Gehäuse in 16,2 mm.

**In der Kammer** gilt, was am 24.10. abends entschieden wurde: kein
Isolierschlauch, kein blankes Leiterende außerhalb der Klemme, Adern von den
Netzadern weg fixieren. Neu dazu: kleine Schlaufe lassen, die massiven Adern
drücken sonst gegen den Wago; vorher Netzstecker ziehen.
