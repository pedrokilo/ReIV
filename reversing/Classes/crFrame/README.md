# rage::crFrame

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución en el EXE: vtable `0x00EB94D4` (RTTI `.?AVcrFrame@rage@@`, ranuras `0x0058C870`, `0x0058DA30`, `0x0058DA40`). Código: `source/rage/base/src/cranimation/crFrame.{h,cpp}`. Nombres descriptivos (no hay símbolos); campos sin nombre.

```powershell
pwsh reversing/Classes/crFrame/run.ps1
```

7 cuerpos completos, 4000 semillas cada uno, y un byte alterado en cada original. Compara EAX completo, bytes desapilados, traza y 64 KB. Única relajación: `ReleaseDofs` sin entradas y `Slot2` con nulo no comparan EAX (el original no lo calcula). No compara ECX/EDX ni flags. Objetos sintéticos; **sin probar en el juego**. El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch3.*`) y en el catálogo, con todos los hooks en `off`. Los sitios marcados como bloqueados abajo no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

Dependencias (`crFrameDependencies`): `threadSlots` y vtables `0x00EB94D4`, `0x00D61B88`, `0x00D61BC4`, `0x00DB8EEC`, `0x00EB9494`.

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x0058C850` | `Construct` | thiscall, 0 args; EAX=this | apto |
| `0x0058C870` | `ScalarDeletingDestructor` | thiscall, flags; `ret 4`; ranura 0 | apto |
| `0x0058C9C0` | `Destruct` | thiscall, 0 args | apto |
| `0x0058DA30` | `Slot1` (crear dof) | thiscall, tipo (byte bajo); `ret 4`; ranura 1 | apto |
| `0x0058DA40` | `Slot2` (destruir dof) | thiscall, dof*; `ret 4`; ranura 2 | apto sin `shadow` (EAX residual con nulo) |
| `0x0058CA20` | `ReleaseDofs` | this en ESI | bloqueado (registro) |
| `0x0058C660` | `CreateDof` | tipo en AL | bloqueado (registro) |

- `class_targets.csv` da 5 candidatas; `0x0058CA20` (llamada por `Destruct`) y `0x0058C660` (llamada por `Slot1`) se añaden como dependencias propias. `0x0058C660` figura en el catálogo sin clase.
- El `jmp` de cola de `Slot2` al destructor del dof se escribe como llamada normal.
- El segundo `free` de `0x0058C9C0` es código muerto (`cmp di,di`) y no se reproduce.
- Fuera de este alcance: otras funciones no virtuales que reciben un `crFrame` (p. ej. `0x0058CCC0`) y `0x0058CA70` (catalogada en `crFrameBuffer`, confianza baja, también llama a `ReleaseDofs`).
