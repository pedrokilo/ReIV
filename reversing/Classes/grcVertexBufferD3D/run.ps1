# Banco aislado de rage::grcVertexBufferD3D y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe',
    [string]$OutDir = 'build/checks/grcVertexBufferD3D')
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
$sources = 'source/core/GameAbi.cpp', 'source/rage/base/src/grcore/grcVertexBufferD3D.cpp'
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source reversing/Classes/grcVertexBufferD3D/check.cpp $sources "/Fe$OutDir/check.exe" "/Fo$OutDir/" 2>&1
if ($LASTEXITCODE) { $log; throw 'No compila el banco' }
$log | Select-String 'warning'
# Atribución: RTTI de la vtable, sus 3 8 ranuras y sus referencias.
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
$descriptor = U32 ((U32 0x00EBB4EC) + 12)
$name = [Text.Encoding]::ASCII.GetString($image, (Offset ($descriptor + 8)), 40).Split([char]0)[0]
if ($name -ne '.?AVgrcVertexBufferD3D@rage@@') { throw "RTTI inesperado: $name" }
$slot = 0
foreach ($va in 0x64F670, 0x64F9D0, 0x64FAC0, 0x64FB70, 0x64FC00, 0x64FD30, 0x64FDA0, 0x64F830) {
    if ((U32 (0x00EBB4F0 + 4 * $slot++)) -ne $va) { throw 'vtable distinta' } }
if ((U32 0x00EBB2D0) -ne 0x63C740) { throw 'vtable del padre distinta' }
# La vtable la escriben los dos constructores (0x0064F5E0, 0x0064F6A0) y el destructor.
$needle = [BitConverter]::GetBytes([uint32]0x00EBB4F0)
$writers = 0
for ($i = [Array]::IndexOf($image, $needle[0]); $i -ge 0; $i = [Array]::IndexOf($image, $needle[0], $i + 1)) {
    if ($image[$i + 1] -eq $needle[1] -and $image[$i + 2] -eq $needle[2] -and $image[$i + 3] -eq $needle[3]) { ++$writers } }
if ($writers -ne 3) { throw "Referencias a la vtable: $writers" }

$normal = & "$OutDir/check.exe" $GameExe
if ($LASTEXITCODE) { $normal; throw "El banco falló ($LASTEXITCODE)" }
$normal
$mutation = & "$OutDir/check.exe" $GameExe --mutate
if ($LASTEXITCODE) { $mutation; throw "Mutaciones sin detectar ($LASTEXITCODE)" }
$mutation

$hashes = [ordered]@{}
foreach ($file in 'source/rage/base/src/grcore/grcVertexBufferD3D.h', 'source/rage/base/src/grcore/grcVertexBufferD3D.cpp', 'reversing/Classes/grcVertexBufferD3D/check.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; bank = "$normal"; mutations = "$mutation"
    comparisons = 'EAX completo en constructores y destructores que devuelven this, AL en los retornos bool/byte, nada en las void; traza de llamadas con argumentos y 1,5 KB de memoria sintética; locales del llamante por contenido; Direct3D falso'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
