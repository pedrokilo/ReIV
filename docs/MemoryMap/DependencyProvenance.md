# Procedencia de dependencias

[Inicio](../../README.md) · [Mapa de memoria](README.md) · [Clasificación de funciones](FunctionClassification.md) · [Progreso del reversing](../ReversedClasses.md)

> Generado por `tools/ReIV.Tools` (C#) a partir de [CPlayerPed.h](../../source/game/Peds/CPlayerPed.h), [CPed.h](../../source/game/Peds/CPed.h) y de los CSV de este directorio.

Este documento es un **análisis de procedencia de dependencias** (*Dependency Provenance Analysis*): para los cuerpos de CPlayerPed y CPed ya reconstruidos, cada dirección externa que invocan o leen (`call…`, `g…`, `object…`, `table…` y las funciones de sus estructuras de dependencias) se clasifica por su **procedencia**. Los cuerpos siguen dependiendo del EXE para todo lo listado aquí; reconstruirlo es trabajo pendiente.

## Resumen

| Medida | Cantidad |
| --- | ---: |
| Direcciones externas distintas | 451 |
| Funciones (sección ejecutable) | 311 |
| Datos globales | 140 |
| Usos en el código | 542 |

### Funciones por procedencia y estado

| Procedencia | Completamente revertidas | Parcialmente revertidas | Sin revertir | Desconocido | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| GTA IV (juego) | 43 | 0 | 42 | 0 | 85 |
| RAGE (motor) | 4 | 0 | 0 | 0 | 4 |
| ART (NaturalMotion) | 0 | 0 | 0 | 0 | 0 |
| NMutils | 0 | 0 | 0 | 0 | 0 |
| Compartida entre varios origenes | 1 | 0 | 1 | 0 | 2 |
| Sin procedencia identificada | 0 | 0 | 0 | 220 | 220 |

Las funciones sin procedencia identificada no se atribuyen a CRT, RenderWare-equivalente ni código generado: esa separación exige desensamblar cada destino y queda pendiente.

## Funciones externas

| Dirección | Procedencia | Propietarios | Nombres de referencia | Estado | Usos | Módulos |
| --- | --- | --- | --- | --- | ---: | --- |
| `0x00404e90` | GTA IV (juego) | CBaseDC | IV-SDK.Net:CBaseDC::Add;IV-SDK:CBaseDC::Add | Completamente revertidas | 1 | CPed |
| `0x00426ab0` | GTA IV (juego) | CPed | IV-SDK.Net:CPed::GetVehicle;IV-SDK:CPed::GetVehicle | Completamente revertidas | 1 | CPed |
| `0x004389d0` | GTA IV (juego) | CPed | — | Completamente revertidas | 2 | Update, ValueAdjustment |
| `0x00439cb0` | GTA IV (juego) | CPool | IV-SDK.Net:CPool::New;IV-SDK:CPool::New | Completamente revertidas | 2 | CPed, Control |
| `0x00444370` | GTA IV (juego) | — | IV-SDK.Net:CTimer::GetIsPaused;IV-SDK:CTimer::GetIsPaused | Sin revertir | 1 | CPed |
| `0x00444410` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x00446970` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x00448300` | GTA IV (juego) | CPool | — | Completamente revertidas | 2 | CPed, Destruction |
| `0x00462f90` | GTA IV (juego) | — | IV-SDK.Net:CNetwork::IsNetworkGameRunning;IV-SDK:CNetwork::IsNetworkGameRunning | Sin revertir | 7 | ActionRange, ActionRequest, ActionSelection, CPed, InputSelection, Update, ValueAdjustment |
| `0x004d9100` | GTA IV (juego) | CDynamicEntity | IV-SDK.Net:CDynamicEntity::GetBoneMatrix2;IV-SDK:CDynamicEntity::GetBoneMatrix2 | Sin revertir | 1 | CPed |
| `0x007bdd80` | GTA IV (juego) | CBaseDC | IV-SDK.Net:CBaseDC::new;IV-SDK:CBaseDC::new | Completamente revertidas | 1 | CPed |
| `0x007c3900` | GTA IV (juego) | — | IV-SDK.Net:CPad::GetPad;IV-SDK:CPad::GetPad | Sin revertir | 1 | Nonvirtual |
| `0x007e6df0` | GTA IV (juego) | — | plugin_IV:CText::Get | Sin revertir | 1 | CPed |
| `0x0080e600` | GTA IV (juego) | — | IV-SDK.Net:CRadar::IsBlipIdInUse;IV-SDK:CRadar::IsBlipIdInUse | Sin revertir | 1 | CPed |
| `0x0080e620` | GTA IV (juego) | — | IV-SDK.Net:CRadar::RemoveBlip;IV-SDK:CRadar::RemoveBlip | Sin revertir | 1 | CPed |
| `0x0080e720` | GTA IV (juego) | — | IV-SDK.Net:CRadar::SetBlipParameter_2;IV-SDK:CRadar::SetBlipParameter | Sin revertir | 1 | CPed |
| `0x00810dc0` | GTA IV (juego) | — | IV-SDK.Net:CRadar::SetBlipParameter;IV-SDK:CRadar::SetBlipParameter | Sin revertir | 1 | CPed |
| `0x00817f20` | GTA IV (juego) | — | IV-SDK.Net:CPlayerInfo::GetPlayerInfo;IV-SDK:CPlayerInfo::GetPlayerInfo | Sin revertir | 1 | Construction |
| `0x0089c2c0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089c350` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089c370` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089c390` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089ce20` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089d270` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089d8f0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089dfb0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | ReceiverHelpers |
| `0x0089e5a0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x0089e930` | GTA IV (juego) | CAnimatedBuilding;CBuilding;CDummyObject;(+6) | — | Sin revertir | 1 | CPed |
| `0x0089fe30` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008a0720` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008a08a0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008a28b0` | GTA IV (juego) | CPed | IV-SDK.Net:CPed::ProcessHeading;IV-SDK:CPed::ProcessHeading | Completamente revertidas | 1 | CPed |
| `0x008a33f0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008a3990` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | Counter |
| `0x008a4d00` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008a5700` | GTA IV (juego) | CPed | — | Completamente revertidas | 3 | CPed |
| `0x008a70c0` | GTA IV (juego) | CPed | plugin_IV:CPed::SetDuck | Sin revertir | 1 | ModelReset |
| `0x008aa480` | GTA IV (juego) | CPed | plugin_IV:CPed::RemoveHelmet | Completamente revertidas | 1 | CPed |
| `0x008aac50` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008aacd0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | CPed |
| `0x008aadc0` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | Update |
| `0x008ac500` | GTA IV (juego) | CPed | — | Completamente revertidas | 1 | Control |
| `0x008c60e0` | GTA IV (juego) | — | IV-SDK.Net:CShadows::StoreStaticShadow;IV-SDK:CShadows::StoreStaticShadow | Sin revertir | 1 | CPed |
| `0x008ff470` | GTA IV (juego) | — | IV-SDK.Net:CGarages::CameraShouldBeOutside;IV-SDK:CGarages::CameraShouldBeOutside | Sin revertir | 1 | InputSelection |
| `0x00924e80` | GTA IV (juego) | — | IV-SDK.Net:CWeaponInfo::GetWeaponInfo;IV-SDK:CWeaponInfo::GetWeaponInfo;plugin_IV:CWeaponInfo::GetWeaponInfo | Sin revertir | 5 | ActionRange, ActionRequest, InputSelection, ReceiverHelpers, Update |
| `0x009be5d0` | GTA IV (juego) | CPed;CPlayerPed | IV-SDK.Net:CPed::GetPadFromPlayer;IV-SDK:CPed::GetPadFromPlayer | Completamente revertidas | 3 | Counter, InputSelection, Update |
| `0x009be7d0` | GTA IV (juego) | CPed;CPlayerPed | IV-SDK.Net:CPed::ProcessWeaponSwitch;IV-SDK:CPed::ProcessWeaponSwitch | Completamente revertidas | 1 | Update |
| `0x009bee70` | GTA IV (juego) | CPlayerPed | — | Completamente revertidas | 1 | Update |
| `0x009beed0` | GTA IV (juego) | CPlayerPed | — | Completamente revertidas | 1 | Update |
| `0x009bf660` | GTA IV (juego) | CPlayerPed | — | Completamente revertidas | 1 | Control |
| `0x009bfd80` | GTA IV (juego) | CPlayerPed | — | Completamente revertidas | 1 | Update |
| `0x009c3090` | GTA IV (juego) | CPedIntelligence | plugin_IV:CPedIntelligence::IsSwimming | Sin revertir | 2 | CPed |
| `0x009c5d60` | GTA IV (juego) | CVehicle | IV-SDK.Net:CVehicle::IsDriver;IV-SDK:CVehicle::IsDriver | Sin revertir | 2 | CPed, InputSelection |
| `0x009e6550` | GTA IV (juego) | ReferenceList | — | Completamente revertidas | 1 | CPed |
| `0x009e6580` | GTA IV (juego) | ReferenceList | — | Completamente revertidas | 3 | CPed, ReferenceClear |
| `0x009e6a10` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+3) | — | Sin revertir | 1 | CPed |
| `0x009e6a80` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+3) | — | Sin revertir | 1 | CPed |
| `0x009e6af0` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+1) | — | Sin revertir | 1 | CPed |
| `0x009e6b00` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+1) | — | Sin revertir | 1 | CPed |
| `0x009e6d80` | GTA IV (juego) | CBuilding;CEntity;CInteriorInst;(+1) | — | Sin revertir | 1 | CPed |
| `0x009e7080` | GTA IV (juego) | CPhysical | IV-SDK.Net:CPhysical::GetConstrainedCollider;IV-SDK:CPhysical::GetConstrainedCollider | Sin revertir | 1 | CPed |
| `0x009e7140` | GTA IV (juego) | CAnimatedBuilding;CBuilding;CCutsceneObject;(+9) | — | Sin revertir | 1 | CPed |
| `0x009e7cf0` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+13) | — | Sin revertir | 1 | CPed |
| `0x009e8280` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+1) | — | Sin revertir | 1 | CPed |
| `0x009e8390` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+1) | — | Sin revertir | 1 | CPed |
| `0x009e8490` | GTA IV (juego) | CBuilding;CDummyObject;CEntity;(+1) | — | Sin revertir | 1 | CPed |
| `0x009ea460` | GTA IV (juego) | CEntity | plugin_IV:CEntity::AllocateMatrix | Sin revertir | 1 | CPed |
| `0x009ea680` | GTA IV (juego) | CBuilding;CEntity;CInteriorInst;(+1) | — | Sin revertir | 1 | CPed |
| `0x009eaf60` | GTA IV (juego) | CAnimatedBuilding;CBuilding;CDummyObject;(+6) | — | Sin revertir | 1 | CPed |
| `0x00a476b0` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+7) | — | Sin revertir | 2 | CPed |
| `0x00a47930` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+7) | — | Sin revertir | 1 | CPed |
| `0x00a47950` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+7) | — | Sin revertir | 1 | CPed |
| `0x00a47970` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+7) | — | Sin revertir | 1 | CPed |
| `0x00a486e0` | GTA IV (juego) | CAutomobile;CBike;CHeli;(+5) | — | Sin revertir | 1 | CPed |
| `0x00a48770` | GTA IV (juego) | CPhysical;CTrain;CVehicle | — | Sin revertir | 1 | CPed |
| `0x00a48a40` | GTA IV (juego) | CBike;CPhysical;CTrain;(+1) | — | Sin revertir | 1 | CPed |
| `0x00a4a320` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+7) | — | Sin revertir | 1 | CPed |
| `0x00a4a890` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+5) | — | Sin revertir | 1 | CPed |
| `0x00a4af20` | GTA IV (juego) | CAutomobile;CBike;CBoat;(+7) | IV-SDK.Net:CPhysical::_ProcessWater;IV-SDK:CPhysical::_ProcessWater | Sin revertir | 1 | CPed |
| `0x00aa7d70` | GTA IV (juego) | CEventGroup | — | Completamente revertidas | 1 | CPed |
| `0x00aa7da0` | GTA IV (juego) | CEventGroup | — | Completamente revertidas | 1 | CPed |
| `0x00aa7e00` | GTA IV (juego) | CEventGroup | — | Completamente revertidas | 1 | CPed |
| `0x00aa80d0` | GTA IV (juego) | CEventGroup | — | Completamente revertidas | 1 | Update |
| `0x00afea00` | GTA IV (juego) | CCamScriptInstruction | plugin_IV:CCamScriptInstruction::SetInstruction | Sin revertir | 1 | Update |
| `0x00c79660` | GTA IV (juego) | CPool | — | Completamente revertidas | 1 | CPed |
| `0x004011d0` | RAGE (motor) | rage::engineMemory | — | Completamente revertidas | 1 | CPed |
| `0x005b1c10` | RAGE (motor) | rage::engineMemory | — | Completamente revertidas | 1 | Destruction |
| `0x005b1c30` | RAGE (motor) | rage | IV-SDK.Net:rage::atStringHash;IV-SDK:rage::atStringHash | Completamente revertidas | 1 | CPed |
| `0x0069ad80` | RAGE (motor) | rage::phSleep | — | Completamente revertidas | 1 | CPed |
| `0x00c28820` | Compartida entre varios origenes | CAddModelInfoReferenceDC;CAddTxdReferenceDC;CAlterWantedLevelEvent;(+173) | — | Sin revertir | 3 | ActionRange, ActionSelection, CPed |
| `0x00cfaee0` | Compartida entre varios origenes | CAlterWantedLevelEvent;CAnimTaskInfo;CAnimatedBuilding;(+438) | — | Completamente revertidas | 1 | CPed |
| `0x00401020` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00401950` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x004255a0` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x00426780` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x00426800` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00426850` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x00426910` | Sin procedencia identificada | — | — | Desconocido | 4 | CPed, Counter, InputSelection |
| `0x004269b0` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00441f20` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x00445fd0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x004475f0` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x004479a0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00447a20` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00447a60` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00448330` | Sin procedencia identificada | — | — | Desconocido | 1 | Counter |
| `0x004967c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00496eb0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00497360` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0049f330` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed, Control |
| `0x004e0460` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x004f4d20` | Sin procedencia identificada | — | — | Desconocido | 1 | Control |
| `0x00506c80` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00513430` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005171a0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x00534930` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0053bda0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0059a640` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005be050` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d3060` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d3090` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d3260` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d32f0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d3390` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d34d0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d35a0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d36c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x005d3740` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00686a20` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00686ad0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x00688f70` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00699f90` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0069a240` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0069a800` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0069adf0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0069ae50` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0069c760` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x006a3960` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x006a4470` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x006a6fc0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x006a71c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x006ac130` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x006ac410` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00785eb0` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x007955d0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x007c2b00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x007c2bf0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x007c2d50` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x007c30e0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x007c8c00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x007d6880` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00811200` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00812700` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00818110` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0081ca00` | Sin procedencia identificada | — | — | Desconocido | 1 | RelatedFlags |
| `0x0083b900` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008631e0` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x008788d0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008793f0` | Sin procedencia identificada | — | — | Desconocido | 1 | ModelReset |
| `0x0088f5d0` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x0089ba00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089bd00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089bf80` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089c780` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089c890` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089c8b0` | Sin procedencia identificada | — | — | Desconocido | 1 | ModelReset |
| `0x0089d1b0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089d3a0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x0089d6c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089e0e0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089e1f0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089e250` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x0089e300` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x0089e6b0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089e980` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089ea80` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed, Update |
| `0x0089eab0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089f9c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0089ffb0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a02d0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a0540` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a07e0` | Sin procedencia identificada | — | — | Desconocido | 1 | ModelReset |
| `0x008a09e0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a13b0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a23c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a2980` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a2cf0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a2f00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a3390` | Sin procedencia identificada | — | — | Desconocido | 1 | ReceiverHelpers |
| `0x008a4730` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a5780` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a57e0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x008a6910` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x008a74e0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a7890` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008a92c0` | Sin procedencia identificada | — | — | Desconocido | 1 | ModelReset |
| `0x008aaa80` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008ab200` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008ab9c0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008ac1e0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed, Destruction |
| `0x008ae670` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x008db2b0` | Sin procedencia identificada | — | — | Desconocido | 1 | Control |
| `0x008db8b0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x008dd270` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x008dd530` | Sin procedencia identificada | — | — | Desconocido | 1 | Control |
| `0x008dd8b0` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x0091a050` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x0091a0a0` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00920cd0` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x00921320` | Sin procedencia identificada | — | — | Desconocido | 1 | ReceiverHelpers |
| `0x00921e00` | Sin procedencia identificada | — | — | Desconocido | 1 | ReceiverHelpers |
| `0x00922020` | Sin procedencia identificada | — | — | Desconocido | 1 | ReceiverHelpers |
| `0x00922850` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00923a20` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00924d90` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009252d0` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x0092f4d0` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x00952250` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00959a20` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00962b20` | Sin procedencia identificada | — | — | Desconocido | 2 | StateHelpers, ValueAdjustment |
| `0x0096d520` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00972470` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00976e90` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x0097d7c0` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00987730` | Sin procedencia identificada | — | — | Desconocido | 3 | CPed, InputSelection, Update |
| `0x0098aa80` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x0099c5e0` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x009a9cf0` | Sin procedencia identificada | — | — | Desconocido | 3 | ActionRequest, InputSelection, Update |
| `0x009a9ef0` | Sin procedencia identificada | — | — | Desconocido | 3 | ActionRange, ActionRequest, Nonvirtual |
| `0x009aa330` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x009ac110` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x009ac500` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009adb90` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x009b3b00` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x009be4a0` | Sin procedencia identificada | — | — | Desconocido | 1 | InputSelection |
| `0x009bf0d0` | Sin procedencia identificada | — | — | Desconocido | 2 | ModelReset, RelatedFlags |
| `0x009bf360` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009bf390` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009bf420` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009c03e0` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009c0660` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009c07a0` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009c0a70` | Sin procedencia identificada | — | — | Desconocido | 1 | Destruction |
| `0x009c1300` | Sin procedencia identificada | — | — | Desconocido | 3 | ActionRange, ActionRequest, ActionSelection |
| `0x009c2680` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c2720` | Sin procedencia identificada | — | — | Desconocido | 1 | Counter |
| `0x009c2960` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c31d0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c4590` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c4940` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c4df0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c5760` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009c5b00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009dfed0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009dff40` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e0090` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e1190` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e14a0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e1f70` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e2390` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e3000` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x009e3020` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e30a0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e30f0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e3110` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e3540` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x009e3980` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e6630` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed, Update |
| `0x009e6bd0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009e86f0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x009e9090` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009e9340` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x009ebe30` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009ebff0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009efb80` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x009f70a0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a26fc0` | Sin procedencia identificada | — | — | Desconocido | 1 | RelatedFlags |
| `0x00a28660` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a40220` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a41600` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a47660` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a47750` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a47ae0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a47c30` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x00a49290` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a4b8d0` | Sin procedencia identificada | — | — | Desconocido | 2 | CPed |
| `0x00a4b940` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a4bcf0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a4c560` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a4dbc0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a4e400` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a58e00` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a58e60` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a5cf70` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a66860` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a66c40` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00a72220` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00aa83f0` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00aae360` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00aaf6f0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00ab3b60` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00abcfd0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00afe160` | Sin procedencia identificada | — | — | Desconocido | 1 | Update |
| `0x00c68930` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00c6e8e0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00c70e60` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00c72280` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00c72bd0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00cba1f0` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |
| `0x00d0c8e4` | Sin procedencia identificada | — | — | Desconocido | 1 | ActionSelection |
| `0x00d0d21a` | Sin procedencia identificada | — | — | Desconocido | 1 | CPed |

## Datos globales

| Dirección | Sección | Nombre de referencia | Usos | Módulos |
| --- | --- | --- | ---: | --- |
| `0x00d50398` | `.rdata` | — | 4 | ActionSelection, CPed, Update |
| `0x00d50960` | `.rdata` | — | 1 | RelatedFlags |
| `0x00d529c4` | `.rdata` | — | 1 | CPed |
| `0x00d57060` | `.rdata` | — | 1 | CPed |
| `0x00d582a0` | `.rdata` | — | 1 | Update |
| `0x00d5a154` | `.rdata` | — | 3 | CPed, RelatedFlags, ValueAdjustment |
| `0x00d694dc` | `.rdata` | — | 1 | CPed |
| `0x00d69824` | `.rdata` | — | 1 | CPed |
| `0x00d6982c` | `.rdata` | — | 1 | CPed |
| `0x00d79274` | `.rdata` | — | 1 | CPed |
| `0x00d796e4` | `.rdata` | — | 1 | Update |
| `0x00d81944` | `.rdata` | — | 1 | Update |
| `0x00d81958` | `.rdata` | — | 2 | ActionSelection, Update |
| `0x00d819b4` | `.rdata` | — | 1 | ValueAdjustment |
| `0x00d819b8` | `.rdata` | — | 1 | Update |
| `0x00d85e58` | `.rdata` | — | 1 | CPed |
| `0x00d8f340` | `.rdata` | — | 2 | CPed, Update |
| `0x00dafa18` | `.rdata` | — | 1 | CPed |
| `0x00dc9290` | `.rdata` | — | 2 | ActionSelection, Update |
| `0x00dcb2a4` | `.rdata` | — | 1 | CPed |
| `0x00dcb2a8` | `.rdata` | — | 2 | ActionSelection, CPed |
| `0x00dcb2ac` | `.rdata` | — | 2 | CPed, Update |
| `0x00dcc5f8` | `.rdata` | — | 1 | CPed |
| `0x00dcc5fc` | `.rdata` | — | 1 | CPed |
| `0x00dcd0ec` | `.rdata` | — | 1 | CPed |
| `0x00dce034` | `.rdata` | — | 1 | CPed |
| `0x00dce03c` | `.rdata` | — | 1 | ActionSelection |
| `0x00dcea38` | `.rdata` | — | 3 | CPed, ValueAdjustment |
| `0x00decd60` | `.rdata` | — | 4 | ActionSelection, CPed, RelatedFlags, ValueAdjustment |
| `0x00e3447c` | `.rdata` | — | 2 | CPed, Update |
| `0x00e998b0` | `.rdata` | — | 1 | CPed |
| `0x00ebded0` | `.rdata` | — | 1 | CPed |
| `0x00ebded4` | `.rdata` | — | 2 | CPed, Update |
| `0x00ebdee4` | `.rdata` | — | 2 | ActionSelection, CPed |
| `0x00ebdfa4` | `.rdata` | — | 1 | CPed |
| `0x00ebdff0` | `.rdata` | — | 1 | CPed |
| `0x00ebdffc` | `.rdata` | — | 1 | CPed |
| `0x00ebe008` | `.rdata` | — | 1 | CPed |
| `0x00ebe00c` | `.rdata` | — | 1 | CPed |
| `0x00ebe02c` | `.rdata` | — | 1 | CPed |
| `0x00ebe034` | `.rdata` | — | 1 | CPed |
| `0x00ebe060` | `.rdata` | — | 1 | CPed |
| `0x00ebe0d8` | `.rdata` | — | 1 | CPed |
| `0x00ebe128` | `.rdata` | — | 1 | ActionSelection |
| `0x00ebe294` | `.rdata` | — | 1 | ActionSelection |
| `0x00ebe344` | `.rdata` | — | 1 | CPed |
| `0x00ebe35c` | `.rdata` | — | 1 | CPed |
| `0x00ebe4c0` | `.rdata` | — | 1 | CPed |
| `0x00ebe65c` | `.rdata` | — | 1 | CPed |
| `0x00f0e4a0` | `.data` | — | 2 | CPed, Update |
| `0x00f21a70` | `.data` | IV-SDK.Net:CCamera::g_pFinalCam;IV-SDK:CCamera::g_pFinalCam | 1 | Update |
| `0x00f21d2c` | `.data` | — | 1 | CPed |
| `0x00f21ecc` | `.data` | — | 1 | CPed |
| `0x00f21ed0` | `.data` | — | 1 | CPed |
| `0x00f21ed4` | `.data` | — | 1 | CPed |
| `0x00f21edc` | `.data` | — | 1 | CPed |
| `0x00f21ee0` | `.data` | — | 1 | CPed |
| `0x00f22024` | `.data` | — | 1 | CPed |
| `0x00f22028` | `.data` | — | 1 | CPed |
| `0x00f2202c` | `.data` | — | 1 | CPed |
| `0x00f22030` | `.data` | — | 1 | CPed |
| `0x00f22034` | `.data` | — | 1 | CPed |
| `0x00f22284` | `.data` | — | 1 | CPed |
| `0x00f27a40` | `.data` | — | 1 | CPed |
| `0x00f2f067` | `.data` | — | 1 | Counter |
| `0x00f2f869` | `.data` | — | 1 | ActionSelection |
| `0x00f2f86a` | `.data` | — | 1 | ActionSelection |
| `0x00f317a8` | `.data` | — | 1 | ActionSelection |
| `0x00f317ac` | `.data` | — | 1 | ActionSelection |
| `0x00f317b0` | `.data` | — | 1 | ActionSelection |
| `0x00f317b4` | `.data` | — | 1 | ActionSelection |
| `0x00f317b8` | `.data` | — | 1 | Update |
| `0x00f36db0` | `.data` | — | 1 | CPed |
| `0x00f36df8` | `.data` | — | 1 | CPed |
| `0x00f36dfc` | `.data` | — | 1 | CPed |
| `0x00f40494` | `.data` | — | 1 | CPed |
| `0x00f4049c` | `.data` | — | 1 | CPed |
| `0x00f404a0` | `.data` | — | 1 | CPed |
| `0x00f404a4` | `.data` | — | 1 | CPed |
| `0x00fc7eff` | `.data` | — | 1 | ActionRange |
| `0x0108a340` | `.data` | — | 1 | CPed |
| `0x0108a350` | `.data` | — | 1 | CPed |
| `0x0108a354` | `.data` | — | 1 | CPed |
| `0x0108a358` | `.data` | — | 1 | CPed |
| `0x010c7a08` | `.data` | — | 1 | ActionRange |
| `0x010c7cd0` | `.data` | — | 1 | CPed |
| `0x010d0170` | `.data` | IV-SDK.Net:CGarages::bCamShouldBeOutside;IV-SDK.Net:CReplay::Mode;IV-SDK:CGarages::bCamShouldBeOutside;(+1) | 2 | CPed, Update |
| `0x010e1984` | `.data` | — | 2 | CPed, Update |
| `0x010f8044` | `.data` | IV-SDK.Net:CGame::m_nCurrentEpisode;IV-SDK:CGame::m_nCurrentEpisode | 3 | ActionRange, ActionRequest, InputSelection |
| `0x01135bcc` | `.data` | — | 1 | CPed |
| `0x011dc4c0` | `.data` | — | 1 | ActionSelection |
| `0x011dc4c4` | `.data` | — | 1 | ActionSelection |
| `0x011dc4c8` | `.data` | — | 1 | ActionSelection |
| `0x011dc4e0` | `.data` | — | 2 | ActionSelection, CPed |
| `0x011dc4e4` | `.data` | — | 1 | ActionSelection |
| `0x011dc4e8` | `.data` | — | 1 | ActionSelection |
| `0x011dde74` | `.data` | IV-SDK.Net:CTimer::m_snTimeInMilliseconds;IV-SDK:CTimer::m_snTimeInMilliseconds | 3 | CPed, RelatedFlags, Update |
| `0x011dde7c` | `.data` | IV-SDK.Net:CTimer::ms_fTimeStep;IV-SDK:CTimer::ms_fTimeStep | 3 | CPed, Update, ValueAdjustment |
| `0x011dde84` | `.data` | — | 1 | CPed |
| `0x011dde8c` | `.data` | — | 1 | CPed |
| `0x011ddf38` | `.data` | IV-SDK.Net:CTimer::m_FrameCounter;IV-SDK:CTimer::m_FrameCounter | 3 | CPed, InputSelection, Update |
| `0x0122e200` | `.data` | — | 1 | CPed |
| `0x0122e204` | `.data` | — | 1 | CPed |
| `0x0122f888` | `.data` | — | 1 | CPed |
| `0x0122f8bd` | `.data` | — | 1 | CPed |
| `0x0122f8c4` | `.data` | — | 1 | CPed |
| `0x012308b0` | `.data` | — | 1 | CPed |
| `0x012308bc` | `.data` | — | 1 | CPed |
| `0x015349dc` | `.data` | — | 1 | CPed |
| `0x01548f88` | `.data` | — | 1 | Destruction |
| `0x015bff22` | `.data` | — | 1 | CPed |
| `0x015f73b0` | `.data` | IV-SDK.Net:CModelInfo::ms_modelInfoPtrs;IV-SDK:CModelInfo::address_line_174;plugin_IV:CModelInfo::ms_modelInfoPtrs | 3 | CPed, Control |
| `0x01618020` | `.data` | IV-SDK.Net:CPools::ms_pCameraPool;IV-SDK:CPools::ms_pCameraPool | 1 | Update |
| `0x016180e8` | `.data` | — | 1 | Update |
| `0x016180ec` | `.data` | — | 1 | Update |
| `0x016180f0` | `.data` | — | 1 | Update |
| `0x016180f4` | `.data` | — | 1 | Update |
| `0x016180f8` | `.data` | — | 1 | Update |
| `0x01618101` | `.data` | — | 1 | ActionSelection |
| `0x01618104` | `.data` | — | 1 | ValueAdjustment |
| `0x01618106` | `.data` | — | 1 | ActionSelection |
| `0x0161810c` | `.data` | — | 1 | Update |
| `0x01618110` | `.data` | — | 1 | Update |
| `0x01639450` | `.data` | — | 1 | CPed |
| `0x016394e4` | `.data` | IV-SDK.Net:CWeather::Rain;IV-SDK:CWeather::Rain;plugin_IV:CWeather::Rain | 1 | CPed |
| `0x0165d2e4` | `.data` | IV-SDK.Net:CPools::ms_pInteriorInstPool;IV-SDK:CPools::ms_pInteriorInstPool | 1 | CPed |
| `0x01662170` | `.data` | — | 1 | Nonvirtual |
| `0x01666880` | `.data` | — | 2 | CPed |
| `0x01666884` | `.data` | — | 1 | CPed |
| `0x0168f910` | `.data` | — | 1 | Update |
| `0x016b7758` | `.data` | — | 1 | CPed |
| `0x016b775c` | `.data` | — | 1 | CPed |
| `0x01706658` | `.data` | — | 1 | CPed |
| `0x01706660` | `.data` | IV-SDK.Net:CPools::ms_pFragInstNMGtaPool;IV-SDK:CPools::ms_pFragInstNMGtaPool | 1 | CPed |
| `0x01706e98` | `.data` | — | 1 | CPed |
| `0x017237b0` | `.data` | — | 2 | ActionSelection, CPed |
| `0x01724286` | `.data` | — | 1 | Update |
| `0x018a82ac` | `.data` | IV-SDK.Net:CPools::ms_pPedPool;IV-SDK:CPools::ms_pPedPool | 3 | CPed, Destruction |
| `0x018a839c` | `.data` | — | 2 | CPed, Control |
| `0x018a8c60` | `.data` | — | 1 | CPed |

Detalle completo en [dependency_provenance.csv](dependency_provenance.csv).

