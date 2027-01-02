# Pools y referencias (parte P2 de `docs/MemoryMap/EngineBase.md`)

11 funciones en `source/game/templates/CPool.{h,cpp}` y `ReferenceList.{h,cpp}`. `CPool` y sus campos vienen de IV-SDK; `ReferenceList` y los nombres de función son descriptivos (no hay RTTI ni vtable).

```powershell
pwsh reversing/Classes/EnginePools/run.ps1
```

100000 semillas por función sin diferencias y 11/11 mutaciones detectadas, contra los cuerpos del EXE canónico copiados y con sus llamadas y globales redirigidos. Pools sintéticos llenos, vacíos, con un hueco y mezclados, con vuelta del cursor; listas con repetidos y sin nodos libres. Se compara `EAX` completo (salvo `0x009E6480/90`) y toda la memoria sintética; no `ECX`/`EDX`/flags. Sin casos con `m_nCount` 0, cursor fuera de `-1..m_nCount-1` ni tamaño de elemento 0. **Sin probar jugando.**

## Integración

Grupos `CPool` y `ReferenceList`.
Integrada: sitios en `source/hooks/Replacement*Batch9.cpp`, todos en `off`; el banco se repite a través de los hooks con `pwsh reversing/Hooks/run.ps1`. Sin `shadow`.


| VA | Función | ABI original |
| --- | --- | --- |
| `0x00439CB0` | `CPool::New` | thiscall, devuelve puntero o 0 |
| `0x0041F180` | `CPool::Sub0041F180` | thiscall(hueco, generación; solo el byte bajo), `ret 8` |
| `0x00426700` | `CPool::GetAt` | thiscall(identificador), `ret 4` |
| `0x00448300` | `CPool::Delete00448300` | thiscall(puntero), `ret 4`; `EAX` = índice |
| `0x00C79660` | `CPool::Delete00C79660` | thiscall(puntero), `ret 4`; `EAX` = índice |
| `0x00B25790` | `CPool::Thunk00B25790` | `jmp 0x0096C730`, 5 bytes |
| `0x0096C730` | `CPool::GetIndex` | thiscall(puntero), `ret 4` |
| `0x009E6550` | `ReferenceList::Add` | thiscall(valor), `ret 4`; `EAX` = nodo o 0 |
| `0x009E6580` | `ReferenceList::Remove` | thiscall(valor), `ret 4`; `EAX` = nodo o 0 |
| `0x009E6480` | `ReferenceList::Enter009E6480` | sin argumentos, `ret`; el puente conserva EAX/ECX/EDX |
| `0x009E6490` | `ReferenceList::Leave009E6490` | sin argumentos, `ret`; el puente conserva EAX/ECX/EDX |

- `0x009E6480` solo cambia flags: sus 4 llamadores (`0x009E6550`, `0x009E6580`, `0x009E65D1`, `0x009E6630`) usan `ECX` = `this` después. `0x009E6490` se alcanza además por `jmp` de cola (`0x009E661D`, `0x009E666C`), así que `EAX` es el retorno del llamador. Los puentes de ambas deben conservar `EAX`, `ECX` y `EDX`; sin puente, no instalar.
- Dependencias (`ReferenceListDependencies`): `global01639550` = `0x01639550`, `global0163955C` = `0x0163955C`. `CPool` no tiene dependencias.
- `0x009E6550`/`80` llaman en C++ a `Enter`/`Leave` (no pasan por sus direcciones); `Delete00C79660` igual con el thunk.
- En un barrido de los `call rel32` no vi llamadores que usen el `ECX`/`EDX` que dejan las otras 9 (heurístico; no cubre llamadas indirectas).
