# T100 — Kabel- und Konfektionierungsliste (Stand 24.10.2026 abends — LAN-Farben neu, Abgleich mit dem Foto)

> **Geändert am 24.10., abends:** LAN-Kabel GND **braun**, +3,3 V **orange**,
> Signale **blau** (Sensor A) und **grün** (Sensor B), weiß-gestreift = Reserve.
> In der T100 sind die Zuleitungen zu `-X7` **rot** (neu `W17`/`W18`), die
> Speisung `W16` ist **grün** (wie gebaut); `-X7` ist im Endausbau ein Wago 221,
> 3-polig (Pol 1 `W16`, Pol 2 `W17`, Pol 3 `W18`), ohne Isolierschlauch; das Foto
> zeigt den Testaufbau mit 5-poligem Wago und vier roten Adern direkt von den
> Sensoren. Am Relais liegt die Einspeisung an `COM2`.

> **Abgeglichen am 24.10.:** Strangtabellen, Farben, Längen, Gehäuse und
> Material stehen jetzt auf dem Stand der Netzliste (`T100-Netzliste.md`). Bis
> dahin zeigte diese Liste in § 1, § 2 und § 5 noch Werte vom 03.–09.10.

> **Geändert am 24.10.:** Die Eingangsfilter an `Y0`…`Y3` (4 × 1 kΩ, 4 × 10 nF)
> und der Pull-down an `D8` sind gestrichen — im T100 ist kein Platz. Neu ist
> ein vorbereitetes Ersatz-Mux-Board. Siehe Kabelplan, Nachtrag 24.10.
>
> **Ebenfalls 24.10.:** Der Wago `-X7` (+3,3 V der Bodensensoren) liegt in
> der **230-V-Kammer**. Die 3,3-V-Adern gehen durch den oberen Giebelschlitz
> dorthin. Siehe
> Kabelplan, Nachtrag 24.10., zweitens.

> **Geändert am 09.10.:** Das Doppelrelais ist um 180° gedreht — Schraubklemmen
> nach −x, Steuerleiste nach +x —, **`-X3` ist ersatzlos entfallen** (der
> Rückleiter zur Ventil-Dose geht direkt unter die Minusschraube von `-T1`),
> `-X7` stand danach allein im Feld `WAGO_M` — **seit 11.10. in der 230-V-Kammer**.
> **Und die beiden NodeMCU-Leisten sind
> vertauscht** — das Board liegt mit der Unterseite nach oben, die `D`-Leiste im
> Norden. Betroffen sind die Längen von
> `W2`, `W6` und `W12`; die gültigen Schnittlängen stehen in
> `claude/T100-Netzliste.md`. Begründung im Kabelplan, Nachtrag 09.10. (zweitens).

Was gefertigt werden muss, bevor etwas in die Dose geht. Grundlage:
`claude/T100-Verdrahtungsplan.md`, Geometrie aus `claude/quelle-v137/` und
`claude/T100-v1314-Sensorlage.md`.

**Einsatzbedingung:** die Dose hängt an der Außenwand, ggf. im Regen. Alles,
was die Dose verlässt, ist UV- und feuchtebeständig oder liegt im Leerrohr;
jedes Kabel bekommt vor der Einführung eine **Tropfschlaufe**.

## Die zwölf Steckergehäuse auf einen Blick

**Höchstens fünf Pole je Gehäuse** (festgelegt am 10.10.), damit sich jedes mit
zwei Fingern gerade ansetzen lässt. Gebraucht werden 4 × 2-polig, 1 × 3-polig, 6 × 4-polig, 1 × 5-polig.

