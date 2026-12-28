# T100 — Netzliste und Kabelsatz (Stand 24.10.2026 abends — LAN-Farben neu, Abgleich mit dem Foto; Nachtrag 21.12.)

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

> **Geändert am 21.12.** (Malte): **`W17`/`W18` entfallen.** Die beiden
> 3,3-V-Adern des LAN-Kabels gehen ohne Übergang direkt in `-X7`, Pol 2 und 3,
> auf dem Weg der roten Zuleitungen (am Ostende des Multiplexers in `MCU_FREI`
> nach oben, durch den oberen Giebelschlitz der Trennwand), etwa 15 cm ab
> `CLMP_3K` (korrigiert 21.12. abends, vorher stand hier 22 cm). **Untere
> Mux-Reihe: ein 8-poliges Gehäuse über Pos 4…11** statt
> 5-polig + 2-polig. Seit dem 20.12. kommt nur **ein** LAN-Kabel in die Box
> (1. OG: blau, grün, braun, orange; 2. OG: weiß-blau, weiß-grün, weiß-braun,
> weiß-orange; `T100-Projektstand.md` § 3.2). Einzelheiten im Nachtrag 21.12.
> am Ende; wo Tabellen oben noch `W7`/`W8` und `W17`/`W18` nennen, gilt er.

> **Geändert am 24.10., abends** (Malte, mit Foto der gebauten T100):
> * **LAN-Kabel:** GND **braun**, +3,3 V **orange**, Signal Sensor A **blau**,
>   Signal Sensor B **grün**; alle weiß-gestreiften Adern sind Reserve.
> * **In der T100 sind die Zuleitungen zu `-X7` rot:** die neuen `W17`/`W18`,
>   die kurz hinter `CLMP_3K` an die orangen LAN-Adern anschließen. Die
>   Speisung `W16` vom NodeMCU ist **grün** (wie gebaut).
> * **`-X7` ist ein Wago 221, 3-polig, in der 230-V-Kammer** — wie im
>   3D-Modell. Pol 1 `W16` (grün), Pol 2 `W17`, Pol 3 `W18`. Kein Schrumpf- oder Isolierschlauch — nicht nötig und passt nicht in die Kammer (Malte, 24.10.).
> * **Am Relais** liegt die Einspeisung `W2` mit der Brücke `W3` an `COM2`
>   (Zwillingshülse), die Brücke geht nach `COM1`. Ausgänge wie bisher: `NO1`
>   rot, `NO2` schwarz.
> Nicht alle Farben folgen der Regel „3,3 V rot, GND schwarz" — Relais, BME280,
> Kanalwahl und die grüne Speisung `W16` bleiben, wie sie gebaut sind.

> **Geändert am 24.10.:** Der Wago `-X7` (+3,3 V der Bodensensoren) sitzt
> in der **230-V-Kammer**, nicht mehr im Feld
> `WAGO_M` auf der Etage. Die Schnittlängen der drei Adern zu ihm (155 / 145 /
> 125 mm) standen schon richtig, nur der Zielort nicht. Ältere Abschnitte sind
> Verlauf; gültig ist der Nachtrag 24.10. am Ende.

> **Lesehilfe:** „Südleiste“ heißt durchgehend die Leiste mit `D0`…`D8`,
> „Nordleiste“ die mit `A0` und `VIN`. **Wo sie im Gehäuse liegen, ist seit dem
> 09.10. getauscht**: die `D`-Leiste liegt im Norden (zum Multiplexer), die
> `A0`-Leiste im Süden (zum Relais). Siehe den Abschnitt am Ende.

Jede Ader mit beiden Enden, Pol für Pol. Diese Liste ist die Quelle für die Zeichnung
`T100-Kabelsatz.html` und für die Prüfung — beides entsteht aus derselben Datei, sie
können nicht auseinanderlaufen.

## 1. Übersicht

| Kabel | Aufdruck | von → nach | Adern | Schnittlänge | Leitungstyp |
|---|---|---|---|---|---|
| **Zuleitung 230 V** | `W1` | Gehäusewand → Wago L und Wago N | 2 | 95…125 mm | vorhandenes Mantelkabel |
| **Primärleitungen der Netzteile** | `W9` | Wago L und Wago N → 12-V- und 5-V-Netzteil | 4 | 60…105 mm | 0,75 mm² flexibel, H05V-K |
| **12-V-Einspeisung** | `W2` | 12-V-Netzteil → Relais COM1, nur noch die Plusader | 1 | 120 mm | 0,5 mm² flexibel |
| **Drahtbrücke am Relais** | `W3` | Relais COM1 → Relais COM2 | 1 | nachmessen | 0,5 mm² flexibel |
| **Strang E — 5-V-Einspeisung** | `W4` | 5-V-Netzteil → NodeMCU VIN und GND | 2 | 100…105 mm | AWG28 Rainbow-Flachband |
| **Stichleitung Sensorversorgung** | `W16` | NodeMCU D-Leiste Pos 15 (3V3) → `-X7`, 3,3 V der Bodensensoren | 1 | 125 mm | AWG28 Rainbow-Flachband |
| **3,3-V-Zuleitung LAN 1. OG** | `W17` | Übergang an der LAN-Ader 1. OG → `-X7` in der 230-V-Kammer | 1 | 155 mm | Litze rot |
| **3,3-V-Zuleitung LAN 2. OG** | `W18` | Übergang an der LAN-Ader 2. OG → `-X7` in der 230-V-Kammer | 1 | 145 mm | Litze rot |
| **Strang A1 — Analogader** | `W10` | NodeMCU A0 und GND → Multiplexer Z und VEE | 3 | 60…75 mm | AWG28 Rainbow-Flachband |
| **Strang A2 — Kanalwahl** | `W11` | NodeMCU D0 / D6 / D8 / 3V3 / GND → Multiplexer S0 / S1 / S2 / VCC / GND | 5 | 60 mm | AWG28 Rainbow-Flachband |
| **Strang B — Relaissteuerung** | `W12` | NodeMCU D5 / D7 / 3V3 / GND → Relais-Steuerleiste | 4 | 100…115 mm | AWG28 Rainbow-Flachband |
| **Strang C — I²C zum BME280** | `W13` | NodeMCU D3 / D4 / 3V3 / GND → BME280 im Zuluftkanal | 4 | 245…255 mm | AWG28 Rainbow-Flachband |
| **Strang D — Feinstaubsensor** | `W14` | SDS011 → NodeMCU, beide Leisten | 4 | 120…125 mm | Originalkabel des SDS011, gekürzt |
| **Ventilkabel zur Ventil-Dose** | `W6` | Relais-Schraubklemmen und 12-V-Netzteil → Ventil-Dose, rund 1,5 m | 3 | innen 60…135 mm + 1,5 m im Schlauch | 3 × 0,5 mm², ohne grüngelb, flexibel, Außen-ø ≤ 5,5 — im Schutzschlauch NW17 |
| **LAN 1. OG** | `W7` | Verteilerdose 1. OG → Multiplexer Y0/Y1/GND und über `W17` an `-X7` | 8 | innen 60…70 mm, Mantel messen | CAT, im Schutzschlauch bis zur Ventil-Dose |
| **LAN 2. OG** | `W8` | Verteilerdose 2. OG → Multiplexer Y2/Y3/VEE und über `W18` an `-X7` | 8 | innen 60…75 mm, Mantel messen | CAT, im Schutzschlauch bis zur Ventil-Dose |
| **Sensorleitung** | `W20` | Verteilerdose 1. OG → Bodenfeuchtesensor 1 | 3 | nachmessen | 3-adrig flexibel, ≤ 2 m |
| **Sensorleitung** | `W21` | Verteilerdose 1. OG → Bodenfeuchtesensor 2 | 3 | nachmessen | 3-adrig flexibel, ≤ 2 m |
| **Sensorleitung** | `W22` | Verteilerdose 2. OG → Bodenfeuchtesensor 3 | 3 | nachmessen | 3-adrig flexibel, ≤ 2 m |
| **Sensorleitung** | `W23` | Verteilerdose 2. OG → Bodenfeuchtesensor 4 | 3 | nachmessen | 3-adrig flexibel, ≤ 2 m |

**64 Adern, davon 39 selbst gecrimpte Dupont-Kontakte** — mit Verschnitt 50 Stück
einplanen. `W9` ist neu vergeben (Primärleitungen der Netzteile); `W17`/`W18` sind seit
dem 24.10. die roten 3,3-V-Zuleitungen; `W15` und `W19` bleiben als Lücke frei.

## 2. Netzliste

