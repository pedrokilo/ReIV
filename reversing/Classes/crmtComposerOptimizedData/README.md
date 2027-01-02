# rage::crmtComposerOptimizedData

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución comprobada en el EXE 1.0.7.0 (SHA-256 verificado): vtable `0x00EB6B88`, RTTI
`.?AVcrmtComposerOptimizedData@rage@@`, base `rage::crmtComposerData` (vtable `0x00EB6B78`).

```powershell
pwsh reversing/Classes/crmtComposerOptimizedData/run.ps1
```

Seis cuerpos, 4000 semillas por función de entrada (`0x00514500` se prueba a través de
`0x00509BD0`), comparando EAX completo, traza de llamadas y 64 KB de memoria; seis
mutaciones detectadas. Sin relajaciones. Objetos sintéticos; integrado en la DLL con los hooks en `off`; **sin
probar en el juego**.

## Para el integrador

Fuentes: `source/rage/suite/src/crmotiontree/crmtComposerOptimizedData.{h,cpp}` (la cabecera
ya existía; el `.cpp` es nuevo y hay que añadirlo al vcxproj/CMake). Dependencias:
`crmtComposerOptimizedDataDependencies`.

| Dirección | Método | Convención | Hook |
| --- | --- | --- | --- |
| `0x00509AF0` | `ScalarDeletingDestructor` | thiscall, `ret 4` (ranura 0) | apto |
| `0x00509B20` | `Destruct` (EAX = 0) | thiscall | apto |
| `0x00509BD0` | `Slot2` (EAX = this+0xBF0) | thiscall (ranura 2) | apto |
| `0x005099D0` | `ParentDestruct` (EAX = 0) | thiscall | apto |
| `0x00509A60` | `Construct` (devuelve this) | **this en ESI** | sin hook: bloqueado |
| `0x00514500` | `ReleaseEntries00514500` | **argumento en ESI** | sin hook: bloqueado |

Dependencias de producción: `call00401020` = `0x00401020` (stdcall, 4 argumentos);
constructores `0x0050A640` y `0x00512990` (solo como valores); vtables `0x00EB6B88`,
`0x00EB6B78`, `0x00D52950` (reubicadas); `threadSlots` = `abi::CurrentThreadSlots`.

## Señalado

- `0x005099D0` es de la **clase padre** `rage::crmtComposerData`; se incluye porque el
  destructor salta a ella. Registrarlo bajo la clase padre y no duplicarlo.
- `0x00514500` no tiene clase atribuida; lo llaman `0x00509BD0` y `0x00509A50` (ranura 2 del
  padre). Se incluye para que `Slot2` no dependa de una llamada con argumento en registro.
- `0x00509A60` no figuraba en `class_targets.csv` (escribe la vtable con this en ESI).
- `0x00509B90` (ranura 1, compartida con el padre) no hacía falta y no se reconstruyó.
- Nombres de método propios; campos sin nombre (`field_<offset>`).
