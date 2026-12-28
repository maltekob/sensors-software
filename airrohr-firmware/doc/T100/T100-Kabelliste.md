# T100 — Kabel- und Konfektionierungsliste (Stand 24.10.2026 abends — LAN-Farben neu, Abgleich mit dem Foto; nachgezogen 22.12.2026: ein LAN-Kabel)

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

> **Stand 22.12.2026 — gilt vor allem Älteren unten.** Gebaut und am 21.12.
> mit der Tischprobe geprüft ist:
> * **Ein LAN-Kabel statt zwei** („LAN-Kabel zum 2. OG“, Cat6, für außen
>   zertifiziert): aus der Box im Wellrohr bis in den Ventilkasten; dort gehen
>   orange, braun, blau, grün über vier Wagos 221-412 auf ein **zweites
>   LAN-Stück** (4,2 m) zur Verteilerdose 1. OG, die weiß-gestreiften Adern
>   laufen ohne Klemmstelle weiter zur Dose 2. OG. Die Kurzzeichen `W7`/`W8`
>   stehen unten noch für die beiden Etagen; beide sind jetzt Adern desselben
>   Kabels (§ 3).
> * **`W17`/`W18` entfallen.** Orange (1. OG) und weiß-orange (2. OG) gehen
>   ohne Lötstelle direkt auf `-X7` Pol 2 und 3, etwa **15 cm** ab `CLMP_3K`.
> * **Unten am Multiplexer ein 8-poliges Gehäuse über Pos 4…11** statt 5 + 2;
>   elf Gehäuse statt zwölf.
> * **Wellrohr 18 mm** statt Schutzschlauch NW17; Stopfen links oben auf
>   ø 15–16 gebohrt, ein zweiter als Reserve. Im Wellrohr nur LAN-Kabel und
>   Ventilkabel (zwei statt drei Kabel).
> * Ventil-Dose = **Ventilkasten**; Wagos dort Bereich 1 und 2 je 221-413,
>   Rückleiter 221-415, Abzweig 1. OG 4 × 221-412. Verteilerdosen sind
>   Y-Verteiler mit drei Einführungen, je 2 × 221-413 und 2 × 221-412.
>
> Ader für Ader: `T100-Netzliste.md`, Nachtrag 21.12. Stand und Arbeitsplan:
> `T100-Projektstand.md`.

> **Geändert am 24.10., abends:** LAN-Kabel GND **braun**, +3,3 V **orange**,
> Signale **blau** (Sensor A) und **grün** (Sensor B), weiß-gestreift = Reserve.
> In der T100 sind die Zuleitungen zu `-X7` **rot** (neu `W17`/`W18`), die
> Speisung `W16` ist **grün** (wie gebaut). `-X7` ist ein Wago 221, **3-polig**,
> in der **230-V-Kammer** (Pol 1 `W16`, Pol 2 `W17`, Pol 3 `W18`), ohne
> Isolierschlauch. Am Relais liegt die Einspeisung an `COM2`.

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

## Die elf Steckergehäuse auf einen Blick

**Höchstens fünf Pole je Gehäuse** (festgelegt am 10.10.), damit sich jedes mit
zwei Fingern gerade ansetzen lässt. **Ausnahme seit 21.12.:** unten am
Multiplexer ein 8-poliges über Pos 4…11 — nur sechs Kammern belegt, bündig an
der Platinenkante, kann nicht versetzt gesteckt werden. Gebraucht werden
3 × 2-polig, 1 × 3-polig, 6 × 4-polig, 1 × 8-polig.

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
| **8** | Multiplexer, untere Reihe | 4…11 | Y4 leer · Y3 Y2 Y1 Y0 · GND · VCC leer · VEE — die vier Bodensensoren und die Massen 1. und 2. OG (seit 21.12.) |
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
| ~~`W17`~~ | 3,3-V-Zuleitung LAN 1. OG | — | — | — | — | **entfällt (21.12.)** — die orange LAN-Ader geht direkt auf `-X7` Pol 2 (§ 3) |
| ~~`W18`~~ | 3,3-V-Zuleitung LAN 2. OG | — | — | — | — | **entfällt (21.12.)** — die weiß-orange LAN-Ader geht direkt auf `-X7` Pol 3 |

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

