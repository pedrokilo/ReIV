# rage::crCreatureComponentExtraDofs

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución comprobada en el EXE 1.0.7.0 (SHA-256 verificado): el COL de la vtable `0x00EB9550` da
`.?AVcrCreatureComponentExtraDofs@rage@@`, base `rage::crCreatureComponent` (`0x00EB94EC`).
Las 9 propias de la vtable son las candidatas de `class_targets.csv` (388 bytes). Además:

- `0x0059B680` y `0x0059B6D0` escriben la vtable y son las factorías del descriptor `0x01089FBC`
  (`{4, 0x00E6C918, 0x0059B680, 0x0059B6D0}`), el que devuelve el slot 10.
- `0x0059B760`: su único llamador (`0x009E1DEA`) la invoca con ECX = componente creado con tipo 4;
  rellena `field_C` y `field_10`.

```powershell
pwsh reversing/Classes/crCreatureComponentExtraDofs/run.ps1
```

12 cuerpos originales contra C++, 4000 semillas cada uno: EAX, bytes desapilados, traza y 64 KB;
12/12 mutaciones detectadas. Los locales del llamante que reciben las externas se comparan por
contenido. `0x0059B870` sin hijos deja el EAX de entrada (no lo calcula) y ahí no se compara.
Externas simuladas: **no** se prueban sus cuerpos. Objetos sintéticos; **sin probar en el juego**.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch3.*`) y en el catálogo, con todos los hooks en `off`. Los sitios marcados como bloqueados abajo no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

`reiv::rage::crCreatureComponentExtraDofsTypes`, dependencias `ExtraDofsDependencies`.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x0059B620` | `ScalarDeletingDestructor` | this ECX, `ret 4`; slot 0 | apto |
| `0x0059B680` | `Create` | sin argumentos | bloqueado (externa con registro) |
| `0x0059B6D0` | `PlacementConstruct` | cdecl, memoria = **2.º** argumento | bloqueado (ídem) |
| `0x0059B700` | `Clone` | this ECX; slot 11 | apto |
| `0x0059B750` | `Slot10` | devuelve `0x01089FBC` (reubicar) | apto; ya está en el catálogo como `ReturnStub_RVA_0019B750`, no duplicar |
| `0x0059B760` | `Initialize` | this ECX, 2 argumentos, `ret 8` | bloqueado (externas con registro) |
| `0x0059B870` | `Release` | this ECX; slot 2 | apto sin `shadow` (destruye hijos) |
| `0x0059B8B0` | `Slot4` | this ECX, `ret 8` | bloqueado (externa con registro) |
| `0x0059B8E0` | `Slot5` | this ECX, `ret 8` | bloqueado (ídem) |
| `0x0059B900` | `Slot6` | this ECX, `ret 8` | bloqueado (ídem) |
| `0x0059B920` | `Slot7` | this ECX, `ret 8` | bloqueado (ídem) |
| `0x0059B940` | `Slot8` | this ECX | bloqueado (externas con registro) |

Bloqueo: `0x00524C80` recibe en EAX, `0x0058E1F0` y `0x0058CAB0` en EDI, `0x00592200` y
`0x005922D0` en EAX. No se pueden llamar desde C++ sin asm; se desbloquean al reconstruirlas.
Las dependencias declaran sus argumentos ya como C++.

Dependencias para los hooks aptos: `threadSlots` = `abi::CurrentThreadSlots`, vtables `0x00EB9550`
y `0x00EB94EC` reubicadas.

Funciones de la clase padre: ninguna requerida ni incluida. Los slots 1, 3 y 9 (`0x0059B9C0`,
`0x00550FF0`, `0x0059BA10`) son heredados de `crCreatureComponent`.
