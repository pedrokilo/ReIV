# Campos de CEntity, CDynamicEntity, CPhysical, CPed y CPlayerPed

Generado por `tools/ReIV.Tools/ClassFields.cs` y `ClassFieldsOutput.cs` (estatico) contra `GTAIV.exe` 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Detalle (un campo o hueco por fila) en [fields_cped.csv](fields_cped.csv).

## Metodo y limites

- 463 funciones de partida: ranuras de vtables de CEntity y derivadas, constructores/destructores, `inventory_cped.csv` confirmado y miembros `__thiscall` de los SDK.
- `this` se propaga por registros, pila, subobjetos (`this+k`) y llamadas directas o virtuales resueltas (hasta 7 niveles). Una funcion alcanzada desde una clase mas baja, o que bifurca por tipo de entidad, solo aporta hasta el limite de esa clase.
- El EXE prueba offset, ancho y forma de uso; **nunca el nombre**. Los nombres son de los SDK o `field_<offset>`.
- No se ven accesos hechos desde otras clases a traves de un puntero al ped, ni copias con indice calculado. Un hueco no significa que el byte no se use.
- Analisis por flujo, sin condiciones de camino: un campo con confianza `baja` puede venir de una rama de otra clase.
- CPlayerPed mide 0xF00, igual que la ranura del pool de peds: no tiene campos propios. La columna `cplayerped` marca los que usan sus metodos.

## Estados y confianza

- `confirmado_exe`: nombre de SDK con acceso del ancho declarado. `ancho_distinto`: acceso con otro ancho. `nombre_dudoso`: hay acceso o declaracion, pero el nombre no es fiable. `solo_direccion`: solo se toma su direccion. `solo_sdk`: sin acceso. `acceso_sin_nombre`: acceso sin nombre en los SDK.
- `alta`: acceso directo en un metodo de partida y 2 o mas funciones. `media`: una de las dos cosas. `baja`: una sola funcion alcanzada por propagacion, o solo direccion.

## Resumen

`antes` = offsets con nombre confirmados en [Layouts.md](Layouts.md). `accedidos` = campos con algun acceso de ancho conocido. Los subcampos de vectores, armas y transformacion cuentan por separado.

| clase | rango | antes | confirmado_exe | acceso_sin_nombre | nombre_dudoso | ancho_distinto | solo_direccion | solo_sdk | accedidos | bytes accedidos | bytes sin acceso |
|---|---|---|---|---|---|---|---|---|---|---|---|
| CEntity | 0x0-0x70 | 14 | 16 | 18 | 1 | 0 | 0 | 0 | 35 | 110 | 2 |
| CDynamicEntity | 0x70-0x110 | 1 | 1 | 28 | 0 | 0 | 0 | 0 | 29 | 92 | 68 |
| CPhysical | 0x110-0x210 | 11 | 16 | 44 | 0 | 1 | 0 | 0 | 61 | 222 | 34 |
| CPed | 0x210-0xF00 | 28 | 63 | 470 | 12 | 1 | 4 | 12 | 543 | 1982 | 1330 |

Confianza de los campos accedidos: alta 263, media 322, baja 83.

## Contradicciones entre SDK decididas por el EXE

| offset | nombre descartado | motivo |
|---|---|---|
| 0xAA0 | `m_fCurrentHeading` | 0x008A7D40 copia un vector de 3 float a 0xAA0..0xAA8; el heading es 0xAB0 (setter 0x0089D0F0) |
| 0xAA4 | `m_fDesiredHeading` | 0xAA4 es la segunda componente del vector de 0xAA0 (0x008A7D46); el heading deseado es 0xAB4 |
| 0xA74 | `m_nDeathState` | 0x00444419 lee 0xA84 y lo compara con 1 y 2 |
| 0xA84 | `m_fMaxHealth` | 0xA84 se compara como entero (0x0044441F); la salud maxima es 0xA94 |
| 0xB30 | `m_pVehicle` | 0xB30 se accede como float; el puntero es 0xB40 |
| 0x7BC | `m_nRagdollTime` | 0x0089C3A0 guarda el tiempo global en 0x7CC; 0x7BC guarda un puntero usado como this (0x008A6824) |

