# T100 — Feldverdrahtung (Stand 15.12.2026, spät — Aufmaß aus Maltes Skizze)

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

Alles außerhalb der Elektronikbox: weißes dreiadriges Kabel, Ventil-Dose,
LAN-Kabel, Verteilerdosen und Sensoren. Für das Innere der Elektronikbox gilt
`T100-Netzliste.md` (Stand 24.10.); Wege und Höhen in der 3D-Ansicht
(nicht öffentlich)
und in `T100-Leitungswege.html` (dort noch die alte Lage der Dosen).
**Seit dem Aufmaß (§ 0) gelten die Längen dieses Dokuments; die 3D-Ansicht
zeigt seit 16.12. dieselben Lagen und Längen.** Gerechnet mit `T100-Laengen.py`.

> **Geändert am 20.12. abends (Malte):** Die Verteilerdosen sind
> Y-Verteiler mit je drei Einführungen; das Durchschleifen durch die Dose
> 1. OG entfällt. Das 1. OG zweigt im Ventilkasten über vier Wagos 221-412
> auf ein zweites LAN-Stück (4,2 m) ab, das mit dem Silikonschlauch 1. OG
> zur Dose 1. OG läuft; das Hauptkabel geht weiter zur Dose 2. OG. Lage,
> Höhen und Längen ab 20.12.: `T100-Projektstand.md` § 3.2 und § 6 und die
> 3D-Ansicht (nicht öffentlich); die Längen
> in diesem Dokument sind vom 15.12.

> **Geändert am 15.12. abends (Malte):** „Das LAN-Kabel läuft auf jeden Fall
> bis zur zweiten Etage hoch.“ Umgesetzt als **ein LAN-Kabel für beide
> Etagen**, in der Verteilerdose 1. OG **durchgeschleift** (nicht
> durchtrennt). Jede Etage hat eigene Masse- und Versorgungsader — damit passt
> die Belegung in der Elektronikbox 1:1 auf den gebauten Kabelsatz (`W17`,
> `W18`, Multiplexer Pos 9 und 11). Sollen es doch zwei Kabel werden
> (Entscheidung 11.10.), ändert sich an der Bestellung nichts.

> **Lage der Dosen, Malte 15.12. spät:** Elektronikbox **im 1. OG auf dem
> Balkon** an der Hauswand zwischen Steckdose und Hauskante, **auf gleicher
> Höhe wie die Ventil-Dose**. Ventil-Dose um die Ecke auf der **linken
> Seitenwand links neben dem Kabelkanal** (1,63 m hinter der Hauskante); der
> Vogelkasten hängt rechts vom Kanal, zur Hauskante hin. Der Kabelkanal ist das
> dünne Rohr vom Dachüberstand zur kleinen Dose auf dem Vordach; das Fallrohr
> sitzt viel weiter hinten links am Haus (Malte, 16.12.). **16.12.:** Der
> Gartenschlauch läuft von der Pumpe an der Hauswand entlang und auf dem
> Vordach an der Hauswand zum Y-Verbinder 13 mm **direkt links neben dem
> Kabelkanal**; ein Zweig zur Schlauchtrommel, einer am Kanal hoch zur
> Ventil-Dose. Auch beide Klarschläuche steigen **direkt links neben dem
> Kabelkanal** hoch. Maße in § 0.

Höhen über dem EG-Boden unter der Balkonecke: Balkonboden 1. OG **3,0 m** und
Kastenoberkante 1. OG **3,24 m** (gemessen) · Ventil-Dose und Elektronikbox
≈ 3,9 m (angenommen) · aus Fotos geschätzt (± 0,3 m): Verteilerdose 1. OG
≈ 3,5 m, Verteilerdose 2. OG ≈ 5,9 m, Kästen 2. OG 5,7…6,0 m.

