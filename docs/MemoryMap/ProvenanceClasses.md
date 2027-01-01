# Clases dentro de las entradas sin procedencia identificada

[Inicio](../../README.md) · [Mapa de memoria](README.md) · [Clasificación de funciones](FunctionClassification.md)

> Generado por `tools/ReIV.Tools/ProvenanceClasses.cs` sobre el EXE canónico `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Sólo análisis estático (capstone y firmas COFF): no se ejecuta ni modifica el juego. No editar a mano.

Se examinan las 34,941 entradas contadas sin procedencia de `function_classification.csv`. Lo que no cumple un criterio queda **sin identificar**. Detalle y evidencia por entrada en [ProvenanceClasses.csv](ProvenanceClasses.csv).

## Recuento

| Grupo | Alta | Media | Total | % |
| --- | ---: | ---: | ---: | ---: |
| CRT / biblioteca estándar estática | 122 | 45 | 167 | 0.48 |
| Generado por compilador o enlazador | 2,620 | 112 | 2,732 | 7.82 |
| Helper (estructural) | 895 | 0 | 895 | 2.56 |
| Sin identificar | — | — | 31,147 | 89.14 |
| **Total** | | | 34,941 | 100 |

## Subtipos

| Grupo | Subtipo | Entradas |
| --- | --- | ---: |
| `crt` | `biblioteca_c` | 163 |
| `crt` | `biblioteca_cxx` | 4 |
| `generado` | `destructor_atexit` | 616 |
| `generado` | `destructor_borrador` | 6 |
| `generado` | `inicializador_estatico` | 1,856 |
| `generado` | `thunk_importacion` | 148 |
| `generado` | `thunk_salto` | 106 |
| `helper` | `asignador` | 451 |
| `helper` | `consultor` | 195 |
| `helper` | `direccion_de_miembro` | 10 |
| `helper` | `reenvio` | 175 |
| `helper` | `retorno_argumento` | 3 |
| `helper` | `retorno_constante` | 53 |
| `helper` | `retorno_vacio` | 8 |

## Criterios

### CRT

Cada función de las bibliotecas COFF es una firma: sus bytes con los 4 bytes de cada relocación enmascarados. Debe coincidir entera desde la entrada y las relocaciones DIR32 deben ser también relocaciones del EXE. Con 48 bytes fijos o más: alta; de 24 a 47: media; de 8 a 24 bytes fijos sólo se acepta si alguna referencia con nombre apunta a un símbolo CRT ya identificado y ninguna lo contradice. Los bytes iguales prueban que el código es el de la biblioteca, no el nombre: con varios símbolos idénticos se listan todos. Las plantillas de `libcpmt` pueden haberse instanciado desde código del juego; siguen siendo código de la biblioteca estándar.

**Versiones.** La cabecera *Rich* y el enlazador 8.0 del EXE indican Visual C++ 2005 (compilación 50727). Se comparan las bibliotecas estáticas x86 de Visual C++ 2005 SP1 (compilador 14.00.50727), extraídas sin instalar nada del parche oficial `VS80sp1-KB2538218-v2-X86-INTL.exe` (versión 1.0.866.2297), además de las versiones posteriores instaladas. **Las bibliotecas de 2005 no están en el repositorio**: se buscan en `REIV_VC2005_LIB` o en `%USERPROFILE%\Tools\MSVC2005-SP1\lib\x86` y se omiten si faltan. El juego puede haber enlazado otra revisión de 2005 (RTM, SP1 sin parche), así que la cobertura CRT sigue siendo un mínimo. SHA-256 de `VC8.0SP1/libcmt.lib`: `a14b827a4f06e1aa4529acc3189d02964d499aa2d738c213fa52fae4ba3c5e3d`. SHA-256 de `VC8.0SP1/libcpmt.lib`: `f2d0047bcee2dba0c987dd216013600fe2339fae4e007531e630dc62ad7a8938`. Las columnas de coincidencias se solapan entre bibliotecas.

| Biblioteca | Ruta | SHA-256 | Funciones firmadas | Entradas coincidentes |
| --- | --- | --- | ---: | ---: |
| `MSVC14.44.35207/libcmt.lib` | `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC\14.44.35207\lib\x86\libcmt.lib` | `77a18147a9cf6475…` | 989 | 14 |
| `MSVC14.44.35207/libcpmt.lib` | `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC\14.44.35207\lib\x86\libcpmt.lib` | `fc8b3e16985b1150…` | 10,608 | 0 |
| `MSVC14.44.35207/libvcruntime.lib` | `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC\14.44.35207\lib\x86\libvcruntime.lib` | `f94b4942804e5893…` | 759 | 4 |
| `MSVC14.51.36231/libcmt.lib` | `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\lib\x86\libcmt.lib` | `e5350669a2e66110…` | 993 | 14 |
| `MSVC14.51.36231/libcpmt.lib` | `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\lib\x86\libcpmt.lib` | `675719da1ecadc12…` | 11,668 | 0 |
| `MSVC14.51.36231/libvcruntime.lib` | `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\lib\x86\libvcruntime.lib` | `699f86b2144f3996…` | 746 | 4 |
| `UCRT10.0.26100.0/libucrt.lib` | `C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x86\libucrt.lib` | `5a17862298fc0433…` | 8,904 | 46 |
| `VC11.0/libcmt.lib` | `C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\lib\libcmt.lib` | `87838ad10f752943…` | 6,311 | 79 |
| `VC11.0/libcpmt.lib` | `C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\lib\libcpmt.lib` | `29a1a8b1eece3886…` | 9,142 | 0 |
| `VC8.0SP1/libcmt.lib` | `%USERPROFILE%\Tools\MSVC2005-SP1\lib\x86\libcmt.lib` | `a14b827a4f06e1aa…` | 2,823 | 149 |
| `VC8.0SP1/libcpmt.lib` | `%USERPROFILE%\Tools\MSVC2005-SP1\lib\x86\libcpmt.lib` | `f2d0047bcee2dba0…` | 4,945 | 0 |

Las 167 entradas CRT están entre `0x00d0ca56` y `0x00d37208`, agrupadas al final de `.text`. En ese tramo quedan 687 de 3,521 entradas sin identificar: pueden incluir más CRT, pero la posición no se usa como evidencia.

### Generado por compilador o enlazador

- **Funclets y manejadores EH:** leídos de las estructuras `FuncInfo` (`0x1993052x`). Los `catch` son código de origen extraído por el compilador a una entrada propia.
- **Inicializadores estáticos y destructores `atexit`:** tablas de `_initterm` y `push función; call atexit`. Resultado: 4 tablas, 1860 punteros; atexit en 0x00d0ca92 (reconocido por su forma y su uso, sin firma, 628 usos en inicializadores).
- Estructuras `FuncInfo` de C++ EH encontradas con funciones asociadas en el catálogo: 0 entradas. Un 0 indica que no se hallaron (compatible con un juego compilado sin excepciones de C++); los fragmentos `fragmento_eh`/`manejador_eh` de [CatalogGaps.md](CatalogGaps.md) son una heurística por bytes, ya vienen excluidos del recuento y no se reclasifican aquí.
- **Destructores borradores:** prueba del indicador oculto, llamada, devuelve `this` y `ret 4`; alta si además está en una vtable.
- **Thunks:** `jmp` de importación (alta), ajuste de `this` (alta si el ajuste coincide con `object_offset` de la vtable) y `jmp` único (media: también puede ser un reenvío escrito en el código).

### Helper

Definición estricta y **sólo estructural**: hasta 7 instrucciones contiguas, sin ramas ni llamadas, que sean exactamente una de: retorno vacío; retorno de constante o argumento; consultor (lee un campo o global y retorna); asignador (escribe campo o global y retorna); dirección de miembro (`lea eax, [ecx+n]`); reenvío (hasta 3 cargas y un `jmp`). **No dice nada de la procedencia**: un helper puede ser del juego, de RAGE o de una biblioteca. La confianza se refiere a la forma, no al origen. Cualquier otra cosa, aunque sea pequeña, queda sin identificar.

## Límites

- Los límites de las entradas son los del catálogo y no están validados.
- No se buscó código de terceros (zlib, DirectX, etc.).
