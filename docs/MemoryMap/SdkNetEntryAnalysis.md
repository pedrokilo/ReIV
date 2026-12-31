# Análisis de las 20 entradas candidatas de `1070.ini`

[Mapa de memoria](README.md) · [Inventario de IV-SDK.Net](SdkNetInventory.md)

> Análisis **estático** del 31-12-2026. Nada aquí está validado en ejecución ni reconstruido. Los nombres son de IV-SDK.Net y siguen siendo referencias externas; las firmas y tipos son inferencias del desensamblado.

## Procedencia

- EXE: `C:\Users\pedro\Tools\ReIV-analysis\targets\GTAIV.exe`, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c` (coincide con [ReferenceBinary.md](../ReferenceBinary.md)).
- Límites, `ret`, llamadores y referencias: recorrido recursivo con capstone y búsqueda de `CALL/JMP rel32` e inmediatos de 32 bits.
- Contraste: Ghidra 12.1.4 vía REA (`procedure_info`). Columna Ghidra: `si` = define la función con los mismos bytes; `no` = la consulta no devolvió función; `fusionada` = es un rango de otra.
- Confianza de límites: **alta** en las 20 (alineación, relleno y todos los caminos terminan en `ret`). La columna de confianza se refiere a la firma.
- En `code_addresses.csv` sólo cambian `body_bytes`, `thunk` y `calling_convention` de estas 20 filas; `source` y `status` no cambian. Esos tres valores se conservan en [sdknet_entry_analysis.csv](sdknet_entry_analysis.csv), que `contrib/build-memory-map.py` aplica al regenerar.

## Guardado y carga

| VA | Nombre en `1070.ini` | Bytes (fin exclusivo) | Convención y firma propuesta | Ghidra | Confianza | Observaciones |
| --- | --- | --- | --- | --- | --- | --- |
| `0x007b79f0` | `CGameLogic::Save` | 42 (`0x007b7a1a`) | `__cdecl` `bool ()` | si | Alta | Callback Save registrado en `0x007b7ad3` bajo `"GameLogic"`; bloques vía `0x0082dea0`. Devuelve 1. |
| `0x007b7a20` | `CGameLogic::Load` | 52 (`0x007b7a54`) | `__cdecl` `bool ()` | si | Alta | Callback Load (mismo registro); bloques vía `0x0082deb0`; pone `[0x10f8068]=0`. |
| `0x0088bf30` | `CTheZones::Save` | 80 (`0x0088bf80`) | `__cdecl` `bool ()` | no | Alta | Save registrado en `0x0088c280` bajo `"Zones"`; 300 registros de 0x28 bytes. |
| `0x0088bf90` | `CTheZones::Load` | 80 (`0x0088bfe0`) | `__cdecl` `bool ()` | no | Alta | Load de `"Zones"`, simétrico. |
| `0x0088ec50` | `CGangs::Save` | 40 (`0x0088ec78`) | `__cdecl` `bool ()` | no | Alta | Save registrado en `0x0088ecd0` bajo `"Gangs"`; 12 registros de 0x14 bytes. |
| `0x0088ec80` | `CGangs::Load` | 40 (`0x0088eca8`) | `__cdecl` `bool ()` | no | Alta | Load de `"Gangs"`, simétrico. |
| `0x00901030` | `CGarages::Save` | 213 (`0x00901105`) | `__cdecl` `bool ()` | no | Alta | Save registrado en `0x00901210` bajo `"Garages"` (Load `0x00901110`). Serializa registros de 0x48 bytes. |

## Garajes, zonas, edificios e IPL

| VA | Nombre en `1070.ini` | Bytes (fin exclusivo) | Convención y firma propuesta | Ghidra | Confianza | Observaciones |
| --- | --- | --- | --- | --- | --- | --- |
| `0x008fef00` | `CSaveGarage::CopyGarageIntoSaveGarage` | 135 (`0x008fef87`) | `__thiscall` `void CSaveGarage::(const CGarage* src)` | si | Alta | ECX = destino, `ret 4`. Copia campos; el único llamador (Garages::Save) guarda 0x48 bytes. |
| `0x00900960` | `CGarage::TidyUpGarageClose` | 300 (`0x00900a8c`) | `__thiscall` `void CGarage::()` | fusionada | Media | Sólo se llega por `jmp` desde `0x0090230a` con ECX = `0x1355030+n`. Ghidra la incluye como rango de `FUN_00902200`. Prólogo y relleno propios; `ret`. |
| `0x0088c3d0` | `CTheZones::GetZoneNumberByName` | 192 (`0x0088c490`) | `__cdecl` `int (const char* name)` | si | Alta | 3 llamadores. Devuelve índice de zona o -1; compara hasta 7 caracteres como dos dwords. |
| `0x00804490` | `CTheScripts::AddToBuildingSwapArray` | 187 (`0x0080454b`) | `__cdecl` `void (void* building, int a, int b)` | si | Media | Tabla de 25 entradas de 12 bytes en `0x011801e0`. Los dos enteros parecen índices de modelo (antiguo/nuevo): inferido. |
| `0x00b26520` | `SetIfIplIsRequired` | 46 (`0x00b2654e`) | `__cdecl` `void (const Vector3* pos, IplDef* def)` | no | Media | Callback pasado a `0x008de130` desde `0x00b267ca`. Marca `[[0x168ffac]+índice] |= 1`. Tipos inferidos. |
| `0x00b26560` | `SetIfIplIsRequiredReducedBB` | 90 (`0x00b265ba`) | `__cdecl` `void (const Vector3* pos, IplDef* def)` | no | Media | Igual, desde `0x00b2716b`; añade un float de margen según `def+0x56`. |

## Texturas, fuente, vehículos y jugador

| VA | Nombre en `1070.ini` | Bytes (fin exclusivo) | Convención y firma propuesta | Ghidra | Confianza | Observaciones |
| --- | --- | --- | --- | --- | --- | --- |
| `0x0061da10` | `CTxdStore::GetTexture;plugin::Overrides::GetTexture` | 156 (`0x0061daac`) | `__stdcall` `grcTexture* (const char* name)` | si | Alta | `ret 4`, 2 llamadas. Compara con `"none"`; busca por hash en diccionarios e incrementa la referencia (`+0xa`). `0x61e150` recibe `&name` en EDI. |
| `0x0062af70` | `rage::grcTexturePC::grcTexturePC` | 689 (`0x0062b221`) | `__stdcall` `grcTexturePC* (grcTexturePC* self, const char* name, void* params)` | si | Media | Constructor: escribe vtable `0xebb054` y devuelve `self`. `self` va en la pila, no en ECX. `ret 0xC`. `params` puede ser nulo (lee `+0xc`); su tipo se desconoce. |
| `0x00bb06b0` | `CFont::SetScale` | 37 (`0x00bb06d5`) | `__cdecl` `void (float w, float h)` | si | Alta | Escribe `+0x1196f04/08` de la entrada `[0x118d5a0]*0x7c`. |
| `0x00bb3f60` | `CFont::SetColor` | 47 (`0x00bb3f8f`) | `__cdecl` `void (uint8 r, uint8 g, uint8 b, uint8 a)` | si | Alta | Empaqueta ARGB en `+0x1196f14`. El llamador limpia 0x10 bytes. |
| `0x00be6930` | `CVehicleModelInfo::ChooseVehicleColour` | 107 (`0x00be699b`) | `__thiscall` `void CVehicleModelInfo::(uint8* c1, uint8* c2, uint8* c3, uint8* c4, int step)` | si | Alta | `ret 0x14`. `idx = (idx + step) % count`; count en `+0x134`, idx en `+0x138`. |
| `0x00be6a60` | `CVehicleModelInfo::GetNumberOfSeats` | 47 (`0x00be6a8f`) | `__cdecl` `int (int modelIndex)` | si | Alta (firma) / Baja (nombre) | Cuenta cuántos de tres campos (`+8,+0xc,+0x10`) son distintos de -1: sólo puede devolver 0..3, así que "número de asientos" es dudoso. |
| `0x00b5e230` | `CPlayerInfo::IsPlayerActive` | 123 (`0x00b5e2ab`) | `__cdecl` `bool (int playerId)` | si | Alta | Devuelve en AL; obtiene el ped con `0x00817f20`. Significado exacto de "activo" sin determinar. |

## Pendiente

- Tipos concretos de `params` (grcTexturePC), del objeto de `AddToBuildingSwapArray` y de los callbacks IPL.
- Significado de los valores que cuenta `0x00be6a60`.
- Prueba en ejecución de cualquiera de las firmas.
