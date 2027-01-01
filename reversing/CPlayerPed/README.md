# CPlayerPed: reconstrucción parcial

Estado según [docs/ReversedClasses.md](../../docs/ReversedClasses.md): **104 de 104 destinos conocidos** (de la vtable y otras operaciones con receptor de jugador confirmado): 45 operaciones propias del jugador y 59 cuerpos heredados de [CPed](../CPed/README.md). Las operaciones propias se exponen en `source/game/Peds/CPlayerPed.h`. **La clase no se declara completa:** faltan el inventario exhaustivo no virtual (ver [Inventory_CPed.md](../../docs/MemoryMap/Inventory_CPed.md)), layout, herencia y adaptadores reales de todas las dependencias. La atribución histórica de algunos métodos a la clase C++ original sigue desconocida. Detalle y relajaciones de comparación aprobadas: [Pending.md](Pending.md). Las sustituciones por función se describen en [docs/Hooks.md](../../docs/Hooks.md): todas apagadas por defecto y nunca probadas jugando.

Se comprobaron los bytes completos contra GTAIV.exe 1.0.7.0 y se ejecutaron 256 comparaciones por método en un proceso Win32, usando los cuerpos originales sin dependencias ni reubicaciones. Las escrituras se compararon sobre todo el objeto de 4096 bytes. Prueba: `check.cpp`; evidencia: `evidence/validation-summary.json`. Esta primera prueba fue independiente del juego; la validación posterior dentro del juego se describe abajo.

Las copias de los slots 79/80 pasaron 62.976 comparaciones aisladas que conservan x87, SSE y orden con entradas solapadas. Valores protegidos: 325.248 comparaciones, incluyendo cuatro métodos y tres ayudantes. Contador: 258.048; constructor: 49.152; modelo/control: 512; destrucción: 256; actualización: 139.920. Los cuerpos complejos usan dependencias simuladas: estas pruebas no acreditan todos los efectos de los subsistemas externos. PlayerPedUpdate usa almacenamiento compartido exclusivo de fixtures, sin concurrencia; su único reemplazo en el juego es la prueba acotada descrita abajo.

La clase tiene 82 slots conocidos; 64 conservan destinos de CPed. El inventario no incluye necesariamente todos sus métodos no virtuales. `evidence/nonvirtual-candidates.json` distingue candidatos de métodos confirmados. `register_results.py` verifica hashes y registra pruebas aisladas con `runtime_checked=0`.

La declaración se conserva también en `reversing/MemoryMap/declarations/CPlayerPed.inc` para futuras regeneraciones.

## Validación dentro del juego

Doce operaciones pasaron 64 muestras cada una (768 comparaciones), sin fallos ni excepciones. Se verificó la vtable del jugador real, los cuerpos completos y el EXE canónico. Getters y direcciones se compararon sobre el jugador; setters repitieron el valor actual. Valores variados, copias y operaciones sobre EE0/EE4/EEC se compararon en buffers aislados de 4096 bytes; las constantes de estas últimas se leyeron del juego. En esta comparación no se instalaron reemplazos CPlayerPed; la prueba de sustitución de Update se describe aparte abajo. El juego cerró normalmente, con consola visible. `run.ps1` registra fuente y ASI exactos en `evidence/runtime-summary.json`; cambios posteriores de fuente requieren nueva prueba. La clase permanece parcialmente revertida hasta completar el inventario, layout e integración real.

## Rutinas adicionales e integración pendiente

El registro contiene 45 operaciones propias del jugador con evidencia de reconstrucción (104 entradas contando las heredadas). Los bancos aislados previos de los módulos propios suman 4.125.408 comparaciones; ese total incluye ayudantes y no representa pruebas dentro del juego. Las dos acciones adicionales y el auxiliar embebido tienen evidencia separada en [Actions.md](Actions.md): 42.320 y 168.960 comparaciones respectivamente. Los cinco [ReceiverHelpers.md](ReceiverHelpers.md) suman 38.400, y la actualización de relaciones suma 4.096. El auxiliar embebido no se atribuye como método directo de CPlayerPed.

