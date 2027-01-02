# rage::grcIndexBufferD3D

11 funciones reconstruidas en `source/rage/base/src/grcore/grcIndexBufferD3D.{h,cpp}`, una del **padre** `rage::grcIndexBuffer`. Atribución en el EXE: vtable `0x00EBB4D4` (RTTI `.?AVgrcIndexBufferD3D@rage@@`, locator `0x00F04850`, 6 ranuras), escrita solo por los constructores `0x0064EFF0`/`0x0064F1A0` y el destructor `0x0064F210`. Las no virtuales reciben `this` de funciones de la clase. Sin símbolos: nombres descriptivos y campos por desplazamiento.

```powershell
pwsh reversing/Classes/grcIndexBufferD3D/run.ps1
```

20000 semillas por función sin diferencias y 11/11 mutaciones detectadas, sobre memoria sintética y Direct3D falso. `EAX` completo en destructores y bloqueos, solo `AL` en `Release`/`Restore` (`bool`), nada en las `void`; no `ECX`/`EDX`/XMM/flags. La salida local de `Lock` se compara por contenido. El puntero COM nunca se anula a mitad de una llamada. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch8.*`) y en el catálogo, con todos los hooks en `off`. Los sitios y externos con argumentos en registro pasan por los puentes (`docs/Hooks.md`). Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI original | Hook |
| --- | --- | --- | --- |
| `0x0064F030` | `DeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto |
| `0x0064F380` | `LockReadOnly` (ranura 1) | thiscall, devuelve puntero | apto |
| `0x0064F390` | `LockWrite` (ranura 2) | thiscall, devuelve puntero | apto |
| `0x0064F3A0` | `Unlock` (ranura 3) | thiscall, `void` | apto |
| `0x0064F410` | `Release` (ranura 4) | thiscall, `bool` en `AL` | apto |
| `0x0064F480` | `Restore` (ranura 5) | thiscall, `bool` en `AL` | apto |
| `0x00646030` | `ParentDeletingDestructor` (**padre**, ranura 0 de `0x00EBB320`) | thiscall, flags, `ret 4`, devuelve `this` | apto |
| `0x0064F060` | `Create` | `this` en EAX | apto (manejador de registros) |
| `0x0064F210` | `Destructor` | `this` en ESI | apto (manejador de registros) |
| `0x0064F2F0` | `Lock` | `this` en ESI, banderas en EAX | apto (manejador de registros) |
| `0x0064F4A0` | `Upload` | `this` en EAX | apto (manejador de registros) |

Dependencias (`grcIndexBufferD3DDependencies`, en este orden tras `context`): vtables `0x00EBB4D4`, `0x00EBB320`, `0x00D52950`; globales `0x018A8738`, `0x018A8730`, `0x018A8734`; bytes `0x018A8627`, `0x018A8634`, `0x00FC7E7B`; `0x01A4FBC4`; `0x0188AB48`; `threadSlots` = `abi::CurrentThreadSlots`; `sleep` = IAT `0x00D4D268` (`Sleep`); direcciones reubicadas de la cola `0x019AF3A8` y de la rutina `0x00D49250`; `0x00D10D10` (copia cdecl); `0x006242D0` (sin argumentos); `0x00D0CA92` (`atexit`, recibe `0x00D49250`); `0x006237D0` (cola `0x019AF3A8` en EAX, recurso en EDI); `0x0064F0E0` (`this` en ESI) y `0x0064F120` (`this` en EDI). Los tres últimos van por `RegCall`. Compila con `core/GameAbi`.

## Sin reconstruir

- `0x0064EFF0`, `0x0064F1A0`: constructores (argumentos en registro).
- `0x0064F0E0`, `0x0064F120`: reservar y liberar la copia en memoria.
- `0x00645FD0`, `0x00646080`: constructores del padre; `0x0064EFC0`: recorre la lista llamando a la ranura 5.
