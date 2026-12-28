# T100 — Ventil-Dose, Stand 15.12.2026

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

Gebaut nach Maltes Foto vom 10.10. Die erste Fassung ging von ½″-Gartenventilen
mit aufgesetzter Zylinderspule aus — das war falsch und hat ein Platzproblem
erfunden, das es nicht gibt.

> **Geändert am 15.12.:** Begriffe — das Kabel aus der Elektronikbox heißt
> jetzt **weißes dreiadriges Kabel** (in den Oktober-Plänen „Ventilkabel“),
> die beiden Sensorkabel **LAN-Kabel 1. OG** und **LAN-Kabel 2. OG**. Neu:
> Wago-Polzahl am Rückleiter, Pumpe und Druck, Ventilabgang 10 mm.
> Verdrahtung außerhalb der Dose: `T100-Feldverdrahtung.md`.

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
| **unten rechts** | weißes dreiadriges Kabel und beide LAN-Kabel aus der Elektronikbox, im Schutzschlauch NW17 |
| **oben links** | Wasserauslass Bereich 1 (1. OG) |
| **oben Mitte** | Wasserauslass Bereich 2 (2. OG) |
| **links oben** (Schmalseite) | LAN-Kabel 1. OG und 2. OG wieder hinaus zu den Verteilerdosen |
| unten links · oben rechts · links unten · rechts unten · rechts oben | frei, Stopfen bleibt |

**Der Wasserweg:** von unten mittig in den Verteilerblock, durch beide Ventile,
aus jedem Ventil vorn heraus, dann im Bogen nach oben und durch die obere linke
bzw. mittlere Öffnung hinaus.

**Der Kabelweg:** alles kommt unten rechts herein. Das weiße dreiadrige Kabel
endet an den drei Wagos; die beiden LAN-Kabel laufen an der Vorderkante durch
die Dose und gehen links oben wieder hinaus — durchgehend, ohne Klemmstelle.

## Was das Foto zeigt

| | |
|---|---|
| Ventile | **zwei flache Magnetventile mit U-förmigem Blechjoch**, direkt aneinander, keine Gartenventile |
| Montage | beide auf einem gemeinsamen **Messing-Verteilerblock** verschraubt, je zwei Kreuzschlitzschrauben |
| Elektrik | **zwei Flachstecker oben je Ventil**, rote und schwarze Litze schon konfektioniert, noch nicht angeschlossen |
| Zulauf | **unten mittig**, Gardena-Schnellkupplung auf einer Verschraubung durch die Dosenwand |
| Abgänge | im Foto **noch nicht montiert** — die unteren Stutzen links und rechts sind noch blind |
| Dose | graue Abzweigdose mit Schraubdomen in den vier Ecken und vorgeprägten Membranstutzen rundum |

Foto vom 14.11. (Aufbau aktuell): das weiße dreiadrige Kabel zeigt die Adern
**rot, gelb und schwarz** — die Pläne nennen rot, schwarz und blau.
**Freilaufdioden sind nicht zu sehen.**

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

Die drei Wagos liegen damit **oben über den Ventilen**, so wie der Plan vom
05.10. es vorsieht: Elektrik oben, Wasser unten.

Die einzige knappe Richtung ist die **Tiefe**: 11,5 mm vor den Ventilkörpern,
und dieser Wert hängt an der angenommenen Ventiltiefe. Nachmessen.

## Verdrahtung

| Ader | Farbe (Plan) | von | auf |
|---|---|---|---|
| Ventil Bereich 1 | **rot** | weißes dreiadriges Kabel | Wago Bereich 1 |
| Ventil Bereich 2 | schwarz | dito | Wago Bereich 2 |
| 12 V minus | blau | dito | Wago Rückleiter |
| Ventillitze links | rot | Flachstecker + | Wago Bereich 1 |
| Ventillitze rechts | rot | Flachstecker + | Wago Bereich 2 |
| Ventillitzen | schwarz | Flachstecker − | Wago Rückleiter, beide |
| Diode 1 / Diode 2, Kathode (Ring) | — | 1N4007 | Wago Bereich 1 / Bereich 2 |
| Diode 1 und 2, Anode | — | 1N4007 | Wago Rückleiter |

**Polzahl:** Bereich 1 und Bereich 2 führen je drei Leiter (3-polig reicht),
der **Rückleiter fünf** — Kabelader, zwei Ventillitzen, zwei Diodenanoden.
Dort also einen **Wago 221-415** (5-polig). Die Oktober-Pläne nennen
„221-2413“; gemeint ist die Baureihe 221.

