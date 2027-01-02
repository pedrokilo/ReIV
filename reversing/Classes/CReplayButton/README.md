# CReplayButton

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

8 funciones reconstruidas en `source/game/control/replay/CReplayButton.{h,cpp}`: 7 propias y **1 del padre `CReplayWidget`** (`0x00CD77E0`, constructor). Atribución en el EXE: vtable `0x00DBBDEC` (RTTI `.?AVCReplayButton@@`, locator `0x00ECEAD8`, ranuras `0x00C3AA10`, `0x00C3A5E0`, `0x00C3A850`); padre vtable `0x00DBAE0C` (`.?AVCReplayWidget@@`). `0x00C3A6E0` y `0x00C3A7F0` escriben la vtable; `0x00C3A560` solo la llama el constructor; `0x00C3A5C0` la llama `0x00C3A9D0` sobre un elemento de su array (atribución por uso de `+0x1C`). Objeto de `0x4C` bytes (reserva en `0x00C3B960`). Sin fuentes: nombres descriptivos y campos `field_<offset>`.

```powershell
pwsh reversing/Classes/CReplayButton/run.ps1
```

20000 semillas por función sin diferencias y 8/8 mutaciones detectadas, sobre memoria sintética. Compara EAX completo (solo en funciones con retorno), bytes desapilados, traza (con el estado del objeto en cada llamada; rect y color por contenido), 64 KB y globales. No compara EAX en las `void`, ni ECX/EDX/flags. Las dependencias son sustitutos. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch6.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00CD77E0` | `0x008D77E0` | `CReplayButton::ConstructWidget` (padre) | thiscall, x, y, ancho, alto (float), controlador; `ret 0x14`; devuelve `this` | apto |
| `0x00C3A6E0` | `0x0083A6E0` | `CReplayButton::Construct` | thiscall, 8 args (pos*, tamaño*, rect*, rect*, nombre*, tipo, byte, controlador), `ret 0x20`, devuelve `this` | apto |
| `0x00C3A7F0` | `0x0083A7F0` | `CReplayButton::Destruct` | thiscall, 0 args, `void` | apto |
| `0x00C3AA10` | `0x0083AA10` | `CReplayButton::ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto |
| `0x00C3A560` | `0x0083A560` | `CReplayButton::UpdateField48` | thiscall, 0 args, `void` | apto |
| `0x00C3A5C0` | `0x0083A5C0` | `CReplayButton::SetTexture` | thiscall, textura*, `ret 4`, `void` | apto |
| `0x00C3A5E0` | `0x0083A5E0` | `CReplayButton::Slot1` | thiscall, 0 args, `void` | apto |
| `0x00C3A850` | `0x0083A850` | `CReplayButton::Slot2` (dibujo) | thiscall, 0 args, `void` | apto |

Dependencias (`CReplayButtonDependencies`):

- Valores: vtables `0x00DBBDEC`, `0x00DBAE0C`; cadena `0x00DBBB4C`.
- Punteros a globales: `0x016D8260`, `0x00FDCEA4`, `0x00FDCEAC`, `0x00FDCEA8`, `0x00FDCEB0`.
- cdecl: `0x004011D0` (reservar), `0x005B1C10` (liberar), `0x00852500`, `0x00853160` (rect*, color*), `0x00869CA0` (salida*, índice; devuelve puntero), `0x006220F0` (`bool`, solo `AL`).
- thiscall: `0x008534A0` (1 arg), `0x008523E0` (0), `0x00852440` (1), `0x00852480` (0), `0x00C3BDE0` (2), `0x00C3BEA0` (1).

No incluidas: `0x00C31430` (destructor de `CReplayWidget`, ranura 0; `CReplayButton` no lo llama) y `0x00C3A610`–`0x00C3A6C0` (usan otro objeto o son retrollamadas que instala `0x00C3B6xx`; sin atribuir aquí).
