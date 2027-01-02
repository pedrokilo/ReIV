# rage::crmtObserverFunctor

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución en el EXE: vtable `0x00EB6BAC` (RTTI `.?AVcrmtObserverFunctor@rage@@`, ranuras `0x0050B810`, `0x0050B6E0`, `0x0050B6F0`, `0x0050B8C0`). Código: `source/rage/suite/src/crmotiontree/crmtObserverFunctor.{h,cpp}`. Nombres descriptivos (no hay símbolos); el Plugin SDK solo tiene `field_N` para el padre.

```powershell
pwsh reversing/Classes/crmtObserverFunctor/run.ps1
```

9 cuerpos completos, 4000 semillas cada uno, y un byte alterado en cada original. Compara EAX completo, bytes desapilados, traza y 64 KB; sin relajaciones de EAX. No compara ECX/EDX ni flags al salir. Objetos sintéticos; integrado en la DLL con los hooks en `off` y probado a través de ellos en [reversing/Hooks](../../Hooks/README.md); **sin probar en el juego**. El banco usa `__asm` para llamar a los originales, como el de la tanda 1.

## Para el integrador

Añadir `crmtObserverFunctor.cpp` a `cmake/ReIV.vcxproj` (usa `core/GameAbi.cpp`).

Dependencias (`crmtObserverFunctorDependencies`): `threadSlots`, vtables `0x00EB6BAC`, `0x00EB6B98`, `0x00D52950`. `Slot3` no las usa.

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x0050B7F0` | `Construct` | thiscall, 0 args; EAX=this | apto |
| `0x0050B810` | `ScalarDeletingDestructor` | thiscall, flags; `ret 4`; ranura 0 | apto |
| `0x0050B840` | `Destruct` | thiscall, 0 args | apto |
| `0x0050B8C0` | `Slot3` (notificar) | thiscall, evento; `ret 4`; ranura 3, **compartida** con `crmtObserverFunctorNoRefCount` | apto, ver nota |
| `0x0050B900` | `Add` | thiscall, clave y functor*; `ret 8` | apto |
| `0x0050B930` | `Reset` | thiscall, 0 args | apto |
| `0x0050B970` | `GrowEntries` | array (`this+0x10`) en ESI | bloqueado (registro) |
| `0x0050BA00` | `AllocateEntries` | número en EAX | bloqueado (registro) |
| `0x00510E40` | `ParentDetach` (**del padre `rage::crmtObserver`**) | observador en ECX, sujeto en EAX | bloqueado (registro) |

- Más allá de las 4 candidatas de `class_targets.csv`: `0x0050B900` y `0x0050B930` se llaman con ECX = objeto construido con `0x0050B7F0` (`0x009EE5F7`, `0x009EEBC1`, `0x009EEC65`); `0x0050B970` y `0x0050BA00` son su array (`atArray`).
- `ParentDetach` tiene 47 sitios de llamada `call`/`jmp` en total sobre `0x00510E40`; quien reconstruya `crmtObserver` debe reutilizarla o moverla, no duplicarla.
- `Slot3`: el original llama al functor dejando además ECX=this, EDX=entrada y EAX=función; la C++ solo garantiza los tres argumentos cdecl. No se revisaron todos los invocadores: confirmarlo antes de activar el hook.