Diode falsch herum schließt die 12 V kurz, sobald das Relais anzieht: Ring
immer zur geschalteten Klemme.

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

## Wasserleitungen zu den Balkonen (entschieden 14.12.2026)

Malte am 14.12.: **zwischen den Balkonen aus optischen Gründen
Silikonschlauch, auf den Blumenkästen das 16-mm-Wasserrohr.**

* **Lage (Malte, 15.12. spät):** linke Seitenwand, links neben dem
  Kabelkanal (1,63 m hinter der Hauskante), ≈ 3,9 m über dem EG-Boden; die
  Elektronikbox auf dem Balkon sitzt gleich hoch. Der Gartenschlauch kommt an
  der Hauswand entlang über das Vordach zum Y-Verbinder 13 mm direkt links
  neben dem Kabelkanal und steigt von dort am Kanal zum Zulauf. **Beide
  Klarschläuche steigen direkt links neben dem Kabelkanal hoch** (Malte
  16.12.) — der zum 2. OG bis unter die Traufe, der zum 1. OG bis über den
  Vogelkasten — und laufen dann waagerecht zur Hauskante. Längen in
  `T100-Feldverdrahtung.md` § 0.
* Je Bereich eine eigene Leitung ab der Ventil-Dose (oben links = Bereich 1,
  oben Mitte = Bereich 2) — die Leitung zum 2. OG läuft am 1. OG vorbei.
* Silikonschlauch **9/12** auf den Ventilabgang. **Gemessen 16.12. (Malte):
  Abgang außen 10…11 mm, innen 7 mm** — passt zu den 10-mm-Teilen. Silikon
  9 mm innen sitzt darauf stramm und dicht, PVC-Gewebeschlauch 10 mm innen
  passt knapp; beide mit Einohrklemme. Klarer Schlauch setzt im Licht Algen an.
* Die 7 mm innen reichen für die ≈ 480 l/h des 1. OG (≈ 3,5 m/s im kurzen
  Stutzen, ≈ 0,1 bar). Ob das Ventil selbst so viel durchlässt, zeigt der
  erste Probelauf: Eimer und Uhr am Ende der Leitung.
* Übergang Silikon → 16-mm-Rohr mit Reduzierverbinder aus dem 16-mm-System,
  jedes Silikonende mit Schlauchschelle. Fünf Übergänge, ein Y-Verteiler
  10 mm, drei Endkappen — Lage in `T100-Leitungswege.html`.

## Pumpe und Druck (15.12.)

**Gardena Regenfasspumpe 4700/2 inox automatic:** höchstens 4700 l/h und
**2,3 bar**, startet bei Wasserentnahme und stoppt danach, Regulierventil für
den Durchfluss.

* Bis zu den Ventilen steht immer Druck an; die Pumpe läuft bei jeder
  Entnahme an, also auch bei einem Leck. Deshalb die **Dichtprobe** vor dem
  Schließen des Deckels (Verdrahtungsplan § 11, Schritt 7a).
* An der Ventil-Dose (≈ 3,9 m über dem Boden; Wasserspiegel der Zisterne auf
  Bodenhöhe angenommen) bleiben höchstens rund 1,9 bar, im 2. OG rund
  1,7 bar. **Ein Druckminderer ist nicht nötig.** Der
  Silikonschlauch sollte laut Händler mindestens 2,5 bar aushalten.
* Bei sehr kleiner Tropfmenge kann eine Automatikpumpe takten — beim ersten
  Gießtest hinhören. Regulierbare Tropfer auf etwa 10 l/h halten den
  Durchfluss hoch genug (`T100-Bestellkorb-Amazon.md`, Abschnitt 3).

## Offen

* **Ventiltiefe nachmessen** — davon hängen die 11,5 mm vor den Ventilen ab.
* **Wandstärke und Deckelhöhe** am Teil prüfen.
* **Wo genau der Auslass am Ventil sitzt.** Im Modell kommt er vorn aus dem
  Kunststoff-Unterteil — im Blechjoch darüber steckt die Spule, dort kann er
  nicht sein. Am Teil nachsehen.
* ~~**Ventilabgang 10 mm** am Teil nachmessen~~ — gemessen 16.12.: außen
  10…11 mm, innen 7 mm.
* **Aderfarben des weißen dreiadrigen Kabels** festhalten (Foto: rot, gelb,
  schwarz).
* **Freilaufdioden** einbauen.
* ~~Längen der beiden Silikonleitungen~~ — nach dem Aufmaß (15.12. spät)
  ≈ 3,3 m ins 1. OG und ≈ 8,4 m zum Y im 2. OG, siehe
  `T100-Feldverdrahtung.md` § 0.
