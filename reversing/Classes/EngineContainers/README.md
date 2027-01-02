# Base del motor, parte 3: cadenas y contenedores

15 funciones de [EngineBase.md](../../../docs/MemoryMap/EngineBase.md), en `source/rage/base/src/atl/`. Nombres descriptivos y campos por desplazamiento: no hay símbolos ni RTTI. `0x005A7660` y `0x00520000` no estaban en la lista; se incluyen porque las llaman `0x005A7720` y `0x005ADF50`.

```powershell
pwsh reversing/Classes/EngineContainers/run.ps1
```

4000 semillas por función sin diferencias y 15/15 mutaciones detectadas, sobre memoria sintética. Compara memoria, traza de asignaciones/liberaciones/llamadas externas y EAX (AL en `0x005A7720`; AX en `0x005B4BE0`, porque el original no calcula la mitad alta; nada en las void). No compara ECX/EDX/flags. **Sin probar jugando.**

## Integración

Grupos `cString`, `atStringBuffer`, `atStringMap`, `atHashTable`, `atStringArray` y `atNamedTable`.
Integrada: sitios en `source/hooks/Replacement*Batch9.cpp`, todos en `off`; el banco se repite a través de los hooks con `pwsh reversing/Hooks/run.ps1`. Sin `shadow`.

`0x0043B470` es la misma función que `datResourceMap::FindOld` de [EngineResources](../EngineResources/README.md): el hook usa aquella y `atRegionTable::IndexOf` queda solo con este banco.


| VA | Función | Convención | Puente |
| --- | --- | --- | --- |
| `0x0051F940` | `cString::Duplicate` | cdecl(texto) | no |
| `0x005B4CA0` | `cString::Hash` | cdecl(texto) | no |
| `0x005B4BE0` | `atStringMap::PrimeSize` | cdecl(u16), retorno AX | ver nota |
| `0x005AFFD0` | `atStringBuffer::Append` | thiscall(texto, longitud), `ret 8` | no |
| `0x00450180` | `atStringMap::InsertLowercase` | EDX=texto; pila: objeto, valor; `ret 8`; void | sí |
| `0x00450440` | `atStringMap::Create` | ESI=this; `ret` | sí |
| `0x0051FEF0` | `atStringMap::Rehash` | stdcall(mapa, u16), `ret 8`; void | no |
| `0x00520000` | `atStringMap::NewNode` | stdcall(&clave, &valor, siguiente), `ret 0xC` | no |
| `0x005ADF50` | `atStringMap::Insert` | EAX=this; pila: &clave, &valor; `ret 8` | sí |
| `0x005A7660` | `atHashTable::Allocate` | ESI=tamaño; `ret`; void | sí |
| `0x005A7720` | `atHashTable::Insert` | stdcall(clave, valor), `ret 8`, bool en AL | no |
| `0x005C9C90` | `atStringArray::Fill` | ESI=this; pila: lista; `ret 4`; EAX=0 | sí |
| `0x005B35B0` | `atNamedTable::Find` | thiscall(nombre), `ret 4` | no |
| `0x005B3BD0` | `atNamedTable::LowerBound` | EAX=fin; cdecl(inicio, &nombre, sin usar) | sí |
| `0x0043B470` | `atRegionTable::IndexOf` | thiscall(dirección), `ret 4` | no |

El código es LTCG: los llamadores pueden contar con registros que el original no toca. Los puentes y detours deben conservar los que no son salida; en particular `0x005B4BE0` solo modifica AX (conserva ECX y EDX).

Dependencias (`ReplacementDepsBatch9.cpp`):

- `threadSlots`: `abi::CurrentThreadSlots`.
- `atStringMapDependencies::insertBuffered`: `0x004503C0` (EAX=clave, ECX=mapa, pila: &valor, `ret 4`), sin reconstruir; necesita puente de llamada.
- `atStringArrayDependencies::create`: `0x005C9D10` (cdecl), sin reconstruir.
- `atHashTableDependencies`: globales `0x01983328`, `0x0198332C`, `0x01983330`, `0x01983334`.
- El `memcpy` del CRT (`0x00D10D10`) se sustituye por `std::memcpy`.

No ejercitado: redimensionar a 0 (desde 65167 cubos el original divide por cero), tamaños que desborden 32 bits y fallos de asignación salvo en `0x00520000` y `0x005A7660`.
