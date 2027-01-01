# Tanda 1 de clases baratas

Plan: clases pequeñas con funciones de clase confirmada. **El multijugador va al final**: las clases de red quedan fuera de las tandas.

| Clase | Funciones | Nota |
| --- | ---: | --- |
| `rage::ptxTimeLine` | 3 | |
| `rage::rageShaderMaterialGroup` | 3 | 2 sin hook |
| `rage::crExpressionProcessor::ExpressionFilter` | 3 | |
| `rage::crWeightSet` | 5 | incluye el cuerpo del destructor `0x0059A980` (this en ESI), sin hook |
| `rage::crmtMotionTree` | 4 | 3 sin hook |
| `rage::crmtFrameBufferDynamic` | 4 | incluye `0x00514030` (this en ESI); 2 sin hook |
| `ART::AgentComponentsManager` | 3 | |
| `ART::AssetManager` | 4 | |
| `CMediaStreamReaderCallback` | 7 | |

La clase de cada función se comprobó en el EXE por RTTI y vtable (o por la escritura de la vtable). «Sin hook»: la función o una a la que llama pasa `this` o argumentos por registro, y `source/` no usa ensamblador; el sitio figura como bloqueado.

```powershell
pwsh reversing/Batch1/run.ps1
```

`check-batch1.cpp` ejecuta los 36 cuerpos originales completos (bytes de `batch1-fixture.h`, contrastados con el EXE) y las clases C++ sobre la misma memoria sintética, con stubs para externos, importaciones, asignador y tabla TLS: 4000 semillas por función. Compara `EAX`, la traza de llamadas y 64 KB de memoria. Después altera un byte de cada original y exige ver la diferencia. Única relajación: en los retornos `bool` solo se compara `AL` (la original no calcula el resto). Resultado: `evidence/validation-summary.json`. Objetos sintéticos; **sin probar en el juego**.

## Pendiente

- Las 7 funciones de `ART::AgentComponentsManager` y `ART::AssetManager` son de NaturalMotion (terceros), que estaban fuera de la cuenta de funciones por reconstruir; al reconstruirlas entran en ella (40.991 → 40.998).
- Tras repetir `catalog`, `review` y `analysis`, las únicas funciones recién asignadas a una clase son `0x0059A980` y `0x00514030`, y `0x0059AA00` y `0x0050CC10` suben a confianza alta, las cuatro por el propio registro de esta tanda (`registro_previo`). La reconstrucción no aporta evidencia independiente al análisis: solo mira vtables, escrituras de vtable con `this` en ECX y llamadas con `ECX=this`.
- Estas clases no quedan completas: hay constructores (y algún destructor) que escriben su vtable con `this` en otro registro y el análisis no les asigna clase: `0x0056F8E0` y `0x005853F0` (`ptxTimeLine`), `0x006708C0` (`rageShaderMaterialGroup`), `0x005D7040` (`AgentComponentsManager`), `0x005D7AC0` (`AssetManager`).
- `ExpressionFilter` `0x0050ECF0`/`0x0050ED70` recorren la tabla de `field_C` desde su inicio y leen el número en su segunda palabra: con dos o más entradas usarían ese número como puntero. Reconstruido tal cual; sin explicación.
