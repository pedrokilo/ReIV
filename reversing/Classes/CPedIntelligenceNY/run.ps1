# Banco aislado de CPedIntelligenceNY y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = "$env:TEMP/reiv-checks/CPedIntelligenceNY")
$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path "$PSScriptRoot/../../..").Path
Set-Location $repoRoot
$canonical = 'ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c'
if ((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash.ToLower() -ne $canonical) { throw 'EXE distinto del canónico' }

# Atribución: RTTI y ranuras de la vtable, y el único llamante del constructor (la fábrica).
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
function Rtti([uint32]$vtable) {
    $descriptor = U32 ((U32 ($vtable - 4)) + 12)
    [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 64).Split([char]0)[0]
}
$expected = @{ 0x00E9F3DC = '.?AVCPedIntelligenceNY@@'; 0x00D81CE8 = '.?AVCPedIntelligence@@'
    0x00E9F274 = '.?AVCEventHandlerNY@@'; 0x00E9F3C8 = '.?AVCEventScannerNY@@'; 0x00D81CD8 = '.?AVCObjectScanner@@' }
foreach ($vtable in $expected.Keys) { if ((Rtti $vtable) -ne $expected[$vtable]) { throw "RTTI inesperado en $vtable" } }
$slots = (0..8 | ForEach-Object { '{0:x6}' -f (U32 (0x00E9F3DC + 4 * $_)) }) -join ','
if ($slots -ne '451a70,451a10,451a10,451ae0,451b50,451bd0,451c00,451a00,451a00') { throw "vtable inesperada: $slots" }
function CallTarget([uint32]$at) { [uint32](([int64]$at + 5 + [BitConverter]::ToInt32($image, (Offset ($at + 1)))) -band 0xFFFFFFFFL) }
foreach ($site in @(@(0x00443B91, 0x00451A20), @(0x00451A29, 0x009C3F40), @(0x00451A9D, 0x009C4160))) {
    if ($image[(Offset $site[0])] -ne 0xE8 -or (CallTarget $site[0]) -ne $site[1]) { throw "llamada inesperada en $($site[0])" }
}

$vs = & "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe" -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$tool = (Get-ChildItem "$vs/VC/Tools/MSVC" -Directory | Sort-Object Name -Descending | Select-Object -First 1).FullName
$root = 'C:/Program Files (x86)/Windows Kits/10'
$sdk = (Get-ChildItem "$root/Include" -Directory | Sort-Object Name -Descending | Select-Object -First 1).Name
$env:INCLUDE = "$tool/include;$root/Include/$sdk/ucrt;$root/Include/$sdk/shared;$root/Include/$sdk/um"
$env:LIB = "$tool/lib/x86;$root/Lib/$sdk/ucrt/x86;$root/Lib/$sdk/um/x86"
$env:PATH = "$tool/bin/Hostx64/x86;$env:PATH"
New-Item -ItemType Directory -Force $OutDir | Out-Null
$dir = 'source/game/Peds/PedIntelligence'
$sources = 'source/core/GameAbi.cpp', "$dir/CPedIntelligenceNY.cpp"
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source "$PSScriptRoot/check.cpp" $sources "/Fe$OutDir/check.exe" "/Fo$OutDir/" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
$log | Select-String 'warning'
$normal = & "$OutDir/check.exe" $GameExe
if ($LASTEXITCODE) { $normal; throw "El banco falló ($LASTEXITCODE)" }
$normal
$mutation = & "$OutDir/check.exe" $GameExe --mutate
if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar ($LASTEXITCODE)" }
$mutation

$hashes = [ordered]@{}
foreach ($file in @($sources) + "$dir/CPedIntelligenceNY.h", 'source/core/GameAbi.h', 'reversing/Classes/CPedIntelligenceNY/check.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; bank = "$normal"; mutations = "$mutation"
    comparisons = 'EAX completo (salvo el destructor void del padre), bytes desapilados por el original, traza de llamadas externas con argumentos y 12 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
