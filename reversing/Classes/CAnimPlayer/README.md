# CAnimPlayer

Vtable `0x00D8ACB8` (RTTI `.?AVCAnimPlayer@@`, ranuras `0x00A4DC50`, `0x00A4C3B0`, `0x00A4D670`). 6 funciones en `source/game/animation/CAnimPlayer.{h,cpp}` y `CAnimPlayerX87.cpp`. Nombres descriptivos; campos sin nombre.

```powershell
pwsh reversing/Classes/CAnimPlayer/run.ps1
```

100000 semillas por función sin diferencias y 13/13 mutaciones detectadas, contra los cuerpos del EXE canónico copiados y reubicados (15 direcciones absolutas, cada entrada de `.reloc` con su sustituto). Repetido a mano compilando todo con `/Od`, con el mismo resultado (`run.ps1` usa `/O2`). Compara `EAX` completo (no en `Slot1`/`Slot2`), `ST0` de 80 bits, palabras de control/estado/etiquetas x87, `MXCSR`, traza de llamadas con la memoria en cada una, memoria sintética, bytes desapilados, `EBX`/`ESI`/`EDI` y la dirección del fallo. Varía precisión y redondeo x87, redondeo/FTZ/DAZ de SSE, constantes, NaN/denormales/infinitos. No compara `ECX`/`EDX`/flags. **Sin probar jugando.** Los hooks están abajo.

## Hooks

Grupo `CAnimPlayer`, seis sitios sin puente, `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch11.cpp`; enlaces en `ReplacementDepsBatch11.cpp`, todos por `Map`). `reversing/Hooks/hooked-animplayer.cpp` repite el banco a través de cada hook, incluido `ST0` de 80 bits en `Slot1`/`Slot2`. Los llamadores directos de `Construct` y `Destruct` no leen `ECX`/`EDX` después.

| VA | Función | Convención original |
| --- | --- | --- |
| `0x00A4C280` | `Reset` | thiscall sin argumentos; `EAX` = 0. Único llamador: `Construct`. Confianza B en `class_analysis.csv` |
| `0x00A4D920` | `Construct` | thiscall sin argumentos; `EAX` = `this`. Un llamador (`0x009EF5A1`) |
| `0x00A4D980` | `Destruct` | thiscall sin argumentos; llamadores `0x009EBAFC`, `0x009EE6BC`, `0x00A4DC53` |
| `0x00A4DC50` | `ScalarDeletingDestructor` | thiscall(flags), `ret 4`; `EAX` = `this`; ranura 0 |
| `0x00A4C3B0` | `Slot1` | thiscall sin argumentos; `float` en `ST0`; ranura 1 |
| `0x00A4D670` | `Slot2` | thiscall sin argumentos; `float` en `ST0`; ranura 2 |

- **Sin puentes de registros**: todo llega por `ECX` o pila.
- **Compilación**: `CAnimPlayerX87.cpp` necesita `/arch:IA32` (como `X87.cpp`; sin LTCG). `CAnimPlayer.cpp` va con SSE. Añadir ambos al proyecto, más `CPool.cpp` y `engineMemory.cpp`.
- `Slot1`/`Slot2` devuelven `double` para dejar en `ST0` el producto sin redondear a simple. El detour debe conservar ese tipo de retorno; un retorno `float` cambiaría el valor.
- Dependencias (`CAnimPlayerDependencies`): `memory` (la de `engineMemory`, para `0x005B1C10`; su `vtable00D52950` no se usa aquí); `vtable00D8ACB8`, `vtable00D8ACA4`; puntero a código `0x00C28820`; constantes `0x00EBDED4`, `0x00D50398`, `0x00D886BC`, `0x00D50978`; globales `0x011DDE7C` (float) y `0x016397C8` (puntero a `CPool`); llamadas `0x009C0A70` (cdecl, índice; devuelve `EAX`) y `0x0050B710` (thiscall, constructor de `crmtObserver`, sin reconstruir).
- `Construct` llama a `CPool::New` (`0x00439CB0`) donde el original llama a `0x0096D520`, otra instancia del mismo método; el banco compara contra los bytes de `0x0096D520`. `0x0096D520` no se registra ni se engancha.
- Con el pool lleno el original desreferencia un puntero nulo; la reconstrucción falla igual.

## Fuera de alcance

Las direcciones de `seed_analysis.csv` marcadas `nuevo` (media/baja, entre `0x00A4C330` y `0x00A4DBC0`) no están confirmadas y no se han reconstruido.
