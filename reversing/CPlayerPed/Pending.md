# CPlayerPed: funciones pendientes

Referencia: GTAIV.exe 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c` (verificado en la copia de pruebas). Cuenta actual: **95 de 101 destinos conocidos; 6 pendientes** (todos grandes). CPed: **66 de 81**; como destinos de su vtable le faltan esos mismos 6. El inventario no es exhaustivo.

## Slots de la vtable `0x00D819C4` pendientes

Los 6 son **heredados**: CPed (vtable del RTTI) apunta a la misma dirección en el mismo slot. Ninguno es un método propio de CPlayerPed; se cuentan para la clase porque están en su tabla. "Desde" es la primera clase de la cadena RTTI con ese destino (no prueba la clase que lo declara). El tamaño es el recorrido de flujo con capstone, sin tablas de datos. Los nombres de IV-SDK son candidatos por número de slot, no validados.

| Lote | VA | Slots | Bytes | Desde | Nombre SDK candidato | Dependencias |
| ---: | --- | --- | ---: | --- | --- | --- |
| 4 | `8A15E0` | 58 | 2664 | CPed | — | `89E930`, `8A09E0`, `9E6580`, `8A13B0`, `69A800`, `9E86F0` (+10); 7 indirectas; 23 globales |
| 4 | `8A7D70` | 65 | 1481 | CPed | — | `89BF80`, `D0CDB8`, `89EA80`, `5B1C30`, `8A7890`, `8A28B0` (+20); 11 indirectas; 11 globales |
| 4 | `8A8340` | 51 | 2429 | CPed | — | `9E14A0`, `9DFED0`, `A4BCF0`, `5171A0`, `959A20`, `89C390` (+5); 4 indirectas; 36 globales |
| 4 | `8A8CC0` | 31 | 880 | CPed | — | `9C4DF0`, `923A20`, `924D90`, `8A6910`, `89C390`, `9E6580` (+12); 9 indirectas; 2 globales |
| 4 | `8AC540` | 70 | 1160 | CPed | — | `A4A890`, `8AB200`, `462F90`, `8AAC50`, `9EA460`, `9E9440` (+12); 3 indirectas; 6 globales |
| 4 | `9E0BD0` | 27 | 1469 | CDynamicEntity | — | `9E9440`; 1 indirectas; 5 globales |

## Plan de lotes

1. **Hecho** (20): cuerpos pequeños o autocontenidos; `check-inherited-slots.cpp`, `evidence/inherited-slots-validation.json`.
2. **Hecho** (14): reenvíos y cuerpos cortos.
3. **Hecho** (11): cuerpos medianos. Lotes 2 y 3: [check-virtual-slots.cpp](../CPed/check-virtual-slots.cpp), `../CPed/evidence/virtual-slots-validation.json`.
4. **Hecho** (13): `9E1B70` (slot 34, heredado) y 12 slots pequeños de CPed que CPlayerPed redefine (slots 0, 14, 47, 48, 60–63, 73, 75–77); [check-small-slots.cpp](../CPed/check-small-slots.cpp), `../CPed/evidence/small-slots-validation.json`.
5. Cuerpos grandes: inventario de campos y globales propio para cada uno.
   - **Hecho** (4, con relajaciones aprobadas): `9E1960` (slot 4), `8A3B30` (35), `8A5060` (39) y `8A6780` (42).
   - **Hecho** (4): `89ED00` (slot 3), `9E9E10` (slot 5), `9E06C0` (slot 26) y `8AADC0` (slot 29, que CPlayerPed redefine; solo cuenta para CPed). [check-large-slots.cpp](../CPed/check-large-slots.cpp), `../CPed/evidence/large-slots-validation.json`: 208.896 comparaciones, sin ignorar ni normalizar nada.

## Estado de los 6 restantes

| VA | Slot | Estado |
| --- | ---: | --- |
| `9E0BD0` | 27 | Sin coincidencia estricta: ver abajo. |
| `8A15E0` | 58 | No intentado. |
| `8A7D70` | 65 | No intentado. |
| `8A8340` | 51 | No intentado. |
| `8A8CC0` | 31 | No intentado. |
| `8AC540` | 70 | No intentado. |

Los cinco no intentados pasan direcciones de variables locales a sus dependencias. Para validarlos sin relajación hay que ejecutar esas dependencias como código original en ambos lados (como `0x506C80` en el slot 3) si son autocontenidas; si no lo son, haría falta aprobar que se compare el contenido apuntado en lugar de la dirección. No se ha determinado cuál de los dos casos es cada uno.

## Sin coincidencia estricta posible con el banco actual

Requieren que se apruebe una relajación concreta; no se han registrado.

- `9E0BD0` (slot 27): escribe en `salida+0x0C` y `salida+0x1C` los valores de `[esp+0x1C]` y `[esp+0x2C]`, que la función nunca inicializa (residuo de pila). Relajación necesaria: no comparar esos dos dwords. Por lectura estática; no hay código ni banco.

## Slots 4, 35, 39 y 42: dos relajaciones aprobadas

Aprobadas por el usuario solo para estos cuatro (`9E1960`, `8A3B30`, `8A5060`, `8A6780`); ningún otro banco cambia. [check-residue-slots.cpp](../CPed/check-residue-slots.cpp), `../CPed/evidence/residue-slots-validation.json`: 319.488 comparaciones.

1. **Residuo de pila que el original nunca calcula**: no se compara; la reconstrucción debe entregar cero en esos bytes (se comprueba).
   - Slot 39, solo en la rama que mezcla dos posiciones: `salida+0x0C` (4 bytes).
   - Slot 35, solo los 3 bytes altos de: argumento 5 de `7C2B00`, 3 de `7C30E0`, 6 y 8 de `7C2BF0`, 7 de `7C2D50`, y 5 de `7C2D50` únicamente en la rama directa (argumentos contados desde 0). En la otra rama esos 3 bytes sí salen de `[[+34]+4]` y se comparan.
2. **Direcciones de variables locales**: se compara el contenido, no la dirección.
   - Slot 4: los cuatro dwords apuntados por los argumentos de `9E0090`.
   - Slot 42: los tres floats del vector que recibe `6AC410` (la reconstrucción pone cero en un cuarto que el original no calcula y no se compara).

Todo lo demás (memoria, llamadas y argumentos, retorno, estado x87 y MXCSR) se compara exacto. No están probados dentro del juego ni tienen ABI nativa. El slot 35 no lee su cuarto argumento.

## Lo que no cubre el banco del lote 5

- En el slot 3, `0x506C80` no está reconstruido: el cuerpo nuevo lo llama por dependencia, y en el banco es la copia original con sus auxiliares.
- `0x441ED0`, `0x5090F0`, `0x5171A0`, `0x535080`, `0x9E77F0` y `0x9E9440` están reconstruidos como auxiliares internos de `CPed.cpp`; se validan solo a través de sus llamadores y no se cuentan ni registran aparte.
- Seno, coseno y arcocoseno del CRT son sustitutos deterministas. No se prueban rectángulos con NaN o +infinito en un límite inferior de la slot 5 (el original recorrería unas 2^31 celdas), ni la clase 0 o mayor que 8 de la lista por sectores (el original falla).

## Dónde están los cuerpos heredados

Los de CPlayerPed y los demás de CPed están en `source/game/Peds/CPed.h/.cpp` (clase `CPed`, dependencias en `PedSlotDependencies`). El catálogo registra los heredados para los dos propietarios (`CPed` y `CPlayerPed`; los 12 slots pequeños redefinidos, solo para `CPed`): cada clase cuenta el destino una vez y el total global de destinos únicos no lo duplica (el total de entradas es por propietario y RVA).

Diferencias no comparables o no reproducidas respecto al original:

- Slots 1 y 54: la cuarta componente de la matriz o vector local es residuo de pila indefinido en el original; aquí es cero y el banco no la compara.
- Slots 1, 15 y 54: el callee recibe la dirección de una copia local; el banco compara su contenido, no la dirección.
- Ningún cuerpo de estos lotes está probado dentro del juego ni tiene ABI nativa.

## No virtuales cercanos sin atribución demostrada (fuera de la cuenta de 101)

Entradas de Ghidra en `0x9BE000`–`0x9C33FF` que no figuran como reconstruidas en el catálogo. La cercanía no demuestra pertenencia. Muchas son de otras clases (por ejemplo, acceden a offsets mayores que el bloque de pool `0xF00` u operan sobre un gestor en `+0x44`). Requieren analizar llamadores antes de contarlas.

- Auxiliares conocidos, no métodos del jugador: `9BEE90`, `9BF360`, `9C0A70`; `9C1300` (ya reconstruido como auxiliar de `+E7C`).
- No son métodos del ped: `9C2680`, `9C2960` y `9C3090`. Sus llamadores les pasan en ECX el puntero guardado en `+0x224` del ped (los 4 de `9C2680`, el único de `9C2960` y los revisados de `9C3090`), y acceden a `+0x40`..`+0x2E0` de ese objeto. plugin_IV nombra `9C3090` como `CPedIntelligence::IsSwimming` (no validado). `8A3990` llama igual a `9C31D0` (sigue en la lista sin adjudicar).
- Dependencias sin reconstruir de cuerpos ya migrados: `9BF0D0`, `9BF390`, `9BF420`, `9C03E0`, `9C0660`, `9C07A0`, `9C2720`.
- Candidatos prioritarios por usar campos del ped desde ECX (receptor sin probar): `9BFCC0`, `9BFD20` (`+228`).
- Sin adjudicar (56), VA/bytes: `9BE0A0`/33, `9BE0D0`/246, `9BE1D0`/170, `9BE280`/488, `9BE470`/33, `9BE4A0`/27, `9BEF90`/223, `9BF710`/557, `9BF940`/431, `9BFAF0`/454, `9BFED0`/1132, `9C0340`/156, `9C2290`/36, `9C22C0`/13, `9C22D0`/13, `9C22E0`/13, `9C22F0`/17, `9C2310`/17, `9C2330`/283, `9C2450`/75, `9C24B0`/33, `9C24E0`/58, `9C2520`/18, `9C2580`/23, `9C25A0`/23, `9C25C0`/23, `9C25E0`/52, `9C2620`/14, `9C2630`/14, `9C2640`/57, `9C26C0`/92, `9C28B0`/123, `9C2930`/33, `9C29E0`/115, `9C2A60`/61, `9C2AA0`/104, `9C2B10`/111, `9C2B80`/45, `9C2BB0`/30, `9C2BD0`/41, `9C2C00`/250, `9C2D00`/5, `9C2D10`/62, `9C2D50`/59, `9C2DD0`/51, `9C2E10`/28, `9C2E30`/73, `9C2E80`/333, `9C2E94`/313, `9C2FD0`/108, `9C3040`/67, `9C30C0`/67, `9C3110`/67, `9C3160`/112, `9C31D0`/142, `9C3260`/612.
