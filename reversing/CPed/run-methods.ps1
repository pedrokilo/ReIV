# Banco de los métodos no virtuales (check-methods.cpp): 28 cuerpos originales contra
# CPed.cpp/CPlayerPed.cpp, y una mutación de la fuente por función, que debe fallar.
# No lanza el juego ni escribe en su carpeta.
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

$out = 'build/checks/methods'
New-Item -ItemType Directory -Force "$out/obj", "$out/mutant" | Out-Null
$ped = 'source/game/Peds/CPed.cpp'
$player = 'source/game/Peds/CPlayerPed.cpp'
$others = @('source/core/Hooks.cpp', 'source/hooks/Bridge.cpp', 'source/hooks/ReplacementDeps.cpp', 'source/hooks/ReplacementDepsPed.cpp',
    'source/hooks/ReplacementDetours.cpp', 'source/hooks/ReplacementDetoursPed.cpp',
    'source/game/renderer/DrawLists/CBaseDC.cpp', 'source/game/renderer/DrawLists/CDrawRectDC.cpp',
    'source/game/renderer/DrawLists/CDrawSpriteDC.cpp', 'source/rage/AtStringHash.cpp', 'source/hooks/ReplacementStartup.cpp',
    'source/core/GameAbi.cpp',
    'source/hooks/ReplacementDepsBatch1.cpp',
    'source/hooks/ReplacementDetoursBatch1.cpp',
    'source/rage/suite/src/rmptfx/ptxTimeLine.cpp',
    'source/rage/base/src/shaderMaterial/rageShaderMaterialGroup.cpp',
    'source/rage/suite/src/animExprData/crExpressionProcessor/ExpressionFilter.cpp',
    'source/rage/base/src/cranimation/crWeightSet.cpp',
    'source/rage/suite/src/crmotiontree/crmtMotionTree.cpp',
    'source/rage/suite/src/crmotiontree/crmtFrameBufferDynamic.cpp',
    'source/external/ART/AgentComponentsManager.cpp',
    'source/external/ART/AssetManager.cpp',
    'source/game/frontend/CMediaStreamReaderCallback.cpp',
    'source/hooks/ReplacementDepsBatch2.cpp',
    'source/hooks/ReplacementDetoursBatch2.cpp',
    'source/rage/base/src/grpostfx/CPostFX.cpp',
    'source/rage/suite/src/crmotiontree/crmtComposerOptimizedData.cpp',
    'source/rage/suite/src/crmotiontree/crmtComposerOptimized/CombiningFilter.cpp',
    'source/rage/suite/src/crmotiontree/crmtObserverFunctor.cpp',
    'source/hooks/ReplacementDepsBatch3.cpp',
    'source/hooks/ReplacementDetoursBatch3.cpp',
    'source/rage/base/src/cranimation/crFrame.cpp',
    'source/rage/suite/src/rmptfx/rmPtfxShader.cpp',
    'source/rage/base/src/grmodel/grmShaderPreset.cpp',
    'source/rage/suite/src/rmptfx/ptxRulePropList.cpp',
    'source/rage/base/src/creature/crCreatureComponentExtraDofs.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequest.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestSource_1_77ed73fe66fd.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestFrame.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestExtrapolate.cpp',
    'source/hooks/ReplacementDepsBatch4.cpp',
    'source/hooks/ReplacementDetoursBatch4.cpp',
    'source/rage/base/src/shaderMaterial/rageShaderMaterialTemplate.cpp',
    'source/game/frontend/html/CHtmlNode.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestSource_2_2416d6ba70dd.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestAddSubtract.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestBlend.cpp',
    'source/rage/suite/src/crmotiontree/crmtRequestAnimation.cpp',
    'source/rage/suite/src/shadercontrollers/SkyDome.cpp',
    'source/hooks/ReplacementDepsBatch5.cpp',
    'source/hooks/ReplacementDetoursBatch5.cpp',
    'source/rage/base/src/shaderMaterial/rageShaderMaterialUserData.cpp',
    'source/game/event/CEventGroup.cpp',
    'source/rage/suite/src/rmptfx/ptxDomain.cpp',
    'source/rage/suite/src/rmptfx/ptxSpriteRulePropList.cpp',
    'source/rage/suite/src/rmptfx/ptxModelRulePropList.cpp',
    'source/game/Peds/PedIntelligence/CPedIntelligenceNY.cpp',
    'source/rage/suite/src/fragment/fragTuneStruct.cpp',
    'source/hooks/ReplacementDepsBatch6.cpp',
    'source/hooks/ReplacementDetoursBatch6.cpp',
    'source/rage/base/src/shaderMaterial/rageShaderMaterial.cpp',
    'source/rage/base/src/parser/parStreamOutXml.cpp',
    'source/game/control/replay/CReplayButton.cpp',
    'source/rage/suite/src/rmptfx/ptxDomainShape.cpp',
    'source/rage/suite/src/rmptfx/ptxDomainVortex.cpp',
    'source/rage/suite/src/rmptfx/ptxDomainSphere.cpp',
    'source/rage/base/src/creature/crCreatureComponentBlendShapes.cpp',
    'source/hooks/ReplacementDepsBatch7.cpp',
    'source/hooks/ReplacementDetoursBatch7.cpp',
    'source/rage/base/src/physics/phSleep.cpp',
    'source/rage/base/src/physics/phRopeContact.cpp',
    'source/rage/base/src/parser/parStreamOutRbf.cpp',
    'source/rage/base/src/parser/parStreamInXml.cpp',
    'source/hooks/ReplacementDepsBatch8.cpp',
    'source/hooks/ReplacementDetoursBatch8.cpp',
    'source/rage/base/src/paging/pgBasicScheduler.cpp',
    'source/rage/base/src/grcore/grcIndexBufferD3D.cpp',
    'source/rage/suite/src/shadercontrollers/ProceduralTextureVerletWater.cpp',
    'source/hooks/ReplacementDepsBatch9.cpp',
    'source/hooks/ReplacementDetoursBatch9.cpp',
    'source/rage/base/src/system/engineMemory.cpp',
    'source/rage/base/src/data/datBase.cpp',
    'source/rage/base/src/data/datResource.cpp',
    'source/rage/base/src/paging/pgBase.cpp',
    'source/rage/base/src/atl/cString.cpp',
    'source/rage/base/src/atl/atStringBuffer.cpp',
    'source/rage/base/src/atl/atStringMap.cpp',
    'source/rage/base/src/atl/atHashTable.cpp',
    'source/rage/base/src/atl/atStringArray.cpp',
    'source/rage/base/src/atl/atNamedTable.cpp',
    'source/rage/base/src/atl/atRegionTable.cpp',
    'source/game/templates/CPool.cpp',
    'source/game/templates/ReferenceList.cpp',
    'source/hooks/ReplacementDetoursBatch10.cpp',
    'source/rage/base/src/data/datBitStream.cpp',
    'source/rage/base/src/file/fiStream.cpp',
    'source/rage/base/src/atl/atDelegate.cpp',
    'source/hooks/ReplacementDepsBatch11.cpp',
    'source/hooks/ReplacementDetoursBatch11.cpp',
    'source/rage/base/src/audioengine/audWrapperSound.cpp',
    'source/rage/base/src/audioengine/audVariableCurveSound.cpp',
    'source/rage/suite/src/fragment/fragDrawable.cpp',
    'source/game/Vehicles/CVehicleFactoryNY.cpp',
    'source/game/animation/CAnimPlayer.cpp',
    'source/hooks/ReplacementDepsBatch12.cpp',
    'source/hooks/ReplacementDetoursBatch12.cpp',
    'source/rage/base/src/audioengine/audRandomizedSound.cpp',
    'source/rage/base/src/audioengine/audMultitrackSound.cpp',
    'source/rage/base/src/system/sysTimeManager.cpp',
    'source/rage/base/src/grcore/grcVertexBufferD3D.cpp')
