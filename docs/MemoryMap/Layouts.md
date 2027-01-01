# Layouts de clases

Generado por `tools/ReIV.Tools/ClassLayouts.cs` (estatico, sin ejecutar el juego) contra `GTAIV.exe` 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Detalle completo en [layouts.csv](layouts.csv).

## Estados

- `confirmado_exe`: tamano visto en la asignacion, base segun RTTI, o acceso `[this+offset]` con el ancho declarado (campos compuestos: acceso al inicio). **Confirma posicion y ancho, no el nombre**, que es el del SDK.
- `consistente`: compatible (cota de pool o de derivada, acceso de otro ancho, o cabe en el tamano confirmado) sin prueba directa.
- `solo_sdk`: sin evidencia en el EXE.
- `contradiccion`: el EXE o los SDK entre si discrepan. Cuando dos SDK dan offsets distintos al mismo nombre, el que no tiene acceso observado queda aqui.

## Resumen

| tipo | confirmado_exe | consistente | solo_sdk | contradiccion | total |
|---|---|---|---|---|---|
| tamano | 555 | 571 | 138 | 11 | 1275 |
| base | 3241 | 0 | 0 | 3 | 3244 |
| campo | 389 | 43 | 1033 | 75 | 1540 |

## Cobertura (sobre 4016 tipos RTTI)

- Con tamano exacto confirmado: 561.
- Con declaracion de layout en algun SDK: 118.
- Con al menos un campo confirmado: 48.
- Con base RTTI (jerarquia, no es layout): 3241.
- Clases/estructuras de los SDK sin RTTI (aparte de los 4016): 145.
- Funciones usadas como metodos de partida: 5487.

Limites: el flujo de datos solo sigue `this` en registros y huecos `[ebp]`, un nivel de llamadas directas; no ve accesos a traves de punteros desde otras clases. Por eso `solo_sdk` no significa falso. Los campos de relleno (`pad`, `field_*`, banderas numeradas) no se listan.

## Declaraciones cuyo calculo no cuadra

Sus offsets posteriores al desajuste pueden estar mal calculados por esta herramienta o mal declarados.

- `T_CB_Generic_NoArgs` (plugin-sdk): el calculo de la declaracion (0x8) no cuadra con su VALIDATE_SIZE (0xC)
- `rage::fiDevice` (IV-SDK): el calculo de la declaracion (0x20C) no cuadra con su VALIDATE_SIZE (0x210)
- `rage::fiDevice` (IV-SDK.NET): el calculo de la declaracion (0x20C) no cuadra con su VALIDATE_SIZE (0x210)
- `rage::fiDeviceLocal` (IV-SDK): el calculo de la declaracion (0x20C) no cuadra con su VALIDATE_SIZE (0x210)
- `rage::fiDeviceLocal` (IV-SDK.NET): el calculo de la declaracion (0x20C) no cuadra con su VALIDATE_SIZE (0x210)

## Contradicciones de tamano y base

| clase | tipo | SDK | valor SDK | EXE | evidencia |
|---|---|---|---|---|---|
| `CCamFollowPed` | size | plugin-sdk | 0x560 | <=0x500 | ranura del pool "Cam" creado en 0x009AD49C |
| `CCamGame` | size | plugin-sdk | 0x520 | <=0x500 | ranura del pool "Cam" creado en 0x009AD49C |
| `CGrcState_SetCullMode` | size | plugin-sdk | 0x8 | 0xC | alloc 0xC en 0x007DB655/0x007DBCAB |
| `CGrcState_SetDepthWrite` | size | plugin-sdk | 0x8 | 0xC | alloc 0xC en 0x007DA5B1/0x007DA75D/0x007DA7D8 |
| `CGrcState_SetLightingMode` | size | plugin-sdk | 0x8 | 0xC | alloc 0xC en 0x007DAC5E/0x007DAC79/0x007DAC94 |
| `CRAGE_SetRenderStateDC` | size | plugin-sdk | 0x8 | 0x10 | alloc 0x10 en 0x0082BD3E/0x0082BD62/0x0082BD95 |
| `CRenderFontBufferDC` | size | plugin-sdk | 0x8 | 0xC | alloc 0xC en 0x007FDD7F |
| `rage::atReferenceCounter` | size | plugin-sdk | 0x4 | 0x44 | alloc 0x44 en 0x00C492A9 |
| `rage::fiDevice` | size | IV-SDK;IV-SDK.NET | 0x210 | <=0x4C | no mayor que su derivada fiDeviceLiveContent, segun 0x008138B5 |
| `rage::fiDeviceLocal` | size | IV-SDK;IV-SDK.NET | 0x210 | <=0x4C | no mayor que su derivada fiDeviceLiveContent, segun 0x008138B5 |
| `rage::phConstrainedCollider` | size | plugin-sdk | 0x11C | 0x380 | alloc 0x380 en 0x0053AA56/0x008A67EA/0x008E4AD7 |
| `CPortalTracker` | base | plugin-sdk | CVirtualBase |  | RTTI, vtable 0x00DA602C |
| `CSimpleIkManager` | base | plugin-sdk | CVirtualBase |  | RTTI, vtable 0x00D79218 |
| `rage::grcTexture` | base | plugin-sdk | rage::pgBase |  | RTTI |

## Clases prioritarias

### CEntity

- tamano 0x70: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); alloc 0x70 en 0x00A74535
- base CVirtualBase: `confirmado_exe` (plugin-sdk); RTTI, vtable 0x00D83BAC