```
Elektronikbox ──┬─ weißes dreiadriges Kabel ─┐  im Schutzschlauch NW17, ≈ 2,9 m:
 (Balkon 1. OG) └─ LAN-Kabel ────────────────┘  Tropfschlaufe, um die Hausecke,
                                             │  von unten in die Ventil-Dose
                                       Ventil-Dose ── 3 Wagos, 2 Dioden, Doppelventil
                                (am Kabelkanal) │  LAN-Kabel läuft durch, ohne Klemmstelle
                                             │  ≈ 2,8 m (durch die Dose, zurück zur Hausecke)
                               Verteilerdose 1. OG ── 1. OG: Sensor 1 (≈ 1 m), Sensor 2 (≈ 9,8 m)
                                             │  LAN-Kabel durchgeschleift, ≈ 12,5 m
                               Verteilerdose 2. OG ── 2. OG: Sensor 1 (≈ 1 m), Sensor 2 (5 m)
```

---

## 0. Aufmaß Balkon 1. OG (Skizze Malte, 15.12. spät)

Vom Garten aus gesehen; Hauskante = linke Hausecke.

| Maß | Wert | Bemerkung |
|---|---|---|
| Steckdose → Hauskante | **1,24 m** | an der Hauswand auf dem Balkon; bisher angenommen ≈ 1,2 m |
| Balkonboden → Steckdose | **0,30 m** | |
| Hauskante → Kabelkanal | **1,63 m** | linke Seitenwand; Ventil-Dose links daneben |
| Balkonboden über EG-Boden | **3,0 m** | direkt unter der Balkonecke; bisher geschätzt ≈ 2,9 m |
| Kastenoberkante über Balkonboden | **0,24 m** | Kastenoberkante 1. OG damit 3,24 m über EG-Boden |
| Boden Grundstück → Kastenoberkante 1. OG | **3,76 m** | der Garten liegt damit ≈ 0,5 m tiefer als der EG-Boden an der Ecke |
| Kastenreihe vorn | **15,30 m** | |
| Kastenreihe seitlich | **1,83 m** | links bemaßt, rechts gleich angenommen |
| Hauskante → Eingang Treibhaus | **≈ 11,24 m** | an der Seitenwand entlang; dort die Zisterne mit der Pumpe (in der Skizze „Regenrohr“) |

**Annahmen für die Rechnung:** Elektronikbox Mitte ≈ 0,74 m von der Hauskante
(≈ 0,5 m links der Steckdose, wie bisher). Ventil-Dose Mitte ≈ 1,74 m hinter
der Hauskante, 3 cm neben dem Kabelkanal. Beide Dosen ≈ 3,9 m über dem
EG-Boden (bisherige Höhe der Ventil-Dose am Vogelkasten) = **≈ 0,9 m über dem
Balkonboden**. Beide Klarschläuche steigen direkt links neben dem Kabelkanal
hoch (Malte 16.12.): der zum 2. OG bis unter die Traufe, der zum 1. OG bis
über den Vogelkasten; dann laufen sie waagerecht vor dem Kanal vorbei zur
Hauskante. Der Gartenschlauch läuft vom Eingang des Treibhauses an der
Hauswand entlang, am hinteren Ende des Vordachs hoch und auf dem Vordach an
der Hauswand bis zum Y direkt links neben dem Kabelkanal; von dort steigt er
am Kanal zum Zulauf der Ventil-Dose.

### Längen

