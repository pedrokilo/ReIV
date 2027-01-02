# rage::pgBasicScheduler

Atribución en el EXE: vtable `0x00EBA17C` (RTTI `.?AVpgBasicScheduler@rage@@`, sin base registrada), 9 ranuras, las 9 reconstruidas (596 bytes). `0x005C95C0` escribe esa vtable; `0x005C9900` (retrollamada de `0x005C9930`) llama a la ranura 3 del global `0x018A860C`. Código: `source/rage/base/src/paging/pgBasicScheduler.{h,cpp}`. Nombres por ranura y campos `field_<offset>`: no hay fuentes.

```powershell
pwsh reversing/Classes/pgBasicScheduler/run.ps1
```

9 casos, 4000 semillas cada uno, y un byte alterado en cada uno. Compara EAX completo (salvo ranura 8, `void`), bytes desapilados, traza y 64 KB, sin relajaciones. Retrollamadas, ranura 4 llamada desde la 5, `0x005C9930`, asignador, TLS, global y constante son sustitutos. No compara ECX/EDX ni flags. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch8.*`) y en el catálogo, con todos los hooks en `off`. Los sitios y externos con argumentos en registro pasan por los puentes (`docs/Hooks.md`). Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x005C95C0` | `DeletingDestructor` | thiscall, flags (1 libera); `ret 4` | apto |
| `0x005C9600` | `Slot1` | thiscall, 6 args (petición, prioridad float, retrollamada, 2 sin uso, argumento); `ret 0x18` | apto |
| `0x005C96A0` | `Slot2` | thiscall, 4 args (solo usa el primero); `ret 0x10` | apto |
| `0x005C9680` | `Slot3` | thiscall, 1 arg sin uso; `ret 4`; EAX=0 | apto |
| `0x005C97C0` | `Slot4` | thiscall, petición; `ret 4`; `bool` | apto (`0x005C9930` por puente: EAX, EDI) |
| `0x005C9720` | `Slot5` | thiscall, 0 args | apto (llama a la ranura 4 por vtable) |
| `0x005C96D0` | `Slot6` | thiscall, 0 args | apto |
| `0x005C9700` | `Slot7` | thiscall, 0 args; EAX 0/1 | apto |
| `0x005C9830` | `Slot8` | thiscall, petición; `ret 4`; void | apto |

- `0x005C9700` tiene un salto corto en el prólogo: sin `shadow`.

## Pendiente

`0x005C9930` y `0x005C9900` no son ranuras ni candidatas; no reconstruidas.
