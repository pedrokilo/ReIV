# CPlayerPed: funciones pendientes

Referencia: GTAIV.exe 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c` (verificado en la copia de pruebas). Cuenta actual: **62 de 101 destinos conocidos; 39 pendientes**. El inventario no es exhaustivo.

## Slots de la vtable `0x00D819C4` pendientes

Los 39 son **heredados**: CPed (vtable del RTTI) apunta a la misma dirección en el mismo slot. Ninguno es un método propio de CPlayerPed; se cuentan para la clase porque están en su tabla. "Desde" es la primera clase de la cadena RTTI con ese destino (no prueba la clase que lo declara). El tamaño es el recorrido de flujo con capstone, sin tablas de datos. Los nombres de IV-SDK son candidatos por número de slot, no validados.

| Lote | VA | Slots | Bytes | Desde | Nombre SDK candidato | Dependencias |
| ---: | --- | --- | ---: | --- | --- | --- |
| 2 | `447BA0` | 13 | 10 | CPed | — | `8A33F0` |
| 2 | `89C520` | 16 | 61 | CPed | — | `9E7CF0`, `9E3110`, `8DB8B0` |
| 2 | `89C5A0` | 17 | 5 | CPed | — | `9E6A80` |
| 2 | `89D360` | 32 | 57 | CPed | — | `AA7D70`, `AA7E00`, `AA7DA0` |
| 2 | `8A3EC0` | 38 | 8 | CPed | — | `89D8F0` |
| 2 | `8A9070` | 69 | 116 | CPed | — | `8A4730`, `A4A320`, `686AD0` |
| 2 | `8AAC30` | 44 | 32 | CPed | — | `8A6910`, `A486E0` |
| 2 | `9BE780` | 72 | 5 | CPed | — | `8A08A0` |
| 2 | `9E0410` | 7 | 47 | CDynamicEntity | — | `A4C560`, `A40220`; 2 globales |
| 2 | `9E0440` | 8 | 67 | CDynamicEntity | — | `A4C560`, `A41600`; 1 globales |
| 2 | `9E05C0` | 20 | 79 | CDynamicEntity | — | `7D6880`, `9E8390`; 1 indirectas |
| 2 | `9E0610` | 23 | 71 | CDynamicEntity | — | `7D6880`, `9E8490`; 1 indirectas |
| 2 | `9E69E0` | 15 | 39 | CEntity | — | `98AA80`; 1 indirectas |
| 2 | `A48550` | 68 | 80 | CPhysical | — | `89E0E0`, `9E6580` |
| 3 | `89C100` | 43 | 255 | CPed | — | `5171A0`, `9E7080`, `69C760`, `5D35A0`, `69AE50`, `699F90` (+1); 5 indirectas; 1 globales |
| 3 | `89C200` | 46 | 186 | CPed | — | `9E7140`; 1 indirectas |
| 3 | `89EFE0` | 57 | 106 | CPed | — | `A48A40`, `89C2C0`; 2 globales |
| 3 | `89F050` | 45 | 237 | CPed | — | `A48770`, `89C2C0`; 1 globales |
| 3 | `8A3250` | 54 | 320 | CPed | — | `89C890`, `A4B8D0`, `4D9100`; 5 indirectas |
| 3 | `8A3850` | 33 | 315 | CPed | — | `444370`, `A66860`, `9C3090`, `9C2680`, `9DFF40`, `952250`; 4 indirectas; 7 globales |
| 3 | `9E04D0` | 21 | 228 | CDynamicEntity | — | `9E8280`; 1 indirectas |
| 3 | `9E18A0` | 18 | 94 | CDynamicEntity | — | `9E6A10`, `53BDA0`, `9EBE30`, `59A640`, `CBA1F0` |
| 3 | `9E1ED0` | 6 | 145 | CDynamicEntity | — | `C79660`, `9EA680`; 2 globales |
| 3 | `A48EB0` | 1 | 229 | CPhysical | CEntity::Teleport | `89BA00`, `89E6B0`, `9EAF60`; 1 indirectas; 1 globales |
| 3 | `A49650` | 64 | 130 | CPhysical | — | `9E7080`, `A47AE0`; 1 indirectas |
| 4 | `89ED00` | 3 | 724 | CPed | — | `D112E3`, `D1112B`, `441ED0`, `506C80`, `5171A0`, `9E7080` (+2); 4 indirectas; 3 globales |
| 4 | `8A15E0` | 58 | 2664 | CPed | — | `89E930`, `8A09E0`, `9E6580`, `8A13B0`, `69A800`, `9E86F0` (+10); 7 indirectas; 23 globales |
| 4 | `8A3B30` | 35 | 907 | CPed | CEntity::PreRender | `426AB0`, `444370`, `7BDD80`, `4479A0`, `447A20`, `7C2B00` (+5); 3 indirectas; 3 globales |
| 4 | `8A5060` | 39 | 298 | CPed | — | `447A60`; 2 indirectas; 3 globales |
| 4 | `8A6780` | 42 | 396 | CPed | — | `96D520`, `C70E60`, `686A20`, `686AD0`, `89C350`, `4011D0` (+7); 2 indirectas; 5 globales |
| 4 | `8A7D70` | 65 | 1481 | CPed | — | `89BF80`, `D0CDB8`, `89EA80`, `5B1C30`, `8A7890`, `8A28B0` (+20); 11 indirectas; 11 globales |
| 4 | `8A8340` | 51 | 2429 | CPed | — | `9E14A0`, `9DFED0`, `A4BCF0`, `5171A0`, `959A20`, `89C390` (+5); 4 indirectas; 36 globales |
| 4 | `8A8CC0` | 31 | 880 | CPed | — | `9C4DF0`, `923A20`, `924D90`, `8A6910`, `89C390`, `9E6580` (+12); 9 indirectas; 2 globales |
| 4 | `8AC540` | 70 | 1160 | CPed | — | `A4A890`, `8AB200`, `462F90`, `8AAC50`, `9EA460`, `9E9440` (+12); 3 indirectas; 6 globales |
| 4 | `9E06C0` | 26 | 1287 | CDynamicEntity | — | `9E77F0`; 1 indirectas; 3 globales |
| 4 | `9E0BD0` | 27 | 1469 | CDynamicEntity | — | `9E9440`; 1 indirectas; 5 globales |
| 4 | `9E1960` | 4 | 424 | CDynamicEntity | — | `9E0090`, `96D520`, `9E6D80`; tabla de saltos; 4 globales |
| 4 | `9E1B70` | 34 | 380 | CDynamicEntity | — | `7955D0`, `9EFB80`; 9 indirectas; 7 globales |
| 4 | `9E9E10` | 5 | 1482 | CEntity | — | `96D520`, `5090F0`; tabla de saltos; 15 globales |

## Plan de lotes

1. **Hecho** (20): cuerpos pequeños o autocontenidos; `check-inherited-slots.cpp`, `evidence/inherited-slots-validation.json`.
2. Reenvíos y cuerpos cortos con dependencias directas (14). Cada dependencia se declara como callback y el banco la sustituye. Verificar antes la limpieza de pila y el retorno de cada callee.
3. Cuerpos medianos (11): varias dependencias o llamadas virtuales; fixtures de objetos relacionados.
4. Cuerpos grandes (14): inventario de campos y globales propio para cada uno; uno o dos por tanda.

## No virtuales cercanos sin atribución demostrada (fuera de la cuenta de 101)

Entradas de Ghidra en `0x9BE000`–`0x9C33FF` que no figuran como reconstruidas en el catálogo. La cercanía no demuestra pertenencia. Muchas son de otras clases (por ejemplo, acceden a offsets mayores que el bloque de pool `0xF00` u operan sobre un gestor en `+0x44`). Requieren analizar llamadores antes de contarlas.

- Auxiliares conocidos, no métodos del jugador: `9BEE90`, `9BF360`, `9C0A70`; `9C1300` (ya reconstruido como auxiliar de `+E7C`).
- Atribuidos a CPed por sus llamadores: `9C2680`, `9C2960`, `9C3090`.
- Dependencias sin reconstruir de cuerpos ya migrados: `9BF0D0`, `9BF390`, `9BF420`, `9C03E0`, `9C0660`, `9C07A0`, `9C2720`.
- Candidatos prioritarios por usar campos del ped desde ECX (receptor sin probar): `9BFCC0`, `9BFD20` (`+228`).
- Sin adjudicar (56), VA/bytes: `9BE0A0`/33, `9BE0D0`/246, `9BE1D0`/170, `9BE280`/488, `9BE470`/33, `9BE4A0`/27, `9BEF90`/223, `9BF710`/557, `9BF940`/431, `9BFAF0`/454, `9BFED0`/1132, `9C0340`/156, `9C2290`/36, `9C22C0`/13, `9C22D0`/13, `9C22E0`/13, `9C22F0`/17, `9C2310`/17, `9C2330`/283, `9C2450`/75, `9C24B0`/33, `9C24E0`/58, `9C2520`/18, `9C2580`/23, `9C25A0`/23, `9C25C0`/23, `9C25E0`/52, `9C2620`/14, `9C2630`/14, `9C2640`/57, `9C26C0`/92, `9C28B0`/123, `9C2930`/33, `9C29E0`/115, `9C2A60`/61, `9C2AA0`/104, `9C2B10`/111, `9C2B80`/45, `9C2BB0`/30, `9C2BD0`/41, `9C2C00`/250, `9C2D00`/5, `9C2D10`/62, `9C2D50`/59, `9C2DD0`/51, `9C2E10`/28, `9C2E30`/73, `9C2E80`/333, `9C2E94`/313, `9C2FD0`/108, `9C3040`/67, `9C30C0`/67, `9C3110`/67, `9C3160`/112, `9C31D0`/142, `9C3260`/612.