| Pole | Platine, Leiste | Positionen | Kammern |
|---|---|---|---|
| **3** | NodeMCU, `D`-Leiste (liegt im **Norden**) | 1…3 | D0 D1 D2 — Kanalwahl S0 und das Paar zum Feinstaubsensor |
| **4** | NodeMCU, `D`-Leiste (liegt im **Norden**) | 4…7 | D3 D4 · 3V3 a · GND a — der vollstaendige Strang zum BME280 |
| **4** | NodeMCU, `D`-Leiste (liegt im **Norden**) | 8…11 | D5 D6 D7 D8 — Pumpen und Kanalwahl S1/S2 |
| **2** | NodeMCU, `D`-Leiste (liegt im **Norden**) | 14/15 | GND b · 3V3 b — Versorgung Relais und Bodensensoren |
| **2** | NodeMCU, `A0`-Leiste (liegt im **Süden**) | 1/2 | A0 · GND |
| **2** | NodeMCU, `A0`-Leiste (liegt im **Süden**) | 14/15 | GND · VIN |
| **4** | Multiplexer, obere Reihe | 1…4 | E S2 S1 S0 — Freigabe und Kanalwahl |
| **4** | Multiplexer, obere Reihe | 5…8 | Z GD VCC VEE — Messausgang und Versorgung |
| **5** | Multiplexer, untere Reihe | 5…9 | Y3 Y2 Y1 Y0 GND — die vier Bodensensoren und ihre Masse |
| **2** | Multiplexer, untere Reihe | 10/11 | VCC leer · VEE |
| **4** | Doppelrelais, Steuerleiste | 1…4 | Vcc In1 In2 Gnd |
| **4** | BME280, Winkelleiste | 1…4 | VIN GND SCL SDA |

**Das Gehäuse auf Position 4…7 der `D`-Leiste trägt genau den vollständigen
Strang zum BME280** — `SDA`, `SCL`, `3V3` und `GND`. Wer den Sensor tauscht,
zieht ein Gehäuse. Weiter geht die Strangtreue nicht: der Strang zur Kanalwahl
sitzt auf den Positionen 1, 6, 7, 9 und 11, der zur Relaissteuerung auf 8, 10,
14 und 15 — beide über die ganze Leiste verteilt, weil `3V3` und `GND` am
NodeMCU fest auf 6/7 und 14/15 liegen. Auf den Positionen 6, 7 und 15 stecken
zwei Stränge im selben Crimpkontakt.

**Position 12/13 der `D`-Leiste (`RX`/`TX`) bleibt offen** — dort laufen die
Adern des Strangs zum BME280 und zum Feinstaubsensor über die Leiste hinweg,
und die beiden Pins bleiben zum seriellen Flashen erreichbar.

**Benachbarte Gehäuse stoßen aneinander**, die Pole liegen lückenlos im 2,54er
Raster. Im Modell haben sie 0,25 mm Luft und abwechselnd zwei Grautöne, damit
die Teilung sichtbar ist.


Zählung von **Pos 1 am +x-Ende**, also an dem Ende gegenüber der USB-Buchse.
Die beiden 8-poligen am NodeMCU und am Multiplexer unten enden jeweils bündig
an einer Platinenkante und haben dort ihren Anschlag.

---

Die Kabelnummern `W…` sind dieselben wie im Kabelplan
(`claude/T100-Kabelplan.md`); die Buchstaben A1…G sind die alten
Strangbezeichnungen aus dem Verdrahtungsplan.

**Ergänzt am 03.10.:** Das Board ist ein **NodeMCU V3 „LoLin"** (Foto) —
Strang A1 ist dadurch ein 2-poliges Gehäuse auf Pos 1/2 der `A0`-Leiste.
~~Strang G (`W16`) wandert auf Pos 10/11 derselben Leiste~~ — **seit 09.10.
liegt `W16` auf Pos 15 der `D`-Leiste**, doppelt gekrimpt neben `W12`; Pos 10/11
der `A0`-Leiste ist frei und das Gehäuse dort entfallen. **Welche Leiste im
Gehäuse oben liegt, ist seit dem 09.10. getauscht** — die `D`-Leiste liegt im
Norden, die `A0`-Leiste im Süden. Die Steuerleiste des Relais ist
`Vcc In1 In2 Gnd`. `W9` ist jetzt vergeben — die vier Primäradern von den
230-V-Wagos zu den beiden Netzteilen. Die vier Signal-Wagos in den
Verteilerdosen heißen `-X13`…`-X16`. Ader für Ader steht alles in
`claude/T100-Netzliste.md`, als Zeichnung in `T100-Kabelsatz.html`.

