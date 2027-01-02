# rage::crCreatureComponentBlendShapes

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución comprobada en el EXE 1.0.7.0 (SHA-256 verificado): el COL de la vtable `0x00EB951C` da
`.?AVcrCreatureComponentBlendShapes@rage@@`; base `rage::crCreatureComponent` (`0x00EB94EC`).
Además de las propias de la vtable:

- El descriptor `0x01089FAC` (`{3, 0x00E6CA58, 0x0059ADA0, 0x0059ADD0}`), que devuelve el slot 10,
  apunta a las dos factorías.
- `0x0059AB10`, `0x0059AC20`, `0x0059ACF0`, `0x0059AE20`: escriben la vtable.
- `0x0059AED0` (llamada por `AC20`), `0x0059B550` y `0x0059B5B0` (entradas de 0x14 bytes; solo las
  llaman cuerpos de esta clase).
- `0x0059B970` es del **padre** (`crCreatureComponent`, constructor de recurso).

```powershell
pwsh reversing/Classes/crCreatureComponentBlendShapes/run.ps1
```

20 cuerpos originales contra C++, 4000 semillas cada uno: EAX, bytes desapilados, traza y 64 KB;
20/20 mutaciones detectadas. No se compara EAX en `Slot4`..`Slot7` con `field_10 == 0` (la original
no lo calcula) ni en `Initialize` con la tabla vacía (dirección de un local). Externas simuladas:
**no** se prueban sus cuerpos. Objetos sintéticos; **sin probar en el juego**.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch6.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x0059AB10` | `DefaultConstruct` | this ESI; EAX = this (el hook debe devolverlo) | bloqueado (registro) |
| `0x0059ABC0` | `ScalarDeletingDestructor` | this ECX, `ret 4`; slot 0 | apto sin `shadow` (libera) |
| `0x0059AC20` | `Construct` | this ECX, 3 argumentos, `ret 0xC` | bloqueado (`0x0044EF60`) |
| `0x0059ACF0` | `ResourceConstruct` | this EAX, `ret 4` | bloqueado (registro) |
| `0x0059ADA0` | `Create` | sin argumentos | apto |
| `0x0059ADD0` | `PlacementConstruct` | cdecl (recurso, memoria) | apto |
| `0x0059ADF0` | `Clone` | this ECX; slot 11 | apto |
| `0x0059AE20` | `CopyConstruct` | this ESI, `ret 4` | bloqueado (registro) |
| `0x0059AEC0` | `Slot10` | devuelve `0x01089FAC` (reubicar) | apto; sustituye a su registro de stub `ReturnStub_RVA_0019AEC0` |
| `0x0059AED0` | `Initialize` | this ESI, ECX + 2 argumentos, `ret 8` | bloqueado (registro, `0x0044EF60`) |
| `0x0059B030` | `Release` | this ECX; slot 2 | apto sin `shadow` |
| `0x0059B080` | `Slot3` | this ECX, `ret 4` (argumento sin usar) | bloqueado (externas con registro) |
| `0x0059B3A0` | `Slot4` | this ECX, `ret 8` (2.º sin usar) | bloqueado (`0x0058D7C0`) |
| `0x0059B3F0` | `Slot5` | ídem | bloqueado (ídem) |
| `0x0059B440` | `Slot6` | ídem | bloqueado (`0x0058D6C0`, `0x0058E020`) |
| `0x0059B4D0` | `Slot7` | ídem | bloqueado (`0x0058D7C0`) |
| `0x0059B520` | `Slot8` | this ECX | apto |
| `0x0059B550` | `AllocateEntries` | cuenta en EAX | bloqueado (registro) |
| `0x0059B5B0` | `CopyEntries` | destino EDI, origen en pila, `ret 4` | bloqueado (registro) |
| `0x0059B970` | `BaseResourceConstruct` (padre) | this EDI | bloqueado (registro); registrar una sola vez si otra clase la incluye |

Registro en EAX/ECX de externas: `0x0044EF60` (EAX); `0x0058D7C0` (EAX, CX); `0x0058D6C0` (EDI);
`0x0058E020` (EDX); `0x006461B0` (ESI); `0x00659830`, `0x006597B0`, `0x006597F0`, `0x00659880` (EDI).

Dependencias de los hooks aptos: `threadSlots` = `abi::CurrentThreadSlots`; vtables `0x00EB951C` y
`0x00EB94EC` y descriptor `0x01089FAC` reubicados; `0x0043B4C0` y `0x0043B540` (thiscall, 1
argumento) y `0x00635C50` (stdcall, 2) enlazables directamente. Los demás punteros no los usan los
hooks aptos.

Los slots 1 y 9 (`0x0059B9C0`, `0x0059BA10`) son heredados y no se incluyen.
