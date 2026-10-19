# ============================================================================
#  WERKZEUG - NICHT TEIL DER FIRMWARE
#
#  Einmalige Instandsetzung von Messdaten auf der openSenseMap. Wird nicht
#  uebersetzt, nicht auf ein Geraet geladen und nicht regelmaessig ausgefuehrt.
#
#  ACHTUNG: Loescht Messwerte auf einem oeffentlichen Server. Das laesst sich
#  nicht rueckgaengig machen. Vor jeder weiteren Verwendung die Zeitfenster und
#  Sensor-IDe unten pruefen - sie gelten fuer einen bestimmten Vorfall.
#
#  Bereits ausgefuehrt am 20.10.2026. Entfernt wurden:
#    FgS 20 (.25)   3 x 1416 Werte   17.10. 13:45 - 18.10. 14:36 UTC
#    HaH 10 (.92)   3 x   35 Werte   19.10. 11:34 - 12:15 UTC
#  Nachgeprueft: Die Fenster sind leer, die uebrigen Sensoren derselben
#  Zeitraeume unveraendert (je 1416 bzw. 35 Punkte mit plausiblen Werten).
# ============================================================================

# Entfernt fehlerhafte Messwerte von der openSenseMap.
#
# Anlass: Ein unterversorgter BME280 liefert eingefrorene Registerinhalte, die als
# gueltige Zahlen durchgehen und veroeffentlicht werden (siehe BME280-AUSFALL.md).
# Die Firmware verwirft solche Werte seit dem 20.10.2026, bereits hochgeladene
# bleiben aber stehen.
#
# Das Loeschen verlangt eine Anmeldung am Konto; der Box-Schluessel reicht nicht,
# er darf nur Messwerte einliefern. Die Anmeldung passiert hier auf deinem Rechner,
# das Passwort wird nirgends gespeichert und nicht ausgegeben.
#
# Ablauf: Das Skript zeigt erst, was es loeschen wuerde, und fragt dann nach.
#
# Aufruf:   powershell -ExecutionPolicy Bypass -File opensensemap-messwerte-loeschen.ps1

$ErrorActionPreference = 'Stop'
$api = 'https://api.opensensemap.org'

# --------------------------------------------------------------------------
# Was entfernt werden soll. Die Zeitfenster sind in UTC und wurden so gewaehlt,
# dass sie ausschliesslich fehlerhafte Werte enthalten - geprueft am 20.10.2026:
# im Fenster lagen 1416 bzw. 35 Punkte, davon kein einziger unbeschaedigt.
# --------------------------------------------------------------------------
$auftraege = @(
    @{ box = '6a23eb14f6ce550007d55187'; name = 'FgS 20 (192.168.178.25)'
       von = '2026-10-17T13:45:00Z'; bis = '2026-10-18T14:36:00Z'
       sensoren = [ordered]@{
           'BME280_temperature' = '6a23eb14f6ce550007d5518b'
           'BME280_humidity'    = '6a23eb14f6ce550007d5518c'
           'BME280_pressure'    = '6a23eb14f6ce550007d5518d' } }
    @{ box = '6ad50f679f715c00083620e4'; name = 'HaH 10 (192.168.178.92)'
       von = '2026-10-19T11:34:00Z'; bis = '2026-10-19T12:15:00Z'
       sensoren = [ordered]@{
           'Temperatur'       = '6ad50f679f715c00083620e7'
           'rel. Luftfeuchte' = '6ad50f679f715c00083620e8'
           'Luftdruck'        = '6ad50f679f715c00083620e9' } }
)

# --------------------------------------------------------------------------
# Vorschau: Was liegt in den Fenstern?
# --------------------------------------------------------------------------
Write-Host "`nVorschau - diese Messwerte wuerden entfernt:`n" -ForegroundColor Cyan
$gesamt = 0
foreach ($a in $auftraege) {
    Write-Host ("  {0}   {1} bis {2} UTC" -f $a.name, $a.von, $a.bis)
    foreach ($t in $a.sensoren.Keys) {
        $u = "$api/boxes/$($a.box)/data/$($a.sensoren[$t])?from-date=$($a.von)&to-date=$($a.bis)"
        $d = Invoke-RestMethod -Uri $u -TimeoutSec 60
        $v = @($d | ForEach-Object { [double]$_.value })
        $gesamt += $v.Count
        if ($v.Count -eq 0) { Write-Host ("      {0,-20} keine Punkte" -f $t) }
        else {
            Write-Host ("      {0,-20} {1,5} Punkte   Spanne {2} .. {3}" -f $t, $v.Count,
                ($v | Measure-Object -Minimum).Minimum, ($v | Measure-Object -Maximum).Maximum)
        }
    }
}
Write-Host ("`n  Summe: {0} Messwerte`n" -f $gesamt) -ForegroundColor Cyan