Bits de 0x26C: mascaras mas usadas por el EXE 0x4 (53), 0x1 (23), 0x2 (7), 0x2000 (2), 0x200000 (2). IV-SDK pone `bInCar` en el bit 3 y la declaracion de plugin-sdk deja `m_bInVehicle` en el bit 0; ninguno corresponde a la mascara 0x4 (bit 2), la mas frecuente. Los nombres de bits no estan confirmados. Detalle por bit en la columna `note`.

## Huecos de 16 bytes o mas

| clase | desde | hasta | bytes |
|---|---|---|---|
| CDynamicEntity | 0x84 | 0xB0 | 44 |
| CPed | 0x430 | 0x444 | 20 |
| CPed | 0x4CC | 0x4F0 | 36 |
| CPed | 0x598 | 0x5D4 | 60 |
| CPed | 0x7E8 | 0xA70 | 648 |
| CPed | 0xC18 | 0xC98 | 128 |
| CPed | 0xCB0 | 0xCC0 | 16 |
| CPed | 0xE80 | 0xE90 | 16 |

## Campos con nombre

| clase | offset | ancho | nombre | estado | confianza |
|---|---|---|---|---|---|
| CEntity | 0x4 | 4 | `m_nCurrentWeaponSlot` | nombre_dudoso | alta |
| CEntity | 0x10 | 4 | `m_Transform.m_vPosition.x` `m_placement.m_vPosition.x` | confirmado_exe | alta |
| CEntity | 0x14 | 4 | `m_Transform.m_vPosition.y` `m_placement.m_vPosition.y` | confirmado_exe | alta |
| CEntity | 0x18 | 4 | `m_Transform.m_vPosition.z` `m_placement.m_vPosition.z` | confirmado_exe | alta |
| CEntity | 0x1C | 4 | `m_Transform.m_fHeading` `m_placement.m_fHeading` | confirmado_exe | alta |
| CEntity | 0x20 | 4 | `m_pMatrix` | confirmado_exe | alta |
| CEntity | 0x24 | 4 | `m_bHasCollision` `m_bbIsStatic` `m_bbIsVisible` `m_nEntityFlags` | confirmado_exe | alta |
| CEntity | 0x28 | 4 | `m_nEntityFlags2` | confirmado_exe | alta |
| CEntity | 0x2E | 2 | `m_nModelIndex` | confirmado_exe | alta |
| CEntity | 0x30 | 4 | `m_pReference` | confirmado_exe | media |
| CEntity | 0x34 | 4 | `m_pDrawablePtr` | confirmado_exe | alta |
| CEntity | 0x38 | 4 | `m_pColModel` `m_pInstGta` | confirmado_exe | alta |
| CEntity | 0x48 | 4 | `m_hInterior` | confirmado_exe | alta |
| CEntity | 0x4C | 4 | `m_unkDeletePtr` | confirmado_exe | alta |
| CEntity | 0x50 | 4 | `m_fDrawDistance` | confirmado_exe | alta |
| CEntity | 0x63 | 1 | `m_nAlpha` | confirmado_exe | alta |
| CEntity | 0x6C | 4 | `m_pNetworkObject` | confirmado_exe | alta |
| CDynamicEntity | 0x78 | 4 | `m_pAnim` | confirmado_exe | alta |
| CPhysical | 0x110 | 1 | `m_nBodyPart[8]` | confirmado_exe | media |
| CPhysical | 0x118 | 4 | `m_bInvincible` `m_nPhysicalFlags` | confirmado_exe | alta |
| CPhysical | 0x11C | 2 | `m_nRelationshipGroup` | confirmado_exe | alta |
| CPhysical | 0x120 | 4 | `m_fPercentSubmerged` | confirmado_exe | alta |
| CPhysical | 0x144 | 4 | `m_nSubmergedState` | confirmado_exe | alta |
| CPhysical | 0x1BC | 4 | `m_pAttachedToEntity` | confirmado_exe | alta |
| CPhysical | 0x1C0 | 4 | `m_vAttachOffset.x` | confirmado_exe | alta |
| CPhysical | 0x1C4 | 4 | `m_vAttachOffset.y` | confirmado_exe | alta |
| CPhysical | 0x1C8 | 4 | `m_vAttachOffset.z` | confirmado_exe | alta |
| CPhysical | 0x1D0 | 4 | `m_qAttachOffset.x` | confirmado_exe | alta |
| CPhysical | 0x1D4 | 4 | `m_qAttachOffset.y` | confirmado_exe | alta |
| CPhysical | 0x1D8 | 4 | `m_qAttachOffset.z` | confirmado_exe | alta |
| CPhysical | 0x1DC | 4 | `m_qAttachOffset.w` | confirmado_exe | alta |
| CPhysical | 0x1E4 | 4 | `m_pLastDamageEntity` | confirmado_exe | alta |
| CPhysical | 0x1EC | 4 | `m_nLastDamageWeapon` | ancho_distinto | alta |
| CPhysical | 0x1F0 | 4 | `m_fHealth` `m_fLife` | confirmado_exe | alta |
| CPhysical | 0x1F8 | 4 | `m_pEntityIgnoredCollision` | confirmado_exe | alta |
| CPed | 0x210 | 1 | `m_bDead` | confirmado_exe | alta |
| CPed | 0x211 | 1 | `m_bInjured` | confirmado_exe | alta |
| CPed | 0x212 | 1 | `m_bFatallyInjured` | confirmado_exe | alta |
| CPed | 0x214 | 4 | `m_fHealth` `m_fPedHealth` | confirmado_exe | alta |
| CPed | 0x218 | 1 | `m_nPlayerIndex` | confirmado_exe | alta |
| CPed | 0x219 | 1 | `m_bIsPlayer` | confirmado_exe | alta |
| CPed | 0x21C | 4 | `m_pDrawableInfo` | confirmado_exe | alta |
| CPed | 0x224 | 4 | `m_pPedIntelligence` | confirmado_exe | alta |
| CPed | 0x228 | 4 | `m_pPlayerInfo` | confirmado_exe | alta |
| CPed | 0x22C | 4 | `m_pPedData` | confirmado_exe | alta |
| CPed | 0x260 | 4 | `m_bAllowedToDuck` `m_bBleeding` `m_bBulletproofVest` `m_bCanBeShotInVehicle` `m_bDraggedOut` `m_bDropWeaponsWhenDead` `m_bNoHeadshot` `m_nPedFlags` | confirmado_exe | alta |
| CPed | 0x264 | 4 | `m_bCanSmashGlass` `m_bCanSwitchWeapons` `m_bIsEnemy` `m_bWantedByPolice` `m_bWontAttackWithoutWantedLevel` `m_nPedFlags2` | confirmado_exe | alta |
| CPed | 0x26C | 4 | `m_bInAir` `m_bInVehicle` `m_nPedFlags2` `m_nPedFlags3` | confirmado_exe | alta |
| CPed | 0x270 | 4 | `m_bFleeWhilstDrivingVehicle` `m_bLoadCover` `m_bNoRagdollFromImpact` | confirmado_exe | alta |
| CPed | 0x274 | 1 | `m_bKilledByHeadshot` `m_bSteerAroundObject` `m_bSteerAroundPeds` | confirmado_exe | alta |
| CPed | 0x278 | 4 | `m_fClimbAnimRate` | confirmado_exe | baja |
| CPed | 0x29C | 4 | `m_bBlockCharHead` `m_bIsShooting` `m_bStuckUnderCar` | confirmado_exe | alta |
| CPed | 0x2C8 | 4 | `m_pWeaponData.m_nActiveWeaponSlot` | confirmado_exe | alta |
| CPed | 0x2DC | 4 | `m_pWeaponData.m_pWeaponObject` | confirmado_exe | alta |
| CPed | 0x388 | 1 | `m_nShootRate` | confirmado_exe | baja |
| CPed | 0x389 | 1 | `m_nAccuracy` | confirmado_exe | media |
| CPed | 0x484 | 4 | `m_pStandingOnEntity` | confirmado_exe | media |
| CPed | 0x61C | 4 | `m_nVoiceHash` | confirmado_exe | media |
| CPed | 0x770 | 1 | `m_bIsDrunk` | ancho_distinto | media |
| CPed | 0x780 | 4 | `m_nPedFlags4` | confirmado_exe | media |
| CPed | 0x7B8 | 4 | `m_nRagdollState` | confirmado_exe | media |
| CPed | 0x7BC | 4 | `m_pCollider` | confirmado_exe | alta |
| CPed | 0x7C8 | 4 | `m_nRagdollStatus` | confirmado_exe | alta |
| CPed | 0x7CC | 4 | `m_nRagdollTime` | confirmado_exe | alta |
| CPed | 0x7F1 | 1 | `m_nWeaponObjectVisible` | solo_sdk | ninguna |
| CPed | 0xA60 | 4 | `m_nPedType` | solo_sdk | ninguna |
| CPed | 0xA6E | 1 | `m_bHasBeenArrested` | solo_sdk | ninguna |
| CPed | 0xA70 | 1 | `m_nCreatedBy` | confirmado_exe | alta |
| CPed | 0xA78 | 4 | `m_nLastDamageBone` | nombre_dudoso | alta |
| CPed | 0xA84 | 4 | `m_nDeathState` | confirmado_exe | alta |
| CPed | 0xA90 | 4 | `m_pPedMoveBlendOnFoot` | confirmado_exe | alta |
| CPed | 0xA94 | 4 | `m_fMaxHealth` | confirmado_exe | alta |
| CPed | 0xAB0 | 4 | `m_fCurrentHeading` | confirmado_exe | alta |
| CPed | 0xAB4 | 4 | `m_fDesiredHeading` | confirmado_exe | alta |
| CPed | 0xB28 | 4 | `m_fMaxTimeInWater` | nombre_dudoso | alta |
| CPed | 0xB2C | 4 | `m_fMaxTimeUnderwater` | nombre_dudoso | ninguna |
| CPed | 0xB40 | 4 | `m_pVehicle` | confirmado_exe | alta |
| CPed | 0xB84 | 4 | `m_fArmour` | nombre_dudoso | alta |
| CPed | 0xB88 | 4 | `m_nMoney` | nombre_dudoso | alta |
| CPed | 0xBE0 | 4 | `m_nLegIK` | nombre_dudoso | alta |
| CPed | 0xD2C | 4 | `m_nCellphoneRingTime` | nombre_dudoso | ninguna |
| CPed | 0xD30 | 1 | `m_nCellphoneState` | nombre_dudoso | alta |
| CPed | 0xD48 | 4 | `m_fHeadingLimitForAttachedPed` | nombre_dudoso | media |
| CPed | 0xD4C | 4 | `m_fHeadingLimitForAttachedPed2` | nombre_dudoso | media |
| CPed | 0xE0C | 4 | `m_fWindyClothingScale` | nombre_dudoso | alta |
| CPed | 0xE80 | 4 | `m_nUnkPlayerSettingsRelated` | solo_direccion | baja |
| CPed | 0xE97 | 1 | `m_bIsCop` | nombre_dudoso | ninguna |
| CPed | 0xEA8 | 4 | `m_pComponentModels` | confirmado_exe | alta |