| Leitung | Strecke | Länge | vorhanden |
|---|---|---|---|
| Netzleitung 230 V (neu in der Liste) | Elektronikbox → Steckdose, mit Schlaufe | ≈ 1,1 m außen | Zuleitung der Box — Länge prüfen |
| Schutzschlauch NW17 | Box unten → Tropfschlaufe → Hauskante → Seitenwand → Ventil-Dose unten rechts | ≈ 2,9 m | **nicht vorhanden** — neu: MOCNT Wellrohr weiß, 18 mm außen / 14,5 mm innen, 5 m (16.12.) |
| weißes dreiadriges Kabel | im NW17 + 0,4 m Anschluss | ≈ 3,3 m | 5 m |
| LAN-Kabel | Box → Ventil-Dose 2,9 · durch die Dose und zurück zur Verteilerdose 1. OG 2,8 · → Verteilerdose 2. OG 12,5 · Schlaufen 1,5 | ≈ 19,7 m | 25 m |
| Klarschlauch 10 mm | Ventil-Dose → 1. OG 3,3 · → Y 2. OG 8,4 · 2. OG 1,0 + 1,6 + 2,3 | ≈ 16,6 m | 2 × 10 m (+ 6 m) |
| 16-mm-Rohr | 1. OG 1,83 + 15,30 + 1,83 = 19,0 · 2. OG 0,8 + 5,1 + 0,7 | ≈ 25,5 m | 25 m + ≈ 3 m vorhanden (Malte 16.12.) |
| schwarzes dreiadriges Kabel | 1. OG Sensor 2 in der Balkonmitte 9,8 · übrige 0,3 + 0,8 + 5,1 | ≈ 16,1 m | 10 m + 10 m |
| Gartenschlauch ½″ | Eingang Treibhaus → an der Hauswand → auf dem Vordach an der Hauswand → Y 11,7 · Y → Ventil-Dose 1,8 · Y → Schlauchtrommel 3,0 | ≈ 16,6 m + Weg in der Zisterne | 20 m |

**Was sich gegenüber der 3D-Ansicht vom 15.12. abends ändert**

* **NW17 2,7 → 2,9 m, weißes Kabel 3,1 → 3,3 m, LAN 19,2 → 19,7 m:** Die
  Ventil-Dose sitzt nach Aufmaß ≈ 0,25 m weiter hinten, als die Fotoschätzung
  ergab.
* **Klarschlauch 16,0 → 16,6 m:** Die Leitung ins 1. OG wird 2,8 → 3,3 m.
* **16-mm-Rohr 1. OG 17,7 → 19,0 m:** Kästen auf beiden Seiten je 1,83 m,
  vorn 15,30 m. **16.12. (Malte):** keine dünnen Rohre; die Fensterkästen im
  2. OG (0,8 + 0,7 m) bekommen 16-mm-Rohr aus ≈ 3 m vorhandenem Rohr, die
  25-m-Rolle deckt 1. OG und Mittelbalkon (24,1 m). Die 10-m-Rolle entfällt.
* **Sensor 2 im 1. OG:** genau in der Balkonmitte (7,65 m ab dem linken
  Kastenende) ≈ 9,8 m — aus einer vollen 10-m-Rolle, sehr knapp. Bei ≈ 7 m ab
  dem linken Kastenende ≈ 9,2 m.
* **Gartenschlauch:** Die Pumpe steht in der Zisterne im Treibhaus. Vom
  Eingang an der Hauswand entlang und über das Vordach bis zum Y ≈ 11,7 m; für
  den Weg von der Zisterne zum Eingang bleiben von den 20 m ≈ 3,4 m.
* **Netzleitung neu:** ≈ 1,1 m außen. Rückt die Box 0,1 m näher an die
  Hauskante, wird die Netzleitung 0,1 m länger und NW17, weißes Kabel und LAN
  werden je 0,1 m kürzer.

**Offen dazu**

* **Höhe der Ventil-Dose festlegen** — gerechnet ≈ 0,9 m über dem
  Balkonboden, Box gleich hoch. Je 0,1 m tiefer: Netzleitung und Gartenschlauch
  zur Ventil-Dose 0,1 m kürzer, Klarschlauch zum 2. OG 0,1 m länger.
* **Kabelkanal und Vogelkasten** liegen zwischen Hauskante und Ventil-Dose.
  NW17, LAN-Kabel und Klarschlauch zum 1. OG kreuzen den Kanal vorn — NW17 und
  LAN unter dem Vogelkasten, der Klarschlauch darüber.
* **Rechte Seite der Kastenreihe** ist nicht bemaßt (1,83 m angenommen).
  Liegt dort kein Rohr, sind es im 1. OG 17,1 m statt 19,0 m.
* **Weg von der Zisterne zum Eingang des Treibhauses** messen.

---