**Seit 20.12. sind es zwei Kabel:** das LAN-Kabel zum 2. OG (ø 6,8) und das
Ventilkabel (ø 5,5) liegen **senkrecht übereinander** in `CLMP_3K`: Schlitz
7,6 mm breit, nutzbar von z 8,0 bis 29,3 = 21,3 mm; Stapel 12,3 mm. Bis zum
20.12. waren es drei Kabel (6,8 + 6,8 + 5,5 = 19,1 mm).

**Beide gehen durch dieselbe Öffnung** — die obere linke Gummitülle bei
(−64,3 / +17), direkt vor der Klemme (Entscheidung 04.10., bestätigt 20.12.).

**Außerhalb der Dose laufen sie im Wellrohr 18 mm** (weiß, innen 14,5 mm) bis
in den Ventilkasten (Stand 20.12.; bis dahin war ein Schutzschlauch NW17
geplant). Der **Gummistopfen links oben ist auf ø 15–16 gebohrt** (Rillengrund
des Wellrohrs ≈ 15 mm), ein zweiter als Reserve; das Wellrohr wird am
Einbauort mit etwas Spülmittelwasser eingedreht und rastet in einer Rille
ein. Außen biegt es gleich nach unten, eine Kopp-Klemmschelle M20 hält es
3–5 cm unter der Einführung. Das Ventilkabel braucht keine UV-Festigkeit.

| Kabel | Bezeichnung | von | nach | Typ | Länge |
|---|---|---|---|---|---|
| `W6` | **Ventilkabel** (weiß) | Relais `NO1` (rot, Bereich 1. OG), `NO2` (schwarz, Bereich 2. OG), Minusschraube von `-T1` (gelb, 12 V minus) — so gebaut, Stand 20.12. | **Ventilkasten** — die freien Plätze der Wagos Bereich 1, Bereich 2 und Rückleiter | 3 × 0,3 mm² weiß (5 m vorhanden), Aderendhülsen 0,34 mm² am Relais, im Wellrohr | ≈ 2,85 m im Wellrohr + Anschlüsse ≈ 3,3 m |
| `W7` + `W8` | **LAN-Kabel zum 2. OG** | `CLMP_3K` → Multiplexer `Y0`…`Y3`, `GND`, `VEE` und `-X7` Pol 2/3 (Aderbelegung unten) | Ventilkasten (Abzweig 1. OG), dann Verteilerdose **2. OG** | Cat6 massiv, für außen zertifiziert; im Wellrohr bis in den Ventilkasten, danach mit dem Silikonschlauch 2. OG | ≈ 14,6 m mit Anschlüssen |
| — | **Zweites LAN-Stück** | Ventilkasten, Abzweig-Wagos (orange, braun, blau, grün) | Verteilerdose **1. OG** | aus derselben Rolle, weiß-gestreifte Adern und Schirm am Abzweig kurz und isoliert | 4,2 m geschnitten, ≈ 3,4 m gebraucht |
| `W20`…`W23` | **Sensorleitungen**, 4 × | Verteilerdose (je 2) | je ein HW-390 | 3-adrig, flexibel, ≤ 2 m | ≤ 2 m |

**Aderbelegung des LAN-Kabels** (seit 20.12. ein Kabel für beide Etagen;
die einfarbigen Adern gehören zum 1. OG, die weiß-gestreiften zum 2. OG):

| Ader | Funktion | Abschluss in der Box | weiter |
|---|---|---|---|
| **blau** | Signal Sensor 1. OG links | Dupont-Kontakt → Multiplexer `Y0` (Pos 8) | Abzweig im Ventilkasten → zweites LAN-Stück → Dose 1. OG |
| **grün** | Signal Sensor 1. OG Mitte | Dupont-Kontakt → `Y1` (Pos 7) | wie blau |
| **braun** | Masse 1. OG | Dupont-Kontakt → `GND` (Pos 9) | wie blau |
| **orange** | +3,3 V 1. OG | direkt in `-X7` Pol 2, 11 mm abisoliert, ≈ 15 cm ab `CLMP_3K` | wie blau |
| **weiß-blau** | Signal Sensor Mittelbalkon | Dupont-Kontakt → `Y2` (Pos 6) | ohne Klemmstelle → Dose 2. OG |
| **weiß-grün** | Signal Sensor Fensterkasten links | Dupont-Kontakt → `Y3` (Pos 5) | wie weiß-blau |
| **weiß-braun** | Masse 2. OG | Dupont-Kontakt → `VEE` (Pos 11) | wie weiß-blau |
| **weiß-orange** | +3,3 V 2. OG | direkt in `-X7` Pol 3, wie orange | wie weiß-blau |

