# Banco aislado de rage::ptxDomain y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = 'build/checks/ptxDomain')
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
$sources = 'source/core/GameAbi.cpp', 'source/rage/suite/src/rmptfx/ptxDomain.cpp'
# X87.cpp se compila aparte con /arch:IA32.
$log = cl /nologo /c /std:c++17 /O2 /MT /arch:IA32 /W3 /I source source/core/X87.cpp "/Fo$OutDir/X87.obj" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila X87.cpp' }
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source reversing/Classes/ptxDomain/check.cpp $sources "$OutDir/X87.obj" "/Fe$OutDir/check.exe" "/Fo$OutDir/" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
$log | Select-String 'warning'
# Atribución: RTTI de la vtable y sus 7 ranuras.
$image = [IO.File]::ReadAllBytes($GameExe)
$pe = [BitConverter]::ToInt32($image, 0x3C)
$sections = [BitConverter]::ToUInt16($image, $pe + 6)
$table = $pe + 24 + [BitConverter]::ToUInt16($image, $pe + 20)
$base = [BitConverter]::ToUInt32($image, $pe + 24 + 28)
function Offset([uint32]$va) {
    for ($i = 0; $i -lt $sections; ++$i) {
        $at = $table + 40 * $i
        $start = $base + [BitConverter]::ToUInt32($image, $at + 12)
        if ($va -ge $start -and $va -lt $start + [BitConverter]::ToUInt32($image, $at + 16)) { return [int]([BitConverter]::ToUInt32($image, $at + 20) + $va - $start) }
    }
    throw "VA fuera del archivo: $va"
}
function U32([uint32]$va) { [BitConverter]::ToUInt32($image, (Offset $va)) }
$descriptor = U32 ((U32 0x00EB859C) + 12)
$name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 40).Split([char]0)[0]
if ($name -ne '.?AVptxDomain@rage@@') { throw "RTTI inesperado: $name" }
$slot = 0
foreach ($va in 0x557500, 0x557F80, 0x557450, 0x557480, 0x5574B0, 0x558030, 0x5574D0) {
    if ((U32 (0x00EB85A0 + 4 * $slot++)) -ne $va) { throw 'vtable distinta' } }

$normal = & "$OutDir/check.exe" $GameExe
if ($LASTEXITCODE) { $normal; throw "El banco falló ($LASTEXITCODE)" }
$normal
$mutation = & "$OutDir/check.exe" $GameExe --mutate
if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar ($LASTEXITCODE)" }
$mutation

$hashes = [ordered]@{}
foreach ($file in 'source/rage/suite/src/rmptfx/ptxDomain.h', 'source/rage/suite/src/rmptfx/ptxDomain.cpp', 'reversing/Classes/ptxDomain/check.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; bank = "$normal"; mutations = "$mutation"
    comparisons = 'EAX completo, traza de llamadas externas con argumentos (el vector local por contenido) y 2 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