| Kabel | Aufdruck | Signal | Farbe | Code | Schnitt | von — Anschluss | nach — Anschluss |
|---|---|---|---|---|---|---|---|
| Zuleitung 230 V | `W1` | L | braun | — | 125 mm | Netzzuleitung 230 V (bauseits), L — *bauseits* | Wago L (230 V), 3-polig, Pol 1 — *11 mm abisoliert* |
| Zuleitung 230 V | `W1` | N | blau | — | 95 mm | Netzzuleitung 230 V (bauseits), N — *bauseits* | Wago N (230 V), 3-polig, Pol 1 — *11 mm abisoliert* |
| Primärleitungen der Netzteile | `W9` | L | braun | — | 60 mm | Wago L (230 V), 3-polig, Pol 2 — *11 mm abisoliert* | 12-V-Netzteil — Klemme L/N, Pin 1 (L) — *Aderendhülse 0,75/8* |
| Primärleitungen der Netzteile | `W9` | N | blau | — | 65 mm | Wago N (230 V), 3-polig, Pol 2 — *11 mm abisoliert* | 12-V-Netzteil — Klemme L/N, Pin 2 (N) — *Aderendhülse 0,75/8* |
| Primärleitungen der Netzteile | `W9` | L | braun | — | 85 mm | Wago L (230 V), 3-polig, Pol 3 — *11 mm abisoliert* | 5-V-Netzteil — Eingang 230 V, L — *gelötet* |
| Primärleitungen der Netzteile | `W9` | N | blau | — | 105 mm | Wago N (230 V), 3-polig, Pol 3 — *11 mm abisoliert* | 5-V-Netzteil — Eingang 230 V, N — *gelötet* |
| 12-V-Einspeisung | `W2` | +12V | gelb | — | 120 mm | 12-V-Netzteil — Klemme −/+, Pin 1 (+12 V) — *Aderendhülse 0,5/8* | Doppelrelais — Schraubklemmen, Pin 5 (COM2) — *Zwillings-Aderendhülse mit W3* |
| Drahtbrücke am Relais | `W3` | +12V | gelb | — | messen | Doppelrelais — Schraubklemmen, Pin 5 (COM2) — *Zwillings-Aderendhülse mit W2* | Doppelrelais — Schraubklemmen, Pin 2 (COM1) — *Aderendhülse 0,5/8* |
| Strang E — 5-V-Einspeisung | `W4` | +5V | rot | — | 105 mm | 5-V-Netzteil — Ausgang 5 V, +5 V — *gelötet* | NodeMCU V3 — A0-Leiste (Südseite), Pos 14/15, Pin 2 (VIN) — *gecrimpt* |
| Strang E — 5-V-Einspeisung | `W4` | GND | schwarz | — | 100 mm | 5-V-Netzteil — Ausgang 5 V, GND — *gelötet* | NodeMCU V3 — A0-Leiste (Südseite), Pos 14/15, Pin 1 (GND) — *gecrimpt* |
| Stichleitung Sensorversorgung | `W16` | +3V3 | gruen | — | 125 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 14/15, Pin 2 (3V3) — *gecrimpt* | `-X7` Wago 221, 3-polig, 230-V-Kammer, Pol 1 — *10 mm abisoliert* |
| 3,3-V-Zuleitung LAN 1. OG | `W17` | +3V3 | rot | — | 155 mm | Übergang an der LAN-Ader 1. OG, `+3V3` orange — *Übergang, Art nachtragen* | `-X7` Wago 221, 3-polig, 230-V-Kammer, Pol 2 — *10 mm abisoliert* |
| 3,3-V-Zuleitung LAN 2. OG | `W18` | +3V3 | rot | — | 145 mm | Übergang an der LAN-Ader 2. OG, `+3V3` orange — *Übergang, Art nachtragen* | `-X7` Wago 221, 3-polig, 230-V-Kammer, Pol 3 — *10 mm abisoliert* |
| Strang A1 — Analogader | `W10` | SOIL-AN | gelb | — | 75 mm | NodeMCU V3 — A0-Leiste (Südseite), Pos 1/2, Pin 1 (A0) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 5 (Z) — *gecrimpt* |
| Strang A1 — Analogader | `W10` | GND | schwarz | — | 70 mm | NodeMCU V3 — A0-Leiste (Südseite), Pos 1/2, Pin 2 (GND) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 8 (VEE) — *gecrimpt* |
| Strang A1 — Analogader | `W10` | Brücke E an GD | schwarz | — | 60 mm | Multiplexer 74HC4051 — obere Reihe, Pin 1 (E) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 6 (GD) — *gecrimpt* |
| Strang A2 — Kanalwahl | `W11` | MUX-S0 | gruen | — | 60 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 1 (D0) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 4 (S0) — *gecrimpt* |
| Strang A2 — Kanalwahl | `W11` | MUX-S1 | blau | — | 60 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 9 (D6) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 3 (S1) — *gecrimpt* |
| Strang A2 — Kanalwahl | `W11` | MUX-S2 | violett | — | 60 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 11 (D8) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 2 (S2) — *gecrimpt* |
| Strang A2 — Kanalwahl | `W11` | +3V3 | orange | — | 60 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 6 (3V3 a) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 7 (VCC) — *gecrimpt* |
| Strang A2 — Kanalwahl | `W11` | GND | schwarz | — | 60 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 7 (GND a) — *gecrimpt* | Multiplexer 74HC4051 — obere Reihe, Pin 6 (GD) — *gecrimpt* |
| Strang B — Relaissteuerung | `W12` | PUMP-1 | grau | — | 100 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 8 (D5) — *gecrimpt* | Doppelrelais — Steuerleiste, Pin 2 (In1) — *gecrimpt* |
| Strang B — Relaissteuerung | `W12` | PUMP-2 | violett | — | 100 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 10 (D7) — *gecrimpt* | Doppelrelais — Steuerleiste, Pin 3 (In2) — *gecrimpt* |
| Strang B — Relaissteuerung | `W12` | +3V3 | weiss | — | 115 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 14/15, Pin 2 (3V3) — *gecrimpt* | Doppelrelais — Steuerleiste, Pin 1 (Vcc) — *gecrimpt* |
| Strang B — Relaissteuerung | `W12` | GND | blau | — | 110 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 14/15, Pin 1 (GND) — *gecrimpt* | Doppelrelais — Steuerleiste, Pin 4 (Gnd) — *gecrimpt* |
| Strang C — I²C zum BME280 | `W13` | I2C-SDA | orange | — | 255 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 4 (D3) — *gecrimpt* | BME280 im Zuluftkanal — Winkelleiste, Pin 4 (SDA) — *gecrimpt* |
| Strang C — I²C zum BME280 | `W13` | I2C-SCL | gelb | — | 250 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 5 (D4) — *gecrimpt* | BME280 im Zuluftkanal — Winkelleiste, Pin 3 (SCL) — *gecrimpt* |
| Strang C — I²C zum BME280 | `W13` | +3V3 | rot | — | 250 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 6 (3V3 a) — *gecrimpt* | BME280 im Zuluftkanal — Winkelleiste, Pin 1 (VIN) — *gecrimpt* |
| Strang C — I²C zum BME280 | `W13` | GND | braun | — | 245 mm | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 7 (GND a) — *gecrimpt* | BME280 im Zuluftkanal — Winkelleiste, Pin 2 (GND) — *gecrimpt* |
| Strang D — Feinstaubsensor | `W14` | PM-RX | weiss | `.   .   .   .` — vier Punkte, weit | 125 mm | Feinstaubsensor SDS011 — Buchse, Pin 1 (TXD) — *Originalstecker* | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 2 (D1) — *gecrimpt* |
| Strang D — Feinstaubsensor | `W14` | PM-TX | weiss | `. . . .` — vier Punkte, eng | 125 mm | Feinstaubsensor SDS011 — Buchse, Pin 2 (RXD) — *Originalstecker* | NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 3 (D2) — *gecrimpt* |
| Strang D — Feinstaubsensor | `W14` | GND | weiss | `+ + +` — drei Kreuze | 120 mm | Feinstaubsensor SDS011 — Buchse, Pin 3 (GND) — *Originalstecker* | NodeMCU V3 — A0-Leiste (Südseite), Pos 14/15, Pin 1 (GND) — *gecrimpt* |
| Strang D — Feinstaubsensor | `W14` | +5V | weiss | `- --- - ---` — kurz, lang, kurz, lang | 120 mm | Feinstaubsensor SDS011 — Buchse, Pin 5 (5 V) — *Originalstecker* | NodeMCU V3 — A0-Leiste (Südseite), Pos 14/15, Pin 2 (VIN) — *gecrimpt* |
| Ventilkabel zur Ventil-Dose | `W6` | VALVE-1 | rot | — | innen 60 mm | Doppelrelais — Schraubklemmen, Pin 1 (NO1) — *Aderendhülse 0,5/8* | Ventil-Dose — Wago Bereich 1, Pol 1 — *Wago in der Ventil-Dose* |
| Ventilkabel zur Ventil-Dose | `W6` | VALVE-2 | schwarz | — | innen 65 mm | Doppelrelais — Schraubklemmen, Pin 4 (NO2) — *Aderendhülse 0,5/8* | Ventil-Dose — Wago Bereich 2, Pol 1 — *Wago in der Ventil-Dose* |
| Ventilkabel zur Ventil-Dose | `W6` | -12V | blau | — | innen 135 mm | 12-V-Netzteil — Klemme −/+, Pin 2 (−12 V) — *Aderendhülse 0,5/8* | Ventil-Dose — Wago Rückleiter, Pol 1 — *Wago in der Ventil-Dose* |
| LAN 1. OG | `W7` | SOIL-1 | blau | — | innen 70 mm | Wago Signal — Sensor 1, Pin 1 (LAN) — *10 mm abisoliert* | Multiplexer 74HC4051 — untere Reihe, Pin 8 (Y0) — *gecrimpt (massive Ader)* |
| LAN 1. OG | `W7` | SOIL-2 | gruen | — | innen 65 mm | Wago Signal — Sensor 2, Pin 1 (LAN) — *10 mm abisoliert* | Multiplexer 74HC4051 — untere Reihe, Pin 7 (Y1) — *gecrimpt (massive Ader)* |
| LAN 1. OG | `W7` | GND | braun | — | innen 70 mm | Wago GND — Verteilerdose 1. OG, Pol 1 — *10 mm abisoliert* | Multiplexer 74HC4051 — untere Reihe, Pin 9 (GND) — *gecrimpt (massive Ader)* |
| LAN 1. OG | `W7` | +3V3 | orange | — | innen 60 mm | Wago 3,3 V — Verteilerdose 1. OG, Pol 1 — *10 mm abisoliert* | Übergang auf `W17` (rot), kurz hinter `CLMP_3K` — *Übergang, Art nachtragen* |
| LAN 1. OG | `W7` | Reserve | ws-orange | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 1. OG | `W7` | Reserve | ws-gruen | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 1. OG | `W7` | Reserve | ws-braun | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 1. OG | `W7` | Reserve | ws-blau | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 2. OG | `W8` | SOIL-3 | blau | — | innen 65 mm | Wago Signal — Sensor 3, Pin 1 (LAN) — *10 mm abisoliert* | Multiplexer 74HC4051 — untere Reihe, Pin 6 (Y2) — *gecrimpt (massive Ader)* |
| LAN 2. OG | `W8` | SOIL-4 | gruen | — | innen 60 mm | Wago Signal — Sensor 4, Pin 1 (LAN) — *10 mm abisoliert* | Multiplexer 74HC4051 — untere Reihe, Pin 5 (Y3) — *gecrimpt (massive Ader)* |
| LAN 2. OG | `W8` | GND | braun | — | innen 75 mm | Wago GND — Verteilerdose 2. OG, Pol 1 — *10 mm abisoliert* | Multiplexer 74HC4051 — untere Reihe, Pin 11 (VEE) — *gecrimpt (massive Ader)* |
| LAN 2. OG | `W8` | +3V3 | orange | — | innen 60 mm | Wago 3,3 V — Verteilerdose 2. OG, Pol 1 — *10 mm abisoliert* | Übergang auf `W18` (rot), kurz hinter `CLMP_3K` — *Übergang, Art nachtragen* |
| LAN 2. OG | `W8` | Reserve | ws-orange | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 2. OG | `W8` | Reserve | ws-gruen | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 2. OG | `W8` | Reserve | ws-braun | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| LAN 2. OG | `W8` | Reserve | ws-blau | — | innen 60 mm | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* | Reserveadern, nicht aufgelegt, frei — *zurückgeschnitten* |
| Sensorleitung | `W20` | +3V3 | braun | — | messen | Wago 3,3 V — Verteilerdose 1. OG, Pol 2 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 1, VCC — *Steckkontakt am Sensor* |
| Sensorleitung | `W20` | GND | blau | — | messen | Wago GND — Verteilerdose 1. OG, Pol 2 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 1, GND — *Steckkontakt am Sensor* |
| Sensorleitung | `W20` | SOIL-1 | schwarz | — | messen | Wago Signal — Sensor 1, Pin 2 (Sensor) — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 1, AOUT — *Steckkontakt am Sensor* |
| Sensorleitung | `W21` | +3V3 | braun | — | messen | Wago 3,3 V — Verteilerdose 1. OG, Pol 3 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 2, VCC — *Steckkontakt am Sensor* |
| Sensorleitung | `W21` | GND | blau | — | messen | Wago GND — Verteilerdose 1. OG, Pol 3 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 2, GND — *Steckkontakt am Sensor* |
| Sensorleitung | `W21` | SOIL-2 | schwarz | — | messen | Wago Signal — Sensor 2, Pin 2 (Sensor) — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 2, AOUT — *Steckkontakt am Sensor* |
| Sensorleitung | `W22` | +3V3 | braun | — | messen | Wago 3,3 V — Verteilerdose 2. OG, Pol 2 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 3, VCC — *Steckkontakt am Sensor* |
| Sensorleitung | `W22` | GND | blau | — | messen | Wago GND — Verteilerdose 2. OG, Pol 2 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 3, GND — *Steckkontakt am Sensor* |
| Sensorleitung | `W22` | SOIL-3 | schwarz | — | messen | Wago Signal — Sensor 3, Pin 2 (Sensor) — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 3, AOUT — *Steckkontakt am Sensor* |
| Sensorleitung | `W23` | +3V3 | braun | — | messen | Wago 3,3 V — Verteilerdose 2. OG, Pol 3 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 4, VCC — *Steckkontakt am Sensor* |
| Sensorleitung | `W23` | GND | blau | — | messen | Wago GND — Verteilerdose 2. OG, Pol 3 — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 4, GND — *Steckkontakt am Sensor* |
| Sensorleitung | `W23` | SOIL-4 | schwarz | — | messen | Wago Signal — Sensor 4, Pin 2 (Sensor) — *10 mm abisoliert* | Bodenfeuchtesensor HW-390 Nr. 4, AOUT — *Steckkontakt am Sensor* |

