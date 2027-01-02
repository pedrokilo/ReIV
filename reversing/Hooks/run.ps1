# Bancos de las sustituciones (docs/Hooks.md). No lanza el juego ni toca su carpeta.
#  1. check-engine: instala cada sitio sobre las secciones de GTAIV.exe cargadas aparte.
#  2. hooked-*: cada banco diferencial existente, con la reconstrucción llamada a través
#     de su hook; y una mutación de enlaces por banco, que debe fallar.
param([string]$GameExe = 'D:\GTA IV\Grand Theft Auto IV - copia\GTAIV.exe')
$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
Set-Location $repoRoot
$canonical = 'ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c'
if ((Get-FileHash -LiteralPath $GameExe -Algorithm SHA256).Hash.ToLower() -ne $canonical) { throw 'EXE distinto del canónico' }
foreach ($fixture in 'drawrect-fixture.h', 'drawsprite-fixture.h', 'player-protected-fixture.h', 'player-state-fixture.h') {
    if (!(Test-Path "build/$fixture")) { throw "Falta build/$fixture (lo genera el banco de su clase)" }
}
$vs = & "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe" -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$tool = (Get-ChildItem "$vs/VC/Tools/MSVC" -Directory | Sort-Object Name -Descending | Select-Object -First 1).FullName
$root = 'C:/Program Files (x86)/Windows Kits/10'
$sdk = (Get-ChildItem "$root/Include" -Directory | Sort-Object Name -Descending | Select-Object -First 1).Name
$env:INCLUDE = "$tool/include;$root/Include/$sdk/ucrt;$root/Include/$sdk/shared;$root/Include/$sdk/um"
$env:LIB = "$tool/lib/x86;$root/Lib/$sdk/ucrt/x86;$root/Lib/$sdk/um/x86"
$env:PATH = "$tool/bin/Hostx64/x86;$env:PATH"

$out = 'build/checks/hooks'
New-Item -ItemType Directory -Force "$out/obj" | Out-Null
$sources = @('source/core/Hooks.cpp', 'source/hooks/Bridge.cpp', 'source/hooks/ReplacementDeps.cpp', 'source/hooks/ReplacementDepsPed.cpp',
    'source/hooks/ReplacementDetours.cpp', 'source/hooks/ReplacementDetoursPed.cpp', 'source/game/Peds/CPed.cpp',
    'source/game/Peds/CPlayerPed.cpp', 'source/game/renderer/DrawLists/CBaseDC.cpp',
    'source/game/renderer/DrawLists/CDrawRectDC.cpp', 'source/game/renderer/DrawLists/CDrawSpriteDC.cpp',
    'source/rage/AtStringHash.cpp', 'source/hooks/ReplacementStartup.cpp',
    'source/core/GameAbi.cpp', 'source/hooks/ReplacementDepsBatch1.cpp', 'source/hooks/ReplacementDetoursBatch1.cpp',
    'source/rage/suite/src/rmptfx/ptxTimeLine.cpp', 'source/rage/base/src/shaderMaterial/rageShaderMaterialGroup.cpp',
    'source/rage/suite/src/animExprData/crExpressionProcessor/ExpressionFilter.cpp',
    'source/rage/base/src/cranimation/crWeightSet.cpp', 'source/rage/suite/src/crmotiontree/crmtMotionTree.cpp',
    'source/rage/suite/src/crmotiontree/crmtFrameBufferDynamic.cpp', 'source/external/ART/AgentComponentsManager.cpp',
    'source/external/ART/AssetManager.cpp', 'source/game/frontend/CMediaStreamReaderCallback.cpp',
    'source/hooks/ReplacementDepsBatch2.cpp', 'source/hooks/ReplacementDetoursBatch2.cpp', 'source/rage/base/src/grpostfx/CPostFX.cpp',
    'source/rage/suite/src/crmotiontree/crmtComposerOptimizedData.cpp', 'source/rage/suite/src/crmotiontree/crmtComposerOptimized/CombiningFilter.cpp', 'source/rage/suite/src/crmotiontree/crmtObserverFunctor.cpp',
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
# Mismas opciones de generación que la ASI para estas unidades (cmake/ReIV.vcxproj).
cl /nologo /c /std:c++17 /O2 /arch:IA32 /MT /I source source/core/X87.cpp "/Fo$out/obj/X87.obj" | Out-Null
if ($LASTEXITCODE) { throw 'X87' }
# x87 sin SSE, como X87.cpp.
cl /nologo /c /std:c++17 /O2 /arch:IA32 /MT /I source source/game/animation/CAnimPlayerX87.cpp "/Fo$out/obj/CAnimPlayerX87.obj" | Out-Null
if ($LASTEXITCODE) { throw 'CAnimPlayerX87' }
cl /nologo /c /std:c++17 /O2 /arch:IA32 /MT /I source source/rage/base/src/system/sysTimeManagerX87.cpp "/Fo$out/obj/sysTimeManagerX87.obj" | Out-Null
if ($LASTEXITCODE) { throw 'sysTimeManagerX87' }
$log = cl /nologo /c /std:c++17 /O2 /MT /EHsc /W3 /I source $sources "/Fo$out/obj/" 2>&1
if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 10; throw 'No compilan las sustituciones' }
$objects = Get-ChildItem "$out/obj/*.obj" | ForEach-Object FullName