## 1. Weißes dreiadriges Kabel — Elektronikbox → Ventil-Dose

**Vorhanden:** weißes Kabel **3 × 0,3 mm² (22 AWG)**, flexibel, Adern
rot/gelb/schwarz, 5 m (gekauft 08.10.). **Gebraucht ≈ 3,3 m** mit Anschlüssen
(Elektronikbox auf dem Balkon 1. OG, Ventil-Dose um die Ecke links vom
Kabelkanal) — die 5 m reichen. Spannungsabfall bei 3,3 m: ≈ 0,17 V mit einem
offenen Ventil, ≈ 0,25 V mit beiden — die Ventile ziehen bis 10,2 V sicher an.

**Schutzschlauch, ≈ 2,9 m:** ein gewelltes Kunststoffrohr (Wellrohr), weiß,
neu gekauft (16.12.): **MOCNT, 18 mm außen, 14,5 mm innen**, ungeschlitzt —
statt NW17 (21 außen), das erst im Januar käme. Darin laufen **nur das weiße
dreiadrige Kabel und das LAN-Kabel** (zusammen ≈ 12,3 mm, Füllgrad ≈ 36 %),
keine Wasserschläuche; beide zusammen durchziehen. Das LAN-Kabel ist
Verlegekabel ohne Stecker. Verschraubungen braucht es nicht: an der Box geht
der Schlauch durch den auf **ø 18** gebohrten Gummistopfen (die Kabelliste
nennt noch ø 21 für NW17), an der Ventil-Dose durch einen passend
aufgeschnittenen Membranstutzen. Elektronikbox und Ventil-Dose
sitzen auf gleicher Höhe. Damit kein Wasser durch den Schlauch in die Elektronik läuft:
an **beiden** Dosen **von unten** einführen, dazwischen ≈ 20 cm durchhängen
lassen und am tiefsten Punkt ein kleines Ablaufloch; die gebohrte Einführung
oben links an der Box mit einem ungebohrten Stopfen schließen. Weg: Box unten
→ Hauskante → an der Seitenwand unter dem Vogelkasten durch und vorn über den
Kabelkanal → Ventil-Dose unten rechts.

| Ader | Funktion | Elektronikbox | Ventil-Dose |
|---|---|---|---|
| rot | Ventil Bereich 1 = 1. OG | Relais `NO1` | Wago Bereich 1 |
| schwarz | Ventil Bereich 2 = 2. OG | Relais `NO2` | Wago Bereich 2 |
| gelb | 12 V minus, gemeinsamer Rückleiter | Minusschraube 12-V-Netzteil | Wago Rückleiter |

> Vorschlag — am Bau bestätigen und an beiden Enden gleich klemmen. In der
> Elektronikbox ist gelb sonst +12 V: das Kabelende beschriften.

### Ventil-Dose innen

| Wago | Leiter | Pole |
|---|---|---|
| Bereich 1 | Kabelader rot · rote Litze Ventil 1 · **Kathode** Diode 1 | 3 → 221-413 |
| Bereich 2 | Kabelader schwarz · rote Litze Ventil 2 · **Kathode** Diode 2 | 3 → 221-413 |
| Rückleiter | Kabelader gelb · beide schwarzen Ventillitzen · **Anoden** beider Dioden | **5 → 221-415** |

* Freilaufdiode 1N4007, je Spule eine: **Ring (Kathode) an die geschaltete
  Klemme**, Anode an den Rückleiter. Falsch herum schließt sie die 12 V kurz,
  sobald das Relais anzieht.
* Wagos und Dioden oben in der Dose, Wasserführung darunter, Ablaufbohrung
  ø 3…4 am tiefsten Punkt.

---

## 2. LAN-Kabel — ein Kabel für beide Etagen

**Vorhanden:** Cat 6 FTP Verlegekabel, 23 AWG massiv, weiß, 25 m (gekauft
08.10.). Außen-ø nachmessen: **≤ 6,8 mm** für die Klemme in der
Elektronikbox (mit nur noch einem LAN-Kabel ist dort reichlich Platz). Es ist
ein Innenkabel: wo es draußen in der Sonne liegt, in UV-beständiges Wellrohr.
Tropfschlaufe vor jeder Dose.

