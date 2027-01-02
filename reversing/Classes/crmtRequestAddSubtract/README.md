# rage::crmtRequestAddSubtract

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución comprobada en el EXE (`run.ps1` la repite): vtable `0x00EB6EB4`, RTTI `rage::crmtRequestAddSubtract`, ranuras `0x005118E0`, `0x005119C0`, `0x00511A00`. Las no virtuales se atribuyen por sus llamantes (`0x009EF176`, `0x009EF188`, `0x009EF390`). Nombres descriptivos (no hay símbolos); campos `field_<offset>`.

```powershell
pwsh reversing/Classes/crmtRequestAddSubtract/run.ps1
```

7 cuerpos originales contra la C++, 4000 semillas cada uno, y un byte alterado en cada uno (7/7 detectados). Compara EAX (salvo `0x005119C0`, `0x005119F0` y `0x00511810`, void: EAX sin calcular o sobrescrito por el llamante), bytes desapilados, traza y 64 KB. No compara ECX/EDX ni flags. `0x00511280`, `0x0050FEB0` y `0x00510E40` se copian como dependencias; la C++ reutiliza `crmtRequest` y `crmtObserverFunctor`. La rama de `0x00511280` con bandera 0 no se usa ni se reconstruye. Objetos sintéticos; **sin probar en el juego**.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch4.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x005118E0` | `ScalarDeletingDestructor` | thiscall, flags, `ret 4`; slot 0 | apto |
| `0x00511910` | `Construct` | thiscall, origen y float, `ret 8` | apto |
| `0x00511960` | `Destruct` | thiscall, 0 args | apto |
| `0x005119C0` | `Slot1` | thiscall, 0 args, void | apto |
| `0x005119F0` | `SetField1C` | thiscall, float, `ret 4` | apto (plegada, ver abajo) |
| `0x00511A00` | `Slot2` | thiscall, árbol y nodo anterior, `ret 8` | bloqueado: dependencias con registros |
| `0x00511810` | `GenerateSource` | ECX=this, EAX=nodo, 2 en pila, `ret 8` | bloqueado: registros |

- **Compartida:** `0x00511810` y `0x00511280` son de `rage::crmtRequestSource<2>` (`crmtRequestSource_2_2416d6ba70dd.{h,cpp}`), con una sola definición y un solo sitio; la usan esta clase y `crmtRequestBlend`.
- `0x005119F0` también opera sobre `rage::crmtRequestAnimation` (`0x009EDB73`, vtable `0x00EB6D84`): un solo hook.
- Dependencias: `vtable00EB6EB4`; `0x00515840` (cdecl, crea el nodo); `0x00510D50` (EAX, EDI, pila), `0x00510CC0` y `0x0050CB00` (EAX), más las de `crmtRequest`. El nodo se usa por su ranura 14 y `+0x28`.