function Build($name, $source) {
    $log = cl /nologo /std:c++17 /O2 /MT /EHsc /I source /I reversing/CPlayerPed /I reversing/CPed $source $objects "/Fe$out/$name.exe" "/Fo$out/$name.obj" 2>&1
    if ($LASTEXITCODE) { $log | Select-String 'error' | Select-Object -First 10; throw "No compila $name" }
}

$report = [ordered]@{ exe_sha256 = $canonical; engine = $null; banks = [ordered]@{}; mutations = [ordered]@{} }
Build 'check-engine' 'reversing/Hooks/check-engine.cpp'
$output = & "$out/check-engine.exe" $GameExe
if ($LASTEXITCODE) { $output; throw 'check-engine falló' }
$report.engine = @($output | Select-Object -Last 3)
$report.engine

# banco = mutación que debe detectar (dependencia:sustituta), o vacío.
$banks = [ordered]@{
    virtual = '1666884:1666880'; small = ''; large = ''; residue = 'D50398:D85E58'; final = 'D694E4:D694F0'
    ground = ''; inherited = '9E6AF0:9E6B00'; destructor = '1548F88:18A82AC'; control = ''; counter = ''
    constructor = '447610:89E5A0'; nonvirtual = ''; initialization = ''; modelreset = '8A92C0:8A07E0'
    referenceclear = ''; relatedflags = ''; accumulation = 'D81948:D81950'; extrafields = ''
    statehelpers = 'D50398:F1D9D8'; protected = ''; receivers = ''; drawrect = 'F1023C:EBE030'
    drawsprite = '852540:852570'; methods = '11DDE74:DCEA38'; routines = 'D50398:EBE030'
    batch1 = 'EB6C5C:D52950'; cpostfx = 'D50398:11E8F10'; composerdata = 'EB6B78:D52950'
    combining = 'EB6F88:EB6F70'; functor = 'EB6BAC:D52950'
    frame = 'EB94D4:D61B88'; shader = 'EB858C:18A847C'; preset = 'EBB2F4:D52950'; ruleprops = '55CE20:55CF00'
    extradofs = 'EB94EC:EB9550'; request = 'EB6D64:D52950'
    template = 'EBB520:EBB524'; htmlnode = 'E9EC78:D52950'; addsubtract = 'EB6EB4:D52950'; blend = 'EB6EA4:D52950'
    animation = 'EB6D84:D52950'; skydome = 'DC4D64:D52950'
    userdata = '18A8794:670C10'; eventgroup = 'D90084:D90080'; ptxdomain = 'E93650:18A8484'; ptxchildren = '18A8574:18A8578'
    pedintelligence = 'E9F3C8:D52950'; fragtune = 'EB78F8:D52950'
    shadermaterial = 'EBB514:EBB524'; parstream = 'EB9ED8:EB9EA4'; replaybutton = 'DBBDEC:DBAE0C'; ptxshapes = '18A848C:18A8490'; blendshapes = 'EB94EC:EB951C'
    sleep = 'FD2858:FD285C'; ropecontact = 'EBCA64:EBBCE0'; streamoutrbf = 'EBA3D8:EB9EA4'; streaminxml = '5B5080:5B5081'
    scheduler = '18A860C:EBDECC'; indexbuffer = '18A8730:18A8734'; verletwater = '18A8454:DCE034'
    enginememory = 'D52950:D52954'; enginepools = '1639550:163955C'; enginecontainers = '1983330:198332C'; engineresources = 'E9EC6C:E9EC70'
    enginebitstream = ''; enginestreams = ''
    wrappersound = 'DDFF6C:DDFF70'; curvesound = 'DDF3A4:DDF3A8'; fragdrawable = 'EB813C:EB8140'
    vehiclefactory = 'E93650:E93F30'; animplayer = 'D50398:EBDED4'
    randomizedsound = 'DDC814:DDC818'; multitrack = 'DDF694:DDF698'; timemanager = 'EBA01C:EBA020'; vertexbuffer = 'EBB4F0:EBB2D0'
}
# Mutaciones añadidas a los bancos con convenciones por registro: "regs" cambia los registros
# de entrada de los sitios con manejador y el par hex desvía un externo que recibe registros.
$registerMutations = @{
    batch1 = 'regs', '61DE90:6709C0'; composerdata = @('regs'); functor = @('regs'); frame = @('regs')
    ruleprops = 'regs', '55CCF0:5802A0'; extradofs = 'regs', '592200:5922D0'; request = 'regs', '510CC0:50CB00'
    addsubtract = 'regs', '510CC0:50CB00'; blend = 'regs', '510CC0:50CB00'; animation = @('510D50:50F020')
    skydome = @('52E8B0:54A2E0'); userdata = @('6703C0:66F9E0'); ptxdomain = @('5802A0:5803B0')
    ptxchildren = 'regs', '55DA20:56A8F0'; pedintelligence = 'regs', '449B60:44A4D0'; shadermaterial = @('regs')
    parstream = 'regs', '5B8C50:5B95E0'; ptxshapes = 'regs', '528550:424CA0'; blendshapes = 'regs', '659830:6597B0'
    sleep = @('69AEA0:401240'); ropecontact = @('regs'); streamoutrbf = 'regs', '5CF940:5CF9C0'
    streaminxml = 'regs', '5B6990:5B5080'
    scheduler = @('5C9930:18A860C'); indexbuffer = 'regs', '64F0E0:64F120', '19AF3A8:D49250'; verletwater = 'regs', '54AEE0:54AF90'
    enginecontainers = 'regs', '4503C0:5C9D10'; engineresources = @('regs'); enginestreams = @('regs')
    fragdrawable = 'regs', '553350:553660'
    vertexbuffer = 'regs', '6237D0:625F60'
}
$used = @{}
$failed = @()
New-Item -ItemType Directory -Force build | Out-Null
foreach ($bank in $banks.Keys) {
    Build "hooked-$bank" "reversing/Hooks/hooked-$bank.cpp"
    $env:REIV_MUTATE = $null
    $output = & "$out/hooked-$bank.exe"
    $code = $LASTEXITCODE
    $output | Where-Object { $_ -like 'USED *' } | ForEach-Object { $used[$_.Substring(5)] = $true }
    $summary = @($output | Where-Object { $_ -match 'PASS|passed|FAIL' } | Select-Object -Last 1)
    $report.banks[$bank] = @{ exit = $code; summary = "$summary" }
    "{0,-15} exit={1} {2}" -f $bank, $code, "$summary"
    if ($code) { $failed += $bank }
    $mutations = @($banks[$bank]) + @($registerMutations[$bank]) | Where-Object { $_ }
    if ($mutations) { $report.mutations[$bank] = @() }
    foreach ($mutation in $mutations) {
        $env:REIV_MUTATE = $mutation
        & "$out/hooked-$bank.exe" *> $null
        $code = $LASTEXITCODE
        $env:REIV_MUTATE = $null
        $report.mutations[$bank] += @{ mutation = $mutation; detected = [bool]$code }
        "{0,-15} mutación {1} detectada={2}" -f $bank, $mutation, [bool]$code
        if (!$code) { $failed += "$bank (mutación $mutation)" }
    }
}
$report.sites_exercised_through_hooks = @($used.Keys | Sort-Object)
$report.passed = $failed.Count -eq 0
$sourceHashes = [ordered]@{}
foreach ($file in @($sources) + 'source/core/Hooks.h', 'source/hooks/Replacements.h', 'source/hooks/Bridge.h', 'source/core/X87.cpp', 'source/game/animation/CAnimPlayerX87.cpp', 'source/rage/base/src/system/sysTimeManagerX87.cpp') {
    $sourceHashes[$file] = (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash.ToLower()
}
$report.source_sha256 = $sourceHashes
New-Item -ItemType Directory -Force "$PSScriptRoot/evidence" | Out-Null
$report | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath "$PSScriptRoot/evidence/hooks-validation.json" -Encoding utf8
"sitios ejecutados a través de su hook en los bancos diferenciales: $($used.Count)"
if ($failed) { throw "Fallos: $($failed -join ', ')" }
'PASS'