> **Die Längen sind die Schnittlängen der Netzliste** — verlegte Länge aus dem
> 3D-Modell + 25 mm für Serviceschleife und Abisolieren, aufgerundet auf 5 mm,
> mindestens 60 mm. Dort steht für jedes Ende auch die Anschlussart (gecrimpt,
> Aderendhülse, abisoliert, gelötet). Bei Abweichungen gilt die Netzliste.

---

## 1. Interne Stränge — Flachbandkabel AWG28, Dupont 2,54

Rainbow-Flachbandkabel, Adern einzeln abgezogen, Kontakte selbst gecrimpt.
Die Farbregel **rot = 5 V, orange = 3,3 V, schwarz = GND** gilt nur noch für
A1, A2, E und G. Der Strang zum BME280 und die Relaissteuerung haben seit dem
10.10. eigene Farben — **beim Bauen nach dieser Tabelle gehen, nicht nach der
Farbe.** Beide Enden beschriften. Dupont rastet nicht — jeden Stecker sichern
(§ 4 des Verdrahtungsplans).

| Kabel | Strang | von (Ende 1) | nach (Ende 2) | Pole | Adern | Länge |
|---|---|---|---|---|---|---|
| `W10` | **A1** Analogader | `A0`-Leiste (Süd) Pos 1 `A0`, Pos 2 `G` | Multiplexer oben Pos 5 `Z`, Pos 8 `VEE` · dazu Brücke Pos 1 `E` → Pos 6 `GD` | 2 + Brücke | gelb, schwarz · Brücke schwarz | 75 / 70 · Brücke 60 mm |
| `W11` | **A2** Kanalwahl | `D`-Leiste (Nord) Pos 1 `D0`, 9 `D6`, 11 `D8`, 6 `3V3 a`, 7 `GND a` | Multiplexer oben Pos 4 `S0`, 3 `S1`, 2 `S2`, 7 `VCC`, 6 `GD` | 5 | grün, blau, violett, orange, schwarz | je 60 mm |
| `W12` | **B** Relais | `D`-Leiste Pos 8 `D5`, 10 `D7`, 15 `3V3 b`, 14 `GND b` | Relais-Steuerleiste `In1`, `In2`, `Vcc`, `Gnd` | 4 | grau, violett, weiß, blau | 100 / 100 / 115 / 110 mm |
| `W13` | **C** BME280 | `D`-Leiste Pos 4 `D3`, 5 `D4`, 6 `3V3 a`, 7 `GND a` | BME280 `SDA`, `SCL`, `VIN`, `GND` | 4 | orange, gelb, rot, braun | 255 / 250 / 250 / 245 mm |
| `W14` | **D** SDS011 | Originalkabel, gekürzt: Buchse Pos 1 `TXD`, 2 `RXD`, 3 `GND`, 5 `5 V` | `D`-Leiste Pos 2 `D1`, 3 `D2` · `A0`-Leiste Pos 14 `GND`, 15 `VIN` | 2 + 2 | alle weiß, unterschieden durch die Markierung (Kabelsatz § 4) | 125 / 125 / 120 / 120 mm |
| ~~`W15`~~ | **E** 5-V-Einspeisung | — | — | — | **entfällt** — das Netzteil geht direkt auf `VIN`, siehe `W4` | — |
| `W16` | **G** Sensorversorgung | NodeMCU `D`-Leiste Pos 15 (`3V3 b`), Doppelkontakt mit `W12` | `-X7` Pol 1, **230-V-Kammer** — quer über den NodeMCU, durch den oberen Giebelschlitz | 1 | **grün** | **125 mm** |
| `W17` | 3,3-V-Zuleitung LAN 1. OG | Übergang an der orangen LAN-Ader, kurz hinter `CLMP_3K` | `-X7` Pol 2 — am Ostende des Multiplexers durch `MCU_FREI` und den oberen Giebelschlitz | 1 | **rot** (Litze) | 155 mm |
| `W18` | 3,3-V-Zuleitung LAN 2. OG | wie `W17`, LAN 2. OG | `-X7` Pol 3 | 1 | **rot** (Litze) | 145 mm |

