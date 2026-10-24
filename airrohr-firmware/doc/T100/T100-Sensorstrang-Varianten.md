# T100 — Ein LAN-Kabel statt zwei? Prüfung vom 11.10.2026

Malte fragt: Wäre es für **höchstens vier** Bodenfeuchtesensoren nicht
sinnvoller, ein LAN-Kabel aus dem Hauptgehäuse zu führen und es erst in der
ersten Abzweigdose auf 1. OG und 2. OG aufzuteilen?

**Kurz: ja, wenn vier wirklich das Maximum bleibt — aber dann mit doppelt
geführter Masse und Versorgung, nicht mit einfacher.**

## Die drei Varianten

| | Stammkabel T100 → Dose 1. OG | Stich zum 2. OG |
|---|---|---|
| **A — heute** | zwei Kabel parallel, je 2 Signal + GND + 3V3 | — |
| **B — Vorschlag** | ein Kabel: 4 Signal + 1 GND + 1 × 3V3, 2 Adern frei | 2 Signal + GND + 3V3 |
| **C — Vorschlag, verbessert** | ein Kabel: 4 Signal + **2 GND** + **2 × 3V3**, alle 8 belegt | 2 Signal + GND + 3V3 |

## Elektrisch: der Masseversatz

Jeder Sensor zieht 5 mA. Der Strom aller Sensoren eines Zweigs fließt über
dessen Masseader zurück; der Spannungsabfall darauf verschiebt die Messung
direkt. AWG24 massiv hat 0,084 Ω/m, ein ADC-Zähler sind 3,12 mV.

Schlechtester Kanal (Sensor 3 oder 4), bei verschiedenen Streckenlängen:

| Stamm + Stich | A zwei Kabel | B ein Kabel, 1 × GND | C ein Kabel, 2 × GND |
|---|---|---|---|
| 8 m + 4 m | 10,1 mV (3,2 Z) | 16,8 mV (5,4 Z) | **10,1 mV (3,2 Z)** |
| 11,5 m + 4 m | 13,0 mV (4,2 Z) | 22,7 mV (7,3 Z) | **13,0 mV (4,2 Z)** |
| 15 m + 7 m | 18,5 mV (5,9 Z) | 31,1 mV (10,0 Z) | **18,5 mV (5,9 Z)** |
| 20 m + 10 m | 25,2 mV (8,1 Z) | 42,0 mV (13,5 Z) | **25,2 mV (8,1 Z)** |

**Variante B verdoppelt den Masseversatz** auf dem gemeinsamen Abschnitt —
vier Sensoren teilen sich eine Rückleitung statt zwei. **Variante C hebt das
exakt auf:** zwei parallele Adern halbieren den Widerstand, der doppelte Strom
gleicht sich damit aus. C steht bei jeder Länge genau da, wo A steht.

Alle drei Werte sind unkritisch — es ist ein **konstanter Offset**, den
Schritt 6 der Inbetriebnahme mitkalibriert, weil alle Sensoren dauernd
versorgt sind und der Multiplexer nur das Signal umschaltet. Selbst die
13,5 Zähler von B sind 1,3 % vom Vollausschlag.

## Was wirklich den Ausschlag gibt

**Für ein Stammkabel:**

* **Ein Kabel weniger auf der längsten Strecke** — 8 bis 20 m, je nach Weg.
* **Dünneres Bündel im Schutzschlauch:** ø 10,7 statt 13,5 mm. NW13 würde
  reichen statt NW17.
* **Mehr Luft in `CLMP_3K`:** Stapel 12,3 statt 19,1 mm von 21,3 mm Schlitzhöhe.
* Eine Kabeleinführung weniger am T100.

**Dagegen:**

* **Die Ausbaugrenze sinkt von acht auf sechs Sensoren** (B) bzw. auf **vier**
  (C, alle Adern belegt). Der Verdrahtungsplan sieht die Erweiterung auf vier
  Sensoren je Etage ausdrücklich vor: „blau und weiß-blau werden Signaladern [seit 24.10.: die weiß-gestreiften Reserveadern],
  Versorgung und Masse bleiben — nur Umklemmen, kein neues Kabel." Das wäre
  dahin.
* **Zwei zusätzliche Klemmstellen** im Signalweg von Sensor 3 und 4, in der
  Dose 1. OG. Elektrisch unkritisch (Wago < 1 mΩ), aber zwei Stellen mehr,
  an denen beim Bauen etwas schiefgehen kann.
* **Ein Schaden am Stammkabel legt alle vier Sensoren lahm**, nicht nur eine
  Etage.
* **Von vier Signalen hat nur noch eines seinen Paarpartner als Rückleiter.**
  Bei einem Gleichspannungssignal, alle 10 s gemessen und vierfach gemittelt,
  ist das zweitrangig — es war schon in der heutigen Fassung so.

## Masseschleife?

Der Verdrahtungsplan warnt: „Die Massen der beiden Kabel nirgends sonst
verbinden, insbesondere nicht auf den Balkonen, sonst läuft eine Schleife über
zwei Etagen." **Das bleibt bei B und C gewahrt** — die Aufteilung passiert an
genau einer Stelle, es entsteht ein Baum, kein Ring. Der Sternpunkt wandert
nur vom Multiplexer in die Dose 1. OG. Der Satz im Plan müsste dann heißen:
*genau einmal verbinden, nämlich dort.*

