# T100 — Verdrahtung der Bewässerungserweiterung

Pläne und Listen für den Einbau von NodeMCU, Multiplexer, Doppelrelais und
Netzteilen in die OBO-Dose T100 (Elektronikbox) und für die
Bodenfeuchtesensoren auf den Balkonen. Stand **22.12.2026**: so gebaut, die
Tischprobe am 21.12. ist bestanden (alle vier Sensoren auf ihrem Kanal,
Rohwerte in Luft 773 / 780 / 776 / 769, beide Relais schalten).

**Achtung, Stand 29.12.:** Die beiden Ventiladern am Relais sind noch vertauscht, Bereich 1
öffnet den Schlauch zum 2. OG. Was zu tun ist, steht im [Projektstand](../../PROJEKTSTAND.md).

**Seit dem 20.12. ein LAN-Kabel statt zwei.** Ein Cat6-Kabel führt beide
Etagen: die einfarbigen Adern (`W7`) gehen im Ventilkasten über vier Wagos
221-412 auf ein zweites LAN-Stück zur Verteilerdose 1. OG, die
weiß-gestreiften (`W8`) laufen ohne Klemmstelle zur Verteilerdose 2. OG. In der
Elektronikbox sitzen alle sechs Signal- und Masseadern in **einem 8-poligen
Gehäuse** über Pos 4…11 der unteren Multiplexer-Reihe; orange und
weiß-orange gehen direkt in `-X7` (Pol 2 und 3), die roten Zuleitungen
`W17`/`W18` entfallen. Zwischen Elektronikbox und Ventilkasten liegt ein
Wellrohr 18 mm statt des Schutzschlauchs NW17. Einzelheiten Ader für Ader:
Nachtrag 21.12. in `T100-Netzliste.md`.

| Datei | Inhalt | Stand |
|---|---|---|
| `T100-Netzliste.md` | **Maßgeblich.** Jede Ader mit Farbe, Schnittlänge und beiden Enden; Nachtrag 21.12.: ein LAN-Kabel | 21.12. |
| `T100-Kabelsatz.html` / `.pdf` | Zeichnung jedes Kabels zum Konfektionieren | 22.12. |
| `T100-Kabelliste.md` | Was zu fertigen und zu kaufen ist, Reihenfolge beim Konfektionieren | 22.12. |
| `T100-Kabelplan.md` | Betriebsmittel, Kabel, Signale, Klemmen — und alle Nachträge als Verlauf | 21.12. |
| `T100-Verdrahtungsplan.md` | Warum es so verdrahtet ist, Fallen, Inbetriebnahme (§ 11) | 22.12. |
| `T100-Feldverdrahtung.md` | **neu:** alles außerhalb der Elektronikbox — Ventilkabel, LAN-Kabel, Verteilerdosen, Sensoren, Aufmaß und Längen | 15.12., Hinweis 20.12. |
| `T100-Ventildose.md` | Ventilkasten mit Doppelventil, Wagos und Freilaufdioden | 15.12. |
| `T100-Entleerung-Frost.md` | **neu:** Leitungen vor Frost entleeren, Kugelhähne | 18.12. |
| `T100-Bodenfeuchte-Verdrahtung.html` / `-A3.pdf` | Grafischer Plan: vier HW-390, Verteilerdosen, Anschlüsse in der T100 — **zeigt noch zwei LAN-Kabel** | 24.10. |
| `T100-Sensorstrang-Varianten.md` | Prüfung „ein LAN-Kabel statt zwei“; damals entschieden: zwei, gebaut seit 20.12.: eins | 11.10. |
| `T100-Regensensor.md` | Vorschlag Regensensor — zurückgestellt | 24.10. |

Bei Widersprüchen gilt die Netzliste mit ihrem Nachtrag 21.12. Verweise auf
`T100-Projektstand.md`, `T100-Leitungswege.html`, `T100-Laengen.py`, die
Arbeitsliste und die 3D-Ansicht meinen Unterlagen, die nicht öffentlich sind.

**Vor dem Betrieb in der Firmware einstellen:** Die Rohwerte für trocken und
nass (`soil_dry_raw_value`, `soil_wet_raw_value`) nach den Messwerten in Luft
und Wasser setzen. Mit der Vorgabe 500 / 200 gelten die HW-390 in Luft (≈ 775)
als ungültig, und die Automatik gießt nicht (siehe `ZISTERNENBETRIEB.md`).

Die 3D-Modelle und Bilder liegen in `Claude outputs/` im
Repository-Wurzelordner (von git ignoriert).
