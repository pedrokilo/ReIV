# rage::crmtRequestBlend

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución comprobada en el EXE (`run.ps1` la repite): vtable `0x00EB6EA4`, RTTI `rage::crmtRequestBlend` (bases `crmtRequestSource<2>`, `crmtRequest`), ranuras `0x005115C0`, `0x00511700`, `0x005117A0`. Constructor y métodos `0x00511740`/`0x00511770`: su único llamante (`0x009EF0DF`–`0x009EF3B1`) los usa sobre el mismo objeto. Nombres descriptivos (no hay símbolos); campos `field_<offset>`.

```powershell
pwsh reversing/Classes/crmtRequestBlend/run.ps1
```

9 cuerpos originales completos contra la C++, 20000 semillas cada uno, y un byte alterado en cada uno (9/9 detectados). Compara EAX (salvo funciones void), bytes desapilados, traza y 64 KB; no ECX/EDX ni flags. `0x0050FEB0` y `0x00510E40` se copian como dependencias y la C++ reutiliza `crmtRequest` y `crmtObserverFunctor`. Objetos sintéticos; **sin probar en el juego**.

Relajaciones: las funciones void no calculan EAX; `0x00511810` escribe un temporal en su argumento de pila (lo consume su `ret 8`), no se reproduce.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch4.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x005115C0` | `crmtRequestBlend::ScalarDeletingDestructor` | thiscall, flags, `ret 4`; slot 0 | apto |
| `0x005115F0` | `crmtRequestBlend::Construct` | thiscall, 4 args, `ret 0x10` | apto |
| `0x00511690` | `crmtRequestBlend::Destruct` | thiscall, 0 args | apto |
| `0x00511700` | `crmtRequestBlend::Slot1` | thiscall, 0 args | apto |
| `0x00511740` | `crmtRequestBlend::SetField1C` | thiscall, float, `ret 4` | apto |
| `0x00511770` | `crmtRequestBlend::SetField28` | thiscall, puntero, `ret 4` | apto |
| `0x005117A0` | `crmtRequestBlend::Slot2` | thiscall, árbol y nodo anterior, `ret 8` | bloqueado: dependencias con registros |
| `0x00511810` | `crmtRequestSource<2>::GenerateSources` | ECX=this, EAX=nodo, 2 en pila, `ret 8` | bloqueado: registros |
| `0x00511280` | `crmtRequestSource<2>::AddChild` | ESI=hijo, EDI=padre, 1 en pila, `ret 4` | bloqueado: registros |

- **Compartido:** `0x00511810` lo llaman Blend (`0x005117EC`) y `crmtRequestAddSubtract` (`0x00511A58`); vive, con `0x00511280`, en `crmtRequestSource_2_2416d6ba70dd.{h,cpp}`.
- `0x00511280` solo se llama desde `0x00511810`; su clase propietaria no está demostrada.
- Dependencias sin reconstruir: `0x00510CC0` y `0x0050CB00` (EAX); `0x00510D50` (EAX, EDI, pila); `0x00515FF0` (cdecl, crea el nodo); `0x005160F0` (ESI, EDI, 4 en pila, `ret 0x10`); y las de `crmtRequest` (`0x00510DF0`). `0x00511700` y los destructores llaman ranuras virtuales de los objetos en `+0x28`/`+0x2C`.
- `Construct` original lee la constante 1.0f de `0x00E93650`; la C++ usa el literal.
