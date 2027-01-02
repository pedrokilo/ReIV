# rage::ptxDomainVortex y rage::ptxDomainSphere

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

8 funciones propias reconstruidas (4 por clase), hijas de [`rage::ptxDomain`](../ptxDomain/README.md). Código en `source/rage/suite/src/rmptfx/`: `ptxDomainVortex.{h,cpp}`, `ptxDomainSphere.{h,cpp}` y lo común en `ptxDomainShape.{h,cpp}`.

```powershell
pwsh reversing/Classes/ptxDomainChildren/run.ps1
```

20.000 semillas por función sin diferencias y 8/8 mutaciones detectadas, con `/Od /Oi` y con `/O2` (`/fp:precise`, SSE2), sobre memoria sintética. Se compara `EAX` completo, la traza de externos y la memoria; no `ECX`/`EDX`/XMM/x87/flags. **Sin probar en el juego.**

## Atribución

- Vtables `0x00EB85C0` (Vortex) y `0x00EB8600` (Sphere), comprobadas por RTTI y ranuras.
- Los constructores `0x00558CC0` y `0x005592B0` (sin procedencia en `function_classification.csv`) escriben la vtable de su clase; los llaman `0x00557EED`/`0x0055A4E4` y `0x00557F2D`/`0x0055A514`, que reservan 0x140 bytes.
- Sin nombres de fuente real: funciones por ranura, campos por desplazamiento.

## Diferencias aprobadas

- `0x00559720` escribe en `out[3]` un float de pila que nunca calcula: aquí se escribe 0 y el banco lo excluye.
- `0x00558D90` puede dejar en `EAX` la dirección de su matriz local (retorno de `0x00424CA0`): el banco la compara como marca y la matriz por contenido. Los vectores locales también por contenido.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch6.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x00558CC0` | `ptxDomainVortex::Construct` | ECX = this, EAX = argumento, devuelve this | **bloqueado**: entrada en EAX y `0x00557300` recibe this en ESI |
| `0x005591D0` | `ptxDomainVortex::Slot4` | thiscall(out, point), `ret 8`, devuelve out | apto |
| `0x00558D90` | `ptxDomainVortex::Slot5` | thiscall(float, matriz), `ret 8` | **bloqueado**: `0x00557230` recibe EDX y EDI |
| `0x005574E0` | `ptxDomainVortex::Slot6` | devuelve `[0x018A848C]` | apto (6 bytes) |
| `0x005592B0` | `ptxDomainSphere::Construct` | como el de Vortex | **bloqueado** |
| `0x00559720` | `ptxDomainSphere::Slot4` | thiscall(out, origin), `ret 8`, devuelve out | apto |
| `0x00559380` | `ptxDomainSphere::Slot5` | thiscall(float, matriz), `ret 8` | **bloqueado**: como Vortex |
| `0x00557560` | `ptxDomainSphere::Slot6` | devuelve `[0x018A8490]` | apto (6 bytes) |

Las ranuras 0 a 3 son las de `ptxDomain` y no se registran otra vez. Dependencias: `MakeptxDomainChildDependencies`.
