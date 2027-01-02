# Recursos `pg`/`dat` (EngineBase.md, P4)

7 funciones: las 5 de la parte P4 y sus 2 auxiliares (`0x0043B470`, `0x005B4E30`), que no tenían otra dueña. Código: `source/rage/base/src/data/datResource.{h,cpp}` y `source/rage/base/src/paging/pgBase.{h,cpp}`. Vtables comprobadas por RTTI: `0x00DB43E8` (`rage::pgBase`), `0x00D52950` (`rage::datBase`). `datResource`/`datResourceMap` y los nombres de función son descriptivos; único nombre de campo real: `blockMap` (`pgBase+4`, Plugin SDK).

```powershell
pwsh reversing/Classes/EngineResources/run.ps1
```

20000 semillas por función sin diferencias y 8/8 mutaciones detectadas, sobre memoria sintética y con los cuerpos leídos del EXE (`…- copia`, SHA-256 verificado). Compara `EAX` completo (salvo las dos `void`), traza y 16 KB; en los originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. Sustitutos: TLS, asignador y `0x005A8CB0`. No compara `ECX`/`EDX`/flags. Sin relajaciones. **Sin probar jugando.** El banco usa `__asm` para llamar a los originales.

## Integración

Grupos `datResourceMap`, `datResource` y `pgBase`.
Integrada: sitios en `source/hooks/Replacement*Batch9.cpp`, todos en `off`; el banco se repite a través de los hooks con `pwsh reversing/Hooks/run.ps1`. Sin `shadow`.


| VA | Nombre | Convención original | Sitios `call` |
| --- | --- | --- | ---: |
| `0x0043B470` | `datResourceMap::FindOld` | thiscall (`ECX` = mapa), 1 puntero, `ret 4`, `EAX` = índice o -1 | 22 |
| `0x0043B4C0` | `datResourceMap::FindNew` | igual | 172 |
| `0x0043B540` | `datResource::GetFixup` | thiscall (`ECX` = datResource), 1 puntero, `ret 4`, `EAX` | 350 |
| `0x005B4D30` | `pgBase::DeletingDestructor` | thiscall, flags (1 libera), `ret 4`, devuelve `this` | 0 (vtable) |
| `0x005B4D80` | `pgBase::Constructor` | thiscall, sin argumentos, `ret`, devuelve `this` | 25 |
| `0x005B4E00` | `pgBase::Destructor` | thiscall, `void` | 1 |
| `0x005B4E30` | `datResourceMap::FillPageMap` | **registro**: `EAX` = mapa, `[esp+4]` = `pgBase*`, `ret 4`, `void`; conserva `EBX`/`ESI`/`EDI` | 1 (`0x005B4DE6`) |

- Solo `0x005B4E30` necesita puente (entrada: `EAX` y el argumento de pila hacia `FillPageMap(map, object)`). La clase C++ ya lo llama directamente desde `Constructor`, así que no hay dependencia externa con registros.
- Los conteos son `call rel32` hallados en `.text`; no incluyen llamadas indirectas.
- Las sustituciones C++ llaman entre sí sin pasar por los originales (`Constructor` → `FindNew`, `GetFixup`, `FillPageMap`; `GetFixup` → `FindOld`).
- `datResourceDependencies`: `threadSlots` = `abi::CurrentThreadSlots` (entrada 0: +4 recurso activo, +8 asignador); `report005A8CB0` = `0x005A8CB0`, cdecl de 3 argumentos; `data00E9EC6C` = `0x00E9EC6C` (reubicar con el módulo).
- `pgBaseDependencies`: la anterior, `vtable00DB43E8` y `vtable00D52950` (reubicadas).
- Compilar `datResource.cpp` y `pgBase.cpp` (usan `core/GameAbi.cpp`), añadir `hooks.csv`, catálogo y la fila en `reversing/Classes/README.md`. `pgBase.h` conserva su bloque generado de hooks pendientes, que incluye `0x005B4D30`.