**Zu den Längen im Einzelnen**

* **C ist der längste Strang in der Dose** (245…255 mm). Seit dem 11.10. geht
  er vom BME280 an der **+y-Kante** entlang, im Korridor x 31…36,4 auf z 27
  unter der Etage, und steigt am **Westende von `MCU_FREI`** neben dem
  Multiplexer auf (Kabelplan, Nachtrag 11.10., fünftens).
* **D wird nicht neu gebaut.** Der SDS011 bringt sein Kabel mit; es wird
  gekürzt und bekommt am Boxende die Dupont-Kontakte. Seit dem 13.10. steigen
  alle vier Adern **in `MCU_FREI`** auf, nicht mehr durch den linken
  Durchtritt (Kabelplan, Nachtrag 13.10., fünftens).
* **E (`W4`) geht seit dem 11.10. durch den unteren Giebelschlitz** der
  Trennwand, neben dem 12-V-Strang (Nachtrag 11.10., sechstens).

---

## 2. Leistungsverdrahtung in der Dose — 0,5 mm² Litze

Nicht aus dem Flachbandkabel: AWG28 hat 0,08 mm², das trägt die Ventile
nicht. Aderendhülsen an allen Schraubklemmen.

| Kabel | von | nach | Querschnitt | Länge | Bemerkung |
|---|---|---|---|---|---|
| `W2` | 12-V-Netzteil `+` | Relais `COM2` (mittlerer Anschluss) | 0,5 mm² **gelb** | 120 mm | unterer Giebelschlitz (y −30), südlich an den Klemmblöcken vorbei; an `COM2` Zwillingshülse mit `W3` (Foto 24.10.) |
| ~~`W2`−~~ | — | — | — | — | **entfällt 09.10.** — der Rückleiter geht als `W6` `−12V` direkt von der Minusschraube von `-T1` zur Ventil-Dose |
| `W3` | Relais `COM2` | Relais `COM1` | 0,5 mm² **gelb** | messen | Drahtbrücke zwischen den beiden mittleren Anschlüssen |
| ~~`W5`~~ | Puffer-Elko | — | — | — | **entfällt vorerst (08.10.)** — erst fertigen, wenn Schritt 8 den Elko verlangt |
| `W4` | 5-V-Netzteil `+5V` / `GND` (gelötet) | NodeMCU `A0`-Leiste Pos 15 `VIN` / Pos 14 `GND` | **AWG28** rot / schwarz | 105 / 100 mm | unterer Giebelschlitz (seit 11.10.). 0,5 mm² passt nicht in den Dupont-Kontakt; 440 mA über rund 80 mm sind gut 10 mV |
| `W1` | 230 V `L`, `N` | Wago L, Wago N, je Pol 1 | Adern der Zuleitung, braun / blau | 125 / 95 mm | in der Klemme abmanteln, zwei Adern durch `NET_SLOT`, 11 mm abisoliert |
| `W9` | Wago L / N, Pol 2 und 3 | 12-V-Netzteil `L`/`N` (Aderendhülse **0,75/8**), 5-V-Netzteil `L`/`N` (gelötet) | **0,75 mm²** H05V-K braun / blau | 60 / 65 / 85 / 105 mm | in der 230-V-Kammer |

Das 12-V-Netzteil hat **Schraubklemmen** (03.10.) — Aderendhülsen, nicht
verzinnen. In die Wagos gehört die blanke, unverzinnte Litze.

---

## 3. Feldkabel — alles außerhalb der Dose

Die drei Kabel der linken Schmalseite liegen **senkrecht gestapelt** in
`CLMP_3K`: Schlitz 7,6 mm breit, nutzbar von z 8,0 bis 29,3 = 21,3 mm.
Stapel 6,8 + 6,8 + 5,5 = **19,1 mm**, also 2,2 mm Reserve.