**Schirm (FTP):** Folie und Beidraht an allen Enden und im Fenster im
Ventilkasten zurückschneiden und isolieren, nicht auf GND legen. Nur
wenn Schritt 8b der Inbetriebnahme unruhige Rohwerte zeigt, den Beidraht in
der Elektronikbox einseitig auf GND legen.

### Belegung — einfarbig = 1. OG, weiß-gestreift = 2. OG

| Ader | Funktion | Elektronikbox | Verteilerdose 1. OG (über das zweite LAN-Stück) | Verteilerdose 2. OG |
|---|---|---|---|---|
| **blau** | Signal 1. OG Sensor 1 | Multiplexer `Y0` | endet: Wago Signal 1 | — |
| **grün** | Signal 1. OG Sensor 2 | Multiplexer `Y1` | endet: Wago Signal 2 | — |
| **braun** | GND 1. OG | Multiplexer `GND` (untere Reihe Pos 9) | endet: Wago GND | — |
| **orange** | +3,3 V 1. OG | rote Zuleitung `W17` → Wago 3,3 V (230-V-Kammer) | endet: Wago +3,3 V | — |
| **weiß-blau** | Signal 2. OG Sensor 1 | Multiplexer `Y2` | läuft durch | Wago Signal 1 |
| **weiß-grün** | Signal 2. OG Sensor 2 | Multiplexer `Y3` | läuft durch | Wago Signal 2 |
| **weiß-braun** | GND 2. OG | Multiplexer `VEE` (Pos 11) | läuft durch | Wago GND |
| **weiß-orange** | +3,3 V 2. OG | rote Zuleitung `W18` → Wago 3,3 V | läuft durch | Wago +3,3 V |

* **Kanalreihenfolge ist zwingend:** 1. OG auf `Y0`/`Y1`, 2. OG auf
  `Y2`/`Y3` (Firmware-Einstellung `2;2`).
* **Abzweig im Ventilkasten (seit 20.12. abends):** Mantel des Hauptkabels
  im Ventilkasten auf ≈ 10 cm öffnen, nur blau, grün, braun und orange
  schneiden; die Enden von der Box her über vier Wagos 221-412 auf dieselben
  Farben des zweiten LAN-Stücks zur Dose 1. OG, die Enden zum 2. OG kurz
  abschneiden und isolieren. Die weiß-gestreiften Adern bleiben ganz — für
  das 2. OG gibt es keine Klemmstelle im 1. OG.
* Die Massen der Etagen nur in der Elektronikbox verbinden, nie auf den
  Balkonen.
* **Keine freie Ader mehr.** Ein späterer Regensensor braucht eine Ader:
  dann im 1. OG braun und weiß-braun zusammenlegen (eine Masse für beide
  Etagen) und die freigewordene Ader nutzen — Umklemmen, kein neues Kabel.

### Längen

| Strecke | Kabel | Länge |
|---|---|---|
| Elektronikbox → Ventil-Dose (im NW17) | LAN-Kabel | ≈ 2,9 m |
| durch die Ventil-Dose, links oben hinaus, zurück zur Hausecke und zur Verteilerdose 1. OG | LAN-Kabel | ≈ 2,8 m |
| Verteilerdose 1. OG → Verteilerdose 2. OG (an der Hausecke hoch, unter der Blende mit dem Klarschlauch 5 m waagerecht) | LAN-Kabel | ≈ 12,5 m |
| Schlaufen, Einführungen | LAN-Kabel | ≈ 1,5 m |
| **Summe LAN** | | **≈ 19,7 m von 25 m** — ≈ 5 m Rest. Kürzer: direkt von der Elektronikbox zur Verteilerdose 1. OG (≈ 1 m) statt ≈ 5,7 m über die Ventil-Dose |
| Verteilerdose 1. OG → Sensor 1 | schwarz dreiadrig | ≈ 0,3 m (bis 1 m) |
| Verteilerdose 1. OG → Sensor 2 (Mitte Balkon) | schwarz dreiadrig | ≈ 9,8 m genau in der Mitte (7,65 m ab linkem Kastenende) · ≈ 9,2 m bei 7 m |
| Verteilerdose 2. OG → Sensor 1 (Mittelbalkon) | schwarz dreiadrig | ≈ 0,8 m (bis 1 m) |
| Verteilerdose 2. OG → Sensor 2 (linker Fensterkasten) | schwarz dreiadrig | ≈ 5,1 m |
| **Summe schwarz** | | **≈ 16,1 m** — 10 m vorhanden, 10 m bestellt; Sensor 2 im 1. OG aus einer vollen Rolle |