Am Box-Ende ab `CLMP_3K` etwa 15 cm Mantel ab; die sechs Adern zum
Multiplexer auf 60…75 mm kürzen, erst an den Platz legen, dann abschneiden.
Schirm (Folie und Beidraht) zurückschneiden und isolieren, nicht an Masse.
Im Ventilkasten den Mantel ≈ 10 cm öffnen, die einfarbigen Adern durchschneiden:
die Enden von der Box her in die Abzweig-Wagos (Farbe auf Farbe mit dem
zweiten LAN-Stück), die Enden zum 2. OG kurz und isoliert.

**Entschieden am 03.10.:** die vier Signaladern sind AWG24 massiv und werden
**ohne Zwischenklemme direkt in die Dupont-Kontakte** der unteren Mux-Reihe
gecrimpt — für vier weitere Mini-Wagos ist unter der Etage kein Platz. Sie
dürfen dort nicht als Hebel wirken: Kabelbinder unmittelbar hinter der
Klemme, je Ader rund 20 mm lose Serviceschleife, Isolationskrimpung
sorgfältig schließen, jeden Kontakt einzeln ziehen, beim Ausbau am Gehäuse
ziehen. Die Versorgung beider Etagen geht seit dem 21.12. **direkt** auf den
Wago `-X7` in der 230-V-Kammer (orange Pol 2, weiß-orange Pol 3, kleine
Schlaufe, von den Netzadern weg festgelegt); die Masseadern gehen direkt auf
`GND` und `VEE` der unteren Mux-Reihe.

**In den Verteilerdosen (Stand 20.12.):** die Sensorkabel sind schwarz mit
den Adern **rot +3,3 V, schwarz GND, gelb Signal**. Dose 1. OG: orange (LAN)
und 2 × rot auf +3,3 V, braun (LAN) und 2 × schwarz auf GND, blau bzw. grün
(LAN) und gelb auf das Signal. Dose 2. OG ebenso mit weiß-orange, weiß-braun,
weiß-blau, weiß-grün.

**Kanalreihenfolge ist zwingend:** 1. OG auf `Y0`/`Y1`, 2. OG auf
`Y2`/`Y3`. Vertauscht gießt Bereich 1 nach der Feuchte von Bereich 2.
Geprüft in der Tischprobe am 21.12.: jeder Sensor am richtigen Kanal.

---

## 4. Klemmstellen — was dazugehört

