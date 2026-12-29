# Firmware selbst bauen und flashen unter Windows

Diese Anleitung richtet einen Windows-10- oder -11-Rechner so ein, dass man die
Zisternen-Firmware mit VS Code und PlatformIO compilieren und per USB auf einen
NodeMCU v2 (ESP8266) spielen kann. Wer nur die fertige Firmware aufspielen will,
braucht das alles nicht, siehe [readme.md → Fertige Firmware](../readme.md#fertige-firmware).

Zeitbedarf: etwa 15 Minuten, davon das meiste Warten auf Downloads (rund 1 GB).

## 1. Einrichtungsskript ausführen

Ein Skript installiert alles Nötige und überspringt, was schon vorhanden ist:

| Schritt | Was passiert |
|---|---|
| Git for Windows | wird installiert, falls `git` fehlt |
| Visual Studio Code | wird für den angemeldeten Benutzer installiert, falls es fehlt |
| PlatformIO IDE | VS-Code-Erweiterung wird installiert |
| Firmware | `sensors-software` wird nach `Dokumente\GitHub\sensors-software` geklont, Branch `zisternenbetrieb`; ist der Ordner schon da, wird nur aktualisiert |
| Verknüpfung | „Airrohr-Firmware (VS Code)“ auf dem Desktop |

**PowerShell** öffnen (Startmenü → „PowerShell“ eintippen) und diese zwei Zeilen
einfügen:

```powershell
irm https://raw.githubusercontent.com/maltekob/sensors-software/zisternenbetrieb/airrohr-firmware/tools/setup-windows.ps1 -OutFile $env:TEMP\setup-airrohr.ps1
powershell -ExecutionPolicy Bypass -File $env:TEMP\setup-airrohr.ps1
```

Fragt Windows während der Git-Installation nach Administratorrechten, bestätigen.
Das Skript endet mit „Fertig.“. Bricht es mit einer roten Meldung ab, einfach erneut
starten; bereits erledigte Schritte werden übersprungen.

Wer das Repository schon geklont hat, kann das Skript auch direkt aus
`airrohr-firmware\tools\setup-windows.ps1` starten.

## 2. Erster Start

1. Auf dem Desktop **Airrohr-Firmware (VS Code)** doppelklicken.
2. Beim allerersten Start richtet die PlatformIO-Erweiterung ihren Kern ein (unten rechts
   erscheinen Meldungen). Danach fordert sie zu einem **Neustart von VS Code** auf, bitte
   bestätigen.
3. Fragt VS Code, ob man den Autoren des Ordners vertraut: **Ja**.
4. Einmal compilieren: `Strg+Umschalt+B`. Der erste Lauf lädt die ESP8266-Toolchain und
   die Bibliotheken und dauert einige Minuten. Am Ende steht `SUCCESS`.

## 3. Flashen

1. NodeMCU mit einem **Datenkabel** per USB anschließen (reine Ladekabel funktionieren nicht).
2. Prüfen, ob Windows ihn erkennt: *Terminal → Task ausführen… → 4 Angeschlossene Geräte
   anzeigen*. Es muss ein `COM`-Port erscheinen. Wenn nicht, fehlt der USB-Treiber:
   - Chip **CP2102** (meist Amica-Boards): [Silabs CP210x-Treiber](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)
   - Chip **CH340** (meist LoLin-Boards): [WCH CH341SER](https://www.wch-ic.com/downloads/CH341SER_EXE.html);
     zu Problemen mit neueren Versionen siehe [readme.md](../readme.md#wenn-das-flashen-über-usb-scheitert)
3. Flashen: *Terminal → Task ausführen… → 2 Firmware auf NodeMCU flashen (USB)*
   oder unten in der blauen Statusleiste auf den Pfeil **→** klicken.
   Der COM-Port wird selbst gefunden. Das Gerät wird zuerst gesichert (etwa 2 Minuten), WLAN und
   Einstellungen bleiben erhalten, auch beim Wechsel von der offiziellen airRohr-Firmware.
   Bricht es mit „Keine lesbaren Einstellungen“ ab, siehe [readme.md](../readme.md#selbst-bauen).
4. Ausgabe des Geräts ansehen: Task *3 Serieller Monitor* oder Stecker-Symbol 🔌 in der
   Statusleiste. Beenden mit `Strg+C`.

Scheitert das Flashen mit „Failed to connect“, zuerst das I2C-Modul an D3 abziehen,
siehe [readme.md](../readme.md#wenn-das-flashen-über-usb-scheitert).

Danach geht es weiter mit [readme.md → Einrichten](../readme.md#einrichten) (WLAN, Sensoren,
Kalibrierung).

## Die Bedienelemente in VS Code

| Aktion | Statusleiste unten | Task (*Terminal → Task ausführen…*) |
|---|---|---|
| Compilieren | ✓ | 1 Firmware compilieren (`Strg+Umschalt+B`) |
| Flashen per USB | → | 2 Firmware auf NodeMCU flashen (USB) |
| Serieller Monitor | 🔌 | 3 Serieller Monitor (9600 Baud) |
| COM-Ports anzeigen | – | 4 Angeschlossene Geräte anzeigen |
| Neuen Stand holen | ⟳ (Git) | 5 Neuesten Stand von GitHub holen |

Gebaut wird die Umgebung `nodemcuv2` (`default_envs` in `platformio.ini`). Sie ergibt
dieselbe Firmware wie der [Release](https://github.com/maltekob/sensors-software/releases/latest)
zum selben Stand. Prüfen lässt sich das mit der Prüfsumme aus dem Release:

```powershell
Get-FileHash .pio\build\nodemcuv2\firmware.bin
```

Zum Debuggen in der PlatformIO-Leiste die Umgebung `nodemcuv2_debug` wählen.

## Neue Version holen

Task *5 Neuesten Stand von GitHub holen*, danach neu compilieren und flashen.
Hat man selbst Dateien geändert, verweigert Git das Aktualisieren mit einer Meldung;
die eigenen Änderungen gehen dabei nicht verloren.

## Häufige Probleme

| Problem | Lösung |
|---|---|
| Statusleiste zeigt keine PlatformIO-Symbole | VS Code über die Desktop-Verknüpfung öffnen, nicht über *Datei → Ordner öffnen* auf `sensors-software`. PlatformIO braucht `airrohr-firmware` als obersten Ordner. |
| Task meldet, `pio.exe` sei nicht gefunden | PlatformIO-Erweiterung hat ihre Einrichtung noch nicht abgeschlossen. VS Code offen lassen, bis die Meldungen unten rechts verschwinden, dann neu starten. |
| `git` wird nicht gefunden | Nach der Git-Installation VS Code einmal ganz schließen und neu öffnen. |
| Skript startet nicht („Ausführung von Skripts ist deaktiviert“) | Den zweiten Befehl genau wie oben mit `-ExecutionPolicy Bypass` aufrufen. |
