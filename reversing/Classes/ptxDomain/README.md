# rage::ptxDomain

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

7 funciones reconstruidas en `source/rage/suite/src/rmptfx/ptxDomain.{h,cpp}`. Atribución en el EXE: vtable `0x00EB85A0` (RTTI `.?AVptxDomain@rage@@`, locator `0x00F003D8`), ranuras 0 a 6; padre `rage::datBase` (vtable `0x00D52950`, externo, solo se escribe). Sin nombres de fuente real: funciones por número de ranura, campos por desplazamiento (`+0x08` selector de forma, `rage::rmPtfxKeyframe` en `+0x10`/`+0x38`/`+0x60`/`+0x88`, vectores en `+0xE0` y `+0xF0`).

```powershell
pwsh reversing/Classes/ptxDomain/run.ps1
```

4000 semillas por función sin diferencias y 7/7 mutaciones detectadas, sobre memoria sintética. Se compara `EAX` completo en las 7; no `ECX`/`EDX`/XMM/x87/flags. El vector local de `0x005803B0` se compara por contenido. En las copias originales se redirigen las llamadas, los 2 globales y `fs:[0x2C]`. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch5.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI original | Hook |
| --- | --- | --- | --- | --- |
| `0x00557500` | `0x00157500` | `ptxDomain::ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | **bloqueado**: `0x005802A0` recibe el objeto en ESI |
| `0x00557F80` | `0x00157F80` | `ptxDomain::Slot1` | thiscall, `EAX` = retorno del último `0x005803B0` | apto |
| `0x00557450` | `0x00157450` | `ptxDomain::Slot2` | thiscall, `float* out`, `ret 4`, devuelve `out` | apto |
| `0x00557480` | `0x00157480` | `ptxDomain::Slot3` | igual que `Slot2` | apto |
| `0x005574B0` | `0x001574B0` | `ptxDomain::Slot4` | `float* out` y 1 argumento sin usar, `ret 8`, devuelve `out` | apto |
| `0x00558030` | `0x00158030` | `ptxDomain::Slot5` | thiscall(float, uint32), `ret 8` | apto |
| `0x005574D0` | `0x001574D0` | `ptxDomain::Slot6` | sin argumentos, devuelve `[0x018A8484]` | apto (6 bytes) |

- `0x00557450`, `0x00557480`, `0x00557500`, `0x00557F80` son ranuras compartidas con `ptxDomainBox/Cylinder/Sphere/Vortex`: registrarlas una sola vez.
- Dependencias (`ptxDomainDependencies`): vtables `0x00EB85A0` y `0x00D52950`; `threadSlots` = `abi::CurrentThreadSlots`; globales `0x00E93650` y `0x018A8484`; `0x005803B0` stdcall(miembro, float, const float[4]) devolviendo `EAX`; `0x00558190`, `0x00559380`, `0x00559A30` thiscall(float, uint32); `0x005802A0` (`this` en ESI, sin adaptador en `source/`).
- Fuera de alcance, sin atribuir en el catálogo: `0x00557300` (escribe la vtable; `this` en ESI) y `0x00557DE0` (recoloca los 4 keyframes; registros).
