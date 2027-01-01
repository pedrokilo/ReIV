# Revisión de las candidatas «probable»

Revisa las 1.319 entradas «probable» de [catalog_validation.csv](catalog_validation.csv). Resultado por `va` en [catalog_review.csv](catalog_review.csv) (veredicto y motivo por entrada). EXE canónico, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Análisis estático con desensamblado propio (capstone); no se usó Ghidra/REA. No modifica los CSV de entrada.

| Veredicto | Entradas |
| --- | ---: |
| Confirmada | 1060 |
| Rechazada | 240 |
| Sigue probable | 19 |

## Evidencia usada

- **Confirmada:** salto de cola con la pila restaurada y entrada separada por `int3` (o, sin `int3`, tras fin de flujo y con otra función en medio); filtros y manejadores registrados en tablas de ámbito SEH; llamada directa desde código validado; dirección tomada o puesta en tabla de punteros.
- **Rechazada:** el cuerpo desapila lo que no apiló; se llega con bytes aún en la pila, por salto condicional o caída; cabezas de bucle tras relleno `nop`/`lea`; tablas de índices de `switch`; instrucciones interiores de otra función.
- **Probable:** sin ninguna referencia, o profundidad de pila/separación no concluyente.

## Controles

- De 26.842 funciones validadas con llamada directa, 24.579 van precedidas de `int3` y sólo 5 de relleno `nop`/`lea`.
- El criterio de rechazo por desapilado aplicado a 4.000 funciones llamadas marcó 1 (0,025 %).

## Límites

- «Confirmada» significa punto de entrada de código, no función C++ (los filtros y manejadores SEH no lo son).
- La profundidad de pila en llamadas indirectas no se deduce; esos casos no se usan como prueba de pila restaurada.
- El análisis está portado a C#: `tools/ReIV.Tools/CatalogReview.cs` (`ReIV.Tools review <capstone.dll x64> [GTAIV.exe] [salida]`) genera `catalog_review.csv`. Este texto es una nota escrita a mano; el comando no lo regenera.
- `CatalogValidation.md` y `catalog_validation.csv` conservan su veredicto original (1.319 «probable»). La fusión por `va` la hace `CatalogMerge.cs` al generar la [clasificación de funciones](FunctionClassification.md) y el [progreso](../ReversedClasses.md): las rechazadas aquí o en la validación quedan como `no_es_funcion`.
