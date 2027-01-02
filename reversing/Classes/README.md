# Clases integradas por separado

| Clase | Funciones | Notas |
| --- | ---: | --- |
| [`rage::CPostFX`](CPostFX/README.md) | 3 | |
| [`rage::crmtComposerOptimizedData`](crmtComposerOptimizedData/README.md) | 6 | una es del padre `crmtComposerData`; `0x00514500` no tiene clase atribuida |
| [`rage::crmtComposerOptimized::CombiningFilter`](CombiningFilter/README.md) | 5 | una es del padre `crFrameFilters<8,0>`; `0x00512A00` compara solo `AL` (retorno `bool`) |
| [`rage::crmtObserverFunctor`](crmtObserverFunctor/README.md) | 9 | una es del padre `crmtObserver` |
| [`rage::crFrame`](crFrame/README.md) | 7 | `Slot2` sin `shadow` |
| [`rage::rmPtfxShader`](rmPtfxShader/README.md) | 4 | |
| [`rage::grmShaderPreset`](grmShaderPreset/README.md) | 3 | |
| [`rage::ptxRulePropList`](ptxRulePropList/README.md) | 7 | |
| [`rage::crCreatureComponentExtraDofs`](crCreatureComponentExtraDofs/README.md) | 12 | `Slot10` sustituye a su registro de stub |
| [`rage::crmtRequest`, `crmtRequestFrame`, `crmtRequestExtrapolate`](crmtRequest/README.md) | 14 | incluye `crmtRequestSource<1>`; `Extrapolate::Slot1` sustituye a su registro anterior |
| [`rage::rageShaderMaterialTemplate`](rageShaderMaterialTemplate/README.md) | 3 | |
| [`CHtmlNode`](CHtmlNode/README.md) | 3 | |
| [`rage::crmtRequestAddSubtract`](crmtRequestAddSubtract/README.md) | 6 | |
| [`rage::crmtRequestSource<2>`](crmtRequestBlend/README.md) | 2 | compartidas por `AddSubtract` y `Blend` |
| [`rage::crmtRequestBlend`](crmtRequestBlend/README.md) | 7 | |
| [`rage::crmtRequestAnimation`](crmtRequestAnimation/README.md) | 6 | `0x00510180` compara solo `AL` |
| [`rage::SkyDome`](SkyDome/README.md) | 3 | |
| [`rage::rageShaderMaterialUserData`](rageShaderMaterialUserData/README.md) | 3 | |
| [`CEventGroup`](CEventGroup/README.md) | 19 | retornos `bool` comparan solo `AL` |
| [`rage::ptxDomain`](ptxDomain/README.md) | 7 | |
| [`rage::ptxSpriteRulePropList`, `ptxModelRulePropList`](ptxRulePropListChildren/README.md) | 12 | |
| [`CPedIntelligenceNY`](CPedIntelligenceNY/README.md) | 10 | incluye 2 del padre `CPedIntelligence` |
| [`rage::fragTuneStruct`](fragTuneStruct/README.md) | 4 | `0x00534410` compartida con `atSingleton<rage::fragTuneStruct>` |
| [`rage::rageShaderMaterial`](rageShaderMaterial/README.md) | 4 | |
| [`rage::parStreamOutXml`](parStreamOutXml/README.md) | 22 | incluye 1 del padre `rage::parStream` |
| [`CReplayButton`](CReplayButton/README.md) | 8 | incluye el constructor del padre `CReplayWidget` |
| [`rage::ptxDomainVortex`, `ptxDomainSphere`](ptxDomainChildren/README.md) | 8 | |
| [`rage::crCreatureComponentBlendShapes`](crCreatureComponentBlendShapes/README.md) | 20 | incluye 1 del padre `crCreatureComponent`; `Slot10` sustituye a su registro de stub |
| [`rage::phSleep`](phSleep/README.md) | 6 | |
| [`rage::phRopeContact`](phRopeContact/README.md) | 22 | incluye 8 del padre `rage::phContact`; `0x005FDCD0` ya registrada como `CPed.ReturnFalseSlot9` |
| [`rage::parStreamOutRbf`](parStreamOutRbf/README.md) | 11 | |
| [`rage::parStreamInXml`](parStreamInXml/README.md) | 20 | subconjunto de la clase |
| [`rage::pgBasicScheduler`](pgBasicScheduler/README.md) | 9 | |
| [`rage::grcIndexBufferD3D`](grcIndexBufferD3D/README.md) | 11 | incluye 1 del padre |
| [`rage::ProceduralTextureVerletWater`](ProceduralTextureVerletWater/README.md) | 10 | incluye 2 del padre; `0x00549B60` no reconstruida |
| [Base del motor: memoria](EngineMemory/README.md) | 8 | P1 de [EngineBase.md](../../docs/MemoryMap/EngineBase.md) |
| [Base del motor: pools y referencias](EnginePools/README.md) | 11 | P2 |
| [Base del motor: cadenas y contenedores](EngineContainers/README.md) | 15 | P3; `0x0043B470` compartida con P4 |
| [Base del motor: recursos `pg`/`dat`](EngineResources/README.md) | 7 | P4 |
| [Base del motor: flujo de bits](EngineBitStream/README.md) | 4 | P5 |
| [Base del motor: streams de fichero y delegado](EngineStreams/README.md) | 5 | P6; incluye la auxiliar `0x005AC2D0` |
| [`rage::audWrapperSound`](audWrapperSound/README.md) | 4 | |
| [`rage::audVariableCurveSound`](audVariableCurveSound/README.md) | 3 | |
| [`rage::fragDrawable`](fragDrawable/README.md) | 4 | Un puente de entrada |
| [`CVehicleFactoryNY`](CVehicleFactoryNY/README.md) | 5 | |
| [`CAnimPlayer`](CAnimPlayer/README.md) | 6 | Dos virtuales x87 |
| [`rage::audRandomizedSound`](audRandomizedSound/README.md) | 7 | |
| [`rage::audMultitrackSound`](audMultitrackSound/README.md) | 3 | `Initialise` (`0x00CFE940`) sin registrar, pendiente de aprobación |
| [`rage::sysTimeManager`](sysTimeManager/README.md) | 4 | Partes x87 |
| [`rage::grcVertexBufferD3D`](grcVertexBufferD3D/README.md) | 18 | incluye 2 del padre; puentes de entrada y de externos |

Con los puentes de registros (`docs/Hooks.md`) todas las sustituciones de estas clases son instalables.

Primera tanda: 23 direcciones; segunda: 47; tercera: 30; cuarta: 55; quinta: 62; sexta: 59; séptima: 30. Ninguna de NaturalMotion ni de otra librería de terceros (todas cuentan como motor/juego). Los cuerpos compartidos (`0x005129D0`, `0x0050B8C0`, `0x00534410`) se registran una vez. En `ReIV.asi`, todos los hooks en `off`; **nada probado en el juego**.

Cada banco: `pwsh reversing/Classes/<clase>/run.ps1`. A través de los hooks: `pwsh reversing/Hooks/run.ps1`.

## Cifras

Primera tanda: reconstruidas 198 → 221; con clase asignada 12.322 → 12.328 (confianza baja 808 → 807). Las 6 nuevas asignaciones vienen del propio registro (`registro_previo`), no de evidencia independiente. Las candidatas confirmadas de `catalog`/`review` no cambian (16.080 y 1.060).

Segunda tanda: reconstruidas 221 → 268; con clase asignada 12.328 → 12.339 (confianza baja sin cambio, 807). Las 11 nuevas vienen también de `registro_previo`. Las candidatas confirmadas no cambian.
