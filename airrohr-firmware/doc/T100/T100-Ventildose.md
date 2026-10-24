# T100 — Ventil-Dose, Stand 10.10.2026

Gebaut nach Maltes Foto vom 10.10. Die erste Fassung ging von ½″-Gartenventilen
mit aufgesetzter Zylinderspule aus — das war falsch und hat ein Platzproblem
erfunden, das es nicht gibt.

**Modell:** `T100-Ventildose.3mf`, 61 Objekte, Hüllkörper mit den richtigen
Außenmaßen, jede Ader einzeln in ihrer Farbe.

## Koordinaten

An der Wand montiert gedacht, Ursprung in der Mitte der Rückwand unten:

| Achse | | |
|---|---|---|
| `x` | −75 … +75 | Breite 150 mm |
| `z` | 0 … 110 | Höhe, 0 = unten (Zulaufseite) |
| `y` | 0 … 70 | Tiefe, 0 = Rückwand an der Mauer |

## Die zehn Durchlässe und was durch sie geht

Festgelegt von Malte am 10.10. Je drei auf den beiden langen Seiten, je zwei
auf den Schmalseiten. Vier sind belegt, sechs behalten ihren Gummistopfen.

| Durchlass | was |
|---|---|
| **unten Mitte** | Wassereinlass, Gardena-Kupplung |
| **unten rechts** | Ventilkabel und beide LAN aus dem T100, im Schutzschlauch NW17 |
| **oben links** | Wasserauslass Bereich 1 |
| **oben Mitte** | Wasserauslass Bereich 2 |
| **links oben** (Schmalseite) | LAN 1 und LAN 2 wieder hinaus zu den Verteilerdosen |
| unten links · oben rechts · links unten · rechts unten · rechts oben | frei, Stopfen bleibt |

**Der Wasserweg:** von unten mittig in den Verteilerblock, durch beide Ventile,
aus jedem Ventil vorn heraus, dann im Bogen nach oben und durch die obere linke
bzw. mittlere Öffnung hinaus.

**Der Kabelweg:** alles kommt unten rechts herein. Das Ventilkabel endet an den
drei Wagos; die beiden LAN laufen an der Vorderkante durch die Dose und gehen
links oben wieder hinaus — durchgehend, ohne Klemmstelle.

## Was das Foto zeigt

| | |
|---|---|
| Ventile | **zwei flache Magnetventile mit U-förmigem Blechjoch**, direkt aneinander, keine Gartenventile |
| Montage | beide auf einem gemeinsamen **Messing-Verteilerblock** verschraubt, je zwei Kreuzschlitzschrauben |
| Elektrik | **zwei Flachstecker oben je Ventil**, rote und schwarze Litze schon konfektioniert, noch nicht angeschlossen |
| Zulauf | **unten mittig**, Gardena-Schnellkupplung auf einer Verschraubung durch die Dosenwand |
| Abgänge | im Foto **noch nicht montiert** — die unteren Stutzen links und rechts sind noch blind |
| Dose | graue Abzweigdose mit Schraubdomen in den vier Ecken und vorgeprägten Membranstutzen rundum |

## Maße

Aus dem Foto gemessen, mit der Dosenbreite 150 mm als Maßstab:

| | |
|---|---|
| ein Ventil, Breite | ~35 mm |
| beide zusammen | ~70 mm |
| Ventilhöhe mit Anschlusskopf | ~52 mm, mit Flachsteckern ~59 |
| Blechjoch, Breite | ~29 mm |
| Verteilerblock, Breite | ~70 mm |
| Gardena-Überwurf | ~29 mm |

**Die Tiefe ist aus der Aufsicht nicht zu messen** und mit 38 mm angenommen.
Ebenso Wandstärke 2,5 mm und Deckelhöhe 14 mm. Diese drei Werte stehen im
Skript beieinander und sind in je einer Zeile zu ersetzen.

## Platzbilanz — es geht bequem auf

Nutzraum innen **145 × 105 × 53,5 mm**:

| | |
|---|---|
| Luft über den Flachsteckern | 40,5 mm |
| Luft über den Wagos | 23,3 mm |
| Luft seitlich je Seite | 37,5 mm |
| Luft vor den Ventilen (Tiefe) | 11,5 mm |

Die drei Wagos 221-2413 liegen damit **oben über den Ventilen**, so wie der
Plan vom 05.10. es vorsieht: Elektrik oben, Wasser unten. In der ersten
Fassung mussten sie zwischen die Spulen ausweichen — das ist erledigt.

Die einzige knappe Richtung ist die **Tiefe**: 11,5 mm vor den Ventilkörpern,
und dieser Wert hängt an der angenommenen Ventiltiefe. Nachmessen.

## Verdrahtung im Modell

| Ader | Farbe | von | auf |
|---|---|---|---|
| `VALVE-1` | **rot** (seit 11.10., vorher braun) | Ventilkabel aus dem T100 | Wago Bereich 1 |
| `VALVE-2` | schwarz | dito | Wago Bereich 2 |
| `−12V` | blau | dito | Wago Rückleiter |
| Ventillitze links | rot | Flachstecker + | Wago Bereich 1 |
| Ventillitze rechts | rot | Flachstecker + | Wago Bereich 2 |
| Ventillitzen | schwarz | Flachstecker − | Wago Rückleiter, beide |

Beide Freilaufdioden 1N4007 sitzen an den Wagos, Kathode an der geschalteten
Klemme. LAN 1 und LAN 2 laufen durchgehend durch die Dose, ohne Klemmstelle.

## Warum die erste Datei nicht zu öffnen war

Die Objekt-IDs begannen bei 1 — und die 1 gehört dem `basematerials`-Block.
Zwei Ressourcen mit derselben `id` sind nach der 3MF-Spezifikation unzulässig;
Slicer weisen die Datei dann ohne verwertbare Meldung ab. Die Objekte zählen
jetzt ab 2, wie im T100-Modell auch.

Die neue Datei ist geprüft: Paketstruktur und ZIP-Prüfsumme in Ordnung,
62 Ressourcen-IDs ohne Dopplung, 61 Objekte mit 61 Build-Items, kein
Materialindex außerhalb der Palette, keine entarteten Dreiecke — und jedes
Mesh ist **geschlossen und einheitlich orientiert** (jede Kante genau zweimal,
gegenläufig).

## Offen

* **Ventiltiefe nachmessen** — davon hängen die 11,5 mm vor den Ventilen ab.
* **Wandstärke und Deckelhöhe** am Teil prüfen.
* **Wo genau der Auslass am Ventil sitzt.** Im Modell kommt er vorn aus dem
  Kunststoff-Unterteil — im Blechjoch darüber steckt die Spule, dort kann er
  nicht sein. Am Teil nachsehen.
* **Schlauchdurchmesser** der beiden Auslassbögen: im Modell 10 mm
  angenommen.
