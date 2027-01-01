# Clasificación de funciones binarias

[Inicio](../../README.md) · [Mapa de memoria](README.md) · [Procedencia de dependencias](DependencyProvenance.md) · [Progreso del reversing](../ReversedClasses.md)

> Generado por `tools/ReIV.Tools` (C#) a partir de los CSV de este directorio y de `docs/hooks.csv`. Sobre el EXE canónico `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`.

Este documento es una **clasificación de funciones binarias** (*Binary Function Classification*, parte del análisis estático de binarios): cada entrada de código del EXE recibe una **procedencia** y un **estado de reversión**. No desensambla ni valida comportamiento; solo cruza la evidencia ya inventariada.

## Criterios

- **Procedencia** (por el propietario RTTI del destino o, si solo hay nombre de referencia, por el espacio de nombres del nombre): GTA IV (juego), RAGE (motor), ART (NaturalMotion), NMutils, compartida entre varios orígenes o sin procedencia identificada. **No** distingue CRT, RenderWare-equivalente ni código generado: eso exige desensamblado y queda como *sin procedencia identificada*.
- **Estado de reversión**, en este orden: **Completamente revertidas** (reconstruida y con prueba aprobada), **Parcialmente revertidas** (reconstruida sin prueba aprobada), **Sin revertir** (procedencia identificada, sin reconstrucción) y **Desconocido** (sin procedencia).
- Una entrada de código no es una función demostrada; los límites son los detectados por Ghidra, los destinos de vtables y el recorrido estático de `ReIV.Tools gaps`.
- Las **candidatas estáticas** (`static_entry_candidate`) están **sin validar**. Las que son código generado (thunks y fragmentos o manejadores de excepciones) figuran en el CSV con `counted=0` y **no** entran en las tablas de estado y procedencia.

## Alcance: qué se reconstruye

La columna `scope` une [catalog_validation.csv](catalog_validation.csv), [catalog_review.csv](catalog_review.csv), [ProvenanceClasses.csv](ProvenanceClasses.csv) y [thirdparty_ranges.csv](thirdparty_ranges.csv); de [seed_analysis.csv](seed_analysis.csv) toma como `owner_candidate` solo las atribuciones de confianza alta. Solo excluye lo identificado con evidencia; `owner_candidate` y `name_candidate` son candidatos, no validados. Las tablas siguientes a esta no aplican la exclusión.

| Alcance | Entradas |
| --- | ---: |
| `reconstruir` | 40,998 |
| `generado` | 3,170 |
| `terceros` | 862 |
| `no_es_funcion` | 415 |
| `crt` | 164 |

## Origen de las entradas

| Estado de la entrada | Fuerte | Media | Débil | Total | De ellas, no contadas |
| --- | ---: | ---: | ---: | ---: | ---: |
| `ghidra_candidate` | — | — | — | 28,035 | 0 |
| `static_entry_candidate` | 619 | 9,149 | 1,680 | 11,448 | 444 |
| `vtable_target_candidate` | — | — | — | 6,106 | 0 |
| `sdknet_entry_candidate` | — | — | — | 20 | 0 |
| **Total** | | | | 45,609 | 444 |

Formas de las candidatas estáticas: `codigo` 10,763; `thunk` 393; `retorno_vacio` 241; `fragmento_eh` 46; `manejador_eh` 5.

## Resumen

| Dimensión | Progreso | Medición |
| --- | --- | --- |
| Completamente revertidas | `░░░░░░░░░░░░░░░░░░░░` | 415/45,165 · 0.92% |
| Parcialmente revertidas | `░░░░░░░░░░░░░░░░░░░░` | 0/45,165 · 0.00% |
| Sin revertir | `████░░░░░░░░░░░░░░░░` | 9,945/45,165 · 22.02% |
| Desconocido | `███████████████░░░░░` | 34,805/45,165 · 77.06% |

## Procedencia por estado

| Procedencia | Completamente revertidas | Parcialmente revertidas | Sin revertir | Desconocido | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| GTA IV (juego) | 196 | 0 | 5,424 | 0 | 5,620 |
| RAGE (motor) | 197 | 0 | 3,934 | 0 | 4,131 |
| ART (NaturalMotion) | 7 | 0 | 181 | 0 | 188 |
| NMutils | 0 | 0 | 3 | 0 | 3 |
| Compartida entre varios origenes | 15 | 0 | 403 | 0 | 418 |
| Sin procedencia identificada | 0 | 0 | 0 | 34,805 | 34,805 |
| **Total** | 415 | 0 | 9,945 | 34,805 | 45,165 |

## Base de la clasificación

| Base | Entradas |
| --- | ---: |
| ninguna | 34,805 |
| RTTI/vtable, referencia o catalogo con propietario | 10,151 |
| solo nombre de referencia (SDK) | 209 |

## Secciones por estado

### Completamente revertidas · 415 entradas

| Sección del PE | Entradas |
| --- | ---: |
| `.text` | 415 |

### Parcialmente revertidas · 0 entradas

Ninguna entrada en esta categoría.

### Sin revertir · 9,945 entradas

| Sección del PE | Entradas |
| --- | ---: |
| `.text` | 9,945 |

### Desconocido · 34,805 entradas

| Sección del PE | Entradas |
| --- | ---: |
| `.text` | 34,805 |

Detalle por dirección en [function_classification.csv](function_classification.csv).

