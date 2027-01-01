# Banco aislado de rage::ptxDomainVortex/ptxDomainSphere y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = 'build/checks/ptxDomainChildren')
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
$base_src = 'source/rage/suite/src/rmptfx'
$sources = 'source/core/GameAbi.cpp', "$base_src/ptxDomainShape.cpp", "$base_src/ptxDomainVortex.cpp", "$base_src/ptxDomainSphere.cpp"
# Atribución: RTTI de las dos vtables, sus ranuras, la vtable que escribe cada constructor y quién lo llama.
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
foreach ($class in @(
    @{ name = 'Vortex'; vtable = 0x00EB85C0; ctor = 0x558CC0; callers = 0x557EED, 0x55A4E4; slots = 0x557500, 0x557F80, 0x557450, 0x557480, 0x5591D0, 0x558D90, 0x5574E0 },
    @{ name = 'Sphere'; vtable = 0x00EB8600; ctor = 0x5592B0; callers = 0x557F2D, 0x55A514; slots = 0x557500, 0x557F80, 0x557450, 0x557480, 0x559720, 0x559380, 0x557560 })) {
    $descriptor = U32 ((U32 ($class.vtable - 4)) + 12)
    $name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 48).Split([char]0)[0]
    if ($name -ne ".?AVptxDomain$($class.name)@rage@@") { throw "RTTI inesperado: $name" }
    $slot = 0
    foreach ($va in $class.slots) { if ((U32 ($class.vtable + 4 * $slot++)) -ne $va) { throw 'vtable distinta' } }
    if ((U32 ($class.ctor + 0x18)) -ne $class.vtable) { throw 'el constructor escribe otra vtable' }
    foreach ($at in $class.callers) {
        $offset = Offset $at
        if ($image[$offset] -ne 0xE8 -or $at + 5 + [BitConverter]::ToInt32($image, $offset + 1) -ne $class.ctor) { throw 'llamante del constructor distinto' }
    }
}

# X87.cpp va con /arch:IA32; el resto con SSE2, sin optimizar (como ReIV) y con /O2.
$results = [ordered]@{}
foreach ($flags in @('/Od /Oi', '/O2')) {
    $dir = "$OutDir/$($flags.Substring(1, 2))"
    New-Item -ItemType Directory -Force $dir | Out-Null
    $log = cl /nologo /c /std:c++17 /O2 /MT /arch:IA32 /W3 /I source source/core/X87.cpp "/Fo$dir/X87.obj" 2>&1
    if ($LASTEXITCODE) { $log; throw 'No compila X87.cpp' }
    $log = cl /nologo /std:c++17 $flags.Split(' ') /fp:precise /MT /EHsc /W3 /I source reversing/Classes/ptxDomainChildren/check.cpp $sources "$dir/X87.obj" "/Fe$dir/check.exe" "/Fo$dir/" 2>&1
    if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
    $log | Select-String 'warning'
    $normal = & "$dir/check.exe" $GameExe
    if ($LASTEXITCODE) { $normal; throw "El banco falló con $flags ($LASTEXITCODE)" }
    "$flags : $normal"
    $mutation = & "$dir/check.exe" $GameExe --mutate
    if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar con $flags ($LASTEXITCODE)" }
    "$flags : $mutation"
    $results[$flags] = "$normal; $mutation"
}

$hashes = [ordered]@{}
foreach ($file in "$base_src/ptxDomainShape.h", "$base_src/ptxDomainShape.cpp", "$base_src/ptxDomainVortex.h", "$base_src/ptxDomainVortex.cpp",
    "$base_src/ptxDomainSphere.h", "$base_src/ptxDomainSphere.cpp", 'reversing/Classes/ptxDomainChildren/check.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; results = $results
    comparisons = 'EAX completo (la matriz local como marca), traza de externos con argumentos (vectores y matrices locales por contenido) y 2 KB de memoria sintética; out[3] de 0x00559720 excluido'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
