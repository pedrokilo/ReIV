# rage::fragTuneStruct

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

4 funciones reconstruidas en `source/rage/suite/src/fragment/fragTuneStruct.{h,cpp}`. Atribución en el EXE: vtable `0x00EB78F8` (RTTI `.?AVfragTuneStruct@rage@@`, locator `0x00EFE7F8`), 2 ranuras; padre `rage::datBase` (vtable `0x00D52950`, externo). El constructor y el destructor escriben esa vtable. Objeto de `0x848` bytes (reserva en `0x00A73F21` antes de llamar al constructor). Sin nombres de campos: `field_<desplazamiento>`.

```powershell
pwsh reversing/Classes/fragTuneStruct/run.ps1
```

4000 semillas por función sin diferencias y 8/8 mutaciones detectadas, sobre memoria sintética. En las copias originales se redirigen las llamadas, las lecturas de globales y `fs:[0x2C]`. Se compara `EAX` completo salvo en el destructor (`void`); no `ECX`/`EDX`/flags. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch5.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00534560` | `0x00134560` | `fragTuneStruct::Construct` | thiscall sin argumentos, devuelve `this` | apto |
| `0x005347A0` | `0x001347A0` | `fragTuneStruct::Destruct` | thiscall, `void` | apto |
| `0x00534770` | `0x00134770` | `fragTuneStruct::ScalarDeletingDestructor` (ranura 0) | thiscall, `ret 4`, devuelve `this` | apto |
| `0x00534410` | `0x00134410` | `fragTuneStruct::Slot1` | sin argumentos, devuelve el global en `EAX` | apto; **compartida** con la ranura 1 de `atSingleton<rage::fragTuneStruct>` (vtable `0x00D8D700`), registrar una sola vez |

Dependencias (`fragTuneStructDependencies`):

- Vtables `0x00EB78F8`, `0x00D52950`, `0x00D55F2C`; dirección de la cadena `0x00E7626C`.
- Globales copiados como bits: `0x00EBE668`, `0x00E93650`, `0x00E7DE90`, `0x00EBE5EC`, `0x00E0348C`, `0x00E03490`, `0x00E91DB8`, `0x0108434C`.
- Globales puntero: `0x018A8448`, `0x019AB8DC`.
- `threadSlots` = `abi::CurrentThreadSlots`.
- `register00534420`: `0x00534420`, cdecl sin argumentos.
- `unregister005ADA30`: `0x005ADA30`, stdcall `(manager, structure)`, `ret 8`.

Fuera de la clase y sin reconstruir: `0x00534420` (crea el objeto de `0x018A8448`; sin clase atribuida en `function_classification.csv`) y `0x00A722A0` (ranura 0 de `atSingleton<rage::fragTuneStruct>`).