**Alle drei Kabel gehen durch dieselbe Öffnung** — die obere linke Gummitülle
bei (−64,3 / +17), senkrecht gestapelt in der Klemme (Entscheidung 04.10.).

**Außerhalb der Dose laufen sie in einem gemeinsamen Schutzschlauch NW17**
(innen 17,0 / außen 21,2) bis in die Ventil-Dose — Entscheidung 05.10. Das
Bündel misst ø 13,9 und füllt den Schlauch zu 42 %. Gedichtet wird mit dem
**Gummistopfen der Dose selbst**, auf ø 21 gebohrt: 2,4 mm Gummiwand. Damit
entfallen die früher geplanten Einführungsplatten, und das Ventilkabel braucht
keine UV-Festigkeit mehr.

| Kabel | Bezeichnung | von | nach | Typ | Länge |
|---|---|---|---|---|---|
| `W6` | **Ventil** | Relais `NO1` (`VALVE-1` rot), `NO2` (`VALVE-2` schwarz), Minusschraube von `-T1` (`−12V` blau) | **Ventil-Dose** — drei Wagos | 3-adrig **0,5 mm²**, **ohne grüngelb**, flexibel, **ø ≤ 5,5** — läuft im Schutzschlauch, **UV-Festigkeit nicht nötig** | rund **1,5 m** + innen 60 / 65 / 135 mm |
| `W7` | **LAN 1** | `CLMP_3K` → Multiplexer `Y0`, `Y1`, `GND` + über `W17` (rot) an `-X7` | Verteilerdose Balkon **1. OG** | CAT 5e/6 massiv; bis zur Ventil-Dose im Schlauch, **ab dort UV-fest oder im Leerrohr** | **nachmessen** |
| `W8` | **LAN 2** | `CLMP_3K` → Multiplexer `Y2`, `Y3`, `VEE` + über `W18` (rot) an `-X7` | Verteilerdose Balkon **2. OG** | wie LAN 1 | **nachmessen** |
| `W20`…`W23` | **Sensorleitungen**, 4 × | Verteilerdose (je 2) | je ein HW-390 | 3-adrig, flexibel, ≤ 2 m | ≤ 2 m |

**Aderbelegung je LAN-Kabel** (gilt für beide, Kanäle unterscheiden sich):

| Ader | Funktion | Abschluss in der Dose | Kabel 1 | Kabel 2 |
|---|---|---|---|---|
| **blau** | Signal Sensor A | Dupont-Kontakt → Multiplexer | `Y0` | `Y2` |
| **grün** | Signal Sensor B | Dupont-Kontakt → Multiplexer | `Y1` | `Y3` |
| **braun** | **GND**, einzige Masseader | Dupont-Kontakt → Multiplexer | `GND` (Pos 9) | `VEE` (Pos 11) |
| **orange** | **+3,3 V**, einzige Versorgungsader | Übergang kurz hinter `CLMP_3K` auf die rote Zuleitung | `W17` → `-X7` | `W18` → `-X7` |
| weiß-orange, weiß-grün, weiß-braun, weiß-blau | Reserve | isoliert zurückschneiden | — | — |

**Entschieden am 03.10.:** die vier Signaladern sind AWG24 massiv und werden
**ohne Zwischenklemme direkt in die Dupont-Kontakte** der unteren Mux-Reihe
gecrimpt — für vier weitere Mini-Wagos ist unter der Etage kein Platz. Sie
dürfen dort nicht als Hebel wirken: Kabelbinder unmittelbar hinter der
Klemme, je Ader rund 20 mm lose Serviceschleife, Isolationskrimpung
sorgfältig schließen, jeden Kontakt einzeln ziehen, beim Ausbau am Gehäuse
ziehen. Die Versorgung beider Kabel wird über die roten Zuleitungen `W17`/`W18`
am Wago `-X7` in der 230-V-Kammer zusammengeführt; die Masseadern gehen direkt
auf `GND` und `VEE` der unteren Mux-Reihe.

