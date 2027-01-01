# Validación del catálogo, clases y nombres

Generado por `tools/ReIV.Tools/CatalogValidation.cs` sobre el EXE canónico (SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`). Sólo análisis estático (capstone). No modifica los CSV existentes; el detalle está en [catalog_validation.csv](catalog_validation.csv). No editar a mano.

## Candidatas

| Origen | Confirmada | Probable | Rechazada | Total |
| --- | ---: | ---: | ---: | ---: |
| `static_entry_candidate` | 9970 | 1313 | 165 | 11448 |
| `vtable_target_candidate` | 6091 | 5 | 10 | 6106 |
| `sdknet_entry_candidate` | 19 | 1 | 0 | 20 |

| Estáticas por fuerza previa | Confirmada | Probable | Rechazada | Total |
| --- | ---: | ---: | ---: | ---: |
| fuerte | 618 | 1 | 0 | 619 |
| media | 9055 | 92 | 2 | 9149 |
| debil | 297 | 1220 | 163 | 1680 |

| Forma de las estáticas no rechazadas | Entradas |
| --- | ---: |
| `cuerpo` | 10590 |
| `thunk` | 403 |
| `retorno_vacio` | 241 |
| `fragmento_eh` | 43 |
| `thunk_ajuste_this` | 4 |
| `manejador_eh` | 2 |

| Motivo de rechazo (todas las candidatas) | Entradas |
| --- | ---: |
| el flujo cae en relleno int3 | 111 |
| etiqueta interna de otro cuerpo, sin llamadas ni relleno previo | 34 |
| evidencia insuficiente: sin relleno ni alineacion a 16; continua en otra entrada sin terminar | 9 |
| relocacion desalineada con las instrucciones | 8 |
| cae dentro de una instruccion de otro cuerpo | 5 |
| instruccion impropia de codigo de usuario | 4 |
| bytes no decodificables | 2 |
| solapa instrucciones desalineadas con otro cuerpo | 2 |

Criterios. **Confirmada:** recorrido que termina bien, sin instrucciones no válidas, sin relocaciones partidas ni solape desalineado; con llamada directa, puntero relocado o slot; y con relleno previo o alineación a 16. **Probable:** recorrido válido al que falta una de las dos cosas. **Rechazada:** el resto. Una entrada confirmada es un punto de entrada de código, no necesariamente una función C++ (ver formas).

## Antes y después

| Medida | Antes | Después |
| --- | ---: | ---: |
| Candidatas sin validar (confirmadas quedan validadas; probables siguen abiertas) | 17574 | 1319 |
| Entradas con clase propietaria | 10151 | 12601 (unión con las anteriores; 2450 nuevas) |
| Entradas con nombre de referencia | 218 | 276 |

## Clases asignadas

| Evidencia | Alta | Media | Baja | Total |
| --- | ---: | ---: | ---: | ---: |
| slot de vtable | 6156 | 983 | 1702 | 8841 |
| ctor/dtor (escribe vtable) | 2023 | 0 | 0 | 2023 |
| propagación de this | 0 | 63 | 844 | 907 |

Sin decidir: 678 funciones compartidas por vtables sin base común y 53 que reciben `this` de clases no relacionadas.

## Nombres candidatos

| Fuente | Entradas |
| --- | ---: |
| code_addresses.sdk_names | 218 |
| patron Plugin SDK | 41 |
| sdk_exact_owner_slot | 15 |
| cadena unica en el cuerpo | 2 |

2 entradas tienen más de un nombre candidato (separados por `|`): no se elige ninguno.

## No decidible automáticamente

- Las «probable»: sólo saltos o ninguna referencia, sin alineación, o flujo que continúa en otra entrada (límite de función incierto).
- Funciones sin retorno y punteros calculados en ejecución pueden alargar u ocultar cuerpos.
- La clase por slot indica quién hereda o comparte el cuerpo (ICF puede plegar funciones idénticas); por `this` es una cota superior, puede ser de una base.
- Los nombres son candidatos: ninguno está validado semánticamente. Firmas y convenciones no se deducen.
- Las entradas de Ghidra no se revalidan.

## Integración

Añadir `<Compile Include="CatalogValidation.cs" />` a `ReIV.Tools.csproj` y en `Program.cs` un comando que llame a `CatalogValidation.Run(root, exe, capstone, Path.Combine(root, "docs", "MemoryMap"))`. Para fusionar, unir `catalog_validation.csv` por `va` (en `contrib/build-memory-map.py` o en la clasificación), conservando `confidence` y marcando los nombres como candidatos.
