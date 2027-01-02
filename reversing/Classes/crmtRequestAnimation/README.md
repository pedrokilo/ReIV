# rage::crmtRequestAnimation

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Hija de `rage::crmtRequest` (reutiliza `crmtRequest::Destruct`, `crmtRequest::Slot1` y `crmtObserverFunctor::ParentDetach`). Fuente: `source/rage/suite/src/crmotiontree/crmtRequestAnimation.{h,cpp}`.

Atribución en el EXE: RTTI de la vtable `0x00EB6D84` (ranuras `0x0050FFF0`, `0x00510140`, `0x005101B0`); `0x00510020` y `0x005100C0` escriben esa vtable; `0x00510180` no es virtual y se atribuye porque `0x009EDB64` lo llama sobre el objeto que `0x009EDB59` acaba de construir (`run.ps1` lo comprueba). Nombres de función descriptivos; campos `field_<offset>`.

```powershell
pwsh reversing/Classes/crmtRequestAnimation/run.ps1
```

6 cuerpos originales completos contra la C++, 4000 semillas cada uno, y un byte alterado en cada uno (6/6 detectados). Compara EAX completo (solo `AL` en `0x00510180`), bytes desapilados, traza y 64 KB. No compara ECX/EDX, flags ni estado x87/XMM. El banco no usa ensamblador en línea. Objetos sintéticos; **sin probar en el juego**.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch4.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x0050FFF0` | `ScalarDeletingDestructor` | thiscall, flags, `ret 4`; slot 0 | apto |
| `0x00510020` | `Construct` | thiscall, 3 args, `ret 0xC` | apto |
| `0x005100C0` | `Destruct` | thiscall, 0 args | apto |
| `0x00510140` | `Slot1` | thiscall, 0 args | apto |
| `0x00510180` | `Set20_21` | thiscall, 2 args, `ret 8`, void | apto (la original deja AL = primer argumento y la C++ lo devuelve; el banco compara `AL`) |
| `0x005101B0` | `Slot2` | thiscall, árbol y nodo anterior, `ret 8` | bloqueado: dependencias con registros |

- `0x00510180` ya estaba en `function_classification.csv` sin clase; la clase la aporta ahora su entrada del catálogo.
- `0x005101A0` (escribe el byte `+0x22`) queda fuera: sin llamantes ni vtable, solo contigüidad.
- Externos sin reconstruir: `0x0050EED0` (cdecl, crea el nodo); `0x0050F020` (nodo en ESI, `+0x14` en EDI, 2 floats en pila, `ret 8`); `0x00510D50` (EAX, EDI, pila).
- Dependencias de datos: vtables `0x00EB6D64`, `0x00EB6B98`, `0x00D52950`, `0x00EB6D84`; constante `0x00E93650` (1.0f).
- Los dos floats de `Slot2` pasan por x87 en el original (un NaN señalizador sale silenciado); la C++ lo reproduce.