La vinculación de actualización, ajuste e input usa las reubicaciones COFF del código reconstruido; su diseño está en [NativeBindingDesign.md](NativeBindingDesign.md). Los clones pasaron 5.343.936 ejecuciones aisladas. **Update también pasó una sustitución real en el juego:** 32 llamadas originales observadas, 64 al cuerpo reconstruido, cero excepciones, vtable restaurada y cierre normal con consola visible. Sus dependencias externas siguieron siendo las originales. La evidencia exacta está en `evidence/native-runtime-summary.json`; runner `run-native.ps1`. Es una prueba acotada de ejecución, no una comparación duplicada con efectos sobre el jugador ni certificación de toda la clase.

El alcance pendiente y los candidatos excluidos están en [EXHAUSTIVENESS.md](EXHAUSTIVENESS.md), [Pending.md](Pending.md) y `evidence/native-abi-completion-gaps.json`. Para regenerar los registros conservando ambas pruebas del juego, ejecutar `python reversing/CPlayerPed/register_results.py --runtime --native` y luego `python reversing/HookRegistry/generate.py`, siempre con fuentes coincidentes con sus hashes de evidencia.

## Estructura de fuentes: `CPlayerPed.h` y `CPlayerPed.cpp`

Como en `PlayerPed.h` / `PlayerPed.cpp` de gta-reversed, toda la reconstrucción vive en dos archivos: [CPlayerPed.h](../../source/game/Peds/CPlayerPed.h) (declaraciones, estructuras y dependencias) y [CPlayerPed.cpp](../../source/game/Peds/CPlayerPed.cpp) (cuerpos). Cada antiguo módulo `PlayerPed*` es una sección con banner dentro de ellos, en el mismo orden y espacios de nombres. El enlace nativo extrae `Update`, `Adjust` e `InputSelection` de `CPlayerPed.obj` como secciones COMDAT ([NativeBindingDesign.md](NativeBindingDesign.md)).

La validación se repite tras cambiar las fuentes. [cpp-split-revalidation.json](evidence/cpp-split-revalidation.json) (`revalidate_cpp_split.py`) rehace los bancos aislados de CPlayerPed y CPed con los mismos recuentos que la evidencia original, y fija los hashes de `CPlayerPed.h/.cpp`, `CPed.h/.cpp` y **`core/X87.h/.cpp`**: un cambio en X87 también invalida la evidencia. `run.ps1` y `run-native.ps1` registran igualmente X87 en los resúmenes del juego (12 operaciones, 768 comparaciones; `Update`, 32 llamadas originales y 64 del clon, vtable restaurada). La evidencia original no se reescribe: `HookRegistry/generate.py` y `register_results.py` aceptan la revalidación solo si los hashes actuales coinciden. Los bancos de las sustituciones van aparte: [reversing/Hooks](../Hooks/README.md).

## Objetivo: C++ sin ensamblador

**No queda ensamblador en línea en `source/`.** `Update`, `Adjust` e `InputSelection` (`player_input::Select`) están escritas en C++ en `CPlayerPed.cpp`. Sus bytes compilados **cambiaron** (2094, 382 y 1540 bytes) y el enlace nativo se volvió a fijar. Los tres bancos comparan contra los bytes originales con los recuentos anteriores más una fase aleatoria (400.000, 2.000.000 y 1.500.000 casos; NaN con distinta carga y dependencias que cambian el estado), sin diferencias; Update pasó además las pruebas en el juego. En `Update` los locales pasados por dirección se comparan por contenido y las salidas que el original no calcula se entregan a cero. Las dos operaciones x87 que C++ no expresa van como dependencias: `x87::Load` (FLD) y `x87::Greater` (FCOMIP, `core/X87Compare.cpp` con `/arch:SSE`).

## Notas sobre el estado actual

- Los documentos por tema dicen «no se instaló reemplazo» sobre sus propios bancos. Hoy existen sitios de sustitución, todos apagados y sin probar jugando; cinco no son instalables (`UpdateIsolated`, `AdjustValueIsolated`, `SelectInputIsolated`, `ActInRangeIsolated`, `RequestActionIsolated`). Ver [Hooks.md](../../docs/Hooks.md).
- El ensamblador que queda está fuera de `source/`: varios bancos lo usan para llamar a los cuerpos originales.
- Los generadores `*_asm.py` están desactivados porque sobrescribirían fuentes ya convertidas a C++.
- Prioridad acordada: seguir con clases pequeñas que tengan funciones confirmadas, empezando por las más baratas. Los pendientes no virtuales de CPed quedan aplazados.
