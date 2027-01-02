# Familia rage::crmtRequest: crmtRequestFrame y crmtRequestExtrapolate

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución comprobada en el EXE (RTTI de cada vtable; `run.ps1` lo repite): `0x00EB6D64` `rage::crmtRequest` (ranuras `0x0050FE40`, `0x0050FEA0`, `0x00401210`), `0x00EB6ED4` `rage::crmtRequestFrame` (`0x00511BB0`, `0x00511C80`, `0x00511CA0`), `0x00EB6EC4` `rage::crmtRequestExtrapolate` (`0x00511A70`, `0x00511B50`, `0x00511B60`). `rage::crmtRequestSource<1>` no tiene vtable propia.

Nombres de función descriptivos (no hay símbolos); campos `field_<offset>`.

```powershell
pwsh reversing/Classes/crmtRequest/run.ps1
```

14 cuerpos originales completos contra la C++, 4000 semillas cada uno, y un byte alterado en cada uno (14/14 detectados). Compara EAX completo (salvo `0x005103F0`, que es void: sus 3 llamantes, `0x005103E0`, `0x00510660` y `0x00511BA1`, sobrescriben EAX), bytes desapilados, traza y 64 KB. No compara ECX/EDX ni flags. `0x00510E40` se copia como dependencia y la C++ reutiliza `crmtObserverFunctor::ParentDetach`. El banco no usa ensamblador en línea: los adaptadores de registros son bytes de código máquina. Objetos sintéticos; **sin probar en el juego**.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch3.*`) y en el catálogo, con todos los hooks en `off`. Los sitios marcados como bloqueados abajo no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x0050FE40` | `crmtRequest::ScalarDeletingDestructor` | thiscall, flags, `ret 4`; slot 0 | apto |
| `0x0050FEA0` | `crmtRequest::Slot1` | thiscall, 0 args | apto |
| `0x0050FEB0` | `crmtRequest::GenerateNode` | fastcall(ECX=nodo anterior, EDX=árbol, petición), `ret 4` | bloqueado: llama a `0x00510DF0` (ESI, EDI) |
| `0x005103F0` | `crmtRequestSource<1>::GenerateSource` | EAX=this, EDX=árbol, 2 en pila, `ret 8` | bloqueado: registros |
| `0x00511A70` | `crmtRequestExtrapolate::ScalarDeletingDestructor` | thiscall, flags, `ret 4`; slot 0 | apto |
| `0x00511AA0` | `crmtRequestExtrapolate::Construct` | thiscall, 5 args, `ret 0x14` | apto |
| `0x00511B00` | `crmtRequestExtrapolate::Destruct` | thiscall, 0 args | apto |
| `0x00511B50` | `crmtRequestExtrapolate::Slot1` | thiscall, 0 args | apto |
| `0x00511B60` | `crmtRequestExtrapolate::Slot2` | thiscall, árbol y nodo anterior, `ret 8` | bloqueado: dependencias con registros |
| `0x00511BB0` | `crmtRequestFrame::ScalarDeletingDestructor` | thiscall, flags, `ret 4`; slot 0 | apto |
| `0x00511BE0` | `crmtRequestFrame::Construct` | thiscall, 2 args, `ret 8` | apto |
| `0x00511C20` | `crmtRequestFrame::Destruct` | thiscall, 0 args | apto |
| `0x00511C80` | `crmtRequestFrame::Slot1` | thiscall, 0 args | apto |
| `0x00511CA0` | `crmtRequestFrame::Slot2` | thiscall, árbol y nodo anterior, `ret 8` | bloqueado: llama a `0x00510D50` (EAX, EDI) |

- `0x00401210` (slot 2 de la base, manejador fatal) no se reconstruye.
- `0x0050FEB0` y `0x005103F0` no están en `class_targets.csv`; su asignación al padre es por uso (llaman a la ranura 2 de la petición y leen `+0x14`), no por vtable. Quien reconstruya otras subclases de `crmtRequest` debe reutilizarlas, igual que `0x0050FE40` y `0x0050FEA0`.

Externos sin reconstruir (dependencias): `0x0050BB60` y `0x005159F0` (cdecl, crean el nodo); `0x0050BC30` (ESI, ECX, 4 en pila, `ret 0x10`); `0x00510D50` (EAX, EDI, pila); `0x00510CC0` y `0x0050CB00` (EAX); `0x00510DF0` (ESI, EDI). Las de registros necesitan un adaptador que aún no existe: sin él, los cuerpos marcados como bloqueados no se pueden enlazar.

Vtables de las dependencias: `0x00EB6D64`, `0x00EB6B98`, `0x00D52950`, `0x00EB6ED4`, `0x00EB6EC4`.
