#!/usr/bin/env python3
"""Flasht die Zisternen-Firmware per USB und erhaelt dabei WLAN und Einstellungen.

Warum nicht einfach "esptool write_flash 0x0"?
  Die offizielle airRohr-Firmware legt den Einstellungsspeicher (SPIFFS) bei 1 MB an
  (eagle.flash.4m3m.ld), diese Firmware bei 2 MB (eagle.flash.4m2m.ld, damit ein
  Update per WLAN in den Speicher passt). Nach einem einfachen Flashen findet die neue
  Firmware ihre Einstellungen nicht und startet ohne WLAN mit Vorgabewerten.

Ablauf: Geraet pruefen -> ganzen Speicher sichern -> Einstellungen suchen und
umziehen -> Firmware und Einstellungen schreiben -> Start pruefen.
Ohne gueltige Sicherung wird nichts geschrieben.

Die Sicherung enthaelt das WLAN-Passwort: nicht weitergeben, nicht einchecken.
"""
import argparse
import datetime
import glob
import json
import os
import re
import subprocess
import sys
import tempfile
import time

FLASH = 0x400000
FS_ENDE = 0x3FA000
FS_NEU = 0x200000        # diese Firmware (4m2m)
FS_ALT = 0x100000        # offizielle airRohr-Firmware (4m3m)
APP_MAX = 1044464
USB_SERIELL = (0x1A86, 0x10C4, 0x0403)  # CH340, CP210x, FTDI
PIO = os.environ.get("PLATFORMIO_CORE_DIR") or os.path.expanduser("~/.platformio")


def ende(text):
    sys.exit("ABBRUCH: " + text)


def mkspiffs():
    def finde():
        return glob.glob(os.path.join(PIO, "packages", "tool-mkspiffs", "mkspiffs*"))
    if not finde():
        print("Werkzeug mkspiffs wird einmalig installiert ...")
        subprocess.run([sys.executable, "-m", "platformio", "pkg", "install", "-g", "--tool",
                        "platformio/tool-mkspiffs@~1.200.0"], check=False)
    if not finde():
        ende("mkspiffs fehlt und liess sich nicht installieren (Internetverbindung?).")
    return finde()[0]