**In der Verteilerdose bedeuten die Farben Verschiedenes:** im LAN-Kabel ist
braun GND und blau ein Signal, in der Sensorleitung braun VCC und blau GND.
Zusammen kommen orange (LAN) und braun (Sensor) auf +3,3 V, braun (LAN) und blau
(Sensor) auf GND, blau bzw. grün (LAN) und schwarz (Sensor) auf das Signal.

**Kanalreihenfolge ist zwingend:** Kabel 1. OG auf `Y0`/`Y1`, Kabel 2. OG
auf `Y2`/`Y3`. Vertauscht gießt Bereich 1 nach der Feuchte von Bereich 2.

---

## 4. Klemmstellen — was dazugehört

| Stück | Typ | wofür | Ort |
|---|---|---|---|
| 2 | Wago 3-polig | L und N | 230-V-Kammer, Halter vorhanden |
| 1 | Wago **221, 3-polig** (`-X7`) | 3,3 V: `W16` Pol 1 (grün), `W17` Pol 2, `W18` Pol 3 (rot); kein Isolierschlauch | **230-V-Kammer** — der Testaufbau ist 5-polig, rechts neben dem 12-V-Netzteil (Foto 24.10.) |
| 2 | Wago 221-2415 | 3,3 V und GND je Verteilerdose | Balkon 1. OG und 2. OG |
| 4 | Wago 221-2411 | Signalader je Sensor — jetzt `-X13`…`-X16` | Verteilerdosen |

> **Erledigt: die Sternpunkte brauchen keine Klemmen.** 3,3 V, GND und 5 V
> werden durch **Doppelkrimpung** an den Pins des NodeMCU verteilt — zwei
> AWG28-Adern in einem Dupont-Kontakt sind 0,16 mm², also etwa AWG25 und
> mitten im zulässigen Bereich. Welcher Pin welche zwei Adern führt, steht
> in § 4 des Verdrahtungsplans; dort auch die drei Bedingungen
> (Analogrückweg allein, dünne Netzteilader, Zugtest je Kontakt).

---

## 5. Material

