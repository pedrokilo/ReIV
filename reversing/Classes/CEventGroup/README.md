# CEventGroup

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

19 funciones reconstruidas en `source/game/event/CEventGroup.{h,cpp}`. Atribución en el EXE: vtable `0x00D90084` (RTTI `.?AVCEventGroup@@`, una ranura: `0x00AA83D0`). `0x00AA7A90`, `0x00AA80C0` y `0x00AA83D0` la escriben o la ocupan; el resto está en el mismo bloque, usa `this+4/+8/+0x0C` y sus llamadores revisados pasan un grupo (`ped+0x224` `+0x84`, o el grupo global, que es una clase hija). Objeto de 0x4C bytes. Nombres descriptivos y campos `field_<offset>`: no hay fuentes.

```powershell
pwsh reversing/Classes/CEventGroup/run.ps1
```

20000 semillas por función sin diferencias (precisión x87 de 24 y 53 bits) y 19/19 mutaciones detectadas, sobre memoria sintética. Compara EAX (solo `AL` en los `bool`), `ST0` de `GetSoundLevel` como float, bytes desapilados, traza (con el grupo en cada llamada) y 64 KB. No compara EAX en las `void`, ni ECX/EDX/flags. Las llamadas externas y los métodos virtuales son sustitutos. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch5.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00AA7A90` | `0x006A7A90` | `Construct` | thiscall, ped, `ret 4`, devuelve `this` | **NO instalar** |
| `0x00AA7AE0` | `0x006A7AE0` | `Flush` | thiscall, byte, `ret 4` | apto |
| `0x00AA7B90` | `0x006A7B90` | `Remove` | thiscall, evento, `ret 4` | apto |
| `0x00AA7BE0` | `0x006A7BE0` | `HasEventOfSameType` | thiscall, evento, `ret 4`, `AL` | apto |
| `0x00AA7C50` | `0x006A7C50` | `HasEventMatching` | thiscall, evento, `ret 4`, `AL` | apto |
| `0x00AA7CA0` | `0x006A7CA0` | `GetEventOfType` | thiscall, tipo, `ret 4`, puntero | apto |
| `0x00AA7CF0` | `0x006A7CF0` | `RemoveEventsOfType` | thiscall, tipo, `ret 4` | apto |
| `0x00AA7D40` | `0x006A7D40` | `Contains` | thiscall, evento, `ret 4`, `AL` | apto |
| `0x00AA7D70` | `0x006A7D70` | `TickEvents` | thiscall, 0 args | apto |
| `0x00AA7DA0` | `0x006A7DA0` | `Reorganise` | thiscall, 0 args | apto |
| `0x00AA7E00` | `0x006A7E00` | `RemoveInvalidEvents` | thiscall, byte, `ret 4` | apto |
| `0x00AA7E60` | `0x006A7E60` | `GetLowestPriorityEvent` | thiscall, 0 args, puntero | apto |
| `0x00AA7ED0` | `0x006A7ED0` | `GetHighestPriorityEvent` | thiscall, 0 args, puntero | apto |
| `0x00AA7FB0` | `0x006A7FB0` | `HasScriptCommandOfTaskType` | thiscall, tipo, `ret 4`, `AL` | apto |
| `0x00AA8030` | `0x006A8030` | `GetSoundLevel` | thiscall, 2 args, `ret 8`, float en `ST0` | apto |
| `0x00AA80C0` | `0x006A80C0` | `Destruct` | thiscall, 0 args | apto |
| `0x00AA80D0` | `0x006A80D0` | `Add` | thiscall, evento + 2 bytes, `ret 0Ch`, puntero | apto |
| `0x00AA8340` | `0x006A8340` | `RemoveType62Matching` | thiscall, 1 arg, `ret 4` | apto |
| `0x00AA83D0` | `0x006A83D0` | `ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto |

- **`Construct` bloqueada como hook:** `0x00AA83A0` (`CEventGlobalGroup`) guarda `this` en `EDX`, la llama y escribe `[edx]` después. El C++ no garantiza conservar `EDX`.
- Los `bool`/byte de entrada se declaran `std::uint8_t` (el original lee solo el byte bajo).
- `CEventGroupDependencies`: vtable `0x00D90084` y, sin reconstruir, `0x0049F3F0`, `0x0091C370` (`ret 8`), `0x0091C230`, `0x00916AC0`, `0x00916AD0`, `0x0091C4B0`, `0x00916B30`, `0x009C2B80` (`ret 8`), `0x009164C0`, `0x00916520` (`ret 8`, devuelve `ST0`), `0x00916670` (cdecl, 2 floats, devuelve `ST0`), `0x005B1C10` (cdecl, liberar). `0x00916520` y `0x00916670` se declaran `double` para no redondear `ST0` antes de sumar.
- `0x00AA83D0` ya figura en el bloque generado de hooks pendientes de `CEventGroup.h` (no tocado).
- No incluidas: `0x00AA7950` (sin `this`), `0x00AA8010`, `0x00AA83A0`, `0x00AA83C0`, `0x00AA83F0`, `0x00AA8420`, `0x00AA8440` (del grupo global).
