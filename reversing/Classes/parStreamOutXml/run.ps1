# Banco aislado de rage::parStreamOutXml y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe', [string]$OutDir = "build/checks/parStreamOutXml")
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path (Split-Path (Split-Path $PSScriptRoot -Parent) -Parent) -Parent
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

# Los bytes de fixture.h deben ser los del EXE; las vtables deben ser de la clase (RTTI).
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
function Text([uint32]$va) { $at = Offset $va; $end = [Array]::IndexOf($image, [byte]0, $at); [Text.Encoding]::ASCII.GetString($image, $at, $end - $at) }
$descriptor = U32 ((U32 0x00EB9ED4) + 12)
$name = Text ($descriptor + 8)
if ($name -ne '.?AVparStreamOutXml@rage@@') { throw "RTTI inesperado: $name" }
$slots = 0x5B5630, 0x5B7E60, 0x5B7E80, 0x5B81D0, 0x5B8290, 0x5B82B0, 0x5B81E0
for ($i = 0; $i -lt $slots.Count; ++$i) { if ((U32 (0x00EB9ED8 + 4 * $i)) -ne $slots[$i]) { throw "vtable inesperada en la ranura $i" } }
# Las cadenas que el banco sustituye deben ser las del EXE.
$constants = [regex]::Matches((Get-Content -Raw "$PSScriptRoot/check.cpp"), '\{ 0x([0-9a-f]{6}), "((?:[^"\\]|\\.)*)" \}')
foreach ($match in $constants) {
    $expected = $match.Groups[2].Value.Replace('\r', "`r").Replace('\n', "`n").Replace('\t', "`t").Replace('\"', '"')
    if ((Text ([Convert]::ToUInt32($match.Groups[1].Value, 16))) -cne $expected) { throw "Cadena distinta en $($match.Groups[1].Value)" }
}
if ($constants.Count -ne 19) { throw 'Faltan cadenas por contrastar' }
if ((Text 0x00E6B0A8) -cne 'content') { throw 'Cadena content inesperada' }
if ((Text 0x00FE7738).Substring(0, 64) -cne 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/') { throw 'Alfabeto inesperado' }

New-Item -ItemType Directory -Force "$OutDir/obj" | Out-Null
$sources = @('source/core/GameAbi.cpp', 'source/rage/base/src/parser/parStreamOutXml.cpp')
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source "$PSScriptRoot/check.cpp" $sources "/Fe$OutDir/check.exe" "/Fo$OutDir/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 15; throw 'No compila el banco' }
$normal = & "$OutDir/check.exe"
if ($LASTEXITCODE) { $normal; throw 'El banco falló' }
$normal | Select-Object -Last 1
$mutation = & "$OutDir/check.exe" --mutate
if ($LASTEXITCODE) { $mutation; throw 'Mutaciones sin detectar' }
$mutation | Select-Object -Last 1

$hashes = [ordered]@{}
$relative = 'reversing/Classes/parStreamOutXml'
foreach ($file in @($sources) + 'source/core/GameAbi.h', 'source/rage/base/src/parser/parStreamOutXml.h', "$relative/check.cpp", "$relative/fixture.h") {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; fixtures_checked = $checked
    bank = "$($normal | Select-Object -Last 1)"; mutations = "$($mutation | Select-Object -Last 1)"
    comparisons = 'EAX en las dos funciones que devuelven puntero, bytes desapilados, traza de llamadas y 64 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
