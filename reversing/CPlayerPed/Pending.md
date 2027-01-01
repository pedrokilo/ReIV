# CPlayerPed: funciones pendientes

Referencia: GTAIV.exe 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c` (verificado en la copia de pruebas). Cuenta actual: **104 de 104 destinos conocidos de CPlayerPed** y **CPed 105 de 111** (81 de 81 ranuras de vtable) según [ReversedClasses.md](../../docs/ReversedClasses.md); el total incluye funciones conocidas solo por nombre ([detalle](../CPed/README.md)). Ninguna de las dos clases se declara completa: faltan los no virtuales ([Inventory_CPed.md](../../docs/MemoryMap/Inventory_CPed.md)).

## Plan de lotes

1. **Hecho** (20): cuerpos pequeños o autocontenidos; `check-inherited-slots.cpp`, `evidence/inherited-slots-validation.json`.
2. **Hecho** (14): reenvíos y cuerpos cortos.
3. **Hecho** (11): cuerpos medianos. Lotes 2 y 3: [check-virtual-slots.cpp](../CPed/check-virtual-slots.cpp), `../CPed/evidence/virtual-slots-validation.json`.
4. **Hecho** (13): `9E1B70` (slot 34, heredado) y 12 slots pequeños de CPed que CPlayerPed redefine (slots 0, 14, 47, 48, 60–63, 73, 75–77); [check-small-slots.cpp](../CPed/check-small-slots.cpp), `../CPed/evidence/small-slots-validation.json`.
5. Cuerpos grandes: inventario de campos y globales propio para cada uno.
   - **Hecho** (4, con relajaciones aprobadas): `9E1960` (slot 4), `8A3B30` (35), `8A5060` (39) y `8A6780` (42).
   - **Hecho** (4): `89ED00` (slot 3), `9E9E10` (slot 5), `9E06C0` (slot 26) y `8AADC0` (slot 29, que CPlayerPed redefine; solo cuenta para CPed). [check-large-slots.cpp](../CPed/check-large-slots.cpp), `../CPed/evidence/large-slots-validation.json`: 208.896 comparaciones, sin ignorar ni normalizar nada.
   - **Hecho** (4, con relajaciones aprobadas): `9E0BD0` (slot 27), `8A8CC0` (31), `8A7D70` (65) y `8AC540` (70).
   - **Hecho** (2, con relajaciones aprobadas): `8A8340` (slot 51) y `8A15E0` (slot 58).

## Slots 51 y 58

`8A8340` y `8A15E0`, con las dos relajaciones aprobadas para todas las restantes. [check-ground-slots.cpp](../CPed/check-ground-slots.cpp), `../CPed/evidence/ground-slots-validation.json`: 294.912 comparaciones, con mutaciones detectadas.

1. **Bytes que el original nunca calcula** (no se comparan; la reconstrucción entrega cero y se comprueba): cuartas componentes de vectores locales que reciben sus dependencias.
2. **Variables locales pasadas por dirección**: se compara el contenido.

No están probados dentro del juego. Se pueden sustituir o no por separado: [docs/Hooks.md](../../docs/Hooks.md).

## Slots 27, 31, 65 y 70: las dos relajaciones aprobadas

`9E0BD0`, `8A8CC0`, `8A7D70` y `8AC540`, con las dos relajaciones que el usuario aprobó para todas las funciones restantes. [check-final-slots.cpp](../CPed/check-final-slots.cpp), `../CPed/evidence/final-slots-validation.json`: 393.216 comparaciones, con mutaciones detectadas. `5BE050`, `513430` y los auxiliares de buffer `5D3xxx` se ejecutan como código original en ambos lados.

1. **Bytes que el original nunca calcula**: no se comparan; la reconstrucción entrega cero (se comprueba).
   - Slot 27: `salida+0x0C` y `salida+0x1C`.
   - Slot 31: cuarto float del vector que reciben `924D90` y la virtual `+0x08`.
   - Slot 70: cuarta columna de la matriz que recibe la virtual `+0x04` y cuarto float del vector que recibe `A47750`.
   - Slot 65: 3 bytes altos del indicador que recibe `8A2980` (resto de registro, no de pila; el usuario aprobó expresamente no compararlos, solo en `8A7D70`) y, solo si el argumento de fotograma no es cero, del dword que recibe `89D3A0`.
2. **Variables locales pasadas por dirección**: se compara el contenido. Vectores y matriz anteriores y el buffer de `0xCC4` bytes que recibe `5D36C0` (slot 65), entero.

No están probados dentro del juego. Su enlace nativo está en los hooks ([docs/Hooks.md](../../docs/Hooks.md)).

## Slots 4, 35, 39 y 42: dos relajaciones aprobadas

Aprobadas primero para estos cuatro (`9E1960`, `8A3B30`, `8A5060`, `8A6780`) y después para todas las funciones restantes. [check-residue-slots.cpp](../CPed/check-residue-slots.cpp), `../CPed/evidence/residue-slots-validation.json`: 319.488 comparaciones.

1. **Residuo de pila que el original nunca calcula**: no se compara; la reconstrucción debe entregar cero en esos bytes (se comprueba).
   - Slot 39, solo en la rama que mezcla dos posiciones: `salida+0x0C` (4 bytes).
   - Slot 35, solo los 3 bytes altos de: argumento 5 de `7C2B00`, 3 de `7C30E0`, 6 y 8 de `7C2BF0`, 7 de `7C2D50`, y 5 de `7C2D50` únicamente en la rama directa (argumentos contados desde 0). En la otra rama esos 3 bytes sí salen de `[[+34]+4]` y se comparan.
2. **Direcciones de variables locales**: se compara el contenido, no la dirección.
   - Slot 4: los cuatro dwords apuntados por los argumentos de `9E0090`.
   - Slot 42: los tres floats del vector que recibe `6AC410` (la reconstrucción pone cero en un cuarto que el original no calcula y no se compara).

Todo lo demás (memoria, llamadas y argumentos, retorno, estado x87 y MXCSR) se compara exacto. No están probados dentro del juego. El slot 35 no lee su cuarto argumento.

## Lo que no cubre el banco del lote 5

- En el slot 3, `0x506C80` no está reconstruido: el cuerpo nuevo lo llama por dependencia, y en el banco es la copia original con sus auxiliares.
- `0x441ED0`, `0x5090F0`, `0x5171A0`, `0x535080`, `0x9E77F0` y `0x9E9440` están reconstruidos como auxiliares internos de `CPed.cpp`; se validan solo a través de sus llamadores y no se cuentan ni registran aparte.
- Seno, coseno y arcocoseno del CRT son sustitutos deterministas. No se prueban rectángulos con NaN o +infinito en un límite inferior de la slot 5 (el original recorrería unas 2^31 celdas), ni la clase 0 o mayor que 8 de la lista por sectores (el original falla).

## Dónde están los cuerpos heredados

Los de CPlayerPed y los demás de CPed están en `source/game/Peds/CPed.h/.cpp` (clase `CPed`, dependencias en `PedSlotDependencies`). El catálogo registra los heredados para los dos propietarios (`CPed` y `CPlayerPed`; los 12 slots pequeños redefinidos, solo para `CPed`): cada clase cuenta el destino una vez y el total global de destinos únicos no lo duplica (el total de entradas es por propietario y RVA).

Diferencias no comparables o no reproducidas respecto al original:

- Slots 1 y 54: la cuarta componente de la matriz o vector local es residuo de pila indefinido en el original; aquí es cero y el banco no la compara.
- Slots 1, 15 y 54: el callee recibe la dirección de una copia local; el banco compara su contenido, no la dirección.
- Ningún cuerpo de estos lotes está probado dentro del juego. Los enlaces nativos están en los hooks ([docs/Hooks.md](../../docs/Hooks.md)), apagados por defecto.

## No virtuales cercanos sin atribución demostrada (fuera de la cuenta de 101)

Entradas de Ghidra en `0x9BE000`–`0x9C33FF` que no figuran como reconstruidas en el catálogo. La cercanía no demuestra pertenencia. Muchas son de otras clases (por ejemplo, acceden a offsets mayores que el bloque de pool `0xF00` u operan sobre un gestor en `+0x44`). Requieren analizar llamadores antes de contarlas.

- Auxiliares conocidos, no métodos del jugador: `9BEE90`, `9BF360`, `9C0A70`; `9C1300` (ya reconstruido como auxiliar de `+E7C`).
- No son métodos del ped: `9C2680`, `9C2960` y `9C3090`. Sus llamadores les pasan en ECX el puntero guardado en `+0x224` del ped (los 4 de `9C2680`, el único de `9C2960` y los revisados de `9C3090`), y acceden a `+0x40`..`+0x2E0` de ese objeto. plugin_IV nombra `9C3090` como `CPedIntelligence::IsSwimming` (no validado). `8A3990` llama igual a `9C31D0` (sigue en la lista sin adjudicar).
- Dependencias sin reconstruir de cuerpos ya migrados: `9BF0D0`, `9BF390`, `9BF420`, `9C03E0`, `9C0660`, `9C07A0`, `9C2720`.
- `9BFCC0` y `9BFD20` (`+228`) ya están reconstruidos: sus llamadores les pasan en ECX `CPlayerInfo+0x58C`.
- `9BFAF0` ya está reconstruido ([check-routines.cpp](../CPed/check-routines.cpp)).
- Sin adjudicar (55), VA/bytes: `9BE0A0`/33, `9BE0D0`/246, `9BE1D0`/170, `9BE280`/488, `9BE470`/33, `9BE4A0`/27, `9BEF90`/223, `9BF710`/557, `9BF940`/431, `9BFED0`/1132, `9C0340`/156, `9C2290`/36, `9C22C0`/13, `9C22D0`/13, `9C22E0`/13, `9C22F0`/17, `9C2310`/17, `9C2330`/283, `9C2450`/75, `9C24B0`/33, `9C24E0`/58, `9C2520`/18, `9C2580`/23, `9C25A0`/23, `9C25C0`/23, `9C25E0`/52, `9C2620`/14, `9C2630`/14, `9C2640`/57, `9C26C0`/92, `9C28B0`/123, `9C2930`/33, `9C29E0`/115, `9C2A60`/61, `9C2AA0`/104, `9C2B10`/111, `9C2B80`/45, `9C2BB0`/30, `9C2BD0`/41, `9C2C00`/250, `9C2D00`/5, `9C2D10`/62, `9C2D50`/59, `9C2DD0`/51, `9C2E10`/28, `9C2E30`/73, `9C2E80`/333, `9C2E94`/313, `9C2FD0`/108, `9C3040`/67, `9C30C0`/67, `9C3110`/67, `9C3160`/112, `9C31D0`/142, `9C3260`/612.
