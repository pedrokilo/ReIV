# Analisis de funciones por clase

[Mapa de memoria](README.md)

> Generado por `tools/ReIV.Tools/ClassAnalysis.cs` sobre el EXE canonico `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Solo analisis estatico. No editar a mano.

## Cuanto de lo desconocido se identifico

"Desconocida" = `sin_identificar` en ProvenanceClasses.csv y sin propietario en function_classification.csv. Asignar clase no da nombre ni semantica.

| Medida | Funciones |
| --- | ---: |
| Desconocidas de partida | 30755 |
| Asignadas a una clase | 3226 (10.5 %) |
| - confianza alta | 1632 |
| - confianza media | 261 |
| - confianza baja | 1333 |
| Siguen sin clase | 27529 |
| Compartidas entre jerarquias sin base comun (no asignadas) | 695 |
| Con llamadores incompatibles o mayores que la clase (no asignadas) | 2 |

Total asignadas (incluidas las que ya tenian propietario): 12538 de 44766; clases con alguna funcion propia: 2246 de 4016.

## Por evidencia

| Evidencia | Alta | Media | Baja | De ellas desconocidas |
| --- | ---: | ---: | ---: | ---: |
| vtable | 9091 | 94 | 0 | 0 |
| ctor_dtor | 1655 | 0 | 0 | 1617 |
| this_llamada | 0 | 262 | 1358 | 1592 |
| registro_previo | 76 | 0 | 0 | 15 |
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
| 2 | rage::rageShaderMaterialGroup |  | 2 / 1 | 3 | 153 | 0 | 5 | 6 / 0 | 0 | 0 | 16 |
| 3 | rage::ptxTimeLine |  | 2 / 1 | 3 | 182 | 0 | 4 | 4 / 0 | 0 | 0 | 16 |
| 4 | rage::crExpressionProcessor::ExpressionFilter | rage::crFrameFilter | 3 / 0 | 3 | 249 | 0 | 1 | 1 / 0 | 66 | 0 | 0 |
| 5 | CNetObjObject::CNetObjObjectSyncData | CNetworkObject::CNetObjSyncData | 9 / 0 | 9 | 286 | 0 | 0 | 20 / 0 | 41 | 0 | 4 |
| 6 | rage::crmtComposerOptimizedData | rage::crmtComposerData | 2 / 1 | 3 | 225 | 0 | 3 | 15 / 0 | 118 | 0 | 0 |
| 7 | rage::crWeightSet | rage::datBase | 1 / 3 | 3 | 247 | 0 | 3 | 7 / 0 | 41 | 0 | 6 |
| 8 | rage::CPostFX | rage::datBase | 1 / 2 | 3 | 317 | 0 | 5 | 34 / 46 | 41 | 0 | 6 |
| 9 | rage::crmtComposerOptimized::CombiningFilter | rage::crFrameFilters<8,0> | 2 / 1 | 3 | 210 | 0 | 3 | 5 / 0 | 246 | 0 | 0 |
| 10 | rage::crmtObserverFunctor | rage::crmtObserver | 2 / 2 | 4 | 254 | 0 | 4 | 6 / 0 | 125 | 1 | 0 |
| 11 | rage::crmtMotionTree | rage::atReferenceCounter | 1 / 3 | 3 | 222 | 0 | 6 | 8 / 0 | 66 | 0 | 0 |
| 12 | ART::AgentComponentsManager | ART::SegmentLoader | 3 / 0 | 3 | 258 | 0 | 5 | 2 / 0 | 41 | 0 | 1 |
| 13 | rage::crmtRequestExtrapolate | rage::crmtRequestSource<1> | 3 / 1 | 4 | 226 | 2 | 5 | 10 / 0 | 102 | 0 | 0 |
| 14 | rage::crmtFrameBufferDynamic | rage::crmtFrameBuffer | 3 / 0 | 3 | 279 | 0 | 9 | 3 / 0 | 41 | 0 | 0 |
| 15 | rage::crmtRequestFrame | rage::crmtRequest | 3 / 2 | 5 | 292 | 0 | 8 | 6 / 0 | 102 | 0 | 1 |
| 16 | rage::audWrapperSound | rage::audSound | 2 / 2 | 4 | 262 | 0 | 2 | 4 / 0 | 795 | 0 | 19 |
| 17 | CMediaStreamReaderCallback | IWMReaderCallback | 5 / 2 | 7 | 376 | 0 | 7 | 2 / 0 | 0 | 0 | 0 |
| 18 | rage::rlGamespy | rage::netVSocket | 2 / 1 | 3 | 268 | 0 | 10 | 5 / 0 | 215 | 0 | 0 |
| 19 | ART::AssetManager | ART::SegmentLoader | 3 / 1 | 4 | 352 | 0 | 8 | 4 / 0 | 41 | 0 | 1 |
| 20 | rage::audVariableCurveSound | rage::audSound | 2 / 1 | 3 | 297 | 0 | 6 | 6 / 0 | 795 | 0 | 19 |
| 21 | rage::crmtRequestAddSubtract | rage::crmtRequestSource<2> | 3 / 2 | 5 | 363 | 2 | 10 | 8 / 0 | 102 | 0 | 1 |
| 22 | rage::crCreatureComponentExtraDofs | rage::crCreatureComponent | 9 / 0 | 9 | 388 | 0 | 12 | 4 / 0 | 66 | 0 | 1 |
| 23 | rage::grcIndexBufferD3D | rage::grcIndexBuffer | 6 / 1 | 7 | 376 | 0 | 15 | 7 / 0 | 116 | 0 | 0 |
| 24 | rage::crmtRequestBlend | rage::crmtRequestSource<2> | 3 / 2 | 5 | 442 | 4 | 10 | 11 / 0 | 102 | 0 | 1 |
| 25 | rage::crmtRequestAnimation | rage::crmtRequest | 3 / 2 | 5 | 469 | 4 | 11 | 10 / 0 | 102 | 0 | 1 |
| 26 | CPedIntelligenceNY | CPedIntelligence | 7 / 0 | 7 | 454 | 2 | 17 | 2 / 1 | 63 | 0 | 0 |
| 27 | rage::parStreamOutXml | rage::parStreamOut | 6 / 0 | 6 | 617 | 0 | 19 | 5 / 0 | 41 | 0 | 1 |
| 28 | CVehicleFactoryNY | CVehicleFactory | 5 / 0 | 5 | 594 | 4 | 15 | 0 / 0 | 372 | 0 | 0 |
| 29 | rage::fragDrawable | rage::rmcDrawable | 3 / 1 | 4 | 227 | 0 | 11 | 3 / 0 | 2893 | 0 | 0 |
| 30 | rage::ProceduralTextureVerletWater | rage::ProceduralTexture | 6 / 0 | 6 | 787 | 2 | 16 | 9 / 0 | 103 | 0 | 0 |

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
