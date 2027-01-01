# Banco aislado de rage::phRopeContact y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe', [string]$OutDir = 'build/checks/phRopeContact')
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
$descriptor = U32 ((U32 0x00EBCA60) + 12)
$name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 48).Split([char]0)[0]
if ($name -ne '.?AVphRopeContact@rage@@') { throw "RTTI inesperado: $name" }
$slots = 0x70BB60, 0x70D5A0, 0x70D5C0, 0x70D5F0, 0x70D620, 0x70D650, 0x70D6F0, 0x70D8A0, 0x70DB60, 0x70DC20, 0x5FDCD0, 0x70DD40, 0x70DD50, 0x70DD80, 0x70DDF0
for ($i = 0; $i -lt $slots.Length; ++$i) { if ((U32 (0x00EBCA64 + 4 * $i)) -ne $slots[$i]) { throw "vtable inesperada en la ranura $i" } }
# phContact es base en +0x10 (jerarquía RTTI).
$hierarchy = U32 ((U32 0x00EBCA60) + 16)
$baseDescriptor = U32 ((U32 ($hierarchy + 12)) + 4)
if ((U32 ($baseDescriptor + 8)) -ne 0x10) { throw 'desplazamiento de phContact inesperado' }

New-Item -ItemType Directory -Force "$OutDir/obj" | Out-Null
$sources = @('source/core/GameAbi.cpp', 'source/rage/base/src/physics/phRopeContact.cpp')
$log = cl /nologo /std:c++17 /O2 /MT /W3 /c /arch:IA32 /I source source/core/X87.cpp "/Fo$OutDir/obj/X87.obj" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 15; throw 'No compila X87.cpp' }
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source "$PSScriptRoot/check.cpp" $sources "$OutDir/obj/X87.obj" "/Fe$OutDir/check.exe" "/Fo$OutDir/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 15; throw 'No compila el banco' }
$normal = & "$OutDir/check.exe"
if ($LASTEXITCODE) { $normal; throw 'El banco falló' }
$normal | Select-Object -Last 1
$mutation = & "$OutDir/check.exe" --mutate
if ($LASTEXITCODE) { $mutation; throw 'Mutaciones sin detectar' }
$mutation | Select-Object -Last 1

$hashes = [ordered]@{}
$relative = 'reversing/Classes/phRopeContact'
foreach ($file in @($sources) + 'source/core/GameAbi.h', 'source/core/X87.h', 'source/core/X87.cpp', 'source/rage/base/src/physics/phRopeContact.h', "$relative/check.cpp", "$relative/fixture.h") {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; fixtures_checked = $checked
    bank = "$($normal | Select-Object -Last 1)"; mutations = "$($mutation | Select-Object -Last 1)"
    comparisons = 'retorno (EAX, AL en el bool, ST0 o XMM0), bytes desapilados, traza de llamadas y 64 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