## 3. Wie die Enden angeschlossen werden

| Kurzform | Ausführung |
|---|---|
| gecrimpt | Dupont-Kontakt crimpen · 2 mm abisolieren · Isolationskrimpe schließen |
| gecrimpt (massive Ader) | Dupont-Kontakt crimpen · massive Ader, 2 mm abisolieren · Zugentlastung am Kabelbinder |
| Originalstecker | Originalstecker des Sensors — Kabel nur kürzen |
| Aderendhülse 0,5/8 | Aderendhülse 0,5/8 aufcrimpen — nicht verzinnen |
| Aderendhülse 0,75/8 | Aderendhülse 0,75/8 aufcrimpen (für die 0,75-mm²-Adern von `W9`) — nicht verzinnen |
| 11 mm abisoliert | 11 mm abisolieren · Hebel auf · ohne Hülse |
| 10 mm abisoliert | 10 mm abisolieren (Lehre am Gehäuse) · ohne Hülse |
| gelötet | an die Lötpads des Moduls löten · Schrumpfschlauch |
| Wago in der Ventil-Dose | Wago in der Ventil-Dose · 10 mm abisolieren · dazu die Spulenader und die Freilaufdiode |
| Steckkontakt am Sensor | Steckkontakt des HW-390 · Übergang in Schrumpfschlauch mit Innenkleber |
| bauseits | bauseits, 11 mm abisolieren |
| zurückgeschnitten | Ader zurückschneiden und isolieren |
| Übergang, Art nachtragen | Übergang von der orangen LAN-Ader (massiv) auf die rote Zuleitung — Ausführung am Teil ablesen und hier eintragen |

**Nicht verzinnen, was unter eine Schraube kommt.** Verzinnte Litze fließt unter
Druck nach (Kaltfluss) — die Klemme wird nach Wochen locker. In Schraubklemmen
gehört eine **Aderendhülse**, in Wago-Klemmen die **blanke, unverzinnte** Litze.
Verzinnt und gelötet wird nur dort, wo es keine Klemme gibt: am Puffer-Elko und an
den Lötpads des 5-V-Netzteils.

**Die Schnittlängen** sind die verlegte Länge aus dem 3D-Modell plus 25 mm Zuschlag
für Serviceschleife und Abisolieren, aufgerundet auf 5 mm, mindestens 60 mm. Die
drei Feldkabel und die vier Sensorleitungen werden am Bau gemessen.

## 4. Doppelkontakte

