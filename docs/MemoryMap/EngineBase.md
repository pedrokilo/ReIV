# Base del motor: plan de reconstrucción

[Mapa de memoria](README.md)

Análisis estático del EXE 1.0.7.0 (`ab21c0d9…`), 2027-01-01. No se ejecutó el juego.

## Método y límites

- Se desensamblaron los cuerpos de `function_classification.csv` y se contaron los `call`/`jmp` directos. «Sitios» = llamadas desde funciones no reconstruidas según `hooks.csv`; no incluye CRT, pero puede incluir terceros no etiquetados como llamadores.
- «Clases» = clases de `class_analysis.csv`/`seed_analysis.csv` con al menos un llamador. Son cotas inferiores: la mayoría de funciones no tiene clase y las llamadas virtuales no se cuentan.
- «Con dependencia» = clases sin nada reconstruido que llaman a la parte (de 3949). «Completas» = las que solo dependían de ella. Reconstruir la base **no termina clases por sí sola**: las seis partes juntas aparecen en 730 clases, pero cubren todas las dependencias externas de solo 18.
- Los nombres son descriptivos, inferidos del código; no son símbolos confirmados.

## Ya reconstruido

P1 a P6 están reconstruidas, con banco y hooks (`off`): [memoria](../../reversing/Classes/EngineMemory/README.md), [pools](../../reversing/Classes/EnginePools/README.md), [contenedores](../../reversing/Classes/EngineContainers/README.md) [recursos](../../reversing/Classes/EngineResources/README.md), [flujo de bits](../../reversing/Classes/EngineBitStream/README.md) y [streams de fichero](../../reversing/Classes/EngineStreams/README.md); `0x00401020` y `0x00401240` quedaron fuera. Antes, de las funciones base más llamadas solo estaba `rage::atStringHash` (`0x005B1C30`). Las cabeceras de `source/rage/base/src` (`datBase.h`, `pgBase.h`, `sysMem*Allocator.h`) declaran clases; no implementan estas rutinas.

## Excluido

CRT (`memset 0x00D0FF80`, `memcpy 0x00D10D10`, `rand`, `sin/cos/atan2`, `atexit`, `snprintf` y similares) y `__security_check_cookie 0x00D0CDB8`. `0x00C28820` (un `ret`, 2014 llamadas) es un stub plegado: no hay nada que reconstruir.

## Partes (independientes, en orden de prioridad)

| Parte | Contenido | Sitios | Funciones llamadoras | Clases | Con dependencia / completas |
| --- | --- | ---: | ---: | ---: | --- |
| P1 | Memoria: new/delete y objetos base | 4938* | 1455* | 237* | 204* / 8* |
| P2 | Pools y referencias | 4633 | 2964 | 526 | 516 / 3 |
| P3 | Cadenas y contenedores | 785* | 300* | 27* | 19* / 1* |
| P4 | Recursos `pg`/`dat` | 534 | 215 | 52 | 15 / 1 |
| P5 | Flujo de bits (red) | 797 | 279 | 29 | 27 / 1 |
| P6 | Streams de fichero | 481 | 167 | 9 | 8 / 0 |

\* `0x005B4BE0` (32 sitios) se midió en P1 y pertenece a P3; las cifras de ambas varían como mucho en eso.

### P1. Memoria y objetos base

- `0x004011D0` new con el asignador en TLS (2778); `0x005D4FE0` variante con otro asignador (`+0x18`).
- `0x005B1C10` delete (1277); `0x005ABB60`, `0x004018F0`, `0x00401910` liberar miembro.
- `0x00401020` (803) y `0x00401240` (42): iteradores de construcción/destrucción de arrays (probables auxiliares del compilador).
- `0x0046D1A0` destructor borrador de `rage::datBase` (147 derivadas); `0x0050E980`.
- Banco: TLS falso (`fs:[0x2C]` → bloque con asignador en `+8`) que registre tamaño, alineación, liberaciones y orden de callbacks. Comparar original y copia.
- Fuera: implementar `sysMemSimpleAllocator` (`0x005A9370`…) y `sysMemMultiAllocator`; es otra tanda, con poco desbloqueo directo.

### P2. Pools y referencias

- `0x00439CB0` New (1872 sitios, 376 clases), con `0x0041F180`; `0x00426700` GetAt (1162); `0x00448300` y `0x00C79660` Delete; `0x00B25790` → `0x0096C730` índice.
- `0x009E6550` añadir y `0x009E6580` quitar referencia (214 y 229 clases; listas en `this+0x30`, nodos libres en `0x01639550`; probablemente código del juego, no RAGE), con `0x009E6480/90`.
- Banco: pools sintéticos llenos, vacíos, con huecos y vuelta del contador; comparar memoria completa byte a byte. Referencias: listas y globales en memoria del banco.

### P3. Cadenas y contenedores

- `0x0051F940` duplicar cadena (135); `0x005AFFD0` añadir a cadena dinámica (155); `0x00450180`.
- `0x005A7720` búsqueda en tabla hash (101); `0x005B4BE0` tamaño primo; `0x005ADF50` inserción en mapa (99; llama a `0x00450440`, `0x0051FEF0`, `0x005B4CA0`, que entran en la parte).
- `0x005C9C90` copiar array terminado en cero; `0x005B35B0` + `0x005B3BD0` búsqueda por nombre; `0x0043B470`.
- Banco: TLS falso propio, entradas nulas/vacías/largas, crecimiento y colisiones; comparar contenido y asignaciones. Los `atArray::Grow` son copias por plantilla sin un punto único: no se incluyen.

### P4. Recursos `pg`/`dat`

- `0x0043B4C0` (165) y `0x0043B540` (340): buscar la región de un puntero y su desplazamiento de reubicación.
- `0x005B4D80` constructor de recurso de `pgBase` (aplica el fixup; 22 derivadas), `0x005B4E00` destructor, `0x005B4D30` destructor borrador.
- Banco: tabla de reubicación sintética en TLS (`+4`), punteros dentro, fuera, en los límites y nulos; el camino de error (`0x005A8CB0`) se sustituye por un stub.

### P5. Flujo de bits

- `0x00441C30` escribir (191), `0x00441D00` leer (378), `0x005B8D50` copiar bits al búfer (178), `0x005B8CE0` extraer bits (50).
- Banco: exhaustivo y puro: todos los anchos 1–32 y desplazamientos 0–7, datos aleatorios y desbordamiento; comparar retorno, búfer y cursor. Es la parte más segura.

### P6. Streams de fichero

- `0x005B5080` leer (284), `0x005B5180` escribir (63), `0x005B52F0` vaciar (36), `0x005AF9F0` enlazar un delegado (98; `atDelegate::Bind`, no toca ningún stream), y la auxiliar `0x005AC2D0` (escribir todo; un llamador).
- Banco: objeto sintético con dispositivo falso (vtable: leer `+0x14`, escribir `+0x20`, posicionar `+0x24`, vaciar `+0x34`) y búfer pequeño; registra las llamadas al dispositivo.

## Reparto

Cada subagente trabaja solo en sus ficheros (`.h` + `.cpp`) y su banco. Los archivos compartidos (`hooks.csv`, catálogo de hooks, registro, proyectos) los integra uno solo al final, siguiendo el orden de validación habitual.

Candidatas posteriores, sin agrupar: matemáticas (`0x00441ED0` copia de matriz, 434; `0x0042F5D0` normalizar, 400; `0x00404B80` raíz, 354) y secciones críticas (`0x005BC290`, `0x005BC2A0`, `0x005BC2D0`).
