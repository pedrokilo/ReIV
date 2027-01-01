# Banco aislado de rage::phSleep y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = 'build/checks/phSleep')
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
$sources = 'source/core/GameAbi.cpp', 'source/rage/base/src/physics/phSleep.cpp'
# X87.cpp se compila aparte con /arch:IA32.
$log = cl /nologo /c /std:c++17 /O2 /MT /arch:IA32 /W3 /I source source/core/X87.cpp "/Fo$OutDir/X87.obj" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila X87.cpp' }
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source reversing/Classes/phSleep/check.cpp $sources "$OutDir/X87.obj" "/Fe$OutDir/check.exe" "/Fo$OutDir/" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
$log | Select-String 'warning'
# Atribución: RTTI de la vtable, sus 3 ranuras y sus referencias.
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
$descriptor = U32 ((U32 0x00EBBCDC) + 12)
$name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 40).Split([char]0)[0]
if ($name -ne '.?AVphSleep@rage@@') { throw "RTTI inesperado: $name" }
$slot = 0
foreach ($va in 0x697E40, 0x69AE90, 0x69B1F0) {
    if ((U32 (0x00EBBCE0 + 4 * $slot++)) -ne $va) { throw 'vtable distinta' } }
# La vtable solo la escriben los 4 cuerpos reconstruidos que la usan.
$needle = [BitConverter]::GetBytes([uint32]0x00EBBCE0)
$writers = 0
for ($i = [Array]::IndexOf($image, $needle[0]); $i -ge 0; $i = [Array]::IndexOf($image, $needle[0], $i + 1)) {
    if ($image[$i + 1] -eq $needle[1] -and $image[$i + 2] -eq $needle[2] -and $image[$i + 3] -eq $needle[3]) { ++$writers } }
if ($writers -ne 4) { throw "Referencias a la vtable: $writers" }

$normal = & "$OutDir/check.exe" $GameExe
if ($LASTEXITCODE) { $normal; throw "El banco falló ($LASTEXITCODE)" }
$normal
$mutation = & "$OutDir/check.exe" $GameExe --mutate
if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar ($LASTEXITCODE)" }
$mutation

$hashes = [ordered]@{}
foreach ($file in 'source/rage/base/src/physics/phSleep.h', 'source/rage/base/src/physics/phSleep.cpp', 'reversing/Classes/phSleep/check.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; bank = "$normal"; mutations = "$mutation"
    comparisons = 'EAX completo (constructor y destructor con borrado), AL en Slot2, nada en las 3 void; traza de llamadas con argumentos (salidas locales por contenido) y 1 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
