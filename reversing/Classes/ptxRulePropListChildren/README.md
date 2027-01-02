# rage::ptxSpriteRulePropList y rage::ptxModelRulePropList

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

12 funciones (6 por clase) en `source/rage/suite/src/rmptfx/ptx{Sprite,Model}RulePropList.{h,cpp}`. Reutilizan `ptxRulePropList` (C++ del padre). Sin nombres de fuente real: nombres de función descriptivos y campos por desplazamiento.

Atribución en el EXE (`run.ps1` comprueba RTTI y ranuras): vtables `0x00EB8760` (`.?AVptxSpriteRulePropList@rage@@`) y `0x00EB8924` (`.?AVptxModelRulePropList@rage@@`). Cada vtable se escribe en su constructor y en su constructor de recurso. Objetos de `0x4F0` y `0x524` bytes (reservas en `0x00585164` y `0x00585194`): 9 y 10 `rage::rmPtfxKeyframe` de `0x34` bytes desde `+0x31C`.

```powershell
pwsh reversing/Classes/ptxRulePropListChildren/run.ps1
```

Resultado (`evidence/validation-summary.json`): 4000 semillas por función sin diferencias y 12/12 mutaciones detectadas, sobre memoria sintética; los cuerpos originales del padre se ejecutan como parte de la comparación. **Sin probar en el juego.** No se compara `EAX` en `Destruct` ni `Slot1` (`void`), ni `ECX`/`EDX`/XMM/flags al salir. El vector local que se pasa a `0x005803B0` se compara por contenido.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch5.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA Sprite | VA Model | Función | ABI original | Hook |
| --- | --- | --- | --- | --- |
| `0x0055D710` | `0x0056A5C0` | `Slot1` (ranura 1) | thiscall, `void` | apto |
| `0x0055D9E0` | `0x0056A8B0` | `Slot2` (ranura 2) | sin argumentos, devuelve `[0x018A8574]` / `[0x018A8578]` | apto (6 bytes) |
| `0x0055D9F0` | `0x0056A8C0` | `ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | bloqueado: llama a `Destruct` por EDI |
| `0x0055DA20` | `0x0056A8F0` | `Destruct` | `this` en EDI, `void`, salto final a `0x0055CE20` | bloqueado (registro) |
| `0x0055D690` | `0x0056A530` | `Construct` | `this` en EAX, devuelve `this` | bloqueado (registro) |
| `0x00584740` | `0x005847E0` | `ResourceConstruct` | `this` en EAX, 1 argumento, `ret 4` | bloqueado (registro) |

- Dependencias (`ptx{Sprite,Model}RulePropListDependencies`): `base` = las del padre (para `Slot1` bastan `call00584880` y `call005803B0`), la vtable, el global y `call0055DA20` / `call0056A8F0` (solo `ScalarDeletingDestructor`).
- Constantes que usa `Slot1`: `0x00E93650` (1.0) y, en Sprite, `0x00D82338` (5.0); en C++ van como literales.
- `check.cpp` con `PTXCHILDREN_HOOKED` (`reversing/Hooks/hooked-ptxchildren.cpp`) compila y pasa.
- `0x0055DA90`, contigua a Sprite, no está atribuida y queda fuera.