| Stück | Typ | wofür | Ort |
|---|---|---|---|
| 2 | Wago 3-polig | L und N | 230-V-Kammer, Halter vorhanden |
| 1 | Wago **221, 3-polig** (`-X7`) | 3,3 V: `W16` Pol 1 (grün), LAN orange Pol 2, LAN weiß-orange Pol 3 (seit 21.12. direkt); kein Isolierschlauch | **230-V-Kammer**, wie im 3D-Modell |
| 4 | Wago 221-413 | 3,3 V und GND je Verteilerdose (LAN-Ader + 2 Sensoren) | Verteilerdose 1. OG und 2. OG |
| 4 | Wago 221-412 | Signalader je Sensor (LAN-Ader + gelb) — `-X13`…`-X16` | Verteilerdosen |
| 4 | Wago 221-412 | Abzweig 1. OG: orange, braun, blau, grün auf das zweite LAN-Stück | Ventilkasten, innen an der rechten Wand |
| 3 | Wago 221-413 (2) und 221-415 (1) | Ventil Bereich 1, Bereich 2, Rückleiter, mit den Freilaufdioden | Ventilkasten, oben in der Mitte |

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
| 1 | Dupont-Gehäuse **8-polig** — Mux unten Pos 4…11 (seit 21.12., statt 5-polig + 2-polig) |
| 6 | Dupont-Gehäuse **4-polig** — `D`-Leiste Pos 4…7 und 8…11, Mux oben Pos 1…4 und 5…8, Relais-Steuerleiste, BME280 |
| 1 | Dupont-Gehäuse **3-polig** — `D`-Leiste Pos 1…3 |
| 3 | Dupont-Gehäuse **2-polig** — `D`-Leiste 14/15, `A0`-Leiste 1/2 und 14/15 |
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
| 1 | **Ersatz-Multiplexer WCMCU-4051** — vorhanden, aber nicht bestückt; wird nicht vorbereitet (Malte 21.12.) |
| — | Gummistopfen der Dose: links oben **auf ø 15–16 gebohrt** für das Wellrohr (seit 21.12., statt ø 21 für NW17), ein zweiter gebohrt als Reserve; die Stopfen unten bleiben zu (dahinter Abluftrohr und Sensor) — siehe Verdrahtungsplan § 8 |
| — | Schrumpfschlauch mit Innenkleber, Kabelbinder, Etiketten, Heißkleber |
| 3 | Wago für den **Ventilkasten**: 2 × 221-413 (Bereich 1, Bereich 2), 1 × 221-415 (Rückleiter) — eingebaut 20.12. |
| 4 | Wago 221-412 für den **Abzweig 1. OG** im Ventilkasten |
| 1 | Wago 221, **3-polig**, für `-X7` — in der **230-V-Kammer** |
| ~~0,5 m~~ | ~~Litze rot — `W17`, `W18`~~ — **entfällt (21.12.)** |
| 1 | **Ventilkasten**, Öffnungen oben und unten je drei, links und rechts je zwei: Silikonschlauch 1. OG oben links, 2. OG oben rechts, LAN-Kabel zum 2. OG rechts oben, zweites LAN-Stück unten links, Wellrohr unten rechts, Zulauf unten Mitte; Ablaufloch ø 3…4 oder Spalt am Zulauf |
| 5 m | **Wellrohr 18 mm** weiß (2,7 m Box–Ventilkasten, 1,15 m Hülle für das Sensorkabel zum Fensterkasten links); geliefert an den Einbauort. Der Schutzschlauch NW17 entfällt |
| — | Membranen am Ventilkasten mit dem Cutter klein öffnen, keine Verschraubungen |
| — | Wagos nach § 4 |

---

## 6. Reihenfolge beim Konfektionieren

1. **Zuerst `W13` (C) und `W14` (D)**, denn sie liegen unter der Etage und sind danach nicht
   mehr zugänglich. Erst stecken, dann die Etage aufschrauben.
2. LAN-Kabel zum 2. OG durch den gebohrten Stopfen links oben, in `CLMP_3K`
   einlegen, ab der Klemme etwa 15 cm Mantel ab; die sechs Adern zum
   Multiplexer auf Länge lassen, crimpen und an dessen **untere Reihe stecken**
   (ein 8-poliges Gehäuse über Pos 4…11) — das geht nur, solange die Etage ab
   ist (Kabelplan § 9). Orange und weiß-orange am Ostende des Multiplexers in
   `MCU_FREI` nach oben führen, zum oberen Giebelschlitz.
3. Ventilkabel durch denselben Stopfen, in der Klemme unter das LAN-Kabel,
   Kabelbinder durch die Rippen.
4. Etage auflegen, verschrauben.
5. `W10` und `W11` von oben auf die Winkelleiste des Multiplexers, dann
   `W12`, `W16` und `W4` stecken und sichern — die Doppelkontakte zuletzt, jeden mit Zugtest.
6. 230-V-Kammer zuletzt bestücken: erst Wago L und N fertig klemmen, **dann**
   `-X7` setzen und die 3,3-V-Adern (`W16` grün, LAN orange und weiß-orange)
   durch den oberen Giebelschlitz auflegen (11 mm abisoliert, kein blankes Ende
   außerhalb der Klemme, kleine Schlaufe, von den Netzadern weg fixiert). Vorher
   Netzstecker ziehen. Kammerdeckel, Gehäusedeckel.
7. Ventilkasten: Freilaufdioden und Wagos (oben in der Mitte), Abzweig-Wagos
   (innen an der rechten Wand), zweites LAN-Stück unten links herein. Am
   Einbauort Wellrohr über beide Kabel, Abzweig im Ventilkasten anschließen
   (Farbe auf Farbe). Ablauf und Längen: `T100-Projektstand.md`,
   Werkstatt-Zeichnungen 2 bis 5 in der 3D-Ansicht.