if ($gesamt -eq 0) { Write-Host 'Nichts zu tun.' -ForegroundColor Green; exit 0 }

# Sehen die Werte wirklich fehlerhaft aus? Temperaturen unter -40 Grad und
# Druckwerte unter 800 hPa kann kein funktionierender Sensor liefern.
Write-Host 'Pruefe die Spannen oben. Erwartet werden unsinnige Werte:' -ForegroundColor Yellow
Write-Host '  Temperatur um -141 bzw. -147 Grad, Druck um 591 hPa, Feuchte 100 oder -1 Prozent.'
Write-Host 'Stehen dort plausible Messwerte, brich ab - dann stimmt das Zeitfenster nicht.'
$antwort = Read-Host "`nLoeschen? Das ist endgueltig. (ja/nein)"
if ($antwort -ne 'ja') { Write-Host 'Abgebrochen, nichts geaendert.' -ForegroundColor Green; exit 0 }

# --------------------------------------------------------------------------
# Anmeldung. Das Passwort bleibt auf diesem Rechner.
# --------------------------------------------------------------------------
$email = Read-Host "`nopenSenseMap-Konto (E-Mail oder Benutzername)"
$pw = Read-Host 'Passwort' -AsSecureString
$klar = [Runtime.InteropServices.Marshal]::PtrToStringAuto(
    [Runtime.InteropServices.Marshal]::SecureStringToBSTR($pw))
try {
    $anmeldung = Invoke-RestMethod -Uri "$api/users/sign-in" -Method POST -ContentType 'application/json' `
        -Body (@{ email = $email; password = $klar } | ConvertTo-Json) -TimeoutSec 40
    $jwt = $anmeldung.token
} finally {
    $klar = $null
    [GC]::Collect()
}
if (-not $jwt) { Write-Host 'Anmeldung fehlgeschlagen.' -ForegroundColor Red; exit 1 }
Write-Host 'Angemeldet.' -ForegroundColor Green

# --------------------------------------------------------------------------
# Loeschen
# --------------------------------------------------------------------------
$kopf = @{ Authorization = "Bearer $jwt" }
foreach ($a in $auftraege) {
    $body = @{ 'from-date' = $a.von; 'to-date' = $a.bis } | ConvertTo-Json
    foreach ($t in $a.sensoren.Keys) {
        $u = "$api/boxes/$($a.box)/$($a.sensoren[$t])/measurements"
        try {
            $r = Invoke-RestMethod -Uri $u -Method DELETE -Headers $kopf -ContentType 'application/json' -Body $body -TimeoutSec 120
            Write-Host ("  {0,-24} {1,-20} {2}" -f $a.name, $t, $r.message) -ForegroundColor Green
        } catch {
            $code = try { $_.Exception.Response.StatusCode.value__ } catch { '-' }
            Write-Host ("  {0,-24} {1,-20} FEHLER HTTP {2}" -f $a.name, $t, $code) -ForegroundColor Red
        }
    }
}

# --------------------------------------------------------------------------
# Gegenprobe
# --------------------------------------------------------------------------
Write-Host "`nGegenprobe - was steht jetzt noch in den Fenstern?`n" -ForegroundColor Cyan
foreach ($a in $auftraege) {
    foreach ($t in $a.sensoren.Keys) {
        $u = "$api/boxes/$($a.box)/data/$($a.sensoren[$t])?from-date=$($a.von)&to-date=$($a.bis)"
        $d = Invoke-RestMethod -Uri $u -TimeoutSec 60
        Write-Host ("  {0,-24} {1,-20} {2} Punkte" -f $a.name, $t, @($d).Count)
    }
}
Write-Host "`nFertig. Null Punkte bedeutet, dass die Luecke jetzt sauber ist." -ForegroundColor Green
