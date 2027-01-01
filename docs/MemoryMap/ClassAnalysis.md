# Analisis de funciones por clase

[Mapa de memoria](README.md)

> Generado por `tools/ReIV.Tools/ClassAnalysis.cs` sobre el EXE canonico `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Solo analisis estatico. No editar a mano.

## Cuanto de lo desconocido se identifico

"Desconocida" = `sin_identificar` en ProvenanceClasses.csv y sin propietario en function_classification.csv. Asignar clase no da nombre ni semantica.

| Medida | Funciones |
| --- | ---: |
| Desconocidas de partida | 30693 |
| Asignadas a una clase | 3186 (10.4 %) |
| - confianza alta | 1596 |
| - confianza media | 260 |
| - confianza baja | 1330 |
| Siguen sin clase | 27507 |
| Compartidas entre jerarquias sin base comun (no asignadas) | 695 |
| Con llamadores incompatibles o mayores que la clase (no asignadas) | 2 |

Total asignadas (incluidas las que ya tenian propietario): 12561 de 44766; clases con alguna funcion propia: 2247 de 4016.

## Por evidencia

| Evidencia | Alta | Media | Baja | De ellas desconocidas |
| --- | ---: | ---: | ---: | ---: |
| vtable | 9091 | 94 | 0 | 0 |
| ctor_dtor | 1655 | 0 | 0 | 1581 |
| this_llamada | 0 | 261 | 1355 | 1588 |
| registro_previo | 103 | 0 | 0 | 15 |
| cadena | 0 | 0 | 2 | 2 |

## Criterios

- **Alta**: ranura de vtable primaria (la clase mas base que la contiene segun RTTI); escritura de vtable en `[this+0]` (la mas derivada de las escritas); registro previo (hooks.csv, inventario CPed confirmado).
- **Media**: ranura solo en vtable secundaria; o llamada directa con `ECX=this` desde 2 o mas funciones ya asignadas (alta/media) de la misma cadena, mayor de 16 bytes y sin predominio de otros llamadores.
- **Baja**: un solo llamador, llamadores de clases hermanas (se asigna la base comun), propagacion desde baja o cadena `Clase::`. Puede ser un metodo de un miembro en el desplazamiento 0.
- Una funcion plegada por el enlazador puede pertenecer a varias clases; se asigna solo si hay una base comun en las vtables.
- Metodos estaticos y funciones que no reciben this no se detectan con este metodo.
- Complejidad: bytes de instrucciones alcanzadas, instrucciones x87, llamadas directas fuera de la clase y sus bases, e indirectas.

## Clases objetivo

Filtro: sin plantillas, 3-25 funciones propias, 150-2500 bytes, ninguna reconstruida, 90 % de ranuras con clase y 70 % de funciones en alta; maximo 2 por base inmediata. Puntuacion (menor es mejor) = bytes + 25*x87 + 20*llamadas + bytes pendientes de bases/4 - campos - derivadas. Datos en [class_targets.csv](class_targets.csv); detalle de todas las clases (incluidas las direcciones) en [class_analysis.csv](class_analysis.csv).

| # | Clase | Base | V / no V | Alta | Bytes | x87 | Llamadas | Campos this / nombrados | Bases pend. (B) | Derivadas | Hermanas aptas |
| ---: | --- | --- | --- | ---: | ---: | ---: | ---: | --- | ---: | ---: | ---: |
| 1 | CNetObjPlayer::CNetObjPlayerSyncData | CNetworkObject::CNetObjSyncData | 9 / 0 | 9 | 232 | 0 | 0 | 5 / 0 | 41 | 0 | 4 |
| 2 | CNetObjObject::CNetObjObjectSyncData | CNetworkObject::CNetObjSyncData | 9 / 0 | 9 | 286 | 0 | 0 | 20 / 0 | 41 | 0 | 4 |
| 3 | rage::rageShaderMaterialUserData |  | 2 / 1 | 3 | 177 | 0 | 7 | 5 / 0 | 0 | 0 | 9 |
| 4 | CEventGroup |  | 1 / 3 | 3 | 288 | 0 | 4 | 10 / 0 | 0 | 1 | 9 |
| 5 | rage::audWrapperSound | rage::audSound | 2 / 2 | 4 | 262 | 0 | 2 | 4 / 0 | 795 | 0 | 19 |
| 6 | rage::rlGamespy | rage::netVSocket | 2 / 1 | 3 | 268 | 0 | 10 | 5 / 0 | 215 | 0 | 0 |
| 7 | rage::audVariableCurveSound | rage::audSound | 2 / 1 | 3 | 297 | 0 | 6 | 6 / 0 | 795 | 0 | 19 |
| 8 | rage::grcIndexBufferD3D | rage::grcIndexBuffer | 6 / 1 | 7 | 376 | 0 | 15 | 7 / 0 | 116 | 0 | 0 |
| 9 | CPedIntelligenceNY | CPedIntelligence | 7 / 0 | 7 | 454 | 2 | 17 | 2 / 1 | 63 | 0 | 0 |
| 10 | rage::fragTuneStruct | rage::datBase | 2 / 2 | 4 | 791 | 0 | 7 | 44 / 0 | 41 | 1 | 1 |
| 11 | rage::parStreamOutXml | rage::parStreamOut | 6 / 0 | 6 | 617 | 0 | 19 | 5 / 0 | 41 | 0 | 1 |
| 12 | CVehicleFactoryNY | CVehicleFactory | 5 / 0 | 5 | 594 | 4 | 15 | 0 / 0 | 372 | 0 | 0 |
| 13 | rage::fragDrawable | rage::rmcDrawable | 3 / 1 | 4 | 227 | 0 | 11 | 3 / 0 | 2893 | 0 | 0 |
| 14 | rage::ProceduralTextureVerletWater | rage::ProceduralTexture | 6 / 0 | 6 | 787 | 2 | 16 | 9 / 0 | 103 | 0 | 0 |
| 15 | CParseDummyPed | CParseDynamicEntity | 6 / 1 | 6 | 706 | 0 | 23 | 1 / 0 | 208 | 0 | 0 |
| 16 | rage::ptxDomain | rage::datBase | 7 / 0 | 7 | 432 | 26 | 12 | 7 / 0 | 41 | 4 | 1 |
| 17 | ART::Rockstar::NmRsCBUDynamicBalancer | ART::Rockstar::CBUTaskBase | 6 / 0 | 6 | 771 | 6 | 19 | 23 / 0 | 102 | 0 | 6 |
| 18 | ART::Rockstar::NmRsCBUHighFall | ART::Rockstar::CBUTaskBase | 5 / 0 | 5 | 927 | 0 | 29 | 20 / 0 | 102 | 0 | 6 |
| 19 | CReplayButton | CReplayWidget | 3 / 3 | 5 | 852 | 8 | 24 | 15 / 0 | 31 | 0 | 0 |
| 20 | rage::ptxSpriteRulePropList | rage::ptxRulePropList | 3 / 0 | 3 | 763 | 18 | 20 | 18 / 0 | 41 | 0 | 1 |
| 21 | rage::crmtRequestAddN | rage::crmtRequestN | 2 / 2 | 4 | 537 | 32 | 11 | 29 / 0 | 314 | 0 | 1 |
| 22 | rage::crmtRequestBlendN | rage::crmtRequestN | 2 / 2 | 4 | 537 | 32 | 11 | 29 / 0 | 314 | 0 | 1 |
| 23 | rage::ptxModelRulePropList | rage::ptxRulePropList | 3 / 0 | 3 | 794 | 20 | 22 | 20 / 0 | 41 | 0 | 1 |
| 24 | rage::netBandwidthRecorder | rage::netPacketRecorder | 4 / 0 | 4 | 668 | 43 | 0 | 11 / 0 | 41 | 0 | 0 |
| 25 | rage::grcVertexBufferD3D | rage::grcVertexBuffer | 8 / 0 | 8 | 1071 | 0 | 38 | 12 / 0 | 85 | 0 | 0 |
| 26 | rage::grmShaderFactoryStandard | rage::grmShaderFactory | 7 / 0 | 7 | 1205 | 0 | 41 | 0 / 0 | 59 | 0 | 0 |
| 27 | rage::ptxDomainVortex | rage::ptxDomain | 3 / 1 | 4 | 1513 | 10 | 12 | 28 / 0 | 473 | 0 | 1 |
| 28 | rage::ptxDomainSphere | rage::ptxDomain | 3 / 1 | 4 | 1657 | 10 | 6 | 28 / 0 | 473 | 0 | 1 |
| 29 | rage::audQTStreamReader | rage::CBaseStreamReader | 9 / 2 | 10 | 1350 | 3 | 36 | 12 / 0 | 31 | 0 | 1 |
| 30 | rage::crCreatureComponentBlendShapes | rage::crCreatureComponent | 10 / 1 | 11 | 1585 | 4 | 24 | 12 / 0 | 66 | 0 | 0 |

## 30 clases con mas funciones propias

| Clase | V / no V | Alta | Media | Baja | Reconstruidas | Bytes | x87 | Llamadas ext. | Campos this |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| CPed | 41 / 94 | 94 | 2 | 39 | 76 | 51144 | 547 | 700 | 222 |
| RageDirect3DDevice9 | 119 / 0 | 119 | 0 | 0 | 0 | 5318 | 4 | 23 | 0 |
| UILayoutFrame | 96 / 3 | 98 | 1 | 0 | 0 | 5867 | 42 | 70 | 60 |
| CVehicle | 33 / 50 | 35 | 2 | 46 | 0 | 24908 | 146 | 257 | 140 |
| audVehicleAudioEntity | 4 / 67 | 6 | 0 | 65 | 0 | 67058 | 1365 | 1137 | 192 |
| CEventHandler | 56 / 2 | 58 | 0 | 0 | 0 | 19357 | 207 | 514 | 11 |
| rage::phCollider | 47 / 5 | 49 | 0 | 3 | 0 | 19317 | 136 | 29 | 121 |
| CAutomobile | 28 / 22 | 30 | 0 | 20 | 0 | 30112 | 365 | 328 | 103 |
| CNetObjPed | 43 / 4 | 45 | 0 | 2 | 0 | 19403 | 111 | 459 | 47 |
| CPlayerPed | 16 / 30 | 41 | 1 | 4 | 41 | 7598 | 68 | 117 | 59 |
| CEntity | 33 / 13 | 35 | 4 | 7 | 2 | 10419 | 81 | 91 | 34 |
| rage::fragInst | 34 / 11 | 34 | 3 | 8 | 0 | 20407 | 94 | 191 | 36 |
| CObject | 20 / 24 | 24 | 3 | 17 | 0 | 18610 | 236 | 257 | 56 |
| CCamGame | 5 / 38 | 7 | 0 | 36 | 0 | 15745 | 92 | 174 | 15 |
| CPhysical | 23 / 20 | 25 | 3 | 15 | 9 | 9400 | 103 | 88 | 64 |
| CTrain | 9 / 33 | 11 | 0 | 31 | 0 | 30202 | 494 | 180 | 58 |
| CCamFollowVehicle | 6 / 35 | 8 | 0 | 33 | 0 | 26706 | 303 | 208 | 50 |
| rage::phArticulatedCollider | 41 / 0 | 41 | 0 | 0 | 0 | 14282 | 253 | 64 | 36 |
| CCutsceneObject | 18 / 20 | 20 | 2 | 16 | 0 | 11810 | 100 | 93 | 46 |
| CDynamicEntity | 20 / 18 | 23 | 4 | 11 | 14 | 7751 | 41 | 61 | 31 |
| rage::crmtComposerOptimized | 32 / 6 | 32 | 3 | 3 | 0 | 4299 | 24 | 53 | 13 |
| CNetObjVehicle | 36 / 1 | 36 | 0 | 1 | 0 | 18658 | 59 | 431 | 25 |
| rage::fiAsciiTokenizer | 36 / 0 | 36 | 0 | 0 | 0 | 2692 | 26 | 36 | 3 |
| CCamFollowPed | 5 / 28 | 7 | 0 | 26 | 0 | 13869 | 254 | 124 | 39 |
| UIBasicClip | 29 / 4 | 32 | 0 | 1 | 0 | 6154 | 118 | 104 | 10 |
| CPedMoveBlendOnFoot | 15 / 17 | 16 | 0 | 16 | 0 | 24505 | 501 | 295 | 24 |
| CDummyPed | 14 / 18 | 17 | 2 | 13 | 0 | 7158 | 45 | 124 | 40 |
| CBike | 21 / 11 | 23 | 2 | 7 | 0 | 21426 | 214 | 178 | 87 |
| CBoat | 20 / 10 | 22 | 1 | 7 | 0 | 8988 | 137 | 82 | 47 |
| CNetObjEntity | 28 / 2 | 28 | 1 | 1 | 0 | 8559 | 50 | 97 | 19 |