cl /nologo /c /std:c++17 /O2 /arch:IA32 /MT /I source source/core/X87.cpp "/Fo$out/obj/X87.obj" | Out-Null
if ($LASTEXITCODE) { throw 'X87' }
# x87 sin SSE, como X87.cpp.
cl /nologo /c /std:c++17 /O2 /arch:IA32 /MT /I source source/game/animation/CAnimPlayerX87.cpp "/Fo$out/obj/CAnimPlayerX87.obj" | Out-Null
if ($LASTEXITCODE) { throw 'CAnimPlayerX87' }
cl /nologo /c /std:c++17 /O2 /arch:IA32 /MT /I source source/rage/base/src/system/sysTimeManagerX87.cpp "/Fo$out/obj/sysTimeManagerX87.obj" | Out-Null
if ($LASTEXITCODE) { throw 'sysTimeManagerX87' }
$log = cl /nologo /c /std:c++17 /O2 /MT /EHsc /I source @others $ped $player "/Fo$out/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 10; throw 'No compila' }
$log = cl /nologo /c /std:c++17 /O2 /MT /EHsc /I source /I reversing/CPlayerPed /I reversing/CPed reversing/CPed/check-methods.cpp "/Fo$out/obj/check-methods.obj" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 10; throw 'No compila el banco' }