| offset | campo | tipo | SDK | estado | evidencia |
|---|---|---|---|---|---|
| 0x4 | `m_nCurrentWeaponSlot` | `uint32_t` | plugin-sdk | confirmado_exe | acceso 4 B en 0x009E9F29/0x009EA0F6/0x00B25959 (9) |
| 0x10 | `m_Transform` | `CSimpleTransform` | plugin-sdk | confirmado_exe | float acceso 4 B en 0x0089E96D/0x008B8FEC/0x009E7B6F (64) |
| 0x10 | `m_placement` | `CSimpleTransform` | IV-SDK;IV-SDK.NET | confirmado_exe | float acceso 4 B en 0x0089E96D/0x008B8FEC/0x009E7B6F (64) |
| 0x20 | `m_pMatrix` | `CMatrix*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x0089BC12/0x0089E930/0x008B8FE0 (421) |
| 0x24 | `m_bHasCollision` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089BBF8/0x0089BBFE/0x008E05A0 (164) |
| 0x24 | `m_bbIsStatic` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089BBF8/0x0089BBFE/0x008E05A0 (164) |
| 0x24 | `m_bbIsVisible` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089BBF8/0x0089BBFE/0x008E05A0 (164) |
| 0x24 | `m_nEntityFlags` | `struct` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x0089BBF8/0x0089BBFE/0x008E05A0 (164) |
| 0x28 | `m_nEntityFlags2` | `uint32_t` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x009E6D92/0x009E6D9B/0x009E7B86 (181) |
| 0x2E | `m_nModelIndex` | `int16_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 2 B en 0x009E6A95/0x009E6AE0/0x009E6AF0 (220) |
| 0x30 | `m_pReference` | `uint32_t` | plugin-sdk | confirmado_exe | acceso 4 B en 0x009E7C02 (1) |
| 0x34 | `m_pDrawablePtr` | `tObjectDrawable*` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x009E6A13/0x009E6A83/0x009E6A99 (52) |
| 0x38 | `m_pColModel` | `uint32_t` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008E05A9/0x009E6A41/0x009E7110 (203) |
| 0x38 | `m_pInstGta` | `phInstGta*` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x008E05A9/0x009E6A41/0x009E7110 (203) |
| 0x48 | `m_hInterior` | `uint32_t` | plugin-sdk | confirmado_exe | acceso 4 B en 0x009E7BBD/0x009E7E2F/0x009E8689 (31) |
| 0x4C | `m_unkDeletePtr` | `uint32_t` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x009E7C08/0x009E9CE4/0x009EA4F7 (4) |
| 0x50 | `m_fDrawDistance` | `float` | IV-SDK;IV-SDK.NET | confirmado_exe | float acceso 4 B en 0x009E7C0B/0x009E7CCE/0x00C2859B (4) |
| 0x63 | `m_nAlpha` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 1 B en 0x009E7BF8/0x009E9C0B/0x00C01372 (20) |
| 0x6C | `m_pNetworkObject` | `CNetworkObject*` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x009E7B83/0x00BFFE31/0x00C00B8B (69) |

### CDynamicEntity

- tamano 0x110: `consistente` (IV-SDK;IV-SDK.NET;plugin-sdk); no mayor que su derivada CAnimatedBuilding, segun 0x00C7963F
- base CEntity: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); RTTI, vtable 0x00D82E14