Die Sternpunkte, die sonst eine Verteilerklemme bräuchten. Beide Adern gleich lang
abisolieren, leicht verdrillen, zusammen einführen — danach jede einzeln ziehen.
Höchstens zwei Adern je Kontakt.

| Kontakt | führt |
|---|---|
| NodeMCU V3 — A0-Leiste (Südseite), Pos 14/15, Pin 1 | W4 GND + W14 GND |
| NodeMCU V3 — A0-Leiste (Südseite), Pos 14/15, Pin 2 | W4 +5V + W14 +5V |
| NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 6 | W11 +3V3 + W13 +3V3 |
| NodeMCU V3 — D-Leiste (Nordseite), Pos 1…11, Pin 7 | W11 GND + W13 GND |
| NodeMCU V3 — D-Leiste (Nordseite), Pos 14/15, Pin 2 | W12 +3V3 + W16 +3V3 |
| Multiplexer 74HC4051 — obere Reihe, Pin 6 | W10 Brücke E an GD + W11 GND |
| Doppelrelais — Schraubklemmen, Pin 5 (COM2) | W2 +12V + W3 +12V |

> **An `COM2` ist es eine Schraube, kein Crimpkontakt.** Dort liegen zwei Adern
> 0,5 mm² (`W2` und `W3`, Foto 24.10.) unter einer Schraube — eine Aderendhülse 0,5/8 nimmt nur
> eine davon auf. Dafür eine **Zwillings-Aderendhülse 2 × 0,5** verwenden, nicht zwei
> einzelne übereinander. `COM1` führt nur `W3`; eine zweite
> Zwillingshülse braucht es dort erst, wenn der Puffer-Elko nachgerüstet wird (dann
> auch an der Minusschraube von `-T1`).

### Korrigiert am 09.10. — die beiden NodeMCU-Leisten waren vertauscht

Am Board abgelesen: oben links liegt `3V3`/`GND` an, nicht 5 V. Grund ist die
**Einbaulage**, nicht die Belegung. Die Stiftleisten sind auf der Bauteilseite
verlötet, die langen Stifte ragen unten heraus — und unter der Platine sind nur
4,5 mm. Gesteckt werden kann nur von oben, also liegt das Board **mit der
Unterseite nach oben**, um die Längsachse gewendet.

| | Plan bis 08.10. | verbaut |
|---|---|---|
| Nord (y 31,75, zum Multiplexer) | `A0`…`VIN` | **`D0`…`D8`**, links `G`/`3V3` |
| Süd (y 2,25, zum Relais) | `D0`…`D8` | **`A0`…`VIN`**, links `G`/`VIN` |

**Die Belegung war richtig:** `W4` und `W14` liegen mit ihren 5 V auf `VIN`,
`W12` und `W16` auf `3V3`. Es ändert sich nur die Lage im Raum — und damit
jede Länge am NodeMCU.

| | vorher | jetzt |
|---|---|---|
| `W11` Kanalwahl | 395 mm | **300 mm** — liegt dem Mux jetzt gegenüber |
| `W14` Feinstaubsensor | 460 mm | **415 mm** |
| `W12` Relaissteuerung | 330 mm | **435 mm** |
| `W13` I²C zum BME280 | 890 mm | **970 mm** |
| `W16` Sensorversorgung | 60 mm | **80 mm** |
| Summe im Gehäuse | 4720 mm | **4790 mm** |
| nach der Pol-Korrektur an `-X1`/`-X2` | | 4815 mm |
| nach den senkrechten Austritten (achte Fassung) | | 5030 mm |
| nach dem Entknicken (zehnte Fassung, 10.10.) | | 4845 mm |
| nach der neuen Gehaeuseaufteilung (elfte Fassung, 10.10.) | | **4855 mm** |

Nebenbei korrigiert: `W10` `GND` lag im Modell auf Pos 10 statt auf Pos 2 —
die Netzliste hatte seit dem 03.10. Pos 2. Und unter der Platine wird es eng:
ESP-Modul und USB-Buchse ragen 3 mm in den 4,5-mm-Spalt, **1,5 mm bleiben**.


### Entschieden am 09.10., zuletzt — Relais gedreht, `-X3` entfallen

**Das Doppelrelais ist um 180° gedreht**: Schraubklemmen nach −x, Steuerleiste
nach +x. Grund sind die Aderendhülsen — ihr Kragen ragt rund 6,5 mm aus dem
Klemmblock, und vor der Trennwand waren nur 7,1 mm. Nach −x sind es bis zur
Dosenwand 20,3 mm. Eine 90°-Drehung schied aus: die Platine wäre dann 43 × 44 mm
in einer lichten Weite von 44,30 × 43,30.

**`-X3` ist ersatzlos entfallen.** An ihm hingen zuletzt genau zwei Adern —
das Netzteilminus und der Rückleiter zur Ventil-Dose. Der Rückleiter geht jetzt
direkt unter die Minusschraube von `-T1`, durch den DC-Schlitz der Trennwand
bei y −30. `W2` schrumpft damit auf die eine Plusader.

| | vorher | jetzt |
|---|---|---|
| Schraubklemmen | +x, Mund bei x −3,1 | **−x, Mund bei x −43,9** |
| Steuerleiste | −x, x −44,2 | **+x, x −2,8** |
| `-X3` | Feld `WAGO_M`, 3-polig | **entfallen** |
| `-X7` | auf `-X3` gestapelt | **allein im Feld `WAGO_M`**, z 32,5…40,7 |
| Adern | 63 | **62** |
| Schnittlängen im Gehäuse | 4775 mm | **4720 mm** |

> **Erledigt am 11.10.:** `-X7` liegt jetzt in der 230-V-Kammer, vor allen
> Relaisklemmen sind 20,3 mm frei. Der folgende Absatz ist Verlauf.

**Der Engpass, der bleibt:** `-X7` steht vor `COM1` und `NO2` — dort sind nur
6,5 mm bis zum Wago, genau die Kragenlänge. `-X7` reicht aber nur bis z 40,7
und der Klemmblock bis z 47,1: liegt die Klemmenbohrung über z 41, läuft die
Hülse darüber hinweg. **Mit der Schieblehre prüfen.** Reicht es nicht, muss
`-X7` zurück unter die Etage hinter `CLMP_3K`.

Ausgerechnet `COM1` sitzt mittig in seinem Block und liegt damit in jedem Fall
im Schatten von `-X7` — und dort steckt die Zwillings-Aderendhülse.


## 5. Steckergehäuse

Alle Leisten im Aufbau haben **2,54 mm** Raster. JST-XH und JST-SYP sind 2,50 mm —
über acht Pole summiert sich das auf 0,28 mm Versatz, über elf auf 0,40 mm. Die
Kontaktöffnung ist rund 0,8 mm bei 0,64 mm Stiftdicke; ab etwa 0,15 mm klemmt es.
**XH-Gehäuse scheiden damit für alle mehrpoligen Stellen aus**, ihre Crimpkontakte
passen in Dupont-Gehäuse. Der einzige echte XH-Steckplatz ist die 7-polige Buchse
des SDS011, für die das Originalkabel beiliegt.

| Pole | Platine, Leiste | Leistenpositionen | Kammerinhalt |
|---|---|---|---|
| **3** | NodeMCU, D-Leiste (Nord) | 1…3 | D0 D1 D2 — Kanalwahl S0 und das Paar zum Feinstaubsensor |
| **4** | NodeMCU, D-Leiste (Nord) | 4…7 | D3 D4 · 3V3 a · GND a — der vollstaendige Strang zum BME280 |
| **4** | NodeMCU, D-Leiste (Nord) | 8…11 | D5 D6 D7 D8 — Pumpen und Kanalwahl S1/S2 |
| **2** | NodeMCU, D-Leiste (Nord) | 14/15 | GND b · 3V3 b — Versorgung Relais und Bodensensoren |
| **2** | NodeMCU, A0-Leiste (Süd) | 1/2 | A0 · GND |
| **2** | NodeMCU, A0-Leiste (Süd) | 14/15 | GND · VIN |
| **4** | Multiplexer, obere Reihe | 1…4 | E S2 S1 S0 — Freigabe und Kanalwahl |
| **4** | Multiplexer, obere Reihe | 5…8 | Z GD VCC VEE — Messausgang und Versorgung |
| **5** | Multiplexer, untere Reihe | 5…9 | Y3 Y2 Y1 Y0 GND — die vier Bodensensoren und ihre Masse |
| **2** | Multiplexer, untere Reihe | 10/11 | VCC leer · VEE |
| **4** | Doppelrelais, Steuerleiste | 1…4 | Vcc In1 In2 Gnd |
| **4** | BME280 | 1…4 | VIN GND SCL SDA |