Bei C liegen zwei Masseadern parallel im selben Kabel — verdrillt und dicht
beieinander, die eingeschlossene Fläche ist verschwindend. Keine wirksame
Schleife.

## Nachtrag 11.10. — Regensensoren kommen später dazu

Malte: zunächst vier Bodenfeuchtesensoren, je zwei pro Etage. **Später aber
auch Regensensoren**, die zwei bis vier Leitungen brauchen könnten.

Damit kippt die Rechnung. Ein Regensensor mit Komparator und LED zieht rund
10 mA statt der 5 mA eines HW-390, und er braucht ein bis zwei zusätzliche
Signaladern — `AO`, bei Bedarf dazu `DO`. Versorgung und Masse teilt er sich
mit den vorhandenen.

**Der Multiplexer ist nicht die Grenze.** Er hat acht Kanäle, vier sind
belegt. Selbst zwei Regensensoren mit je `AO` und `DO` passen noch hinein:

| Ausbau | Signale | Multiplexer |
|---|---|---|
| heute | 4 | reicht |
| + 1 Regensensor (`AO`) | 5 | reicht |
| + 2 Regensensoren (je `AO`) | 6 | reicht |
| + 2 Regensensoren (`AO` und `DO`) | 8 | reicht, voll |

**Die Kabel sind die Grenze:**

| | freie Adern | trägt bis |
|---|---|---|
| **A** zwei Kabel | 4 je Kabel | 12 Signale — der Multiplexer ist zuerst voll |
| **B** ein Kabel, 1 × GND | 2 | **6 Signale** |
| **C** ein Kabel, 2 × GND | 0 | **4 Signale — kein Ausbau ohne neues Kabel** |

Und der Masseversatz beim Ausbau auf sechs Sensoren (vier Boden, zwei Regen):

| Stamm + Stich | A zwei Kabel | B ein Kabel |
|---|---|---|
| 8 m + 4 m | 20,2 mV (6,5 Z) | 33,6 mV (10,8 Z) |
| 11,5 m + 4 m | 26,1 mV (8,3 Z) | 45,4 mV (14,5 Z) |
| 15 m + 7 m | 37,0 mV (11,8 Z) | 62,2 mV (19,9 Z) |
| 20 m + 10 m | 50,5 mV (16,1 Z) | 84,1 mV (26,9 Z) |

Bei sechs Sensoren liegt B beim **Eineinhalbfachen** von A, und C ist
überhaupt nicht mehr dabei.

## Empfehlung

**Bei A bleiben — zwei Kabel.** Mit Regensensoren in Aussicht ist die Reserve
der Wert, nicht das gesparte Kabel.

Zwei Kabel tragen zusammen **zwölf** Signale; der Multiplexer mit seinen acht
Kanälen wird zuerst voll. Jede denkbare Erweiterung — ein Regensensor je
Etage, mit `AO` und `DO`, dazu ein dritter Bodenfeuchtesensor je Balkon —
geht dann durch Umklemmen in den Wagos, ohne ein Kabel zu ziehen. Genau das
sieht der Verdrahtungsplan vor, und genau das wäre bei einem Stammkabel
verloren.

Der Gewinn der Zusammenlegung wäre ein Kabel auf einer Strecke, die ohnehin
Leerrohr oder Schutzschlauch bekommt — acht bis zwanzig Meter CAT. Der
Verlust wäre, dass der erste Regensensor eine neue Leitung durch dieselbe
Strecke braucht. Die Rechnung geht nicht auf.

**Variante C scheidet aus**: alle acht Adern belegt, kein Ausbau ohne neues
Kabel. **Variante B ebenfalls**: ihre zwei freien Adern reichen für genau
zwei weitere Signale, und schon bei sechs Sensoren liegt ihr Masseversatz
beim Eineinhalbfachen von A.

**Wenn ein Stammkabel aus anderen Gründen doch sein muss** — etwa weil nur
ein Leerrohr zur Verfügung steht —, dann nicht mit einem CAT-Kabel, sondern
mit einem **12-adrigen Steuerkabel**: 8 Signale + 2 GND + 2 Versorgung. Das
trägt den vollen Multiplexer, hält den Masseversatz auf dem Stand von A und
spart trotzdem die zweite Leitung. Ein LiYY 12 × 0,14 hat rund ø 7 mm und
passt in dieselbe Verschraubung.

## Entschieden am 11.10.

**Es bleibt bei zwei LAN-Kabeln.** Am Kabelsatz ändert sich nichts.

Die wirklichen Streckenlängen stehen weiter auf „nachmessen" — sie ändern an
dieser Entscheidung nichts, weil die Reserve den Ausschlag gibt und nicht die
Länge.

**Was beim Nachrüsten eines Regensensors zu tun ist**, damit es später
nachlesbar ist: im betreffenden LAN-Kabel wird eine weiß-gestreifte Reserveader
(seit 24.10. sind alle gestreiften Adern Reserve, zuerst `weiß-blau`) zur
Signalader und geht auf einen freien Mux-Kanal (`Y4`…`Y7`); Versorgung und
Masse kommen aus den vorhandenen Wagos der Verteilerdose. Ein Eingangsfilter
am Mux ist seit dem 24.10. nicht mehr vorgesehen (kein Platz im T100) — die
Ader geht wie die anderen direkt auf den Mux-Kanal (Kabelplan, Nachtrag 24.10.).