| offset | campo | tipo | SDK | estado | evidencia |
|---|---|---|---|---|---|
| 0x78 | `m_pAnim` | `uint32_t*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x004D91AD/0x009C77BD/0x009E0390 (74) |

### CPhysical

- tamano 0x210: `consistente` (IV-SDK;IV-SDK.NET;plugin-sdk); no mayor que su derivada CCutsceneObject, segun 0x008E396F
- base CDynamicEntity: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); RTTI, vtable 0x00D89F2C

| offset | campo | tipo | SDK | estado | evidencia |
|---|---|---|---|---|---|
| 0x110 | `m_nBodyPart` | `uint8_t[]` | plugin-sdk | confirmado_exe | float acceso 4 B en 0x00A4B3D2 (1) |
| 0x118 | `m_bInvincible` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x00447B20/0x00A4968A/0x00A4969F (81) |
| 0x118 | `m_nPhysicalFlags` | `struct` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x00447B20/0x00A4968A/0x00A4969F (77) |
| 0x11C | `m_nRelationshipGroup` | `uint16_t` | plugin-sdk | confirmado_exe | acceso 2 B en 0x00A4B3DA (1) |
| 0x120 | `m_fPercentSubmerged` | `float` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | float acceso 4 B en 0x00A4B471/0x00BFCFC7/0x00C033F9 (12) |
| 0x144 | `m_nSubmergedState` | `uint32_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x00A4B0D9/0x00A4B1B2/0x00A4B25D (10) |
| 0x1BC | `m_pAttachedToEntity` | `CEntity*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x00A475B2/0x00A48554/0x00A4A333 (39) |
| 0x1C0 | `m_vAttachOffset` | `CVector` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | float acceso 4 B en 0x00A4A4E3/0x00A4AA14/0x00A4B3F7 (4) |
| 0x1D0 | `m_qAttachOffset` | `CQuaternion` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | float acceso por direccion en 0x00A4A4D0/0x00A4A9BC/0x00A4B3FF (4) |
| 0x1E4 | `m_pLastDamageEntity` | `CEntity*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x00A47596/0x00A4B2CE/0x00A479B0 (7) |
| 0x1EC | `m_nLastDamageWeapon` | `int32_t` | IV-SDK;IV-SDK.NET;plugin-sdk | consistente | acceso de otro ancho o interior: +0x1EC 1 B en 0x00A4B2DA |
| 0x1F0 | `m_fHealth` | `float` | IV-SDK;IV-SDK.NET | confirmado_exe | float acceso 4 B en 0x00447B30/0x00A47936/0x00A47956 (6) |
| 0x1F0 | `m_fLife` | `float` | plugin-sdk | confirmado_exe | float acceso 4 B en 0x00447B30/0x00A47936/0x00A47956 (6) |
| 0x1F8 | `m_pEntityIgnoredCollision` | `CEntity*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x00A475CE/0x00A4B42D/0x00A48124 (3) |

### CPed

- tamano 0xF00: `consistente` (IV-SDK;plugin-sdk); no mayor que su derivada CPlayerPed, segun 0x00439E3F
- base CPhysical: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); RTTI, vtable 0x00D69844

| offset | campo | tipo | SDK | estado | evidencia |
|---|---|---|---|---|---|
| 0x210 | `m_bDead` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 1 B en 0x00444410/0x0089E5EB/0x0089E5FE (6) |
| 0x211 | `m_bInjured` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 1 B en 0x00446993/0x0089E5DE/0x008ABF35 (4) |
| 0x212 | `m_bFatallyInjured` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 1 B en 0x0089E5C7/0x008ABF3B (2) |
| 0x214 | `m_fHealth` | `float` | plugin-sdk | confirmado_exe | float acceso 4 B en 0x0089E5F1/0x0089E604/0x008ABF41 (3) |
| 0x214 | `m_fPedHealth` | `float` | IV-SDK;IV-SDK.NET | confirmado_exe | float acceso 4 B en 0x0089E5F1/0x0089E604/0x008ABF41 (3) |
| 0x218 | `m_nPlayerIndex` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 1 B en 0x0089FE6A/0x0089FFDB/0x008A025C (11) |
| 0x219 | `m_bIsPlayer` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 1 B en 0x0089F125/0x0089FE72/0x0089FFE9 (27) |
| 0x21C | `m_pDrawableInfo` | `tPedDrawableInfo*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x00446973/0x00447B90/0x0089C52C (22) |
| 0x224 | `m_pPedIntelligence` | `CPedIntelligenceNY*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x00444429/0x0089D363/0x0089D374 (56) |
| 0x228 | `m_pPlayerInfo` | `CPlayerInfo*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x004389D0/0x0089FE7A/0x0089FFF6 (50) |
| 0x22C | `m_pPedData` | `CPedDataNY*` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x008AADC8/0x008AC450/0x008AC462 (4) |
| 0x260 | `m_bAllowedToDuck` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_bBleeding` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_bBulletproofVest` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_bCanBeShotInVehicle` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_bDraggedOut` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_bDropWeaponsWhenDead` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_bNoHeadshot` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x260 | `m_nPedFlags` | `struct` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x008AAF62/0x008AC22C/0x008AC261 (4) |
| 0x264 | `m_bCanSmashGlass` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008A4740/0x008A5704/0x008AA4DD (9) |
| 0x264 | `m_bCanSwitchWeapons` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008A4740/0x008A5704/0x008AA4DD (9) |
| 0x264 | `m_bIsEnemy` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008A4740/0x008A5704/0x008AA4DD (9) |
| 0x264 | `m_bWantedByPolice` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008A4740/0x008A5704/0x008AA4DD (9) |
| 0x264 | `m_bWontAttackWithoutWantedLevel` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008A4740/0x008A5704/0x008AA4DD (9) |
| 0x264 | `m_nPedFlags2` | `struct` | IV-SDK.NET | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0x264 (IV-SDK.NET, confirmado_exe) / 0x26C (IV-SDK, confirmado_exe); acceso 4 B en 0x008A4740/0x008A5704/0x008AA4DD (8) |
| 0x26C | `m_bInAir` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 1 B en 0x00426A30/0x00426AB0/0x00446986 (68) |
| 0x26C | `m_bInVehicle` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 1 B en 0x00426A30/0x00426AB0/0x00446986 (68) |
| 0x26C | `m_nPedFlags2` | `struct` | IV-SDK | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0x264 (IV-SDK.NET, confirmado_exe) / 0x26C (IV-SDK, confirmado_exe); acceso 1 B en 0x00426A30/0x00426AB0/0x00446986 (68) |
| 0x26C | `m_nPedFlags3` | `struct` | IV-SDK.NET | confirmado_exe | acceso 1 B en 0x00426A30/0x00426AB0/0x00446986 (68) |
| 0x270 | `m_bFleeWhilstDrivingVehicle` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AB0A2/0x008AB0CA (2) |
| 0x270 | `m_bLoadCover` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AB0A2/0x008AB0CA (2) |
| 0x270 | `m_bNoRagdollFromImpact` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AB0A2/0x008AB0CA (2) |
| 0x274 | `m_bKilledByHeadshot` | `uint8_t:1` | plugin-sdk | confirmado_exe | acceso 1 B en 0x008A7577/0x008A70C3 (2) |
| 0x274 | `m_bSteerAroundObject` | `uint8_t:1` | plugin-sdk | confirmado_exe | acceso 1 B en 0x008A7577/0x008A70C3 (2) |
| 0x274 | `m_bSteerAroundPeds` | `uint8_t:1` | plugin-sdk | confirmado_exe | acceso 1 B en 0x008A7577/0x008A70C3 (2) |
| 0x278 | `m_fClimbAnimRate` | `float` | IV-SDK;IV-SDK.NET;plugin-sdk | solo_sdk |  |
| 0x29C | `m_bBlockCharHead` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089C2EE/0x0089C2FA/0x0089C311 (18) |
| 0x29C | `m_bIsShooting` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089C2EE/0x0089C2FA/0x0089C311 (18) |
| 0x29C | `m_bStuckUnderCar` | `uint32_t:1` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089C2EE/0x0089C2FA/0x0089C311 (18) |
| 0x2B0 | `m_pWeaponData` | `PedWeapons` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso por direccion en 0x008A697A/0x008AAEEF/0x008ABF71 (18) |
| 0x388 | `m_nShootRate` | `uint8_t` | IV-SDK;IV-SDK.NET | solo_sdk |  |
| 0x389 | `m_nAccuracy` | `uint8_t` | IV-SDK;IV-SDK.NET | solo_sdk |  |
| 0x484 | `m_pStandingOnEntity` | `CEntity*` | IV-SDK;IV-SDK.NET;plugin-sdk | solo_sdk |  |
| 0x61C | `m_nVoiceHash` | `uint32_t` | IV-SDK;IV-SDK.NET;plugin-sdk | solo_sdk |  |
| 0x770 | `m_bIsDrunk` | `uint8_t` | plugin-sdk | solo_sdk |  |
| 0x780 | `m_nPedFlags4` | `struct` | IV-SDK.NET | solo_sdk |  |
| 0x7B8 | `m_nRagdollState` | `uint32_t` | plugin-sdk | solo_sdk |  |
| 0x7BC | `m_nRagdollTime` | `uint32_t` | plugin-sdk | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0x7BC (plugin-sdk, confirmado_exe) / 0x7CC (IV-SDK;IV-SDK.NET, confirmado_exe); acceso 4 B en 0x00447C00/0x008A6803/0x008A6824 (9) |
| 0x7BC | `m_pCollider` | `rage::phConstrainedCollider*` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x00447C00/0x008A6803/0x008A6824 (9) |
| 0x7C8 | `m_nRagdollStatus` | `uint32_t` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x0089C394/0x0089D3C1/0x008A0A3F (13) |
| 0x7CC | `m_nRagdollTime` | `uint32_t` | IV-SDK;IV-SDK.NET | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0x7BC (plugin-sdk, confirmado_exe) / 0x7CC (IV-SDK;IV-SDK.NET, confirmado_exe); acceso 4 B en 0x0089C3A0/0x008A694B/0x008AACDE (3) |
| 0x7F1 | `m_nWeaponObjectVisible` | `uint8_t` | IV-SDK;IV-SDK.NET;plugin-sdk | solo_sdk |  |
| 0xA60 | `m_nPedType` | `uint32_t` | plugin-sdk | solo_sdk |  |
| 0xA6E | `m_bHasBeenArrested` | `uint8_t` | plugin-sdk | solo_sdk |  |
| 0xA70 | `m_nCreatedBy` | `uint8_t` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 1 B en 0x008A3464/0x0089FBB4/0x0089C47B (4) |
| 0xA74 | `m_nDeathState` | `eDeathState` | plugin-sdk | contradiccion | los SDK discrepan: 0xA74 (plugin-sdk, contradiccion) / 0xA84 (IV-SDK;IV-SDK.NET, confirmado_exe); entero o puntero segun el SDK, solo acceso float en 0x0089D046 |
| 0xA78 | `m_nLastDamageBone` | `int32_t` | plugin-sdk | confirmado_exe | acceso 4 B en 0x0089D053 (1) |
| 0xA84 | `m_fMaxHealth` | `float` | plugin-sdk | contradiccion | los SDK discrepan: 0xA84 (plugin-sdk, consistente) / 0xA94 (IV-SDK;IV-SDK.NET, confirmado_exe); acceso de otro ancho o interior: +0xA84 4 B en 0x00444419 |
| 0xA84 | `m_nDeathState` | `uint32_t` | IV-SDK;IV-SDK.NET | confirmado_exe | los SDK discrepan: 0xA74 (plugin-sdk, contradiccion) / 0xA84 (IV-SDK;IV-SDK.NET, confirmado_exe); acceso 4 B en 0x00444419/0x008A08A6/0x008A33A8 (5) |
| 0xA90 | `m_pPedMoveBlendOnFoot` | `CPedMoveBlendOnFoot*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x0089D285/0x0089D2BF/0x0089D401 (60) |
| 0xA94 | `m_fMaxHealth` | `float` | IV-SDK;IV-SDK.NET | confirmado_exe | los SDK discrepan: 0xA84 (plugin-sdk, consistente) / 0xA94 (IV-SDK;IV-SDK.NET, confirmado_exe); float acceso 4 B en 0x009C1AEA/0x009C1B00 (2) |
| 0xAA0 | `m_fCurrentHeading` | `float` | plugin-sdk | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0xAA0 (plugin-sdk, confirmado_exe) / 0xAB0 (IV-SDK;IV-SDK.NET, confirmado_exe); float acceso 4 B en 0x008A7D40/0x008A7F23 (2) |
| 0xAA4 | `m_fDesiredHeading` | `float` | plugin-sdk | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0xAA4 (plugin-sdk, confirmado_exe) / 0xAB4 (IV-SDK;IV-SDK.NET, confirmado_exe); float acceso 4 B en 0x008A7D46/0x008A7F1B (2) |
| 0xAB0 | `m_fCurrentHeading` | `float` | IV-SDK;IV-SDK.NET | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0xAA0 (plugin-sdk, confirmado_exe) / 0xAB0 (IV-SDK;IV-SDK.NET, confirmado_exe); float acceso 4 B en 0x0089D0F6/0x0089EDCC/0x0089EECA (27) |
| 0xAB4 | `m_fDesiredHeading` | `float` | IV-SDK;IV-SDK.NET | contradiccion | el EXE accede en ambos offsets y no decide; los SDK discrepan: 0xAA4 (plugin-sdk, confirmado_exe) / 0xAB4 (IV-SDK;IV-SDK.NET, confirmado_exe); float acceso 4 B en 0x0089D116/0x008A49F7/0x008A6AE5 (10) |
| 0xB28 | `m_fMaxTimeInWater` | `float` | plugin-sdk | confirmado_exe | float acceso 4 B en 0x008AAE43 (1) |
| 0xB2C | `m_fMaxTimeUnderwater` | `float` | plugin-sdk | solo_sdk |  |
| 0xB30 | `m_pVehicle` | `CVehicle*` | plugin-sdk | contradiccion | los SDK discrepan: 0xB30 (plugin-sdk, contradiccion) / 0xB40 (IV-SDK;IV-SDK.NET, confirmado_exe); entero o puntero segun el SDK, solo acceso float en 0x008A2FAA |
| 0xB40 | `m_pVehicle` | `CVehicle*` | IV-SDK;IV-SDK.NET | confirmado_exe | los SDK discrepan: 0xB30 (plugin-sdk, contradiccion) / 0xB40 (IV-SDK;IV-SDK.NET, confirmado_exe); acceso 4 B en 0x00426AB9/0x0089C228/0x0089C244 (32) |
| 0xB84 | `m_fArmour` | `float` | plugin-sdk | consistente | acceso de otro ancho o interior: +0xB84 4 B en 0x008AC042 |
| 0xB88 | `m_nMoney` | `uint32_t` | plugin-sdk | confirmado_exe | acceso 4 B en 0x008AC04E/0x00BC897F (2) |
| 0xBE0 | `m_nLegIK` | `uint32_t` | plugin-sdk | contradiccion | entero o puntero segun el SDK, solo acceso float en 0x0089FEA4 |
| 0xD2C | `m_nCellphoneRingTime` | `uint32_t` | plugin-sdk | solo_sdk |  |
| 0xD30 | `m_nCellphoneState` | `int8_t` | plugin-sdk | consistente | acceso de otro ancho o interior: +0xD30 0 B en 0x0089C993 |
| 0xD48 | `m_fHeadingLimitForAttachedPed` | `float` | plugin-sdk | solo_sdk |  |
| 0xD4C | `m_fHeadingLimitForAttachedPed2` | `float` | plugin-sdk | solo_sdk |  |
| 0xE0C | `m_fWindyClothingScale` | `float` | plugin-sdk | solo_sdk |  |
| 0xE80 | `m_nUnkPlayerSettingsRelated` | `uint32_t` | IV-SDK;IV-SDK.NET | consistente | acceso de otro ancho o interior: +0xE80 0 B en 0x009C192A |
| 0xE97 | `m_bIsCop` | `uint8_t` | plugin-sdk | solo_sdk |  |
| 0xEA8 | `m_pComponentModels` | `tPedComponentModels*` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso 4 B en 0x008A389E/0x008A3C26/0x008A3CBF (8) |

### CPlayerPed

- tamano 0xF00: `consistente` (plugin-sdk); ranura del pool "(en linea)" creado en 0x00439E3F
- base CPed: `confirmado_exe` (plugin-sdk); RTTI, vtable 0x00D819C4
- Sin campos propios nombrados en los SDK.

### CBaseDC

- tamano 0x8: `consistente` (IV-SDK;IV-SDK.NET;plugin-sdk); no mayor que su derivada CAddModelInfoReferenceDC, segun 0x008CC622
- Sin campos propios nombrados en los SDK.

### CDrawRectDC

- tamano 0x1C: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); alloc 0x1C en 0x007E53B4/0x007E551F/0x007E6617
- base CBaseDC: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); RTTI, vtable 0x00D55AB8

| offset | campo | tipo | SDK | estado | evidencia |
|---|---|---|---|---|---|
| 0x8 | `m_rect` | `rage::Vector4` | plugin-sdk | confirmado_exe | float acceso 4 B en 0x007C1147/0x007C116E (2) |
| 0x18 | `m_col` | `rage::Color32` | plugin-sdk | confirmado_exe | acceso por direccion en 0x007BF4A0/0x007C1163/0x007C117D (3) |

### CDrawSpriteDC

- tamano 0x30: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); alloc 0x30 en 0x00479E88/0x00479EE7/0x0078E1BE
- base CBaseDC: `confirmado_exe` (IV-SDK;IV-SDK.NET;plugin-sdk); RTTI, vtable 0x00D55A64

| offset | campo | tipo | SDK | estado | evidencia |
|---|---|---|---|---|---|
| 0x8 | `m_aVertices` | `rage::Vector2` | plugin-sdk | confirmado_exe | acceso por direccion en 0x007BF29A/0x007C0F34 (2) |
| 0x8 | `m_vVerts` | `CVector2D[]` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso por direccion en 0x007BF29A/0x007C0F34 (2) |
| 0x28 | `m_pTexture` | `rage::grcTexture*` | plugin-sdk | confirmado_exe | acceso 4 B en 0x007BF273/0x007BF27F/0x007BF2A6 (4) |
| 0x28 | `m_sSprite` | `CSprite2d` | IV-SDK;IV-SDK.NET | confirmado_exe | acceso 4 B en 0x007BF273/0x007BF27F/0x007BF2A6 (4) |
| 0x2C | `m_nColor` | `CRGBA` | IV-SDK;IV-SDK.NET;plugin-sdk | confirmado_exe | acceso por direccion en 0x007BF28A/0x007C0F2B/0x007C0F75 (3) |

## Otras clases con declaracion en los SDK

| clase | RTTI | tamano | estado tamano | campos confirmados | consistentes | solo SDK | contradiccion |
|---|---|---|---|---|---|---|---|
| `CAmmoData` | no | 0x64 | solo_sdk | 0 | 0 | 3 | 0 |
| `CAnimManager::AnimAssocDefinition` | no | 0x58 | solo_sdk | 0 | 0 | 4 | 0 |
| `CAreaName` | no | 0x206 | solo_sdk | 0 | 0 | 2 | 0 |
| `CAutomobile` | si | 0x2080 | consistente | 0 | 0 | 0 | 0 |
| `CBaseModelInfo` | si | 0x60 | solo_sdk | 13 | 0 | 0 | 1 |
| `CBike` | si | 0x2080 | consistente | 0 | 0 | 0 | 0 |
| `CBoat` | si | 0x2080 | consistente | 0 | 0 | 0 | 0 |
| `CBoundBox` | no |  |  | 0 | 0 | 2 | 0 |
| `CBuilding` | si | 0x70 | consistente | 0 | 0 | 0 | 0 |
| `CCam` | si | 0x140/0x500 | consistente/consistente | 19 | 1 | 2 | 0 |
| `CCamFollowPed` | si | 0x560 | contradiccion | 0 | 0 | 0 | 1 |
| `CCamFollowVehicle` | si | 0x500 | consistente | 1 | 0 | 0 | 0 |
| `CCamGame` | si | 0x520 | contradiccion | 0 | 0 | 0 | 0 |
| `CCamIdle` | si | 0x500 | consistente | 0 | 0 | 0 | 0 |
| `CCamScriptInstruction` | si | 0x8 | consistente | 0 | 0 | 0 | 0 |
| `CCamScriptInstruction_CamProcess` | si | 0xC | confirmado_exe | 1 | 0 | 0 | 0 |
| `CCamScriptInstruction_DestroyAllCams` | si | 0x8 | confirmado_exe | 0 | 0 | 0 | 0 |
| `CCamScriptInstruction_EnableDebugCam` | si | 0xC | confirmado_exe | 0 | 1 | 0 | 0 |
| `CCamScriptInstruction_SetCamBehindPed` | no | 0xC | solo_sdk | 0 | 0 | 1 | 0 |
| `CCamScriptInstruction_SetCamInFrontPed` | no | 0xC | solo_sdk | 0 | 0 | 1 | 0 |
| `CCamScriptInstruction_SetPosTargetEntity` | si | 0x10 | confirmado_exe | 2 | 0 | 0 | 0 |
| `CCamera` | no | 0x18 | solo_sdk | 2 | 0 | 6 | 0 |
| `CControl` | no | 0x3A84 | solo_sdk | 0 | 0 | 6 | 0 |
| `CControlledByInfo` | no | 0x3 | solo_sdk | 0 | 0 | 3 | 0 |
| `CControllerState` | no | 0x50 | solo_sdk | 0 | 0 | 20 | 0 |
| `CCustomShaderEffectPedBoneDamageFX` | si | 0x370 | confirmado_exe | 1 | 0 | 0 | 0 |
| `CCustomShaderEffectVehicleFX` | si |  |  | 4 | 0 | 0 | 12 |
| `CDraw` | no |  |  | 1 | 0 | 3 | 0 |
| `CDrawCurvedWindowDC` | si | 0x1C | confirmado_exe | 0 | 0 | 0 | 0 |
| `CDrawRadarCircleDC` | si | 0x1C | confirmado_exe | 3 | 0 | 0 | 0 |
| `CDrawRadioHudTextDC` | si | 0x30 | confirmado_exe | 3 | 0 | 0 | 0 |
| `CDrawSpriteUVDC` | si | 0x50 | confirmado_exe | 4 | 0 | 0 | 0 |
| `CDrawableInfo` | no | 0x84 | solo_sdk | 0 | 0 | 1 | 0 |
| `CEntityScanner` | si | 0x5C | solo_sdk | 2 | 0 | 0 | 0 |
| `CEventGroup` | si | 0x48 | consistente | 0 | 0 | 0 | 0 |
| `CEventHandler` | si | 0x40 | solo_sdk | 0 | 0 | 0 | 0 |
| `CEventScanner` | si | 0x12C | solo_sdk | 0 | 0 | 0 | 0 |
| `CEventScannerNY` | si | 0x12C | solo_sdk | 0 | 0 | 0 | 0 |
| `CEventScanner_obj1` | no | 0x18 | solo_sdk | 0 | 0 | 0 | 0 |
| `CEventScanner_obj2` | no | 0x90 | solo_sdk | 0 | 0 | 0 | 0 |
| `CEventScanner_obj3` | no | 0x1C | solo_sdk | 0 | 0 | 0 | 0 |
| `CFileType` | no | 0x64 | solo_sdk | 0 | 0 | 14 | 0 |
| `CFileTypeMgr` | no | 0x9C8 | solo_sdk | 0 | 0 | 2 | 0 |
| `CFontDetails` | no | 0x60 | solo_sdk | 0 | 0 | 20 | 0 |
| `CGangInfo` | no | 0x14 | solo_sdk | 0 | 0 | 7 | 0 |
| `CGarage` | no | 0x6C | solo_sdk | 16 | 0 | 5 | 0 |
| `CGrcState_SetCullMode` | si | 0x8 | contradiccion | 0 | 0 | 0 | 0 |
| `CGrcState_SetDepthWrite` | si | 0x8 | contradiccion | 0 | 0 | 0 | 0 |
| `CGrcState_SetLightingMode` | si | 0x8 | contradiccion | 0 | 0 | 0 | 0 |
| `CHeli` | si | 0x2080 | consistente | 0 | 0 | 0 | 0 |
| `CHudComponent` | no | 0x16C | solo_sdk | 0 | 0 | 15 | 0 |
| `CHudComponentInfo` | no | 0x1C | solo_sdk | 0 | 0 | 5 | 0 |
| `CIkManager` | si | 0x170 | solo_sdk | 0 | 0 | 0 | 0 |
| `CInteriorInst` | si | 0x160 | consistente | 0 | 0 | 0 | 0 |
| `CKeyboard` | no | 0x8 | solo_sdk | 0 | 0 | 1 | 0 |
| `CMatrix` | no |  |  | 0 | 0 | 4 | 0 |
| `CMenuEntry` | no | 0x16 | solo_sdk | 0 | 0 | 5 | 0 |
| `CMenuScreen` | no | 0x18 | solo_sdk | 0 | 0 | 1 | 0 |
| `CMovementEventHandler` | si | 0xC | solo_sdk | 0 | 0 | 0 | 0 |
| `CObject` | si | 0x320 | consistente | 1 | 0 | 1 | 0 |
| `CObjectScanner` | si | 0xC | solo_sdk | 0 | 0 | 0 | 0 |
| `CPad` | no | 0x3A84/0xBC | solo_sdk/solo_sdk | 0 | 0 | 10 | 0 |
| `CPedFactory` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `CPedFactoryNY` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `CPedIntelligence` | si | 0x2F0 | solo_sdk | 3 | 1 | 2 | 0 |
| `CPedIntelligenceNY` | si | 0x460 | solo_sdk | 1 | 0 | 1 | 1 |
| `CPedModelInfo` | si | 0x160 | solo_sdk | 5 | 0 | 1 | 0 |
| `CPedMoveBlendOnFoot` | si | 0xD0 | consistente | 7 | 0 | 0 | 0 |
| `CPedTasks` | no |  |  | 0 | 0 | 4 | 0 |
| `CPickup` | no |  |  | 0 | 0 | 7 | 0 |
| `CPlane` | si | 0x2080 | consistente | 0 | 0 | 0 | 0 |
| `CPlayerComponents` | no | 0x10 | solo_sdk | 0 | 0 | 1 | 0 |
| `CPlayerData` | no | 0x390 | solo_sdk | 0 | 0 | 1 | 0 |
| `CPlayerInfo` | no | 0x5C0/0x5D0 | solo_sdk/solo_sdk | 0 | 0 | 106 | 18 |
| `CPool` | no |  |  | 6 | 0 | 1 | 0 |
| `CPortalTracker` | si | 0x4C | consistente | 0 | 0 | 0 | 0 |
| `CPtrNodeDouble` | no | 0xC | solo_sdk | 0 | 0 | 3 | 0 |
| `CPtrNodeSingle` | no | 0x8 | solo_sdk | 0 | 0 | 2 | 0 |
| `CQuadTreeNode` | no | 0x28 | solo_sdk | 3 | 1 | 0 | 0 |
| `CQuaternion` | no |  |  | 0 | 0 | 4 | 0 |
| `CRAGE_SetRenderStateDC` | si | 0x8 | contradiccion | 0 | 0 | 0 | 0 |
| `CRGBA` | no |  |  | 0 | 0 | 4 | 0 |
| `CRGBFloat` | no |  |  | 0 | 0 | 3 | 0 |
| `CRadioStation` | no | 0x1934 | solo_sdk | 0 | 0 | 2 | 0 |
| `CRect` | no | 0x10 | solo_sdk | 0 | 0 | 4 | 0 |
| `CRenderFontBufferDC` | si | 0x8 | contradiccion | 0 | 0 | 0 | 0 |
| `CRestart::tSafehouse` | no | 0x40 | solo_sdk | 0 | 0 | 5 | 0 |
| `CSaveGarage` | no | 0x48 | solo_sdk | 19 | 0 | 1 | 0 |
| `CSetCurrentViewportToNULL` | si | 0x8 | confirmado_exe | 0 | 0 | 0 | 0 |
| `CSimpleIkManager` | si | 0x40 | confirmado_exe | 0 | 0 | 0 | 0 |
| `CSimpleTransform` | no | 0x10 | solo_sdk | 0 | 0 | 3 | 0 |
| `CSprite2d` | no | 0x4 | solo_sdk | 0 | 0 | 1 | 0 |
| `CStore` | no |  |  | 0 | 0 | 3 | 0 |
| `CStoredCar` | no | 0x48 | solo_sdk | 14 | 0 | 1 | 0 |
| `CStreetName` | no | 0x280 | solo_sdk | 0 | 0 | 2 | 0 |
| `CStuntJump` | no | 0x60 | solo_sdk | 0 | 0 | 6 | 0 |
| `CTask` | si | 0x8 | consistente | 1 | 0 | 0 | 0 |
| `CTaskComplex` | si | 0xC | consistente | 1 | 0 | 0 | 0 |
| `CTaskComplexAimAndThrowProjectile` | si | 0xC | consistente | 0 | 0 | 0 | 0 |
| `CTaskComplexCombat` | si | 0xC | consistente | 0 | 0 | 0 | 0 |
| `CTaskComplexGun` | si | 0xC | consistente | 0 | 0 | 0 | 0 |
| `CTaskComplexPlayerSettingsTask` | si |  | consistente | 3 | 1 | 0 | 0 |
| `CTaskComplexWander` | si |  |  | 0 | 1 | 0 | 0 |
| `CTaskManager` | no | 0x30 | solo_sdk | 0 | 0 | 3 | 0 |
| `CTaskSimple` | si | 0x8 | consistente | 0 | 0 | 0 | 0 |
| `CTaskSimpleAimGun` | si | 0x108 | consistente | 0 | 0 | 0 | 4 |
| `CTaskSimpleFireGun` | si | 0x8 | consistente | 0 | 0 | 0 | 0 |
| `CTaskTimer` | no | 0x18 | solo_sdk | 0 | 0 | 3 | 0 |
| `CTextureDecodeRequestDesc` | no | 0x1C | solo_sdk | 0 | 0 | 7 | 0 |
| `CTimeCycle` | no |  |  | 0 | 0 | 1 | 0 |
| `CTimeInfo` | no |  |  | 0 | 0 | 2 | 0 |
| `CTrain` | si | 0x2080 | consistente | 0 | 0 | 0 | 0 |
| `CVector` | no |  |  | 0 | 0 | 3 | 0 |
| `CVector2D` | no |  |  | 0 | 0 | 2 | 0 |
| `CVector4` | no |  |  | 0 | 0 | 4 | 0 |
| `CVector_pad` | no |  |  | 0 | 0 | 1 | 0 |
| `CVehicle` | si | 0x20D0/0x2080 | consistente/consistente | 69 | 6 | 13 | 8 |
| `CVehicleDoor` | no | 0x34 | solo_sdk | 0 | 0 | 2 | 0 |
| `CVehicleFactory` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `CVehicleFactoryNY` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `CVehicleModelInfo` | si | 0x3D0 | solo_sdk | 6 | 0 | 1 | 0 |
| `CVehicleName` | no | 0x204 | solo_sdk | 0 | 0 | 2 | 0 |
| `CVehicleStructure` | no | 0x20C | solo_sdk | 0 | 0 | 1 | 0 |
| `CVehicleWheel` | no | 0x170 | solo_sdk | 0 | 0 | 17 | 0 |
| `CViewport` | si | 0x454 | consistente | 1 | 0 | 1 | 0 |
| `CVirtualBase` | si | 0x4 | consistente | 0 | 0 | 0 | 0 |
| `CWanted` | no | 0x388 | solo_sdk | 0 | 0 | 22 | 0 |
| `CWeapon` | no | 0xC | solo_sdk | 0 | 0 | 3 | 0 |
| `CWeaponData` | no | 0x100 | solo_sdk | 0 | 0 | 10 | 0 |
| `CWeaponInfo` | no | 0x110 | solo_sdk | 0 | 0 | 86 | 0 |
| `CZone` | no | 0x28 | solo_sdk | 0 | 0 | 10 | 0 |
| `IVNativeCallContext` | no |  |  | 0 | 0 | 6 | 0 |
| `IplDef` | no | 0x60 | solo_sdk | 0 | 0 | 0 | 0 |
| `PedWeaponSlot` | no |  |  | 0 | 0 | 3 | 0 |
| `PedWeapons` | no | 0xCC | solo_sdk | 2 | 1 | 0 | 0 |
| `Scripting::_ScriptHandle` | no |  |  | 0 | 0 | 1 | 0 |
| `Scripting::vector3` | no |  |  | 0 | 0 | 4 | 0 |
| `T_CB_Generic_NoArgs` | no | 0xC | solo_sdk | 0 | 0 | 0 | 0 |
| `TimeCycleParams` | no |  |  | 0 | 0 | 104 | 0 |
| `TxdDef` | no | 0x10 | solo_sdk | 0 | 0 | 7 | 0 |
| `audAmbientAudioEntity` | si | 0x54 | solo_sdk | 0 | 0 | 0 | 0 |
| `audFrontendAudioEntity` | si | 0x54 | solo_sdk | 0 | 0 | 0 | 0 |
| `audGtaAudioEntity` | si | 0x54 | solo_sdk | 2 | 0 | 0 | 0 |
| `audRadioAudioEntity` | si | 0xE8 | solo_sdk | 7 | 0 | 0 | 2 |
| `audRadioStation` | no | 0x1928 | solo_sdk | 0 | 0 | 3 | 0 |
| `audVehicleAudioEntity` | si | 0xB9C | solo_sdk | 0 | 0 | 0 | 0 |
| `audWeaponAudioEntity` | si | 0x54 | solo_sdk | 0 | 0 | 0 | 0 |
| `building_swap_struct` | no |  |  | 0 | 0 | 3 | 0 |
| `gtaFragType` | si |  |  | 2 | 0 | 0 | 0 |
| `hitPoint` | no | 0x54 | solo_sdk | 0 | 0 | 4 | 0 |
| `phArchetypeGta` | si | 0xC0 | confirmado_exe | 3 | 0 | 0 | 0 |
| `phInstGta` | si | 0x60 | consistente | 1 | 0 | 0 | 1 |
| `rage::BlockMap` | no | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::CPostFX` | si | 0x390 | confirmado_exe | 27 | 19 | 0 | 0 |
| `rage::Color32` | no | 0x4 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::Entry` | no | 0x200 | solo_sdk | 0 | 0 | 1 | 0 |
| `rage::Matrix34` | si | 0x30 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::Matrix44` | no | 0x40 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::Quaternion` | no | 0x10 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::SkyDome` | si | 0x330 | confirmado_exe | 6 | 2 | 0 | 0 |
| `rage::SkyhatMiniNoise` | si | 0x240 | solo_sdk | 1 | 1 | 0 | 0 |
| `rage::SkyhatPerlinNoise` | si | 0x30 | solo_sdk | 1 | 0 | 0 | 0 |
| `rage::VTX` | no | 0x24 | solo_sdk | 0 | 0 | 9 | 0 |
| `rage::Vector4` | no | 0x10 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::atReferenceCounter` | si | 0x4 | contradiccion | 0 | 0 | 0 | 0 |
| `rage::audController` | no | 0x3234 | solo_sdk | 0 | 0 | 5 | 0 |
| `rage::audEntity` | si | 0x8 | solo_sdk | 1 | 0 | 1 | 0 |
| `rage::audSoundInitParams` | no | 0x48 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::crFrame` | si | 0x14 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::crFrameBuffer` | si | 0x24 | solo_sdk | 1 | 0 | 0 | 0 |
| `rage::crSkeleton` | no |  |  | 0 | 0 | 2 | 0 |
| `rage::crSkeletonData` | no | 0xE0 | solo_sdk | 0 | 0 | 2 | 0 |
| `rage::crmtObserver` | si | 0x10 | confirmado_exe | 0 | 0 | 0 | 0 |
| `rage::datBase` | si | 0x4 | consistente | 0 | 0 | 0 | 0 |
| `rage::fiAssetManager` | no | 0x1810 | solo_sdk | 0 | 0 | 6 | 0 |
| `rage::fiDevice` | si | 0x210 | contradiccion | 0 | 0 | 0 | 0 |
| `rage::fiDeviceLocal` | si | 0x210 | contradiccion | 0 | 0 | 0 | 0 |
| `rage::fiFile` | no |  |  | 0 | 0 | 2 | 0 |
| `rage::fiPackfile` | si | 0x478 | confirmado_exe | 0 | 0 | 0 | 0 |
| `rage::fiStream` | no | 0xBC | solo_sdk | 0 | 0 | 8 | 0 |
| `rage::fwBasePool` | no | 0x18 | solo_sdk | 0 | 0 | 6 | 0 |
| `rage::fwRect` | no | 0x10 | solo_sdk | 0 | 0 | 4 | 0 |
| `rage::grcDevice::MSAAMode` | no |  |  | 0 | 0 | 1 | 0 |
| `rage::grcDevice::grcResolveFlags` | no |  |  | 0 | 0 | 10 | 0 |
| `rage::grcEffect` | no | 0x438 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grcImage` | no | 0x48 | solo_sdk | 0 | 0 | 14 | 0 |
| `rage::grcRenderState` | no | 0x8 | solo_sdk | 0 | 0 | 3 | 0 |
| `rage::grcRenderTarget` | si | 0x28 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grcRenderTargetPC` | si | 0x28 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grcTexture` | si | 0x28 | solo_sdk | 9 | 0 | 1 | 0 |
| `rage::grcTextureFactory` | si | 0x8 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grcTextureFactory::CreateParams` | no |  |  | 0 | 0 | 9 | 0 |
| `rage::grcTextureFactoryPC` | si | 0x70/0x74 | solo_sdk/solo_sdk | 1 | 0 | 0 | 2 |
| `rage::grcTexturePC` | si | 0x50 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grcVertexBufferD3D` | si | 0x40 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grcViewport` | no | 0x3B0 | solo_sdk | 0 | 0 | 27 | 0 |
| `rage::grcWindow` | no | 0x18 | solo_sdk | 0 | 0 | 6 | 0 |
| `rage::grmShaderFactory` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::grmShaderFactoryStandard` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::ioMapper` | no | 0x7B8 | solo_sdk | 0 | 0 | 2 | 0 |
| `rage::ioSource` | no | 0x4 | solo_sdk | 0 | 0 | 1 | 0 |
| `rage::ioValue` | si | 0x10 | solo_sdk | 0 | 0 | 3 | 0 |
| `rage::pgBase` | si | 0x8 | solo_sdk | 1 | 0 | 0 | 0 |
| `rage::pgCollection` | no |  |  | 0 | 0 | 3 | 0 |
| `rage::pgDictionary` | no |  |  | 0 | 0 | 2 | 0 |
| `rage::pgPtrCollection` | no |  |  | 0 | 0 | 3 | 0 |
| `rage::pgRef` | no |  |  | 0 | 0 | 1 | 0 |
| `rage::pgStreamableBase` | no | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::phBound` | si | 0x80 | consistente | 0 | 0 | 0 | 0 |
| `rage::phBoundComposite` | si | 0xA0 | confirmado_exe | 0 | 0 | 0 | 0 |
| `rage::phCollider` | si | 0x11C | consistente | 1 | 0 | 0 | 0 |
| `rage::phConstrainedCollider` | si | 0x380/0x11C | confirmado_exe/contradiccion | 8 | 4 | 0 | 1 |
| `rage::phImpact::Iterator` | si |  |  | 0 | 0 | 2 | 0 |
| `rage::phInst` | si | 0x50 | confirmado_exe | 4 | 0 | 0 | 0 |
| `rage::phSleep` | si | 0x2C | confirmado_exe | 1 | 0 | 0 | 0 |
| `rage::ptxRule` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::ptxSprite` | si | 0x4 | solo_sdk | 0 | 0 | 0 | 0 |
| `rage::rmcDrawable` | si |  |  | 2 | 0 | 4 | 0 |
| `rage::scrProgram` | no | 0x1C | solo_sdk | 0 | 0 | 1 | 0 |
| `rage::scrThread` | si | 0x9C | consistente | 8 | 0 | 1 | 0 |
| `rage::scrThread::Info` | no |  |  | 0 | 0 | 6 | 0 |
| `rage::scrThread::InfoWithBuf` | no |  |  | 0 | 0 | 1 | 0 |
| `rage::scrThread::Serialized` | no |  |  | 0 | 0 | 11 | 0 |
| `rage::scrValue` | no |  |  | 0 | 0 | 5 | 0 |
| `rage::sysArray` | no |  |  | 0 | 0 | 1 | 0 |
| `rage::sysArray::iterator` | no |  |  | 0 | 0 | 1 | 0 |
| `rage::sysMemAllocator` | si | 0x4 | consistente | 0 | 0 | 0 | 0 |
| `rage::sysUseAllocator` | no | 0x4 | solo_sdk | 0 | 0 | 1 | 0 |
| `rage::tUnkColliderParams` | no |  |  | 0 | 0 | 1 | 0 |
| `rage::tUnkColliderParams2` | no |  |  | 0 | 0 | 5 | 0 |
| `sRadarTrace` | no |  |  | 0 | 0 | 11 | 0 |
| `sRadarTraceProperties` | no |  |  | 0 | 0 | 1 | 0 |
| `tComponentData` | no | 0x100 | solo_sdk | 0 | 0 | 1 | 0 |
| `tControlRemapInfo` | no | 0xE2 | solo_sdk | 0 | 0 | 5 | 0 |
| `tDoor` | no | 0x34 | solo_sdk | 0 | 0 | 2 | 0 |
| `tDoors` | no | 0x138 | solo_sdk | 0 | 0 | 1 | 0 |
| `tExplosionInfo` | no | 0x70 | solo_sdk | 0 | 0 | 28 | 0 |
| `tGlobalScene` | no |  |  | 0 | 0 | 9 | 0 |
| `tHandlingData` | no | 0x110 | solo_sdk | 0 | 0 | 61 | 10 |
| `tLineOfSightResults` | no | 0x54 | solo_sdk | 0 | 0 | 10 | 2 |
| `tObjectDrawable` | no |  |  | 0 | 0 | 3 | 0 |
| `tPadValues` | no | 0x10 | solo_sdk | 0 | 0 | 7 | 0 |
| `tPedComponentModels` | no |  |  | 0 | 0 | 2 | 0 |
| `tPedDrawableInfo` | no |  |  | 0 | 0 | 3 | 0 |
| `tRadarTrace` | no | 0x60 | solo_sdk | 0 | 0 | 11 | 0 |
| `tRadarTraceProperties` | no | 0x8 | solo_sdk | 0 | 0 | 1 | 0 |
| `tRadioHudTextPos` | no |  |  | 0 | 0 | 4 | 0 |
| `tRenderPhases` | no |  |  | 0 | 0 | 1 | 0 |
| `tSpawnData` | no | 0x2 | solo_sdk | 0 | 0 | 2 | 0 |
| `tValueHistory` | no | 0x200 | solo_sdk | 0 | 0 | 1 | 0 |
| `tValueHistoryItem` | no | 0x8 | solo_sdk | 0 | 0 | 2 | 0 |
| `tViewportData` | no |  |  | 0 | 0 | 13 | 0 |