**Höchstens fünf Pole je Gehäuse** (festgelegt am 10.10.). Ein achtpoliges Gehäuse
muss mit acht Kontakten gleichzeitig angesetzt werden; es verkantet, und beim
Nachdrücken knickt der äußerste Kontakt um. Mit vier oder fünf Polen lässt sich
jedes Gehäuse mit zwei Fingern gerade aufsetzen. Der Preis sind vier Gehäuse mehr
als in der Fassung vom 09.10.

**Wo immer möglich, folgt die Teilung dem Strang.** Das mittlere Gehäuse der
NodeMCU-Südleiste (Pos 4…7) trägt genau den vollständigen Strang zum BME280 —
`SDA`, `SCL`, `3V3` und `GND`. Wer den Sensor tauscht, zieht ein Gehäuse. Weiter
geht die Strangtreue nicht: der Strang zur Kanalwahl sitzt auf den Positionen 1, 6,
7, 9 und 11, der Strang zur Relaissteuerung auf 8, 10, 14 und 15 — beide über die
ganze Leiste verteilt, weil `3V3` und `GND` am NodeMCU fest auf 6/7 und 14/15
liegen und I²C auf `D3`/`D4` muss. Auf den Positionen 6, 7 und 15 stecken ohnehin
**zwei Stränge im selben Crimpkontakt**; die trennt keine Gehäuseaufteilung.

> **Die Lücke bei `RX`/`TX` (Pos 12/13) bleibt offen.** Dort laufen die Adern des
> Strangs zum BME280 und zum Feinstaubsensor über die Leiste hinweg nach +x, und
> die beiden Pins bleiben zum seriellen Flashen erreichbar. Ein durchgehendes
> Gehäuse über Pos 11…15 würde beides verbauen.

**Benachbarte Gehäuse stoßen aneinander** — die Pole liegen lückenlos im 2,54er
Raster, dazwischen ist kein Platz zum Greifen. Im Modell haben sie 0,25 mm Luft
(das reale Untermaß handelsüblicher Gehäuse) und abwechselnd zwei Grautöne, damit
die Teilung beim Ansehen erkennbar bleibt.

**Geprüft:** 39 belegte Leistenkontakte, jeder in genau einem Gehäuse, 1 leere
Kammern (`Y4` und `VCC` am Multiplexer). Keine Abweichung.

| | |
|---|---|
| Gehäuse gesamt | **12** |
| nach Polzahl | 2-polig 4 · 3-polig 1 · 4-polig 6 · 5-polig 1 |
| größtes Gehäuse | **5-polig** (12.45 mm über die Kammern) |
| Crimpkontakte | **39**, mit Verschnitt 50 einkalkulieren |

## 6. Prüfergebnis vom 03.10.

Maschinell gegen die Netzliste geprüft:

* **keine Fehler** — jede Ader hat beide Enden an einem Pol, den es am jeweiligen
  Steckverbinder wirklich gibt;
* **kein Pol doppelt belegt** außer den sieben gewollten Doppelkontakten oben;
* **kein Kontakt mit drei Adern**;
* **Farbregel dort eingehalten, wo sie noch gilt** (rot = 5 V, orange = 3,3 V,
  schwarz = GND). Ausgenommen sind die Kabel, deren Farben vom Kabel oder vom
  Bauteil vorgegeben sind: LAN-Paare, Sensorleitungen, Primärleitungen — und
  seit dem 10.10. der Strang zum BME280 und die Relaissteuerung.

> **Rot bedeutet seitdem an zwei Stellen Verschiedenes:** 5 V an der A0-Leiste,
> 3,3 V am BME280. Und GND ist dreimal verschieden gefärbt — schwarz, braun,
> blau. Beim Bauen nach der Kabelkarte gehen, nicht nach der Farbe.

### Absichtlich unbelegt

| Stelle | Pole | warum |
|---|---|---|
| `-X9`…`-X12` in den Verteilerdosen | je 2 von 5 | Reserve für einen dritten Sensor je Balkon |
| Feinstaubsensor SDS011 | 4, 6, 7 | die beiden PWM-Ausgänge und n.c. |
| `-A1` Nordleiste | `VU` (Pos 3) | 5 V vom USB — **nie anschließen**, siehe Kabelplan § 6 |
| `-A1` Südleiste | `RX`, `TX` | sonst lässt sich nicht mehr flashen |
| `-K1` | `NC1`, `NC2` | die Öffner werden nicht gebraucht |
| `-A2` | `Y4`…`Y7` | frei für die Erweiterung |
| LAN-Reserveadern | je 4 je Kabel | weiß-orange, weiß-grün, weiß-braun, weiß-blau — zurückschneiden und isolieren |

### Was die Prüfung geändert hat

1. **`W9` vergeben.** Die vier Primäradern von `-X1`/`-X2` zu den beiden Netzteilen
   waren bisher in keinem Kabel geführt — sie bekommen die erste freie Nummer.
2. **Die Signal-Wagos in den Verteilerdosen heißen `-X13`…`-X16`** (221-2411, je einer
   für `-B1`…`-B4`). In § 6 des Verdrahtungsplans standen sie schon als „je Sensor
   1 × 221-2411", hatten aber kein Kürzel — und damit lief die Signalader des LAN-Kabels
   in der Liste bisher ins Leere.
3. **`-C1` liegt an `COM2`**, nicht an `COM1`. Sonst säßen in `COM1` drei Adern (Trafo,
   Drahtbrücke, Elko); so sind es überall zwei.
4. **Die Brücke `E` an `VEE`** am Multiplexer ist als eigene kurze Ader geführt und im
   `VEE`-Kontakt mit der GND-Ader von `W10` zusammen gecrimpt. `E`/`INH` muss fest auf
   GND liegen, sonst schaltet der 4051 nicht durch — das stand bisher nur im Fließtext.
5. **Das Board ist ein NodeMCU V3 (LoLin)** — Foto vom 03.10., Aufdruck `Nodemcu V3`,
   `Install CH340G driver`. Auf Position 2 der Nordleiste sitzt ein `G`. Strang A1 ist
   damit ein 2-poliges Gehäuse auf Pos 1/2 — die vorher nötige 10-polige Krücke entfällt.
6. **Die Relaismasse bekommt einen eigenen Kontakt.** Der V3 hat fünf `G`-Pins statt
   vier. `W16` wandert auf Pos 10/11 der Nordleiste (`G`, `3V3`), dadurch sitzt `W12`
   allein auf Pos 14/15 der Südleiste. Statt sechs bleiben **vier Doppelkontakte**, und
   der Spulenstrom läuft nicht mehr über denselben Kontakt wie die Sensorversorgung.
7. **Steuerleiste des Relais: `Vcc In1 In2 Gnd`** (Aufdruck auf dem Foto), nicht die
   früher angenommene Reihenfolge.
8. **Die gemeinsame Rückleitung des Doppelventils** ist als eigener Anschlusspunkt
   geführt (`-Y1`/`-Y2` gemeinsam) statt als Schleife von Spule zu Spule.

### Platz unter der Etage (03.10., gegen `luft13.scad` gerechnet)

> **Überholt:** `-X7` sitzt seit dem 09.10. nicht mehr unter der Etage, seit
> dem 11.10. in der 230-V-Kammer.

Das **Abluftrohr** (ø 20, Achse y −17 / z 20,5, x −29,6…−70,3) belegt das linke
Rahmenband von y −27 bis −7 über die ganze Länge. Der Mini-Wago `-X7` sitzt
deshalb **nördlich davon**: x −63…−50 / y −6…+10,6, z 8,0…16,2, Einführung nach +y.
Bis zum 07.10. waren es zwei gestapelte mit 1,0 mm Luft zur Rohrwand; jetzt ist es
einer, und der Abstand beträgt **9,0 mm**. Das **Ventilkabel** geht zwischen y −8
und −24 **unter dem Rohr hindurch** — Mantelachse höchstens z 7,7, also praktisch auf dem Rost.

### Entschieden am 03.10.

**`Vcc` des Relaismoduls kommt vom `3V3`-Pin des NodeMCU** (Pos 15 der Südleiste);
der Spulenstrom gilt als unkritisch, ein eigener Regler entfällt. Dazu gehört ein
**100 µF direkt am Modul** zwischen `Vcc` und `Gnd`. Welche der drei Schrauben je
Klemmenblock `NO`, `COM` und `NC` ist, ändert am Kabelbaum nichts — alle vier Adern
sind gleich lang, gleich gefärbt und ohne Stecker; das wird bei der Inbetriebnahme
durchgeklingelt.

**Die vier LAN-Signaladern werden direkt gecrimpt.**

