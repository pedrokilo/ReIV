# Banco aislado de rage::ptxSpriteRulePropList/ptxModelRulePropList y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = 'build/checks/ptxRulePropListChildren')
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
# El banco lleva los bytes en fixture.h: comprobar que son los del EXE.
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
$checked = 0
foreach ($match in [regex]::Matches((Get-Content -Raw "$PSScriptRoot/fixture.h"), 'B([0-9A-F]{6})\[\] = \{([^}]*)\}')) {
    $offset = Offset ([Convert]::ToUInt32($match.Groups[1].Value, 16))
    $bytes = [byte[]]($match.Groups[2].Value.Split(',') | ForEach-Object { [Convert]::ToByte($_.Trim(), 16) })
    for ($i = 0; $i -lt $bytes.Length; ++$i) { if ($image[$offset + $i] -ne $bytes[$i]) { throw "Fixture distinta del EXE en $($match.Groups[1].Value)" } }
    ++$checked
}
if ($checked -ne 16) { throw "Fixtures contrastadas: $checked, se esperaban 16" }
foreach ($class in @(
        @{ Name = '.?AVptxSpriteRulePropList@rage@@'; Table = 0x00EB8760; Slots = 0x55D9F0, 0x55D710, 0x55D9E0 },
        @{ Name = '.?AVptxModelRulePropList@rage@@'; Table = 0x00EB8924; Slots = 0x56A8C0, 0x56A5C0, 0x56A8B0 })) {
    $descriptor = U32 ((U32 ($class.Table - 4)) + 12)
    $name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 48).Split([char]0)[0]
    if ($name -ne $class.Name) { throw "RTTI inesperado: $name" }
    $slot = 0
    foreach ($va in $class.Slots) { if ((U32 ($class.Table + 4 * $slot++)) -ne $va) { throw 'vtable distinta' } }
}

New-Item -ItemType Directory -Force $OutDir | Out-Null
$sources = 'source/core/GameAbi.cpp', 'source/rage/suite/src/rmptfx/ptxRulePropList.cpp',
    'source/rage/suite/src/rmptfx/ptxSpriteRulePropList.cpp', 'source/rage/suite/src/rmptfx/ptxModelRulePropList.cpp'
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source reversing/Classes/ptxRulePropListChildren/check.cpp $sources "/Fe$OutDir/check.exe" "/Fo$OutDir/" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
$log | Select-String 'warning'
$normal = & "$OutDir/check.exe"
if ($LASTEXITCODE) { $normal; throw 'El banco falló' }
$normal
$mutation = & "$OutDir/check.exe" --mutate
if ($LASTEXITCODE) { $mutation; throw 'Mutaciones sin detectar' }
$mutation

$hashes = [ordered]@{}
foreach ($file in 'source/rage/suite/src/rmptfx/ptxSpriteRulePropList.h', 'source/rage/suite/src/rmptfx/ptxSpriteRulePropList.cpp', 'source/rage/suite/src/rmptfx/ptxModelRulePropList.h', 'source/rage/suite/src/rmptfx/ptxModelRulePropList.cpp', 'source/rage/suite/src/rmptfx/ptxRulePropList.h', 'source/rage/suite/src/rmptfx/ptxRulePropList.cpp', 'reversing/Classes/ptxRulePropListChildren/check.cpp', 'reversing/Classes/ptxRulePropListChildren/fixture.h') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; fixtures_checked = $checked
    bank = "$normal"; mutations = "$mutation"
    comparisons = 'EAX en las funciones que devuelven valor, traza de llamadas con argumentos (el vector local por contenido) y resumen de memoria, y 4 KB de memoria sintética'
    source_sha256 = $hashes }
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