def spiffs(werkzeug, art, ordner, abbild, groesse):
    # mkspiffs kommt unter Windows mit Rueckwaertsschraegstrichen nicht zurecht
    ordner, abbild = ordner.replace(os.sep, "/"), abbild.replace(os.sep, "/")
    return subprocess.run([werkzeug, art, ordner, "-p", "256", "-b", "8192", "-s", str(groesse), abbild],
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode == 0


def lies_konfig(werkzeug, bereich):
    """Einstellungen aus einem SPIFFS-Abbild; None, wenn keine gueltigen darin stehen."""
    with tempfile.TemporaryDirectory() as tmp:
        abbild, ordner = os.path.join(tmp, "fs.bin"), os.path.join(tmp, "fs")
        os.mkdir(ordner)
        with open(abbild, "wb") as f:
            f.write(bereich)
        spiffs(werkzeug, "-u", ordner, abbild, len(bereich))
        for name in ("config.json", "config.json.old"):
            try:
                with open(os.path.join(ordner, name), encoding="utf-8") as f:
                    konfig = json.load(f)
            except (OSError, ValueError):
                continue
            if isinstance(konfig, dict) and konfig.get("wlanssid") and "SOFTWARE_VERSION" in konfig:
                return konfig
    return None


def baue_fs(werkzeug, konfig):
    """Neues SPIFFS-Abbild; konfig=None ergibt ein leeres Dateisystem."""
    with tempfile.TemporaryDirectory() as tmp:
        abbild, ordner = os.path.join(tmp, "fs.bin"), os.path.join(tmp, "fs")
        os.mkdir(ordner)
        if konfig is not None:
            with open(os.path.join(ordner, "config.json"), "w", encoding="utf-8") as f:
                json.dump(konfig, f, ensure_ascii=False, separators=(",", ":"))
        if not spiffs(werkzeug, "-c", ordner, abbild, FS_ENDE - FS_NEU):
            ende("Einstellungsspeicher liess sich nicht erzeugen.")
        with open(abbild, "rb") as f:
            daten = f.read()
    if konfig is not None and lies_konfig(werkzeug, daten) != konfig:
        ende("Gegenprobe des neuen Einstellungsspeichers fehlgeschlagen.")
    return daten


def plane(werkzeug, flash, neu):
    """Liefert (Beschreibung, neues FS-Abbild oder None = unveraendert lassen)."""
    if len(flash) != FLASH:
        ende("Sicherung ist nicht 4 MB gross.")
    zisterne = b"-zisterne" in flash[:FS_ALT]
    if neu:
        return "Einrichtung als neues Geraet, Einstellungen werden geleert", baue_fs(werkzeug, None)
    # Beide Speicherplaene enden an derselben Adresse. Nach einem Umzug koennen bei 1 MB
    # noch alte Reste lesbar sein, deshalb zaehlt zuerst der Plan der laufenden Firmware.
    for start in ((FS_NEU, FS_ALT) if zisterne else (FS_ALT, FS_NEU)):
        konfig = lies_konfig(werkzeug, flash[start:FS_ENDE])
        if konfig is None:
            continue
        if start == FS_NEU and zisterne:
            return "Einstellungen liegen bereits richtig und bleiben unveraendert", None
        # Sonst ersetzt die offizielle Firmware unsere beim naechsten Update wieder.
        konfig["auto_update"] = False
        # Bewaesserung erst nach bewusstem Einschalten.
        konfig.setdefault("pump_manual", 0)
        konfig.setdefault("pump_2_manual", 0)
        return ("Einstellungen (%d Werte) ziehen von %d MB nach 2 MB um; automatisches Update wird abgeschaltet"
                % (len(konfig), start >> 20), baue_fs(werkzeug, konfig))
    if not flash.strip(b"\xff"):
        return "Leeres neues Geraet", baue_fs(werkzeug, None)
    ende("Keine lesbaren Einstellungen gefunden. Neues Geraet oder fremde Firmware: mit --neu wiederholen.\n"
         "Aus einer frueheren Sicherung uebernehmen: --einstellungen-aus <Sicherung.bin>")


def finde_port():
    from serial.tools import list_ports
    ports = [p.device for p in list_ports.comports() if p.vid in USB_SERIELL]
    if not ports:
        ende("Kein NodeMCU am USB gefunden. Reines Ladekabel? Anderes Datenkabel probieren.")
    if len(ports) > 1:
        ende("Mehrere Geraete gefunden (%s). Mit --port auswaehlen." % ", ".join(ports))
    return ports[0]


def esptool(port, *args, mitlesen=False):
    befehl = [sys.executable, os.path.join(PIO, "packages", "tool-esptoolpy", "esptool.py"),
              "--chip", "esp8266", "--port", port, "--baud", "460800", *args]
    r = subprocess.run(befehl, stdout=subprocess.PIPE if mitlesen else None,
                       stderr=subprocess.STDOUT if mitlesen else None, universal_newlines=True)
    if r.returncode:
        ende("esptool ist gescheitert.\n%s\nBei 'Failed to connect' das I2C-Modul an D3 abziehen."
             % (r.stdout or "")[-600:])
    return r.stdout or ""


def pruefe_start(port, sekunden=30):
    """Startmeldungen auswerten. Es wird nichts davon ausgegeben (Zugangsdaten)."""
    import serial
    s = serial.Serial()
    s.port, s.baudrate, s.timeout, s.dtr, s.rts = port, 9600, 1, False, False
    s.open()
    s.rts = True
    time.sleep(0.2)
    s.rts = False
    text, bis = b"", time.time() + sekunden
    while time.time() < bis:
        text += s.read(512)
    s.close()
    if b"nicht lesbar" in text or b"failed to load json config" in text or b"failed to mount FS" in text:
        return False
    return True if text.strip(b"\x00\xff\r\n ") else None


def main():
    p = argparse.ArgumentParser(description="Zisternen-Firmware per USB flashen, Einstellungen erhalten")
    p.add_argument("--port", default="", help="z. B. COM3; ohne Angabe wird gesucht")
    p.add_argument("--firmware", default=os.path.join("builds", "latest_de.bin"))
    p.add_argument("--sicherungen", default=os.path.expanduser(os.path.join("~", "airrohr-sicherungen")))
    p.add_argument("--neu", action="store_true", help="neues Geraet: Einstellungen leeren")
    p.add_argument("--einstellungen-aus", metavar="BIN", help="Einstellungen aus einer 4-MB-Sicherung")
    p.add_argument("--nur-pruefen", metavar="BIN", help="nur an einer Sicherungsdatei planen, kein Geraet")
    a = p.parse_args()

    with open(a.firmware, "rb") as f:
        firmware = f.read()
    if firmware[:1] != b"\xe9" or b"-zisterne" not in firmware or len(firmware) > APP_MAX:
        ende("%s ist keine passende Zisternen-Firmware." % a.firmware)
    werkzeug = mkspiffs()

    if a.nur_pruefen:
        with open(a.nur_pruefen, "rb") as f:
            print("Plan:", plane(werkzeug, f.read(), a.neu)[0])
        return

    port = a.port.strip() or finde_port()
    info = esptool(port, "flash_id", mitlesen=True)
    mac = re.search(r"MAC: ([0-9a-f:]{17})", info)
    if not mac or "4MB" not in info:
        ende("Kein ESP8266 mit 4 MB Speicher an %s." % port)
    chip = str(int(mac.group(1).replace(":", "")[6:], 16))
    print("Geraet %s an %s" % (chip, port))

    os.makedirs(a.sicherungen, exist_ok=True)
    datei = os.path.join(a.sicherungen, "%s_%s.bin" % (chip, datetime.datetime.now().strftime("%Y-%m-%d_%H%M%S")))
    print("Sicherung nach %s (etwa 2 Minuten) ..." % datei)
    esptool(port, "read_flash", "0x0", hex(FLASH), datei, mitlesen=True)
    quelle = a.einstellungen_aus or datei
    with open(datei, "rb") as f:
        if len(f.read()) != FLASH:
            ende("Sicherung unvollstaendig.")
    with open(quelle, "rb") as f:
        flash = f.read()
    text, fs = plane(werkzeug, flash, a.neu)
    if fs is None and a.einstellungen_aus:
        # Quelle hat bereits den neuen Speicherplan: Einstellungen trotzdem aufspielen.
        text, fs = "Einstellungen werden aus der Sicherung uebernommen", flash[FS_NEU:FS_ENDE]
    print("Plan:", text)

    with tempfile.TemporaryDirectory() as tmp:
        teile = ["0x0", os.path.abspath(a.firmware)]
        if fs is not None:
            teile += [hex(FS_NEU), os.path.join(tmp, "fs.bin")]
            with open(teile[-1], "wb") as f:
                f.write(fs)
        esptool(port, "write_flash", *teile)

    print("Start wird geprueft (30 Sekunden) ...")
    ok = pruefe_start(port)
    if a.neu or not flash.strip(b"\xff"):
        print("FERTIG. Mit dem WLAN des Geraets verbinden und unter 192.168.4.1 einrichten.")
    elif ok:
        print("FERTIG. Einstellungen wurden gelesen. Bitte noch die Werteseite im WLAN aufrufen.")
    elif ok is None:
        print("Geflasht, aber keine Startmeldung empfangen. Bitte die Werteseite im WLAN aufrufen.")
    else:
        ende("Das Geraet kann seine Einstellungen nicht lesen. Sicherung: %s" % datei)


if __name__ == "__main__":
    main()