Die vier Signaladern von `W7`/`W8` sind **massiv** (AWG24) und bekommen **ohne
Zwischenklemme** die Dupont-Kontakte der unteren Mux-Reihe. Vier weitere Mini-Wagos
haben unter der Etage keinen Platz: der freie Streifen x −42…−35 / y −22…0 ist 7 mm
breit, vier 221-2411 brauchen rund 34 mm.

Damit das starre Stück nicht als Hebel wirkt:

* **Kabelbinder unmittelbar hinter `CLMP_3K`**, durch die Rippen der Klemme — das ist
  die Zugentlastung, nicht der Kontakt;
* je Ader rund 20 mm **Serviceschleife**, locker gelegt, nicht gespannt;
* die **Isolationskrimpung sorgfältig schließen** — bei massivem Draht hält nur sie
  zuverlässig, die Leiterkrimpung federt nicht nach;
* jeden der vier Kontakte nach dem Crimpen **einzeln ziehen**;
* beim Ausbau **am Gehäuse ziehen, nie an der Ader** — massiver Draht bricht an der
  Krimpstelle, nicht in der Mitte.

Der Dupont-Kontakt ist für AWG22–28 spezifiziert; 0,2 mm² massiv liegt mitten darin.
Nur nicht mehrfach hin- und herbiegen — einmal legen, dann liegen lassen.


### Entschieden am 04.10. — Kabelführung und Ventil-Dose

**Alle drei Feldkabel gehen durch die obere linke Gummitülle** (Wandöffnung bei
−64,3 / +17): LAN 1, LAN 2 und das Ventilkabel, senkrecht gestapelt in `CLMP_3K`.
Die frühere Variante — Ventilkabel durch die eigene Ventil-Durchführung der Dose —
ist damit erledigt.

| | |
|---|---|
| Stapel im Schlitz (7,6 breit, z 8,0…29,3 = 21,3 mm) | 6,8 + 6,8 + 5,5 = **19,1 mm**, 2,2 mm Reserve |
| Bündel durch die Tülle | enger Umkreis **ø 13,9 mm** |
| Blindstopfen der Dose | ø 26 — lichte Weite der Membran **nachmessen** |

Die Tülle ist der einzige noch ungeprüfte Punkt dieser Führung. Eine Membran dichtet
sauber um **einen** Mantel; drei nebeneinander lassen an den Zwickeln offen. Zu wählen
ist zwischen Mehrfach-Tülle, M25-Verschraubung mit Dreiloch-Einsatz, und Membran plus
Silikon.

**Das Ventilkabel ist 3 × 0,5 mm² und rund 1,5 m lang.** Die beiden Spulenrückleiter
werden **in der Ventil-Dose** zusammengelegt, nicht einzeln zurückgeführt. Bei 1,5 m
kostet das 23 mV:

| | ein Ventil | beide offen |
|---|---|---|
| 3-adrig, gemeinsamer Rückleiter | 46 mV | **69 mV** |
| 4-adrig, getrennte Rückleiter | 46 mV | 46 mV |

Selbst wenn Schritt 8 der Inbetriebnahme nur die geforderten 11,5 V an den
Relaiskontakten zeigt, kommen an der Spule noch 11,43 V an — die Anzugsgrenze liegt
bei 10,2 V. Der Hinweis in § 10 des Verdrahtungsplans, ab etwa 30 m einen eigenen
Rückleiter je Ventil zu legen, greift bei dieser Länge nicht.

**Den Ausschlag gab aber die Klemme, nicht die Elektrik.** Mit getrennten Rückleitern
bräuchte `-X3` vier Pole (Netzteil −, Elko −, Rückleiter 1, Rückleiter 2). Die
Mini-Baureihe 221-24xx gibt es nur mit 2, 3 und 5 Polen; ein 221-2415 ist **21,0 mm**
breit, das markierte Feld auf der Etage misst **18,4 × 18,1 mm**. Es passt nicht — auch
nicht gedreht. Mit drei Adern bleibt es beim 221-2413 mit 13,0 mm, so wie graviert.

**In der Ventil-Dose** sitzen drei Wagos: Bereich 1, Bereich 2 und der gemeinsame
Rückleiter. Auf jeden kommt die zugehörige Ader von `W6` plus die Spulenader(n) des
Doppelventils. **Die beiden Freilaufdioden 1N4007 gehören hierher**, je Spule eine,
Kathode an die geschaltete Klemme — nicht ins T100-Gehäuse.


### Entschieden am 05.10. — Schutzschlauch, Stopfen und Ventil-Dose

**Die drei Feldkabel laufen außerhalb der Dose in einem gemeinsamen
Schutzschlauch NW17** (innen 17,0 / außen 21,2) bis in die Ventil-Dose. Das
Bündel misst ø 13,9 mm und füllt ihn zu 42 % — über 1,5 m gerade Strecke
lassen sich die drei Kabel ohne Ziehdraht einschieben.

**Die zehn Gummistopfen der Dose sind die Dichtungen.** Gedruckte
Blindstopfen und Einführungsplatten entfallen. Gebohrt wird ø 21 für den
Schlauch, ø 8,6 für das 230-V-Kabel und 2 × ø 20 um die Wandstutzen der
Luftteile — die bekommen damit zum ersten Mal überhaupt eine Dichtung. Jeder
Stopfen ragt 3,50 mm nach innen und stößt dort an die Etagenplatte, an zwei
Stellen auch an die Multiplexer-Schienen; **die Nase wird innen bündig
abgeschnitten**. Die Kollisionsrechnung je Stopfen steht in § 8 des
Verdrahtungsplans.

**Damit braucht das Ventilkabel keine UV-Festigkeit mehr** — es liegt auf der
ganzen Strecke im Schlauch.

**Die Ventil-Dose:**

| Seite | was |
|---|---|
| rechts | Schutzschlauch mit `W6`, `W7`, `W8` |
| unten | Wasseranschluss (Zulauf) |
| oben | Abgang zu den Ventilen, weiter zu den Balkonen |
| zweite Verschraubung | `W7` und `W8` wieder hinaus nach oben — durchgehend, ohne Klemmstelle |
| Boden | Ablaufbohrung ø 3…4 am tiefsten Punkt |

Der Schlauch fällt durchgehend vom T100 zur Ventil-Dose: das T100 ist das
hohe dichte Ende, die Ventil-Dose das tiefe ablaufende. Ein beidseitig
dichter Schlauch zwischen zwei dichten Gehäusen wäre ein Trichter. Die drei
Wagos und die Freilaufdioden sitzen **oben** in der Dose, über der
Wasserführung — tropft eine Verschraubung, fällt das Wasser unter ihnen
vorbei zur Ablaufbohrung.

`W7` und `W8` werden dadurch rund 1,5 m länger; beide stehen ohnehin auf
„nachmessen“.


### Abgelesen am 06.10. — die Belegung des Multiplexers

Die letzte Annahme des Plans ist vom Tisch. Vom Board `WCMCU-4051` abgelesen
(74HC4051D, SO-16):

| Reihe | Pole | Belegung von −x nach +x |
|---|---|---|
| **oben** (Winkelleiste, unter dem Deckel) | **8** | `E` `S2` `S1` `S0` `Z` `GD` `VCC` `VEE` |
| **unten** (gerade, unter der Etage) | **11** | `Y7` `Y6` `Y5` `Y4` `Y3` `Y2` `Y1` `Y0` `GND` `VCC` `VEE` |

**Einbaulage:** der Chip zeigt zur Gehäuseinnenseite, `E` liegt in −x
(x −33,4), die obere Reihe steht unter dem Deckel. Damit ist die Zuordnung
eindeutig; in dieser Richtung sind alle Längen gerechnet.

**Zwei Abweichungen vom alten Plan.** Die Reihenfolge oben war mit
`Z E VEE GND VCC S2 S1 S0` angenommen — dieselben acht Signale, aber anders
sortiert. Und die untere Reihe ist **11-polig**, nicht 8-polig: sie führt
zusätzlich `GND`, `VCC` und `VEE`.

**Oben ein einziges 8-poliges Gehäuse.** Alle acht Pole werden gebraucht, und
ein durchgehendes Gehäuse lässt sich nicht um eine Position versetzt stecken —
bei acht benachbarten Stiften ohne Kodierung wäre genau das der wahrscheinlichste
Fehler. Die früher geplante Teilung in 3-polig und 5-polig entfällt.

**Unten eine 11-polige Stiftleiste.** `Y0`…`Y3` liegen auf den Positionen 8, 7,
6 und 5 — mitten in der Reihe, ohne Anschlag. Dafür war zunächst ein 11-poliges
Gehäuse über die ganze Reihe vorgesehen; **seit dem 09.10. ist es ein 8-poliges
über Pos 4…11**, das bündig an der +x-Kante endet (siehe § 5).

