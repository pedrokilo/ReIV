# CVehicleFactoryNY

Las 5 funciones virtuales propias (ranuras 0, 1, 3, 4 y 5 de la vtable `0x00E9ED50`; la 2 es del padre) en `source/game/Vehicles/CVehicleFactoryNY.{h,cpp}`. `CreateVehicle` y sus parámetros toman el nombre de IV-SDK; el resto de nombres son descriptivos.

```powershell
pwsh reversing/Classes/CVehicleFactoryNY/run.ps1
```

100000 semillas por función sin diferencias y 19/19 mutaciones detectadas (algunas, como las de ranura virtual, porque el original alterado falla al ejecutarse), sobre memoria sintética. Los cuerpos se copian en un solo bloque (`0x00443D30..0x00443FAF`) con cada dirección absoluta de `.reloc` redirigida; en el original se sustituye además la lectura de `fs:[0x2C]`. Compara `EAX` completo, bytes desapilados, `EBX`/`ESI`/`EDI`, x87, traza de llamadas con argumentos y la memoria; no `ECX`/`EDX`/flags. Sin relajaciones. **Sin probar jugando.** Los hooks están abajo.

No cubierto: índices de modelo o de la ranura 4 fuera de los arrays sintéticos (el original tampoco los comprueba), `NaN` señalizador de `0x00833900` y concurrencia.

## Hooks

Grupo `CVehicleFactoryNY`, cinco sitios sin puente, `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch11.cpp`; enlaces en `ReplacementDepsBatch11.cpp`, todos por `Map`). `reversing/Hooks/hooked-vehiclefactory.cpp` repite el banco a través de cada hook.

| VA | Nombre | ABI original |
| --- | --- | --- |
| `0x00443D30` | `ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, `EAX` = `this` |
| `0x00443D60` | `CreateVehicle` (ranura 1) | thiscall (modelo, createdBy, matriz, bNetwork), `ret 0x10`, `EAX` |
| `0x00443F50` | `Slot3` | thiscall, 1 arg sin usar, `ret 4` |
| `0x00443F60` | `Slot4` | thiscall, índice, `ret 4` |
| `0x00443F70` | `Slot5` | thiscall (nombre, a, b), `ret 0x0C`, `EAX` de `0x00973990` |

- Puentes de registros: **ninguno**. Las externas reciben solo `ECX` y pila.
- En las 5 no vi ningún `call`/`jmp` rel32 directo: solo las referencia la vtable. `Slot3`/`Slot4` originales no tocan `ECX`/`EDX`; no comprobé si algún llamador virtual lo aprovecha.
- Dependencias (`CVehicleFactoryNYDependencies`): vtable `0x00E9ED50`; globales `0x0108E010`, `0x015F73B0`, `0x00E93650` (1.0f), `0x00E93F30` (`"bmx"`), `0x018A82FD`; `this` `0x011DC4B0` y `0x018EDB70`; `memory` = `engineMemoryDependencies`.
- Externas sin reconstruir: `0x00973BE0`, `0x00973AF0`, `0x00462F90`, `0x00443FB0`, `0x00833900`, `0x009E6BD0`, `0x00973990`.
- `0x00443FB0` figura en `seed_analysis.csv` como candidata de esta clase (confianza alta), pero sus llamadores le pasan `ECX` = `0x018EDB70`, no la fábrica: la atribución es dudosa y no se reconstruyó.
