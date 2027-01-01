# CPed: reconstrucción parcial

Estado según [docs/ReversedClasses.md](../../docs/ReversedClasses.md): **98 de 104** destinos conocidos y **81 de 81** ranuras de vtable. Las ranuras las cubren 72 destinos distintos, todos reconstruidos; los comparten varias ranuras (`447B90`: 52 y 53; `549100`: 49 y 50; `550FF0`: 37 y 78–80; `5FDCD0`: 9–11, 36 y 74). Los otros 26 reconstruidos son métodos no virtuales. En el total cuentan además las funciones conocidas solo por nombre (SDK, patrones): de ahí los 6 pendientes del informe.

**La clase no se declara completa:** quedan métodos no virtuales ([Inventory_CPed.md](../../docs/MemoryMap/Inventory_CPed.md)), igual que layout, herencia y dependencias externas.

Código: `source/game/Peds/CPed.h/.cpp`. [CPlayerPed](../CPlayerPed/README.md) hereda parte de estos cuerpos.

## Bancos

Comparan el cuerpo original completo con la reconstrucción, con dependencias simuladas. No prueban el comportamiento dentro del juego.

| Banco | Slots | Relajaciones |
|---|---|---|
| `check-virtual-slots.cpp` | lotes 2 y 3 | cuarta componente residual y direcciones de copias locales (slots 1, 15, 54) |
| `check-small-slots.cpp` | slots pequeños y 34 | ver el banco |
| `check-large-slots.cpp` | 3, 5, 26, 29 | ninguna |
| `check-residue-slots.cpp` | 4, 35, 39, 42 | aprobadas |
| `check-final-slots.cpp` | 27, 31, 65, 70 | aprobadas |
| `check-ground-slots.cpp` | 51, 58 | aprobadas |
| `check-methods.cpp` (`run-methods.ps1`) | 26 no virtuales y `CPlayerPed` `9BFCC0`/`9BFD20` | ninguna; una mutación por función |

Las relajaciones aprobadas por el usuario son no comparar bytes que el original nunca calcula (la reconstrucción entrega cero) y comparar las variables locales por contenido y no por dirección; en `8A7D70`, además, 3 bytes de registro. El detalle por slot está en cada banco y en [Pending.md](../CPlayerPed/Pending.md). La evidencia está en `evidence/`; los slots heredados restantes se validan en `../CPlayerPed/check-inherited-slots.cpp`.

## Sustituciones

Ver [docs/Hooks.md](../../docs/Hooks.md): todas apagadas por defecto y nunca probadas jugando.
