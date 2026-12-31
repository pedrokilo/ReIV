# Inventario de IV-SDK.Net

[Mapa de memoria](README.md) · [Cruce de SDKs](SdkCrossReference.md)

> Generado por `tools/ReIV.Tools sdknet` (C#). Son declaraciones de una fuente externa: **no** validan clases, offsets ni funciones.

Alcance: los headers de `contrib/IV SDK.Net/IV-SDK-DotNet-main/IVSDKDotNet/IVSDK` (sin subcarpetas; el wrapper .NET y la copia anidada no se cuentan). El parser es textual: no evalúa preprocesador ni plantillas.

| Inventario | Encontrado |
| --- | ---: |
| Headers leídos | 119 |
| Declaraciones de clases/structs | 192 |
| Nombres únicos | 192 |
| Nombres que coinciden con un tipo RTTI | 71 |
| Nombres que también declara IV-SDK | 180 |
| Nombres que no declara IV-SDK | 12 |
| `VALIDATE_SIZE` | 61 |
| `VALIDATE_OFFSET` | 283 |
| Tipos con al menos un offset | 50 |

Detalle: [sdknet_classes.csv](sdknet_classes.csv) y [sdknet_offsets.csv](sdknet_offsets.csv).

## Direcciones de `1070.ini` que no eran entradas del mapa de código

La categoría se decide por los bytes del EXE canónico en la dirección y sus vecinos; es una heurística, no un desensamblado completo.

| Categoría | Direcciones | Criterio |
| --- | ---: | --- |
| `entrada_candidata` | 20 | Alineada a 16 y precedida por relleno `CC` o `RET`: función que Ghidra no detectó. Se añade al mapa con fuente `IVSDKNet_1070`. |
| `operando_push_cadena` | 10 | Operando de `PUSH imm32` que apunta a una cadena (punto de parcheo de ruta). No es una entrada. |
| `sitio_call` | 10 | Instrucción `CALL rel32` a mitad de código (punto de enganche). No es una entrada. |
| `operando_inmediato` | 1 | Inmediato de `MOV dword [addr], imm32` (constante parcheable). No es una entrada. |
| **Total** | 41 | |

| VA | Nombre en `1070.ini` | Categoría | Entrada de Ghidra que la contiene | Destino | Detalle |
| --- | --- | --- | --- | --- | --- |
| `0x004022e6` | `fiDevice::g_nMaxMountPoints` | operando_inmediato | `0x004022e0` |  | `mov dword [0x00fe7848], 64` |
| `0x0041fdc9` | `CGame::sGameFile` | operando_push_cadena | `0x0041fd90` | `0x00e9a3b8` | `common:/data/gta.dat` |
| `0x00420379` | `Hooks::ingameStartupEvent` | sitio_call | `0x00420360` | `0x00831990` |  |
| `0x00421601` | `Hooks::processScriptsEvent` | sitio_call | `0x004212a0` | `0x00c28820` |  |
| `0x0061da10` | `Hooks::GetTexture;CTxdStore::GetTexture` | entrada_candidata |  |  |  |
| `0x0062af70` | `grcTexturePC::grcTexturePC` | entrada_candidata |  |  |  |
| `0x007b2e27` | `Hooks::mountDeviceEvent` | sitio_call | `0x007b2df0` | `0x007b2ce0` |  |
| `0x007b79f0` | `CGameLogic::Save` | entrada_candidata |  |  |  |
| `0x007b7a20` | `CGameLogic::Load` | entrada_candidata |  |  |  |
| `0x007c4002` | `Hooks::processPadEvent` | sitio_call | `0x007c3cd0` | `0x00838550` |  |
| `0x007db970` | `CVisibilityPlugins::sStipplePath` | operando_push_cadena | `0x007db930` | `0x00d58018` | `platform:/textures` |
| `0x007fa992` | `CFileLoader::sButtonsTxdPath` | operando_push_cadena | `0x007fa730` | `0x00d588b0` | `platform:/textures/buttons_360` |
| `0x00804490` | `CTheScripts::AddToBuildingSwapArray` | entrada_candidata |  |  |  |
| `0x0083290c` | `CFileLoader::sStreamIniPath` | operando_push_cadena | `0x00832900` | `0x00d5cbb4` | `platform:/stream.ini` |
| `0x0086afa8` | `Hooks::drawingEvent` | sitio_call |  | `0x00862d80` |  |
| `0x00878f7d` | `CPlayerInfo::KillPlayerOutsideWorld` | sitio_call | `0x00878f70` | `0x00462f90` |  |
| `0x0088a651` | `CTimeCycle::sTimecycleModifierPath` | operando_push_cadena | `0x0088a650` | `0x00d66950` | `platform:/data` |
| `0x0088bf30` | `CTheZones::Save` | entrada_candidata |  |  |  |
| `0x0088bf90` | `CTheZones::Load` | entrada_candidata |  |  |  |
| `0x0088c3d0` | `CTheZones::GetZoneNumberByName` | entrada_candidata |  |  |  |
| `0x0088ec50` | `CGangs::Save` | entrada_candidata |  |  |  |
| `0x0088ec80` | `CGangs::Load` | entrada_candidata |  |  |  |
| `0x008ada9d` | `Hooks::gameLoadPriorityEvent` | sitio_call | `0x008ada50` | `0x008dcae0` |  |
| `0x008adb38` | `Hooks::gameLoadEvent` | sitio_call | `0x008ada50` | `0x008d86d0` |  |
| `0x008f8142` | `CFileLoader::sScenariosDatPath` | operando_push_cadena | `0x008f8130` | `0x00d6e9cc` | `common:/DATA/Scenarios.dat` |
| `0x008fef00` | `CSaveGarage::CopyGarageIntoSaveGarage` | entrada_candidata |  |  |  |
| `0x00900960` | `CGarage::TidyUpGarageClose` | entrada_candidata |  |  |  |
| `0x00901030` | `CGarages::Save` | entrada_candidata |  |  |  |
| `0x009081cd` | `CFileLoader::sProceduralDatPath` | operando_push_cadena | `0x009081b0` | `0x00d70348` | `common:/data/materials` |
| `0x0092c4c2` | `Hooks::processCameraEvent` | sitio_call | `0x0092c3f0` | `0x0092c050` |  |
| `0x00983720` | `CFileLoader::sAmbientDataPath` | operando_push_cadena | `0x00983700` | `0x00d7c374` | `common:/DATA/Ambient.dat` |
| `0x00b26520` | `CIplStore::SetIfIplIsRequired` | entrada_candidata |  |  |  |
| `0x00b26560` | `CIplStore::SetIfIplIsRequiredReducedBB` | entrada_candidata |  |  |  |
| `0x00b5e230` | `CPlayerInfo::IsPlayerActive` | entrada_candidata |  |  |  |
| `0x00bb06b0` | `CFont::SetScale` | entrada_candidata |  |  |  |
| `0x00bb3f60` | `CFont::SetColor` | entrada_candidata |  |  |  |
| `0x00be6930` | `CVehicleModelInfo::ChooseVehicleColour` | entrada_candidata |  |  |  |
| `0x00be6a60` | `CVehicleModelInfo::GetNumberOfSeats` | entrada_candidata |  |  |  |
| `0x00bfe9c6` | `Hooks::processAutomobileEvent` | sitio_call | `0x00bfe870` | `0x009c9ba0` |  |
| `0x00c66753` | `CFileLoader::sGameRpfPath` | operando_push_cadena | `0x00c66730` | `0x00dc0a0c` | `platform:/data/game.rpf` |
| `0x00c82791` | `SkyDome::sTexturePath` | operando_push_cadena | `0x00c82780` | `0x00dc4c48` | `platform:/textures/skydome` |
