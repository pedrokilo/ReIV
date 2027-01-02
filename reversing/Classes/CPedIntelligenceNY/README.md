# CPedIntelligenceNY

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

8 funciones de `CPedIntelligenceNY` y 2 del padre `CPedIntelligence` (**del padre**, las exige la hija) en `source/game/Peds/PedIntelligence/CPedIntelligenceNY.{h,cpp}`. Atribución en el EXE (`run.ps1` la repite): vtable `0x00E9F3DC` (RTTI `.?AVCPedIntelligenceNY@@`, 9 ranuras); el constructor `0x00451A20` solo lo llama la fábrica (`0x00443B91`); `0x009C3F40` solo lo llama ese constructor. Vtable del padre `0x00D81CE8`. Tamaños `0x460`/`0x2F0` según plugin-sdk. Campos por desplazamiento.

```powershell
pwsh reversing/Classes/CPedIntelligenceNY/run.ps1
```

4000 semillas por función sin diferencias y 10/10 mutaciones detectadas, sobre memoria sintética. En las copias originales se redirigen llamadas y globales; las que reciben ESI o EAX usan adaptadores de bytes de máquina. No se compara `ECX`/`EDX`/flags ni `EAX` en `0x009C4160` (`void`). Los globales float aleatorios excluyen NaN señalizadores. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch5.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI original | Hook |
| --- | --- | --- | --- | --- |
| `0x00451A00` | `0x00051A00` | `CPedIntelligenceNY::GetField2F0` (ranuras 7, 8) | thiscall, 0 args | apto |
| `0x00451A10` | `0x00051A10` | `CPedIntelligenceNY::GetField330` (ranuras 1, 2) | thiscall, 0 args | apto |
| `0x00451A20` | `0x00051A20` | `CPedIntelligenceNY::Construct` | **ESI=this**, dueño en pila, `ret 4` | **bloqueado**: registro |
| `0x00451A70` | `0x00051A70` | `CPedIntelligenceNY::ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4` | apto |
| `0x00451AE0` | `0x00051AE0` | `CPedIntelligenceNY::Slot3` | thiscall, evento, `ret 4` | apto |
| `0x00451B50` | `0x00051B50` | `CPedIntelligenceNY::Slot4` | thiscall, evento, `ret 4` | **bloqueado**: `0x00449B60`, `0x0044A4D0`, `0x0044B2A0` reciben ESI |
| `0x00451BD0` | `0x00051BD0` | `CPedIntelligenceNY::Slot5` | thiscall, 1 arg, `ret 4` | **bloqueado**: `0x00449A50` recibe EAX |
| `0x00451C00` | `0x00051C00` | `CPedIntelligenceNY::Slot6` | thiscall, 2 args, `ret 8`, devuelve 0/1 | apto |
| `0x009C3F40` | `0x005C3F40` | `CPedIntelligence::Construct` (**padre**) | thiscall, dueño, `ret 4`, devuelve `this` | apto |
| `0x009C4160` | `0x005C4160` | `CPedIntelligence::Destruct` (**padre**) | thiscall, `void` | apto |

Dependencias (`CPedIntelligenceDependencies`, `CPedIntelligenceNYDependencies`):

- Vtables `0x00E9F3DC`, `0x00E9F274` (`CEventHandlerNY`, `+0x2F0`), `0x00E9F3C8` (`CEventScannerNY`, `+0x330`), `0x00D81CE8`, `0x00D81CD8`; dirección de código `0x00C88280` (se guarda en `+0x260`).
- Globales: `0x018A82B0` (pool), `0x01618014`, `0x0164B01C`, `0x00E86A64` (400.0f), `0x00D50960`, `0x00D7817C`, `0x011DDE74`, `0x00D81CE0`, `0x00D81C60`.
- Externas (convención en la cabecera): las demás de ambas estructuras, sin reconstruir.

Sin reconstruir: el destructor con borrado del padre `0x009C4D10` y sus otras ranuras (`CPedIntelligenceNY` las sustituye todas).