---

## 3. Verteilerdosen — eine je Balkon, beim Sensor 1

Vorhanden: **Y-Verteiler mit je drei Einführungen** (Malte 20.12.).
1. OG: zweites LAN-Stück, B1, B2; 2. OG: Hauptkabel, B3, B4. Keine
Verschraubung nach oben (die Y-Form am besten liegend), vor jeder eine
Tropfschlaufe.

| Wago | LAN 1. OG (zweites Stück) / 2. OG (Hauptkabel) | Sensor 1 | Sensor 2 |
|---|---|---|---|
| +3,3 V — 221-413 | orange / weiß-orange | rot | rot |
| GND — 221-413 | braun / weiß-braun | schwarz | schwarz |
| Signal 1 — 221-412 | blau / weiß-blau | gelb | — |
| Signal 2 — 221-412 | grün / weiß-grün | — | gelb |

**Sensorkabel:** schwarzes Kabel 3 × 0,5 mm² (20 AWG), flexibel, Adern
rot/gelb/schwarz — alle vier Sensorleitungen schwarz (entschieden 15.12.):
flexibel und auf der dunklen Erde unauffällig. **rot = +3,3 V, schwarz = GND,
gelb = Signal**, wie die Litzen am Sensor selbst. Am Sensor den Stecker
abschneiden, das Kabel direkt anlöten, Kopf mit Schrumpfschlauch mit
Innenkleber und etwas Silikon abdichten.

---

## 4. Prüfen beim Anschließen

Die Schritte stehen im `T100-Verdrahtungsplan.md`, § 11:

* Schritt 6 — jeden Sensor einzeln anfassen: stimmt die Etage (`Y0`/`Y1`
  = 1. OG)?
* Schritt 7 — Bereich 1 und 2 von Hand öffnen: Klacken, Pumpe läuft an,
  Wasser kommt am richtigen Balkon.
* Schritt 7a — Dichtprobe unter Druck, bevor der Deckel der Ventil-Dose
  zugeht. Die Pumpe läuft bei jeder Entnahme an, also auch bei einem Leck.
* Schritt 8b — Rohwerte bei offenem Ventil.

## Pumpe

Gardena Regenfasspumpe 4700/2 inox automatic: höchstens 4700 l/h und
2,3 bar, startet bei Wasserentnahme und stoppt danach, Regulierventil für
den Durchfluss. Die Pumpe steht in der Zisterne im Treibhaus, dessen Eingang
≈ 11,2 m hinter der Hauskante liegt. Zuleitung von dort an der Hauswand
entlang, am hinteren Ende des Vordachs hoch und auf dem Vordach an der
Hauswand zum Y-Verbinder 13 mm direkt links neben dem Kabelkanal (≈ 11,7 m ab
Eingang Treibhaus), von dort zur Schlauchtrommel (≈ 3,0 m) und 1,8 m am Kanal
hoch zum Zulauf der Ventil-Dose. Der Weg von der Zisterne zum Eingang ist
nicht gemessen; die 20-m-Rolle lässt dafür ≈ 3,4 m. Die Relais schalten nur
die Ventile. Beim ersten Gießtest
darauf achten, ob die Pumpe bei der kleinen Tropfmenge in kurzen Abständen
an- und ausgeht.
