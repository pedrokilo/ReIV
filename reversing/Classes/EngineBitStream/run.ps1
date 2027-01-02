# Banco aislado del flujo de bits de la base del motor y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = 'build/checks/EngineBitStream')
$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path "$PSScriptRoot/../../..").Path
Set-Location $repoRoot
$canonical = 'ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c'
if ((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash.ToLower() -ne $canonical) { throw 'EXE distinto del canónico' }
$vs = & "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe" -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$tool = (Get-ChildItem "$vs/VC/Tools/MSVC" -Directory | Sort-Object Name -Descending | Select-Object -First 1).FullName
$root = 'C:/Program Files (x86)/Windows Kits/10'
$sdk = (Get-ChildItem "$root/Include" -Directory | Sort-Object Name -Descending | Select-Object -First 1).Name
$env:INCLUDE = "$tool/include;$root/Include/$sdk/ucrt;$root/Include/$sdk/shared;$root/Include/$sdk/um"
$env:LIB = "$tool/lib/x86;$root/Lib/$sdk/ucrt/x86;$root/Lib/$sdk/um/x86"
$env:PATH = "$tool/bin/Hostx64/x86;$env:PATH"
New-Item -ItemType Directory -Force $OutDir | Out-Null
$code = 'source/rage/base/src/data/datBitStream.cpp'
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source reversing/Classes/EngineBitStream/check.cpp $code "/Fe$OutDir/check.exe" "/Fo$OutDir/" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
$log | Select-String 'warning'
$normal = & "$OutDir/check.exe" $GameExe
if ($LASTEXITCODE) { $normal; throw "El banco falló ($LASTEXITCODE)" }
$normal
$mutation = & "$OutDir/check.exe" $GameExe --mutate
if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar ($LASTEXITCODE)" }
$mutation

$hashes = [ordered]@{}
foreach ($file in 'source/rage/base/src/data/datBitStream.h', 'source/rage/base/src/data/datBitStream.cpp',
    'reversing/Classes/EngineBitStream/check.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; bank = "$normal"; mutations = "$mutation"
    comparisons = 'AL en 0x00441C30 y 0x00441D00, nada en las void; página de 4 KB completa (objeto, salida y datos), fallos de acceso y su dirección, y ESP/EBX/ESI/EDI/EBP del original'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
