# Huecos del catálogo de funciones y candidatas estáticas

Generado con `ReIV.Tools gaps` sobre el EXE canónico (SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`). Sólo análisis estático: no se ejecuta ni modifica el juego, no se inventan nombres y nada queda validado ni reconstruido. Este comando no modifica `code_addresses.csv`; "catálogo actual" es el mapa sin las candidatas estáticas.

## Cobertura de `.text`

| Bytes | Catálogo actual | Con las candidatas |
| --- | ---: | ---: |
| Instrucciones alcanzables | 8603078 (88.3 %) | 9279506 (95.2 %) |
| Tablas de saltos | 59720 (0.6 %) | 66228 (0.7 %) |
| Relleno (CC/90/00) | 281752 (2.9 %) | 353769 (3.6 %) |
| Sin explicar | 799915 (8.2 %) | 44962 (0.5 %) |

`.text` mide 9744465 bytes. Quedan 204 rangos sin explicar de 16 bytes o más ([text_gaps.csv](text_gaps.csv)).

## Huecos del catálogo actual

| Medida | Entradas |
| --- | ---: |
| Entradas en `code_addresses.csv` | 34161 |
| Con nombre genérico (`FUN_`, `virtual_entry_`, `sdknet_entry_`) | 33916 |
| Sin convención de llamada | 34140 |
| Sin `body_bytes` | 6106 |
| Sin propietario en `function_classification.csv` | 24172 de 34161 |
| Sin procedencia identificada | 23967 de 34161 |
| Suma de `body_bytes` declarados por Ghidra (bytes) | 8182236 |
| Cuyo recorrido encuentra bytes no válidos como función | 2 |
| Situadas dentro de una instrucción de otro recorrido | 10 |
| `functions.csv` frente a filas reconstruidas en `hooks.csv` | 2 frente a 43 |

## Referencias de otras fuentes en `.text`

| Fuente | Direcciones distintas | Fuera del catálogo | De ellas, candidatas nuevas |
| --- | ---: | ---: | ---: |
| `sdk_addresses.csv` | 230 | 12 | 0 |
| `sdknet_addresses.csv` | 267 | 21 | 0 |
| `plugin_iv_patterns.csv` | 48 | 7 | 4 |
| `hooks.csv` | 2077 | 0 | 0 |

## Candidatas nuevas

[discovered_functions.csv](discovered_functions.csv) usa las columnas de `code_addresses.csv` más `strength`, `boundary_before`, `references`, `first_reference_va` y `shape`. `static_entry_<va>` es un marcador, no un nombre.

| Evidencia | Fuerte | Media | Débil | Total |
| --- | ---: | ---: | ---: | ---: |
| `puntero_en_codigo` | 0 | 4582 | 137 | 4719 |
| `llamada_directa` | 619 | 2544 | 166 | 3329 |
| `puntero_en_datos` | 0 | 2023 | 3 | 2026 |
| `salto_de_cola` | 0 | 0 | 1160 | 1160 |
| `codigo_tras_relleno` | 0 | 0 | 199 | 199 |
| `prologo_tras_relleno` | 0 | 0 | 15 | 15 |
| **Total** | 619 | 9149 | 1680 | 11448 |

- **Fuerte:** `call rel32` desde un recorrido del catálogo o de otra candidata fuerte, con separación previa (relleno, `ret` o salto).
- **Media:** puntero con relocación, llamada sin separación previa, o llamada desde una candidata media.
- **Débil:** salto de cola, prólogo o código sin referencias tras relleno; también lo que sólo se alcanza desde ellas.

Descartadas: 1554 direcciones con decodificación incompatible y 159 etiquetas internas de otro cuerpo.

| Forma (`shape`) | Candidatas |
| --- | ---: |
| `cuerpo` | 10763 |
| `thunk` | 393 |
| `retorno_vacio` | 241 |
| `fragmento_eh` | 46 |
| `manejador_eh` | 5 |

`fragmento_eh`, `manejador_eh` y los thunks son entradas de código generadas por el compilador; no conviene contarlas como funciones del juego. La forma es una heurística por bytes.

## Límites

- Nombres, propietarios, firmas y convenciones no se deducen de este análisis.
- El decodificador mide longitudes y flujo; no comprueba semántica. Un `call` a una función que no retorna puede alargar un cuerpo, y los límites no son definitivos.
- Funciones alcanzadas sólo por punteros calculados en ejecución no aparecen; lo sin explicar puede ser código, datos o tablas auxiliares.

## Integración

`contrib/build-memory-map.py` incorpora `discovered_functions.csv` a `code_addresses.csv` y al visor con estado `static_entry_candidate`; después de repetir `gaps`, regenerar el mapa y la clasificación. Siguen sin validar: revisar empezando por las fuertes.
