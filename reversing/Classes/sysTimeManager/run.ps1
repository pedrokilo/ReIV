# Banco aislado de sysTimeManager y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe', [string]$OutDir = 'build/checks/sysTimeManager')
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

New-Item -ItemType Directory -Force "$OutDir/obj" | Out-Null
$sources = 'source/core/GameAbi.cpp', 'source/rage/base/src/system/sysTimeManager.cpp'
# Las partes x87 se compilan sin SSE.
$log = cl /nologo /c /std:c++17 /O2 /MT /EHa /W3 /arch:IA32 /I source source/rage/base/src/system/sysTimeManagerX87.cpp "/Fo$OutDir/obj/sysTimeManagerX87.obj" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila sysTimeManagerX87.cpp' }
$log = cl /nologo /std:c++17 /O2 /MT /EHa /W3 /I source "$PSScriptRoot/check.cpp" $sources "$OutDir/obj/sysTimeManagerX87.obj" "/Fe$OutDir/check.exe" "/Fo$OutDir/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 15; throw 'No compila el banco' }
$log | Select-String 'warning'
$normal = & "$OutDir/check.exe" $GameExe
if ($LASTEXITCODE) { $normal; throw "El banco falló ($LASTEXITCODE)" }
$normal
$mutation = & "$OutDir/check.exe" $GameExe --mutate 2>$null
if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar ($LASTEXITCODE)" }
$mutation

$hashes = [ordered]@{}
$relative = 'reversing/Classes/sysTimeManager'
foreach ($file in @($sources) + 'source/rage/base/src/system/sysTimeManagerX87.cpp', 'source/rage/base/src/system/sysTimeManager.h',
    'source/core/GameAbi.h', "$relative/check.cpp") {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; bank = "$normal"; mutations = "$mutation"
    comparisons = 'EAX (solo dtor y instancia estática), control/estado/etiquetas x87, MXCSR, traza con memoria, 1 KB sintético, bytes desapilados, EBX/ESI/EDI y dirección del fallo; no ECX/EDX/flags ni EAX de las funciones void'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
