# Inventario de funciones de CPed y CPlayerPed

Generado por `tools/ReIV.Tools/ClassInventory.cs` (análisis estático, capstone). No editar a mano.
Binario: GTAIV.exe 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c` (comprobado al generar). Detalle: [inventory_cped.csv](inventory_cped.csv).

**No es un inventario demostrablemente completo.** Las funciones expandidas en línea no existen como direcciones y no se pueden listar; las alcanzadas solo por llamadas indirectas o punteros, o con un receptor que el análisis no sigue, pueden faltar. Solo los slots de vtable son exhaustivos.

## Recuento (filas = destinos distintos por clase)

Las filas `virtual_heredado` de CPlayerPed repiten direcciones ya listadas en CPed o en sus bases: no sumar las dos tablas.

### CPed

| Categoría | confirmado | probable | candidato | rechazado | total |
| --- | ---: | ---: | ---: | ---: | ---: |
| ctor_dtor | 3 | 0 | 0 | 0 | 3 |
| libre_o_estatica_con_ped | 0 | 0 | 8 | 0 | 8 |
| no_virtual | 50 | 49 | 108 | 126 | 333 |
| sin_this | 0 | 0 | 1 | 41 | 42 |
| virtual_heredado | 29 | 0 | 0 | 0 | 29 |
| virtual_nuevo | 5 | 0 | 0 | 0 | 5 |
| virtual_redefinido | 36 | 2 | 0 | 0 | 38 |
| **total** | 123 | 51 | 117 | 167 | 458 |

Slots de vtable: 81.

### CPlayerPed

| Categoría | confirmado | probable | candidato | rechazado | total |
| --- | ---: | ---: | ---: | ---: | ---: |
| ctor_dtor | 2 | 0 | 0 | 0 | 2 |
| no_virtual | 12 | 4 | 74 | 11 | 101 |
| sin_this | 0 | 0 | 0 | 7 | 7 |
| virtual_heredado | 59 | 0 | 0 | 0 | 59 |
| virtual_nuevo | 1 | 0 | 0 | 0 | 1 |
| virtual_redefinido | 15 | 2 | 0 | 0 | 17 |
| **total** | 89 | 6 | 74 | 18 | 187 |

Slots de vtable: 82.

## Criterios

- **confirmado**: slot de la vtable RTTI de la clase; escritor de su vtable sobre `this`; o no virtual que recibe en ECX el puntero del ped directamente (método seguro o getter del jugador) y accede a campos en `+0x210`..`+0xEFF`.
- **probable**: receptor propagado pero sin campos exclusivos del ped, por cadena indirecta, o slot propio cuya dirección comparten tablas ajenas.
- **candidato**: indicio sin prueba (cercanía, SDK, evidencia contradictoria, ped pasado por pila).
- **rechazado**: evaluado y descartado, con motivo en la columna `evidence`.
- El límite `+0x210` es el `sizeof(CPhysical)` de IV-SDK, coherente con el primer campo que inicia el constructor de CPed; no está demostrado. Los nombres de SDK no están validados. No se inventan nombres.
- La clase asignada a un no virtual indica el nivel de la evidencia, no dónde lo declaró el código original.

Rangos usados como indicio de cercanía: CPed `0x89B000`–`0x8AD000`, CPlayerPed `0x9BE000`–`0x9C4000`.

## Sin resolver

- 191 candidatos por revisar a mano.
- 988 funciones fuera de esos rangos usan ECX y acceden a desplazamientos compatibles con un ped sin receptor probado. La mayoría serán de otras clases; no están en el CSV.
- 21 métodos semilla contienen llamadas o saltos indirectos cuyos destinos no se siguen.
- No se siguen punteros a ped obtenidos de campos, del pool, de `dynamic_cast` o de argumentos; solo `this`, el getter `0x817F40` y `PlayerInfo+0x58C`.
- El seguimiento de pila es aproximado (llamadas indirectas y marcos alineados); puede perder o, raramente, atribuir mal un receptor.
- El pliegue de cuerpos idénticos (COMDAT) impide atribuir una dirección compartida a una sola clase.

## Referencias a las vtables en .text

- CPed en 0x8ABF2B
- CPed en 0x8AC1EE
- CPed en 0xBC8887
- CPlayerPed en 0x9C1932
- CPlayerPed en 0x9C1E6D