function New-Bank($exe, $replaced, $object) {
    $objects = Get-ChildItem "$out/obj/*.obj" | Where-Object Name -ne $replaced | ForEach-Object FullName
    if ($object) { $objects = @($objects) + $object }
    $log = link /nologo /OUT:$exe @objects 2>&1
    if ($LASTEXITCODE) { $log | Select-Object -First 10; throw "No enlaza $exe" }
}
New-Bank "$out/check-methods.exe" '' $null
$output = & "$out/check-methods.exe" $GameExe
if ($LASTEXITCODE) { $output; throw 'El banco falló' }
$comparisons = [int]([regex]::Match(($output -join "`n"), 'PASS comparisons=(\d+)').Groups[1].Value)
$bodies = [ordered]@{}
foreach ($line in $output) {
    if ($line -match '^body (\S+) va=(0x[0-9a-f]+) cases=(\d+)') { $bodies[$matches[1]] = [ordered]@{ va = $matches[2]; cases = [int]$matches[3] } }
}
$output | Select-Object -Last 2

# función = archivo, texto original, texto mutado (primera aparición tras la firma).
$mutations = [ordered]@{
    GetByteA71 = $ped, '0xA71); }', '0xA70); }'
    SetByteA71 = $ped, 'SetByte(object, 0xA71, value)', 'SetByte(object, 0xA72, value)'
    SetFieldBB0To1B6 = $ped, '0x1B6', '0x1B7'
    GetBlock60Of228 = $ped, 'owner + 0x60 : 0', 'owner + 0x64 : 0'
    SetFloatAB0 = $ped, 'value) { StoreScalar(object, 0xAB0', 'value) { StoreScalar(object, 0xAB8'
    SetFloatAB4 = $ped, 'StoreScalar(object, 0xAB4', 'StoreScalar(object, 0xAB8'
    GetFieldB40IfFlag26C = $ped, 'Address(ObjectB40(object))', 'Field(object, 0xB40)'
    SetState7C8 = $ped, 'SetField(object, 0x7CC, *deps.g011DDE74)', 'SetField(object, 0x7CC, value)'
    AttachMember7C0 = $ped, 'AttachMember(object, 0x7C0', 'AttachMember(object, 0x7C4'
    AttachMember7C4 = $ped, 'AttachMember(object, 0x7C4, member', 'AttachMember(object, 0x7C0, member'
    QueryObjectB40 = $ped, 'vehicle, object) : std::uint8_t{0}', 'vehicle, object) : std::uint8_t{1}'
    SetTimedFloatA74 = $ped, 'SetByte(object, 0xA7C, 1)', 'SetByte(object, 0xA7C, 2)'
    ReleaseListD68 = $ped, 'i < 4; ++i, slot', 'i < 3; ++i, slot'
    ExpireState7C8 = $ped, '> 1000u', '> 999u'
    TestState210 = $ped, 'state == 1 || state == 2', 'state == 1 || state == 3'
    CompareIndex264 = $ped, 'if (index < 0) return 0;', 'if (index <= 0) return 0;'
    TestFlags26C = $ped, '0x3C0) == 0x80', '0x3C0) == 0xC0'
    ReleaseObjectD78 = $ped, 'SetField(object, 0xD80, 0)', 'SetField(object, 0xD7C, 0)'
    ReleaseSlotD30 = $ped, '(Field(block, 0x70) >> 3) & 1', '(Field(block, 0x70) >> 2) & 1'
    DetachObjectB40 = $ped, 'Field(object, 0x24) | 0x400', 'Field(object, 0x24) | 0x800'
    SetThresholdFlags214 = $ped, '_mm_comige_ss(_mm_setzero_ps(), input)', '_mm_comigt_ss(_mm_setzero_ps(), input)'
    ReleaseState264 = $ped, 'SetField(object, 0xE50, 0);', 'SetField(object, 0xE54, 0);'
    DispatchTask38 = $ped, '== 0xDA', '== 0xDB'
    UpdateMember7C4 = $ped, 'id != 0xFFFF', 'id != 0xFFFE'
    TestAvailability = $ped, 'state == 2 || state == 3 ? 0 : 1', 'state == 2 ? 0 : 1'
    ApplyHeadingAB0 = $ped, 'entries, 0xFE, 0', 'entries, 0xFD, 0'
    SetInfoFlag200 = $player, 'object, 1, 0, 1)', 'object, 0, 0, 1)'
    SetInfoFlag400 = $player, 'InfoFlags(object) &= ~0x400u', 'InfoFlags(object) &= ~0x200u'
}
$detected = [ordered]@{}
$failed = @()
foreach ($name in $mutations.Keys) {
    $file, $from, $to = $mutations[$name]
    $text = Get-Content -LiteralPath $file -Raw
    $at = $text.IndexOf($from)
    if ($at -lt 0) { throw "Mutación sin texto: $name" }
    $base = Split-Path $file -Leaf
    Set-Content -LiteralPath "$out/mutant/$base" -Value ($text.Remove($at, $from.Length).Insert($at, $to)) -NoNewline
    $object = "$out/mutant/$([IO.Path]::GetFileNameWithoutExtension($base)).obj"
    $log = cl /nologo /c /std:c++17 /O2 /MT /EHsc /I source "$out/mutant/$base" "/Fo$object" 2>&1
    if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 5; throw "No compila la mutación $name" }
    New-Bank "$out/mutant/mutant.exe" ([IO.Path]::GetFileName($object)) $object
    $result = & "$out/mutant/mutant.exe" $GameExe $name
    $caught = $LASTEXITCODE -ne 0 -and [bool]($result -match "^FAIL direct \S+\.$name ")
    $detected[$name] = $caught
    if (!$caught) { $failed += $name }
}
"mutaciones detectadas: $(@($detected.Values | Where-Object { $_ }).Count)/$($mutations.Count)"
if ($failed) { throw "Mutaciones no detectadas: $($failed -join ', ')" }

$hashes = [ordered]@{}
foreach ($file in 'source/game/Peds/CPed.h', 'source/game/Peds/CPed.cpp', 'source/game/Peds/CPlayerPed.h', 'source/game/Peds/CPlayerPed.cpp',
    'source/core/X87.h', 'source/core/X87.cpp', 'source/hooks/ReplacementDepsPed.cpp', 'reversing/CPed/check-methods.cpp') {
    $hashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report = [ordered]@{
    schema = 1; passed = $true; exe_sha256 = $canonical; comparisons = $comparisons; failures = 0; runtime_checked = $false
    scope = 'Isolated Win32 bank: 26 complete original bodies of non-virtual CPed methods and CPlayerPed 0x9BFCC0/0x9BFD20, run in place in a private mapping of GTAIV.exe with only their callees replaced by deterministic stubs (some change the object to check re-reads); same production dependency bindings as the hooks. Whole synthetic arena and globals, call trace, defined return value (AL or EAX), access violations, x87 status and MXCSR under varied MXCSR settings. Nothing ignored or normalized. Synthetic objects; no gameplay validation.'
    source_sha256 = $hashes; bodies = $bodies; mutations = $detected
}
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/methods-validation.json" -Encoding utf8
"PASS comparisons=$comparisons"
