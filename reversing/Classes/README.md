# Clases integradas por separado

| Clase | Funciones | Sin hook (bloqueadas) | Notas |
| --- | ---: | ---: | --- |
| [`rage::CPostFX`](CPostFX/README.md) | 3 | 0 | |
| [`rage::crmtComposerOptimizedData`](crmtComposerOptimizedData/README.md) | 6 | 2 | una es del padre `crmtComposerData`; `0x00514500` no tiene clase atribuida |
| [`rage::crmtComposerOptimized::CombiningFilter`](CombiningFilter/README.md) | 5 | 0 | una es del padre `crFrameFilters<8,0>`; `0x00512A00` compara solo `AL` (retorno `bool`) |
| [`rage::crmtObserverFunctor`](crmtObserverFunctor/README.md) | 9 | 3 | una es del padre `crmtObserver` |
| [`rage::crFrame`](crFrame/README.md) | 7 | 2 | `Slot2` sin `shadow` |
| [`rage::rmPtfxShader`](rmPtfxShader/README.md) | 4 | 0 | |
| [`rage::grmShaderPreset`](grmShaderPreset/README.md) | 3 | 0 | |
| [`rage::ptxRulePropList`](ptxRulePropList/README.md) | 7 | 4 | |
| [`rage::crCreatureComponentExtraDofs`](crCreatureComponentExtraDofs/README.md) | 12 | 8 | `Slot10` sustituye a su registro de stub |
| [`rage::crmtRequest`, `crmtRequestFrame`, `crmtRequestExtrapolate`](crmtRequest/README.md) | 14 | 4 | incluye `crmtRequestSource<1>`; `Extrapolate::Slot1` sustituye a su registro anterior |
| [`rage::rageShaderMaterialTemplate`](rageShaderMaterialTemplate/README.md) | 3 | 0 | |
| [`CHtmlNode`](CHtmlNode/README.md) | 3 | 0 | |
| [`rage::crmtRequestAddSubtract`](crmtRequestAddSubtract/README.md) | 6 | 1 | |
| [`rage::crmtRequestSource<2>`](crmtRequestBlend/README.md) | 2 | 2 | compartidas por `AddSubtract` y `Blend` |
| [`rage::crmtRequestBlend`](crmtRequestBlend/README.md) | 7 | 1 | |
| [`rage::crmtRequestAnimation`](crmtRequestAnimation/README.md) | 6 | 1 | `0x00510180` compara solo `AL` |
| [`rage::SkyDome`](SkyDome/README.md) | 3 | 1 | |
| [`rage::rageShaderMaterialUserData`](rageShaderMaterialUserData/README.md) | 3 | 2 | |
| [`CEventGroup`](CEventGroup/README.md) | 19 | 1 | retornos `bool` comparan solo `AL` |
| [`rage::ptxDomain`](ptxDomain/README.md) | 7 | 1 | |
| [`rage::ptxSpriteRulePropList`, `ptxModelRulePropList`](ptxRulePropListChildren/README.md) | 12 | 8 | |
| [`CPedIntelligenceNY`](CPedIntelligenceNY/README.md) | 10 | 3 | incluye 2 del padre `CPedIntelligence` |
| [`rage::fragTuneStruct`](fragTuneStruct/README.md) | 4 | 0 | `0x00534410` compartida con `atSingleton<rage::fragTuneStruct>` |
| [`rage::rageShaderMaterial`](rageShaderMaterial/README.md) | 4 | 1 | |
| [`rage::parStreamOutXml`](parStreamOutXml/README.md) | 22 | 17 | incluye 1 del padre `rage::parStream` |
| [`CReplayButton`](CReplayButton/README.md) | 8 | 0 | incluye el constructor del padre `CReplayWidget` |
| [`rage::ptxDomainVortex`, `ptxDomainSphere`](ptxDomainChildren/README.md) | 8 | 4 | |
| [`rage::crCreatureComponentBlendShapes`](crCreatureComponentBlendShapes/README.md) | 20 | 13 | incluye 1 del padre `crCreatureComponent`; `Slot10` sustituye a su registro de stub |
| [`rage::phSleep`](phSleep/README.md) | 6 | 1 | |
| [`rage::phRopeContact`](phRopeContact/README.md) | 22 | 6 | incluye 8 del padre `rage::phContact`; `0x005FDCD0` ya registrada como `CPed.ReturnFalseSlot9` |
| [`rage::parStreamOutRbf`](parStreamOutRbf/README.md) | 11 | 4 | |
| [`rage::parStreamInXml`](parStreamInXml/README.md) | 20 | 13 | subconjunto de la clase |

Primera tanda: 23 direcciones; segunda: 47; tercera: 30; cuarta: 55; quinta: 62; sexta: 59. Ninguna de NaturalMotion ni de otra librería de terceros (todas cuentan como motor/juego). Los cuerpos compartidos (`0x005129D0`, `0x0050B8C0`, `0x00534410`) se registran una vez. En `ReIV.asi`, todos los hooks en `off`; **nada probado en el juego**.

Cada banco: `pwsh reversing/Classes/<clase>/run.ps1`. A través de los hooks: `pwsh reversing/Hooks/run.ps1`.

## Cifras

Primera tanda: reconstruidas 198 → 221; con clase asignada 12.322 → 12.328 (confianza baja 808 → 807). Las 6 nuevas asignaciones vienen del propio registro (`registro_previo`), no de evidencia independiente. Las candidatas confirmadas de `catalog`/`review` no cambian (16.080 y 1.060).

Segunda tanda: reconstruidas 221 → 268; con clase asignada 12.328 → 12.339 (confianza baja sin cambio, 807). Las 11 nuevas vienen también de `registro_previo`. Las candidatas confirmadas no cambian.
