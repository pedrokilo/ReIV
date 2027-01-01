# Banco aislado de la tanda 1 y sus mutaciones. No lanza el juego ni toca su carpeta.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe')
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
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

# El banco lleva los bytes en batch1-fixture.h: comprobar que son los del EXE.
$image = [IO.File]::ReadAllBytes($GameExe)
$pe = [BitConverter]::ToInt32($image, 0x3C)
$sections = [BitConverter]::ToUInt16($image, $pe + 6)
$table = $pe + 24 + [BitConverter]::ToUInt16($image, $pe + 20)
$base = [BitConverter]::ToUInt32($image, $pe + 24 + 28)
$checked = 0
foreach ($match in [regex]::Matches((Get-Content -Raw 'reversing/Batch1/batch1-fixture.h'), 'B([0-9A-F]{6})\[\] = \{([^}]*)\}')) {
    $va = [Convert]::ToUInt32($match.Groups[1].Value, 16)
    $bytes = [byte[]]($match.Groups[2].Value.Split(',') | ForEach-Object { [Convert]::ToByte($_, 16) })
    $offset = $null
    for ($i = 0; $i -lt $sections; ++$i) {
        $at = $table + 40 * $i
        $start = $base + [BitConverter]::ToUInt32($image, $at + 12)
        if ($va -ge $start -and $va -lt $start + [BitConverter]::ToUInt32($image, $at + 16)) { $offset = [BitConverter]::ToUInt32($image, $at + 20) + $va - $start }
    }
    for ($i = 0; $i -lt $bytes.Length; ++$i) { if ($image[$offset + $i] -ne $bytes[$i]) { throw "Fixture distinta del EXE en $($match.Groups[1].Value)" } }
    ++$checked
}

$out = 'build/checks/batch1'
New-Item -ItemType Directory -Force "$out/obj" | Out-Null
$sources = @('source/core/GameAbi.cpp', 'source/rage/suite/src/rmptfx/ptxTimeLine.cpp',
    'source/rage/base/src/shaderMaterial/rageShaderMaterialGroup.cpp',
    'source/rage/suite/src/animExprData/crExpressionProcessor/ExpressionFilter.cpp',
    'source/rage/base/src/cranimation/crWeightSet.cpp', 'source/rage/suite/src/crmotiontree/crmtMotionTree.cpp',
    'source/rage/suite/src/crmotiontree/crmtFrameBufferDynamic.cpp', 'source/external/ART/AgentComponentsManager.cpp',
    'source/external/ART/AssetManager.cpp', 'source/game/frontend/CMediaStreamReaderCallback.cpp')
$log = cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /I source reversing/Batch1/check-batch1.cpp $sources "/Fe$out/check-batch1.exe" "/Fo$out/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 15; throw 'No compila el banco' }
$normal = & "$out/check-batch1.exe"
if ($LASTEXITCODE) { $normal; throw 'El banco falló' }
$normal | Select-Object -Last 1
$mutation = & "$out/check-batch1.exe" --mutate
if ($LASTEXITCODE) { $mutation; throw 'Mutaciones sin detectar' }
$mutation | Select-Object -Last 1

$hashes = [ordered]@{}
$files = @($sources) + @($sources | ForEach-Object { $_ -replace '\.cpp$', '.h' }) + 'reversing/Batch1/check-batch1.cpp', 'reversing/Batch1/batch1-fixture.h'
foreach ($file in $files) { $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower() }
$report = [ordered]@{ passed = $true; exe_sha256 = $canonical; fixtures_checked = $checked
    bank = "$($normal | Select-Object -Last 1)"; mutations = "$($mutation | Select-Object -Last 1)"
    comparisons = 'EAX (solo AL en los retornos bool; nada en los void), traza de llamadas externas con sus argumentos y 64 KB de memoria sintética'
    source_sha256 = $hashes }
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/validation-summary.json" -Encoding utf8
'PASS'