### `VEE` liegt nicht auf Masse — ein Lötklecks auf die Pads

`VEE` hängt ab Werk in der Luft; beim 4051 muss es im Einspannungsbetrieb auf
`GND` liegen, sonst schalten die Analogschalter nicht sauber durch.

**Am 07.10. nachgemessen:** die beiden Pads am rechten Platinenrand liegen
direkt an `GND` und `VEE` — es ist die Optionsbrücke des Herstellers, nur offen
gelassen. **Ein Lötklecks darauf schließt sie.** Ebenfalls gemessen: obere und
untere `GND` und `VEE` sind durchverbunden, es ist also je ein Netzpunkt.

Das ist mehr als Kosmetik: nach dem Umbau vom 07.10. führt diese Brücke einen
der beiden Sensor-Rückströme. Nach dem Löten `VEE` gegen `GND` durchklingeln —
0 Ω, und das ist keine Formsache.

**Die Brücke `E` an `GD`** liegt im oberen Gehäuse und überspannt fünf
Rastmaße (12,7 mm) von Position 1 auf Position 6. Früher lagen `E` und `VEE`
nebeneinander — das war die alte, falsche Annahme.


### Entschieden am 07.10. — ein Mini-Wago statt zwei

Die beiden gestapelten 5-poligen Mini-Wagos hinter `CLMP_3K` hatten 1,0 mm Luft
zur Rohrwand der Abluft und keinen Halter. Sie waren die Sternpunkte der
Sensorversorgung: je vier Adern aus den beiden LAN-Kabeln plus eine Stichleitung
vom NodeMCU, also fünf Adern je Netz.

**Zwei Dinge haben sich geändert.** In jeder Verteilerdose liegen Versorgung und
Masse der beiden Sensoren jetzt auf **je einer** Ader statt auf zweien — dort
kostet das nichts, dieselbe Wago, eine Ader weniger. Und die untere Mux-Reihe hat
mit `GND` (Pos 9), `VCC` (Pos 10) und `VEE` (Pos 11) drei freie Pole genau dort,
wo die LAN-Adern ankommen.

| | vorher | jetzt |
|---|---|---|
| Masse der Sensoren | Mini-Wago `-X8`, 5-polig | direkt auf `A2U` Pos 9 (`GND`) und Pos 11 (`VEE`) |
| 3,3 V der Sensoren | Mini-Wago `-X7`, 5-polig | Mini-Wago `-X7`, **3-polig** (221-2413) |
| Speisung des Wagos | `W16` vom NodeMCU, 95 mm, 2-adrig | `W16` als Stichleitung von `A2U` Pos 10 (`VCC`), einadrig |
| Nordleiste Pos 10/11 | 2-poliges Gehäuse | **frei**, Gehäuse entfällt |
| Adern je LAN-Kabel | 2 Signal, 2 GND, 2 Versorgung, 2 Reserve | 2 Signal, 1 GND, 1 Versorgung, **4 Reserve** |

`-X8` entfällt also ersatzlos. Beide GND-Adern kommen auf eigene Kontakte — zwei
massive AWG24 in einem Dupont-Kontakt wären 0,41 mm² und damit über dem Fenster
AWG22–28 (0,33 mm²), eine Doppelbelegung wäre dort also nicht zulässig gewesen.

| Platz hinter `CLMP_3K` | Maße | Luft in x | Luft in z |
|---|---|---|---|
| vorher, 2 × 221-2415 gestapelt | 21 × 16,6 × 16,4 | **1,0 mm** | 4,6 mm |
| jetzt, 1 × 221-2413 einlagig | 13 × 16,6 × 8,2 | **9,0 mm** | 12,8 mm |

**Was es kostet.** Der Sensorstrom (4 × 5 mA) läuft jetzt über `W11` mit: 0,31 mV
über 70 mm AWG28, ein Zehntel eines ADC-Zählers. Der halbierte Querschnitt in der
LAN-Strecke kostet bei 20 m rund 2,6 Zähler. Beides sind **konstante Offsets**, die
Schritt 6 der Inbetriebnahme mitkalibriert — es wird durch dieselben Leitungen
kalibriert, durch die danach gemessen wird.

**Was es kostet, zweitens:** von den beiden Signaladern hat nur noch eine ihren
Paarpartner als Rückleiter. Bei einem Gleichspannungssignal, alle 10 s gemessen
und vierfach gemittelt, ist das zweitrangig — die Schleifenfläche bleibt der
Kabelquerschnitt. Zeigt sich ein Kanal doch unruhig, liegt die passende Ader noch
als Reserve im Kabel und kann über einen 2-poligen Wago nachgerüstet werden.

**Und:** Versorgung und Masse der Sensoren hängen damit am Multiplexer-Board.
Wird es zum Prüfen abgezogen, sind auch die Sensoren spannungslos.

**Eine Ausnahme zum Merken:** an der unteren Mux-Reihe sind sechs der sieben
Adern massiv (AWG24 aus den LAN-Kabeln). Nur die Stichleitung `W16` auf `VCC`
ist flexibles AWG28 — dort gilt die normale Crimpregel, nicht die für starre
Adern.


### Entschieden am 08.10. — der Puffer-Elko bleibt vorerst draußen

> **Teilweise überholt:** `-X3` ist am 09.10. entfallen. Falls der Elko doch
> kommt: Minus als zweite Ader unter die Minusschraube von `-T1`
> (Zwillings-Aderendhülse), Plus an `COM1` (ebenfalls Zwillingshülse; seit
> 24.10. liegt die Einspeisung an `COM2`).

**`-C1` und `W5` entfallen.** Begründung steht schon in § 10 des
Verdrahtungsplans: eine Gleichstromspule hat keinen Einschaltstoß, der Strom
steigt mit L/R an und überschreitet den Endwert nie. Der Puffer fängt nur den
**Lastsprung für die Regelung des Netzteils** ab — und ob die überhaupt
nachgibt, misst **Schritt 8 der Inbetriebnahme**: bei zwei offenen Ventilen die
Spannung an den Relaiskontakten. Bleibt sie über 11,5 V, wird der Elko nie
gebraucht.

**`-X3` bleibt trotzdem 3-polig** (221-2413). Pol 3 ist die Reserve für das
Minus des Elkos, falls Schritt 8 ihn doch verlangt. Neben dem Doppelrelais ist
im gravierten Feld `WAGO_M` (18,4 × 18,1 mm) Platz für **zwei 3-polige Wagos
übereinander**; einer davon ist `-X3`, der zweite Platz bleibt frei.

| | |
|---|---|
| Adern | 65 → **63** |
| `COM2` | führt jetzt nur noch `W3` — eine Zwillings-Aderendhülse weniger |
| Doppelkontakte | sieben → **sechs** |
| Fläche auf der Etage | x −63…−48 / y −6, 10 × 15 mm, wird frei |

**Wenn er nachgerüstet werden muss:** Minus in Pol 3 von `-X3`, Plus an `COM2`
— dann braucht `COM2` wieder eine Zwillings-Aderendhülse, weil dort schon `W3`
liegt. Der Platz dafür ist im Modell freigehalten. Der Preis ist, dass die Dose
dafür noch einmal auf muss; deshalb **Schritt 8 sorgfältig messen, bevor der
Kammerdeckel kommt**.

Der **100-µF-Elko am Relaismodul** bleibt — der sitzt am 3,3-V-Zweig und hat
mit dem 12-V-Kreis nichts zu tun.


### Entschieden am 09.10. — beide Wagos über dem Doppelrelais

> **Überholt.** `-X3` entfiel noch am 09.10., `-X7` wanderte am 11.10. in die
> 230-V-Kammer. Der Weg der Versorgungsadern durch `DURCH` gilt nicht mehr —
> siehe Nachtrag 24.10. am Ende.

**Unter der Etage sitzt keine Klemme mehr.** `-X7` ist aus dem Raum hinter
`CLMP_3K` in das gravierte Feld `WAGO_M` neben dem Doppelrelais gewandert und
steht dort mit `-X3` übereinander.

| | |
|---|---|
| `-X7` | **unten**, z 32,5…43,3 — wird einmal bestückt und nie wieder geöffnet |
| `-X3` | **oben**, z 43,3…54,1 — sein Pol 3 ist die Reserve für den Puffer-Elko, der Hebel muss erreichbar bleiben |
| Grundfläche | 13,0 × 16,6 mm im Feld 18,4 × 18,1 — 5,4 mm Luft in x, 1,5 mm in y |
| Höhe | Stapel 21,6 mm, Deckel bei z 62,0 — **7,9 mm Luft** |

Die Reihenfolge ist kein Zufall: beim Stapeln verdeckt der obere Wago die Hebel
des unteren. Deshalb liegt der unten, der fertig bestückt wird.

