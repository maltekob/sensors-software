<#
.SYNOPSIS
  Richtet einen Windows-Rechner ein, um die airRohr-Firmware (Zisternenbetrieb)
  mit VS Code und PlatformIO zu compilieren und auf einen NodeMCU zu flashen.

.DESCRIPTION
  Jeder Schritt prueft zuerst, ob er schon erledigt ist, und wird dann
  uebersprungen. Das Skript kann also gefahrlos mehrfach laufen.
  Es braucht keine Administratorrechte: Git und VS Code werden fuer den
  angemeldeten Benutzer installiert.

    1. Git for Windows
    2. Visual Studio Code
    3. VS-Code-Erweiterung PlatformIO IDE
    4. Repository klonen (bzw. aktualisieren) und Branch auschecken
    5. Desktop-Verknuepfung "Airrohr-Firmware (VS Code)"

  Aufruf (in PowerShell):
    powershell -ExecutionPolicy Bypass -File setup-windows.ps1
#>
param(
	[string]$RepoUrl   = "https://github.com/maltekob/sensors-software.git",
	[string]$Branch    = "zisternenbetrieb",
	[string]$TargetDir = (Join-Path ([Environment]::GetFolderPath('MyDocuments')) "GitHub\sensors-software")
)

$ErrorActionPreference = "Stop"
$ProgressPreference    = "SilentlyContinue"   # macht Invoke-WebRequest deutlich schneller
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

function Write-Step($text) { Write-Host ""; Write-Host "==> $text" -ForegroundColor Cyan }
function Write-Ok($text)   { Write-Host "    OK: $text" -ForegroundColor Green }

function Update-SessionPath {
	$env:Path = [Environment]::GetEnvironmentVariable("Path", "Machine") + ";" +
	            [Environment]::GetEnvironmentVariable("Path", "User")
}

function Find-Git {
	$cmd = Get-Command git -ErrorAction SilentlyContinue
	if ($cmd) { return $cmd.Source }
	foreach ($p in @("$env:LOCALAPPDATA\Programs\Git\cmd\git.exe",
	                 "$env:ProgramFiles\Git\cmd\git.exe")) {
		if (Test-Path $p) { return $p }
	}
	return $null
}

function Find-Code {
	$cmd = Get-Command code -ErrorAction SilentlyContinue
	if ($cmd) { return $cmd.Source }
	foreach ($p in @("$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd",
	                 "$env:ProgramFiles\Microsoft VS Code\bin\code.cmd")) {
		if (Test-Path $p) { return $p }
	}
	return $null
}

function Invoke-Installer($url, $fileName, $arguments) {
	$dir = Join-Path $env:TEMP ("airrohr-setup-" + [guid]::NewGuid().ToString("N"))
	New-Item -ItemType Directory -Path $dir | Out-Null
	$file = Join-Path $dir $fileName
	Write-Host "    Lade $url"
	Invoke-WebRequest -Uri $url -OutFile $file -UseBasicParsing
	Write-Host "    Installiere (das kann ein bis zwei Minuten dauern) ..."
	$proc = Start-Process -FilePath $file -ArgumentList $arguments -Wait -PassThru
	Remove-Item -Recurse -Force $dir
	if ($proc.ExitCode -ne 0) { throw "Installer $fileName endete mit Fehlercode $($proc.ExitCode)" }
	Update-SessionPath
}

# ---------------------------------------------------------------------------
Write-Step "1/5 Git for Windows"
$git = Find-Git
if ($git) {
	Write-Ok "bereits vorhanden: $git"
} else {
	$release = Invoke-RestMethod -Uri "https://api.github.com/repos/git-for-windows/git/releases/latest" -UseBasicParsing
	$asset = $release.assets | Where-Object { $_.name -match '^Git-[\d\.]+-64-bit\.exe$' } | Select-Object -First 1
	if (-not $asset) { throw "Kein Git-Installer im neuesten Release gefunden." }
	Invoke-Installer $asset.browser_download_url $asset.name `
		"/VERYSILENT /NORESTART /NOCANCEL /SP- /SUPPRESSMSGBOXES /CURRENTUSER"
	$git = Find-Git
	if (-not $git) { throw "Git wurde installiert, ist aber nicht auffindbar." }
	Write-Ok "installiert: $git"
}

# ---------------------------------------------------------------------------
Write-Step "2/5 Visual Studio Code"
$code = Find-Code
if ($code) {
	Write-Ok "bereits vorhanden: $code"
} else {
	Invoke-Installer "https://update.code.visualstudio.com/latest/win32-x64-user/stable" "VSCodeUserSetup.exe" `
		"/VERYSILENT /NORESTART /MERGETASKS=!runcode,addtopath,addcontextmenufiles,addcontextmenufolders"
	$code = Find-Code
	if (-not $code) { throw "VS Code wurde installiert, ist aber nicht auffindbar." }
	Write-Ok "installiert: $code"
}

# ---------------------------------------------------------------------------
Write-Step "3/5 PlatformIO-Erweiterung fuer VS Code"
$extensions = & $code --list-extensions
if ($extensions -contains "platformio.platformio-ide") {
	Write-Ok "bereits installiert"
} else {
	& $code --install-extension platformio.platformio-ide --force
	Write-Ok "installiert (PlatformIO Core wird beim ersten Start von VS Code eingerichtet)"
}

# ---------------------------------------------------------------------------
Write-Step "4/5 Firmware-Repository"
if (Test-Path (Join-Path $TargetDir ".git")) {
	Write-Host "    Vorhanden in $TargetDir - hole neuesten Stand"
	& $git -C $TargetDir fetch origin
	$current = (& $git -C $TargetDir rev-parse --abbrev-ref HEAD).Trim()
	if ($current -ne $Branch) {
		Write-Host "    Hinweis: ausgecheckt ist '$current', nicht '$Branch'. Es wird nichts umgeschaltet." -ForegroundColor Yellow
	} else {
		& $git -C $TargetDir pull --ff-only
	}
} else {
	New-Item -ItemType Directory -Force -Path (Split-Path $TargetDir) | Out-Null
	& $git clone --branch $Branch $RepoUrl $TargetDir
	if ($LASTEXITCODE -ne 0) { throw "git clone ist fehlgeschlagen." }
	& $git -C $TargetDir remote add upstream https://github.com/opendata-stuttgart/sensors-software.git
}
& $git -C $TargetDir submodule update --init arduino/libs/SHT1x
Write-Ok "$TargetDir (Branch $Branch)"

# ---------------------------------------------------------------------------
Write-Step "5/5 Desktop-Verknuepfung"
$workspace = Join-Path $TargetDir "airrohr-firmware\airrohr-firmware.code-workspace"
$codeExe   = Join-Path (Split-Path (Split-Path $code)) "Code.exe"
$link      = Join-Path ([Environment]::GetFolderPath('Desktop')) "Airrohr-Firmware (VS Code).lnk"
$shortcut  = (New-Object -ComObject WScript.Shell).CreateShortcut($link)
$shortcut.TargetPath       = $codeExe
$shortcut.Arguments        = "`"$workspace`""
$shortcut.WorkingDirectory = Split-Path $workspace
$shortcut.IconLocation     = "$codeExe,0"
$shortcut.Save()
Write-Ok $link

Write-Host ""
Write-Host "Fertig. Weiter mit der Anleitung airrohr-firmware\INSTALLATION.md, Abschnitt 'Erster Start'." -ForegroundColor Green
