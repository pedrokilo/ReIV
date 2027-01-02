# rage::rmPtfxShader

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

4 funciones reconstruidas en `source/rage/suite/src/rmptfx/rmPtfxShader.{h,cpp}`. Atribución en el EXE: vtable `0x00EB858C` (RTTI `.?AVrmPtfxShader@rage@@`, locator `0x00EFFFD4`), 2 ranuras. Objeto de `0x20` bytes. Sin nombres de fuente real: `field_<desplazamiento>`.

```powershell
pwsh reversing/Classes/rmPtfxShader/run.ps1
```

4000 semillas por función sin diferencias y 4/4 mutaciones detectadas, sobre memoria sintética. En las copias originales del banco las lecturas de `fs:[0x2C]` y la global `0x018A847C` se redirigen. No se compara `EAX` en el destructor (`void`) ni `ECX`/`EDX`/flags. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch3.*`) y en el catálogo, con todos los hooks en `off`. Los sitios marcados como bloqueados abajo no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00554B30` | `0x00154B30` | `rmPtfxShader::Destruct` | thiscall, `void` | apto |
| `0x00554BC0` | `0x00154BC0` | `rmPtfxShader::Slot1` (ranura 1) | sin argumentos, no usa `this`, `ret`; devuelve `[0x018A847C]` | apto (6 bytes, caben los 5 del salto) |
| `0x00554BD0` | `0x00154BD0` | `rmPtfxShader::ScalarDeletingDestructor` (ranura 0) | thiscall, `ret 4`, devuelve `this` | apto |
| `0x00556740` | `0x00156740` | `rmPtfxShader::Create` | cdecl, sin argumentos; devuelve el objeto o `0` | apto |

Dependencias (`rmPtfxShaderDependencies`): vtable `0x00EB858C`, global `0x018A847C`, `threadSlots` (`abi::CurrentThreadSlots`). Ninguna convención por registro.

- `0x00556740` no estaba atribuida (`static_entry_candidate`, referenciada por puntero): se asigna porque reserva `0x20` bytes y escribe la vtable de esta clase.
- Nombres `Create` y `Slot1` descriptivos (no hay símbolos).
- Otras escrituras de la vtable, fuera de esta clase y sin reconstruir: `0x0055E5BA` y `0x0055E7D2` (miembro en `+0x678` de `rage::ptxSprite`, construcción en línea). `0x0055E72A` llama a `Destruct` sobre ese miembro.
