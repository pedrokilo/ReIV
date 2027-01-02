# rage::ptxRulePropList

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

7 funciones reconstruidas en `source/rage/suite/src/rmptfx/ptxRulePropList.{h,cpp}`. Atribución en el EXE: vtable `0x00EB8750` (RTTI `.?AVptxRulePropList@rage@@`, locator `0x00F00568`), ranuras `0x0055D660`, `0x0055CEF0`, `0x0055D650`. La vtable se escribe en `0x0055CD62`, `0x0055CE2A` y `0x0058466A`. Objeto de `0x31C` bytes (reserva en `0x00585134`): array en `+0x04`/`+0x08`/`+0x0A` y 15 miembros `rage::rmPtfxKeyframe` (vtable `0x00EB92CC`) de `0x34` bytes desde `+0x10`. Sin nombres de fuente real: nombres de función descriptivos y campos por desplazamiento.

```powershell
pwsh reversing/Classes/ptxRulePropList/run.ps1
```

Resultado (`evidence/validation-summary.json`): 4000 semillas por función sin diferencias y 7/7 mutaciones detectadas, sobre memoria sintética. **Sin probar en el juego.** No se compara `EAX` en `Destruct`, `SetupProperties` ni `Slot1` (`void`), ni `ECX`/`EDX`/XMM/flags al salir. El vector local que se pasa a `0x005803B0` se compara por contenido.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch3.*`) y en el catálogo, con todos los hooks en `off`. Los sitios marcados como bloqueados abajo no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI original | Hook |
| --- | --- | --- | --- | --- |
| `0x0055D660` | `0x0015D660` | `ptxRulePropList::ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto (`call0055CE20` = original `0x0055CE20`, thiscall) |
| `0x0055CEF0` | `0x0015CEF0` | `ptxRulePropList::Slot1` (ranura 1) | thiscall, `void` | apto (sus externos son stdcall) |
| `0x0055D650` | `0x0015D650` | `ptxRulePropList::Slot2` (ranura 2) | sin argumentos, devuelve `[0x018A8570]` | apto (6 bytes) |
| `0x0055CF00` | `0x0015CF00` | `ptxRulePropList::SetupProperties` | `this` en ESI | bloqueado (registro) |
| `0x0055CE20` | `0x0015CE20` | `ptxRulePropList::Destruct` | thiscall, `void` | bloqueado: llama externos por registro |
| `0x0055CD60` | `0x0015CD60` | `ptxRulePropList::Construct` | `this` en EDI, devuelve `this` | bloqueado (registro) |
| `0x00584660` | `0x00184660` | `ptxRulePropList::ResourceConstruct` | `this` en ESI, 1 argumento, `ret 4` | bloqueado (registro) |

Dependencias (`ptxRulePropListDependencies`): vtables `0x00EB8750` y `0x00D52950`, `threadSlots`, global `0x018A8570` y:

| Externo | Convención | Qué es |
| --- | --- | --- |
| `0x0055CCF0` / `0x005802A0` | `this` en ESI | constructor / destructor de `rage::rmPtfxKeyframe` |
| `0x00566A00` | capacidad en EAX, puntero en pila, `ret 4` | destruye el array de `+0x04` |
| `0x00585000` | `this+4` en EDI, recurso en pila, `ret 4` | recoloca el array |
| `0x00584610` | miembro en EDI, recurso en EAX | recoloca un keyframe |
| `0x00584880` | stdcall(this, miembro) | busca la propiedad; no toca XMM (el original depende de ello) |
| `0x005803B0` | stdcall(miembro, float, const float[4]) | añade una entrada |

- Más allá de las 4 de `class_targets.csv`: `0x0055CD60`, `0x0055CF00` y `0x00584660`, sin clase en `function_classification.csv`. `0x0055CF00` también lo llaman `ptxSpriteRulePropList` (`0x0055D71D`) y `ptxModelRulePropList` (`0x0056A5CD`); sus constructores usan `0x0055CD60` (`0x0055D694`, `0x0056A534`) y `0x00584660` (`0x0058474A`, `0x005847EA`). Quien reconstruya las derivadas debe reutilizarlas, no duplicarlas.
- `0x0055CE20` lo llaman además `0x0055DA87` y `0x0056A962`.
- El padre `rage::datBase` no aporta llamadas: solo se escribe su vtable `0x00D52950`.
