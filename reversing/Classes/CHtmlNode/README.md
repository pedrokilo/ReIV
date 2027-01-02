# CHtmlNode

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

3 funciones reconstruidas en `source/game/frontend/html/CHtmlNode.{h,cpp}`. Atribución en el EXE: vtable `0x00E9EC78` (RTTI `.?AVCHtmlNode@@`, locator `0x00ED30B4`, una ranura: `0x0043B7E0`). `0x0043B780` y `0x0043B8B0` escriben esa vtable y los llaman como base los constructores y destructores derivados. Nombres descriptivos y campos `field_<offset>`: no hay fuentes. Tamaño del objeto sin verificar.

```powershell
pwsh reversing/Classes/CHtmlNode/run.ps1
```

4000 semillas por función sin diferencias y 3/3 mutaciones detectadas, sobre memoria sintética. Compara EAX completo, bytes desapilados, traza (con el estado de `+0x00..+0x17` en cada llamada) y 64 KB. No compara EAX en `Destruct` (`void`: sus llamadores revisados no lo leen), ni ECX/EDX/flags, ni el ECX que recibe `0x0044D760` (no lo lee). Las lecturas de `fs:[0x2C]` se redirigen; las dependencias son sustitutos. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch4.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x0043B780` | `0x0003B780` | `CHtmlNode::Construct` | thiscall, 1 arg (recurso), `ret 4`, devuelve `this` | apto |
| `0x0043B7E0` | `0x0003B7E0` | `CHtmlNode::ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto |
| `0x0043B8B0` | `0x0003B8B0` | `CHtmlNode::Destruct` | thiscall, 0 args, `void` | apto |

Dependencias (`CHtmlNodeDependencies`): `threadSlots` (`abi::CurrentThreadSlots`), vtable `0x00E9EC78`, y sin reconstruir `0x0043B4C0`, `0x0043B540`, `0x0043FC40`, `0x0044D760` (los cuatro thiscall, 1 arg, `ret 4`).

- `0x0043B7E0` ya figura en la lista de hooks pendientes de `CHtmlNode.h` (bloque generado, no tocado).
- `0x0043BA30` y `0x0043BD70` también escriben la vtable (constructores derivados con `this` en EDI); no se atribuyen a esta clase.
