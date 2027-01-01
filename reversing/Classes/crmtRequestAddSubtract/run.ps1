# Banco aislado de rage::crmtRequestAddSubtract y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe', [string]$OutDir = 'build/checks/crmtRequestAddSubtract')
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
$descriptor = U32 ((U32 (0x00EB6EB4 - 4)) + 12)
$name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 64).Split([char]0)[0]
if ($name -ne '.?AVcrmtRequestAddSubtract@rage@@') { throw "RTTI inesperado: $name" }
$slots = 0..2 | ForEach-Object { '{0:x6}' -f (U32 (0x00EB6EB4 + 4 * $_)) }
if (($slots -join ',') -ne '5118e0,5119c0,511a00') { throw "vtable inesperada: $slots" }
# Atribución de las no virtuales y de la compartida: destino de cada llamada directa conocida.
foreach ($c in @(@(0x009EF176, 0x511910), @(0x009EF188, 0x5119F0), @(0x009EF390, 0x511960), @(0x00511A58, 0x511810), @(0x005117EC, 0x511810))) {
    $target = [int64]$c[0] + 5 + [BitConverter]::ToInt32($image, (Offset ($c[0] + 1)))
    if ($target -ne $c[1]) { throw ('llamada inesperada en {0:x}' -f $c[0]) }
}

New-Item -ItemType Directory -Force "$OutDir/obj" | Out-Null
$dir = 'source/rage/suite/src/crmotiontree'
$names = 'crmtObserverFunctor','crmtRequest','crmtRequestSource_2_2416d6ba70dd','crmtRequestAddSubtract'
$sources = @('source/core/GameAbi.cpp') + @($names | ForEach-Object { "$dir/$_.cpp" })
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source "$PSScriptRoot/check.cpp" $sources "/Fe$OutDir/check.exe" "/Fo$OutDir/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 15; throw 'No compila el banco' }
$normal = & "$OutDir/check.exe"
if ($LASTEXITCODE) { $normal; throw 'El banco falló' }
$normal | Select-Object -Last 3
$mutation = & "$OutDir/check.exe" --mutate
if ($LASTEXITCODE) { $mutation; throw 'Mutaciones sin detectar' }
$mutation | Select-Object -Last 1

$hashes = [ordered]@{}
$relative = 'reversing/Classes/crmtRequestAddSubtract'
$headers = $names | ForEach-Object { "$dir/$_.h" }
foreach ($file in @($sources) + @($headers) + 'source/core/GameAbi.h', "$relative/check.cpp", "$relative/fixture.h") {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; fixtures_checked = $checked
    bank = "$($normal | Select-Object -Last 1)"; coverage = @($normal | Select-Object -Last 3 | Select-Object -First 2); mutations = "$($mutation | Select-Object -Last 1)"
    comparisons = 'EAX completo (salvo 0x005119C0, 0x005119F0 y 0x00511810, void), bytes desapilados, traza de llamadas (el local del llamante por contenido) y 64 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