| Menge | Teil |
|---|---|
| ca. 1,5 m | Rainbow-Flachbandkabel AWG28, 10-adrig |
| 50 | Dupont-Buchsenkontakte 2,54 (39 gebraucht, Rest Verschnitt) |
| 1 | Dupont-Gehäuse **5-polig** — Mux unten Pos 5…9 |
| 6 | Dupont-Gehäuse **4-polig** — `D`-Leiste Pos 4…7 und 8…11, Mux oben Pos 1…4 und 5…8, Relais-Steuerleiste, BME280 |
| 1 | Dupont-Gehäuse **3-polig** — `D`-Leiste Pos 1…3 |
| 4 | Dupont-Gehäuse **2-polig** — `D`-Leiste 14/15, `A0`-Leiste 1/2 und 14/15, Mux unten 10/11 |
| — | **kein 11-poliges** — es gibt keine zu kaufen, der Plan kommt ohne aus |
| 1 | Stiftleiste 2,54 **abgewinkelt, 8-polig** — obere Reihe des Multiplexers |
| 1 | Stiftleiste 2,54 **gerade, 11-polig** — untere Reihe des Multiplexers (`Y7`…`VEE`) |
| — | **Lötklecks auf die Pad-Brücke `GND`–`VEE`** des Mux-Boards — `VEE` ist ab Werk nicht auf Masse |
| 1 | Crimpzange Engineer PA-09 oder SN-28B |
| 0,5 m | Litze 0,5 mm² **gelb** — `W2`, `W3` |
| 0,5 m | H05V-K **0,75 mm²** braun und blau — `W9` |
| (1) | Elko 470 µF / 25 V (`-C1`, 12-V-Kreis) — **erst bei Bedarf**, siehe Kabelplan, Nachtrag 08.10. |
| 1 | Elko 100 µF / 16 V — direkt an `Vcc`/`Gnd` des Relaismoduls |
| 8 | Aderendhülsen **0,5/8** — `NO1`, `NO2`, `COM1`, `+`/`−` am 12-V-Netzteil (5 gebraucht) |
| 4 | Aderendhülsen **0,75/8** — `L`/`N` am 12-V-Netzteil (`W9`, 2 gebraucht) |
| 1 (+2) | **Zwillings-Aderendhülse 2 × 0,5** — `COM2` (`W2` + `W3`); zwei weitere nur, falls der Elko kommt (`COM1` und Minusschraube von `-T1`) |
| 2 | 1N4007 — **in der Ventil-Dose**, je Spule eine, Kathode an die geschaltete Klemme |
| ~~4~~ | ~~Widerstand 1 kΩ + 4 × 10 nF (Mux-Eingänge)~~ — **entfällt (24.10.)**, kein Platz im T100 |
| 2 | Widerstand 10 kΩ (Pull-up `IN1`, `IN2`) — der Pull-down an `D8` entfällt (24.10.), das NodeMCU hat ihn auf der Platine; vor dem Einbau messen |
| (1) | Widerstand 10 kΩ — **nur falls** die Messung `D8`–`GND` keinen Pull-down zeigt (Kabelplan, Nachtrag 24.10.) |
| 1 | **Ersatz-Multiplexer WCMCU-4051**, vorbereitet: 8-polige Winkel- und 11-polige gerade Stiftleiste eingelötet, Lötklecks auf `GND`–`VEE` — ersetzt den Schutz, den die 1-kΩ-Vorwiderstände gaben |
| — | Gummistopfen der Dose: **alle zehn bleiben drin**, gebohrt ø 21 / ø 8,6 / 2 × ø 20, Nase innen bündig abgeschnitten — siehe Verdrahtungsplan § 8 |
| — | Schrumpfschlauch mit Innenkleber, Kabelbinder, Etiketten, Heißkleber |
| 3 | Wago 221-2413 für die **Ventil-Dose** (Bereich 1, Bereich 2, gemeinsamer Rückleiter) |
| 1 | Wago 221, **3-polig**, für `-X7` — in der **230-V-Kammer** |
| 0,5 m | Litze **rot** — `W17`, `W18` |
| 1 | **Ventil-Dose**, IP66 — Schlauch rechts, Wasser unten, Abgang oben, Ablaufbohrung ø 3…4 im Boden |
| 2 m | **Schutzschlauch NW17**, innen 17,0 / außen 21,2 (1,5 m gebraucht) |
| 2 | Verschraubung an der Ventil-Dose — eine für den Schlauch, eine für `W7` + `W8` nach oben |
| — | Wagos nach § 4 |

---

## 6. Reihenfolge beim Konfektionieren

1. **Zuerst `W13` (C) und `W14` (D)**, denn sie liegen unter der Etage und sind danach nicht
   mehr zugänglich. Erst stecken, dann die Etage aufschrauben.
2. LAN-Kabel ablängen, in `CLMP_3K` einlegen, Signaladern
   auf Länge zum Multiplexer lassen und an dessen **untere Reihe stecken** —
   das geht nur, solange die Etage ab ist (Kabelplan § 9). Die beiden orangen
   Versorgungsadern kurz hinter `CLMP_3K` auf `W17`/`W18` (rot) übergehen lassen,
   diese am Ostende des Multiplexers in `MCU_FREI` nach oben führen.
3. Ventilkabel in denselben Stapel, Kabelbinder.
4. Etage auflegen, verschrauben.
5. `W10` und `W11` von oben auf die Winkelleiste des Multiplexers, dann
   `W12`, `W16` und `W4` stecken und sichern — die Doppelkontakte zuletzt, jeden mit Zugtest.
6. 230-V-Kammer zuletzt bestücken: erst Wago L und N fertig klemmen, **dann**
   `-X7` setzen und die 3,3-V-Adern (`W16` grün, `W17` und `W18` rot) durch den oberen
   Giebelschlitz auflegen (10 mm abisoliert, kein blankes Ende außerhalb der
   Klemme, von den Netzadern weg fixiert). Kammerdeckel, Gehäusedeckel.