**Was sich an den Leitungen ändert:**

* Die beiden Versorgungsadern der LAN-Kabel laufen jetzt am linken Rahmen nach
  −y, **unter dem Abluftrohr hindurch** zusammen mit dem Ventilkabel, und durch
  `DURCH` unten links nach oben in `-X7`. Sie werden dadurch länger (115 statt
  60 mm), bleiben aber auf einem Weg, den es ohnehin gibt.
* `W16` kommt nicht mehr vom Multiplexer, sondern von der **Südleiste Pos 15**
  (`3V3 b`) — doppelt gekrimpt neben `W12`. Zwei AWG28 in einem Kontakt sind
  0,16 mm² und liegen damit gut im Fenster AWG22–28. Der Weg schrumpft auf 60 mm.
* **`W13` musste ausweichen.** Der Strang zum BME280 lief oberhalb der Etage
  genau dort, wo jetzt der Stapel steht — und der reicht bis z 54,1, es geht
  weder daneben noch darüber. Die Route ist 2,5 mm nach +x gerückt; westlichster
  Punkt der vier Adern ist jetzt x −48,0, der Stapel endet bei −50,4.

**Nachgerechnet:** keine fremde Ader kreuzt den Grundriss des Stapels mehr, und
kein Bauteil steht im Weg.

## 7. Reihenfolge beim Bauen

1. **Multiplexer vorbereiten:** Lötklecks auf die Pad-Brücke `GND`–`VEE`, beide Stiftleisten einlöten (oben 8-polig abgewinkelt, unten 11-polig gerade), `VEE` gegen `GND` durchklingeln.
2. `W13` und `W14` zuerst legen — beide laufen unter der Etage, danach kommt man dort nicht mehr hin.
3. `W6`, `W7`, `W8` **durch den Schutzschlauch schieben**, dann gemeinsam durch die obere linke Gummitülle und senkrecht gestapelt in `CLMP_3K` einlegen, Kabelbinder setzen. Unter der Etage bleibt nur die untere Mux-Reihe zu stecken.
4. Die **sechs LAN-Adern an der unteren Mux-Reihe** stecken (vier Signal, zwei Masse auf `GND` und `VEE`); die beiden orangen Versorgungsadern kurz hinter `CLMP_3K` auf `W17`/`W18` (rot) übergehen lassen und diese am Ostende des Multiplexers in `MCU_FREI` nach oben führen. Dann die Etage einsetzen.
5. NodeMCU, Multiplexer und Relais bestücken: `W10`, `W11`, `W12`, `W4`.
6. `W2` und `W3` am Relais auflegen.
7. 230-V-Kammer zuletzt: `W1` und `W9` in Wago L und N klemmen, **dann** `-X7` (3-polig) setzen und die 3,3-V-Adern (`W16` grün, `W17` und `W18` rot) durch den oberen Giebelschlitz auflegen. Dann Kammerdeckel, dann Gehäusedeckel.
8. **Ventil-Dose** bestücken: Schlauch von rechts, Wasser von unten, Abgang nach oben, Ablaufbohrung offen; drei Wagos, beide Spulen, beide Freilaufdioden — Elektrik oben, Wasserführung darunter.
9. Vor dem ersten Einschalten jede Ader beidseitig durchklingeln und die sieben
   Doppelkontakte einzeln ziehen.


### Nachtrag 24.10. — `-X7` in der 230-V-Kammer (Stand abends)

`-X7` ist ein **Wago 221, 3-polig**, in der **230-V-Kammer** — so steht er
auch im 3D-Modell. Die Zuleitungen `W17`/`W18` sind **rot**, die Speisung `W16`
ist **grün** (wie gebaut). Das Feld `WAGO_M` auf der Etage ist leer.

| `-X7` Pol | Ader | Schnitt | von |
|---|---|---|---|
| 1 | `W16` `+3V3` **grün** | 125 mm | NodeMCU `D`-Leiste Pos 15 (`3V3 b`), Doppelkontakt mit `W12` — läuft quer über den NodeMCU |
| 2 | `W17` `+3V3` rot | 155 mm | Übergang an der orangen LAN-Ader 1. OG |
| 3 | `W18` `+3V3` rot | 145 mm | Übergang an der orangen LAN-Ader 2. OG |

Kein Schrumpf- oder Isolierschlauch — nicht nötig und passt nicht in die Kammer (Malte, 24.10.). Welche Ader auf welchem
Pol liegt, ist elektrisch gleich — alle Pole sind verbunden. Die Zuordnung oben
ist die der Zeichnung. Die Zuleitungen laufen
durch den **oberen Giebelschlitz der Trennwand**. Erst `-X1`/`-X2` fertig
klemmen, dann `-X7` auflegen; 10 mm abisolieren, kein blankes Leiterende
außerhalb der Klemme, die Adern von den Netzadern weg fixieren.

Die Zeichnung `T100-Kabelsatz.html` ist von Hand nachgezogen, nicht neu
erzeugt.


### Nachtrag 21.12. — 3,3 V ohne Übergang, ein Gehäuse unten am Multiplexer

**Ein LAN-Kabel statt zwei.** Seit dem 20.12. führt nur ein LAN-Kabel aus der
Box (im Wellrohr bis in den Ventilkasten, dort Abzweig 1. OG auf ein zweites
LAN-Stück). In der Box liegen damit alle acht Adern eines Kabels auf:

| Ader | Netz | Ziel in der Box |
|---|---|---|
| blau | Signal Sensor 1. OG links | untere Mux-Reihe Pos 8 (`Y0`) |
| grün | Signal Sensor 1. OG Mitte | untere Mux-Reihe Pos 7 (`Y1`) |
| weiß-blau | Signal Sensor Mittelbalkon | untere Mux-Reihe Pos 6 (`Y2`) |
| weiß-grün | Signal Sensor Fensterkasten links | untere Mux-Reihe Pos 5 (`Y3`) |
| braun | Masse 1. OG | untere Mux-Reihe Pos 9 (`GND`) |
| weiß-braun | Masse 2. OG | untere Mux-Reihe Pos 11 (`VEE`) |
| orange | +3,3 V 1. OG | **`-X7` Pol 2**, direkt |
| weiß-orange | +3,3 V 2. OG | **`-X7` Pol 3**, direkt |

**Gehäuse unten am Multiplexer: ein 8-poliges über Pos 4…11** (wie in der
Fassung vom 09.10.), statt 5-polig über Pos 5…9 und 2-polig über 10/11. Leer
bleiben die Kammern über `Y4` (Pos 4) und `VCC` (Pos 10). Das Gehäuse endet
bündig an der +x-Kante der Platine und kann nicht versetzt gesteckt werden; mit
sechs belegten Kammern verkantet es kaum. Die Regel „höchstens fünf Pole“ vom
10.10. gilt hier nicht mehr. Gehäuse gesamt: 11 statt 12.

**`-X7` in der 230-V-Kammer:**

| `-X7` Pol | Ader | Länge | von |
|---|---|---|---|
| 1 | `W16` `+3V3` grün | 125 mm | NodeMCU `D`-Leiste Pos 15 (`3V3 b`), unverändert |
| 2 | LAN orange (+3,3 V 1. OG), massiv | ≈ 150 mm ab `CLMP_3K` | direkt, ohne Übergang |
| 3 | LAN weiß-orange (+3,3 V 2. OG), massiv | ≈ 150 mm ab `CLMP_3K` | direkt, ohne Übergang |

`W17` und `W18` (rote Litze) kommen heraus; die beiden Übergänge „Art
nachtragen“ entfallen. Am Box-Ende des LAN-Kabels dafür ≈ 15 cm Mantel
abziehen, die übrigen sechs Adern auf ihre Längen (60…75 mm) kürzen. Erst an
den Platz legen, dann abschneiden.

> **Korrigiert am 21.12. abends:** Hier stand ≈ 220 mm und ≈ 23 cm Mantel,
> doppelt gerechnet. Grundlage für die 150 mm sind die Schnittlängen der
> früheren `W17`/`W18` (155 / 145 mm) auf demselben Weg. Tischprobe am 21.12.
> bestanden: Rohwerte in Luft 773 / 780 / 776 / 769 an `Y0`…`Y3`, jeder Kanal
> am richtigen Sensor.

In der Kammer gilt wie am 24.10.: Wago-Lehre (11 mm), kein blankes Leiterende
außerhalb der Klemme, die Adern von den Netzadern und den Netz-Wagos weg
fixieren, kleine Schlaufe gegen Zug am Wago. Vorher Netzstecker ziehen. Die
massiven LAN-Adern nur einmal legen, nicht mehrfach hin- und herbiegen.
