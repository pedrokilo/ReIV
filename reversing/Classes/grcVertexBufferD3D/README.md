# rage::grcVertexBufferD3D

18 funciones reconstruidas en `source/rage/base/src/grcore/grcVertexBufferD3D.{h,cpp}`: las 8 virtuales, 8 no virtuales y 2 del **padre** `rage::grcVertexBuffer`. Atribución en el EXE: vtable `0x00EBB4F0` (RTTI `.?AVgrcVertexBufferD3D@rage@@`, 8 ranuras), escrita solo por los constructores `0x0064F5E0`/`0x0064F6A0` y el destructor `0x0064F760`. Sin símbolos: nombres descriptivos y campos por desplazamiento.

```powershell
pwsh reversing/Classes/grcVertexBufferD3D/run.ps1
```

20000 semillas por función sin diferencias y 18/18 mutaciones detectadas, sobre memoria sintética y Direct3D falso. `EAX` completo cuando devuelven `this`, solo `AL` en los retornos `bool`/byte, nada en las `void`; no `ECX`/`EDX`/XMM/flags. Las locales del llamante (salida de `Lock` y objeto de pila de `0x00640D40`) se comparan por contenido, sin los 3 bytes de relleno que el original no calcula. El puntero COM nunca se anula a mitad de una llamada. La mutación del límite de 1000 esperas no se prueba (el camino agotado sí se ejecuta). Integrada en hooks (`grcVertexBufferD3D.*`, todos en `off`); ver más abajo. **Sin probar jugando.**

## Funciones y ABI

| VA | Nombre | ABI original |
| --- | --- | --- |
| `0x0064F670` | `DeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` |
| `0x0064F9D0` | `Lock` (ranura 1) | thiscall, byte en `AL` |
| `0x0064FAC0` | `LockReadOnly` (ranura 2) | thiscall, byte en `AL` |
| `0x0064FB70` | `LockNoWait` (ranura 3) | thiscall, byte en `AL` |
| `0x0064FC00` | `Unlock` (ranura 4) | thiscall, `bool` en `AL` |
| `0x0064FD30` | `Release` (ranura 5) | thiscall, `bool` en `AL` |
| `0x0064FDA0` | `Restore` (ranura 6) | thiscall, `bool` en `AL` |
| `0x0064F830` | `ReleaseBuffer` (ranura 7) | thiscall, `void` |
| `0x0064F5B0` | `RestoreAll` | sin argumentos, `bool` en `AL` (su dirección se toma en `0x0064F523`) |
| `0x0064F5E0` | `Constructor` | pila: `this`, número (`ret 8`); ECX = formato, AL = dinámico; devuelve `this` |
| `0x0064F6A0` | `ResourceConstructor` | `this` en EAX; devuelve `this` |
| `0x0064F760` | `Destructor` | `this` en EAX |
| `0x0064F870` | `Create` | `this` en EAX |
| `0x0064F900` | `CreateShadow` | `this` en ESI |
| `0x0064F950` | `FreeShadow` | `this` en EDI |
| `0x0064FDC0` | `Upload` | `this` en EAX |
| `0x0063C740` | `ParentDeletingDestructor` (**padre**, ranura 0 de `0x00EBB2D0`) | thiscall, flags, `ret 4`, devuelve `this` |
| `0x0063C900` | `ParentDestructor` (**padre**) | `this` en ESI |

## Integración

Hooks en `source/hooks/*Batch12*`; las entradas por registro van por manejador y los externos por `RegCall`. El banco se repite a través de los hooks (`reversing/Hooks/hooked-vertexbuffer.cpp`). Revisados los llamadores directos: ninguno lee `ECX`/`EDX`/XMM, ni `EAX` tras las `void`, que dejen estas funciones.

Dependencias (`grcVertexBufferD3DDependencies`, en este orden tras `context`), **todas las direcciones pasadas por el Map**:

- vtables `0x00EBB4F0`, `0x00EBB2D0`, `0x00D52950`, `0x00EB7F18`; cola `0x019AF3A8`; rutina `0x00D49250`.
- globales `0x01896C6C`, `0x018A873C`, `0x018A8740`; bytes `0x018A8627`, `0x018A8634`, `0x00FC7E7B`; `0x01A4FBC4`; `0x0188AB48`; `0x0188ABD0`.
- `threadSlots` = `abi::CurrentThreadSlots`; IAT `0x00D4D268` (`Sleep`), `0x00D4D200` (`GetCurrentThreadId`), `0x00D4D31C` (`WaitForSingleObject`), `0x00D4D280` (`ReleaseMutex`).
- Externos, en orden: `0x00D10D10` (copia cdecl); `0x006242D0` (sin argumentos); `0x00D0CA92` (`atexit`); `0x006237D0` (cola en EAX, recurso en EDI); `0x00625F60` (recurso en EAX, cola en pila, `ret 4`, devuelve puntero); `0x00626680` (cola en ESI, puntero en EDX, 0 en pila, `ret 4`); `0x00623F10` (sin argumentos, devuelve la cola); `0x00640D40` (objeto local en EAX; origen y tamaño en pila, `ret 8`); `0x005A89E0` (cdecl tamaño, alineación); `0x0063C770` (`this` en ESI; número, formato, dinámico en pila; `ret 0xC`); `0x0063C860` (`this` en EDI).

Además usa la vtable del objeto (ranuras 1, 3, 4 y 6) y la del asignador (ranuras 3 y 15) y Direct3D (`IDirect3DDevice9` 26, búfer 11 y 12).

## Sin reconstruir

- `0x0063C770`, `0x0063C860`: constructores del padre (dependencias).
- `0x00640D40`, `0x00625F60`, `0x00626680`, `0x006237D0`, `0x00623F10`: externos.
- En `0x0064FC00` las dos llamadas virtuales tras escribir `field_06 = 1` son inalcanzables y se omiten.
