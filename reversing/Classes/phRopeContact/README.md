# rage::phRopeContact

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

23 direcciones reconstruidas (2.897 bytes): las 15 ranuras de la vtable y 8 del **padre** `rage::phContact` y sus auxiliares. Código: `source/rage/base/src/physics/phRopeContact.{h,cpp}`. No hay símbolos: nombres descriptivos y campos por desplazamiento.

Atribución en el EXE: vtable `0x00EBCA64` (RTTI `.?AVphRopeContact@rage@@`, locator `0x00F05BF0`, 15 ranuras). La jerarquía RTTI pone `phContact` (sin vtable) en `+0x10`. Las 8 del padre se le asignan porque reciben ese subobjeto desde esta clase, o las llaman las que lo reciben; no hay RTTI por función. `0x006954C0` y `0x00695570` no reciben el contacto: son auxiliares de `0x006955F0` y `0x006956B0` (y `0x006954C0`, también de la ranura 8). `0x00694780` lo llaman además `0x006946CA` y `0x006B1E97`; `0x00695080`, `0x00695157` y `0x006951C1` (sin revisar).

```powershell
pwsh reversing/Classes/phRopeContact/run.ps1
```

23/23 casos iguales con 4000 semillas cada uno y 23/23 mutaciones detectadas (un byte por original). Compara retorno (EAX completo; solo `AL` en la ranura 10; ST0; XMM0 en `0x006955F0`/`0x006956B0`), bytes desapilados, traza (con `+0x00..+0x1FF` y la cuenta en cada llamada externa) y 64 KB, con NaN, infinitos y desnormales. Los locales del llamador se comparan por contenido (12 bytes). No compara ECX/EDX ni flags al salir, ni la palabra de estado x87/MXCSR. Sustitutos: ranuras virtuales 22, 23, 35, 37, 38 y 39 del colisionador, ranura 7 del objeto, asignador y TLS. Las salidas solapadas de `GetEnd` no incluyen `field_A0`. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch7.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

`0x005FDCD0` es un cuerpo compartido por muchas vtables y ya estaba registrado como `CPed.ReturnFalseSlot9` (y `CBaseDC.ReturnFalse`): no se registra ni se engancha otra vez.

Los argumentos `contact` son `this + 0x10`. 

| VA | Nombre | Convención original | Hook |
| --- | --- | --- | --- |
| `0x0070BB60` | `DeletingDestructor` (0) | thiscall, flags, `ret 4`; devuelve this | apto |
| `0x0070D5A0` | `Reset` (1) | thiscall; EAX = this+0x10 | apto |
| `0x0070D5C0` | `GetIndex` (2) | thiscall, extremo, `ret 4` | apto |
| `0x0070D5F0` | `GetVector60` (3) | igual | apto |
| `0x0070D620` | `GetVector40` (4) | igual | apto |
| `0x0070D650` | `FindObject` (5) | thiscall, objeto, desde, `ret 8` | apto |
| `0x0070D6F0` | `ApplyForce` (6) | thiscall, 0 args, void | apto |
| `0x0070D8A0` | `ApplyForceWith` (7) | thiscall, 2 args, `ret 8`, void | apto |
| `0x0070DB60` | `SumVelocity6955F0` (8) | thiscall, float, ST0, `ret 4` | apto |
| `0x0070DC20` | `SumVelocity6956B0` (9) | igual | apto |
| `0x005FDCD0` | `Slot10` | sin args; `AL` = false | compartida; hook `CPed.ReturnFalseSlot9` |
| `0x0070DD40` | `GetCount` (11) | thiscall | apto |
| `0x0070DD50` | `GetEndObject` (12) | thiscall, extremo, `ret 4` | apto |
| `0x0070DD80` | `GetEnd` (13) | thiscall, 5 args, `ret 0x14`, void | apto |
| `0x0070DDF0` | `GetScale` (14) | thiscall, extremo, ST0, `ret 4` | apto |
| `0x00694780` | `ParentReset` (**padre**) | EAX = contacto | **bloqueado**: registro |
| `0x00695770` | `ParentGetEnd` (**padre**) | ECX = punto, EDX = índice; pila contacto, extremo, objeto, colisionador; `ret 0x10` (= fastcall) | apto (detour `__fastcall`) |
| `0x00695080` | `ParentApply` (**padre**) | ECX = colisionador, EDX = fuerza; pila contacto, punto, índice; `ret 0xC` (= fastcall) | apto (detour `__fastcall`) |
| `0x006950D0` | `ParentApplyWith` (**padre**) | ECX, ESI, EAX y pila; `ret 0xC` | **bloqueado**: registro |
| `0x006954C0` | `ParentVelocity6954C0` (auxiliar) | EDI, ECX, ESI y pila; `ret 0xC` | **bloqueado**: registro |
| `0x00695570` | `ParentVelocity695570` (auxiliar) | ECX, EDX, EDI, ESI y pila; `ret 8` | **bloqueado**: registro |
| `0x006955F0` | `ParentNormalVelocity6955F0` (**padre**) | pila contacto, float; retorno en **XMM0**; `ret 8` | **bloqueado**: retorno en registro |
| `0x006956B0` | `ParentNormalVelocity6956B0` (**padre**) | igual | **bloqueado**: retorno en registro |

## Pendiente

El constructor en línea que escribe la vtable (`0x0070DE93`, dentro de otra función) no está entre las candidatas.
