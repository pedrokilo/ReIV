# rage::audMultitrackSound

4 funciones (2 virtuales propias y 2 no virtuales) en `source/rage/base/src/audioengine/audMultitrackSound.{h,cpp}`. Atribución: vtable `0x00DDF694` (RTTI `.?AVaudMultitrackSound@rage@@`, base `audSound`), escrita por el constructor y el destructor. Sin símbolos: nombres descriptivos y campos por desplazamiento.

```powershell
pwsh reversing/Classes/audMultitrackSound/run.ps1
```

20000 semillas por función sin diferencias y 27/27 mutaciones detectadas, sobre memoria sintética y con los cuerpos leídos del EXE (SHA-256 verificado). Compara `EAX` (solo `AL` en `Initialise`, retorno `bool`; nada en `Destructor`), la traza de llamadas con argumentos y 128 KB; en los originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. Las 10 direcciones absolutas de los cuerpos se localizan con `.reloc` y se sustituyen. Integradas en hooks 3 de las 4 (`audMultitrackSound.*`, en `off`) y el banco se repite a través de ellos (`reversing/Hooks/hooked-multitrack.cpp`).

**`Initialise` (`0x00CFE940`) está pendiente de que el usuario apruebe la diferencia de sus ranuras de argumento** (ver abajo): tiene fuente y banco, pero ni hook ni entrada en el registro, y no cuenta como revertida. **Sin probar jugando.**

Sustitutos: constructor (`0x00CE0B00`), destructor (`0x00CE1160`) y ranura 7 (`0x00CE3560`) de `audSound`, borrar hijo (`0x00CEBE90`), fábrica de sonidos (`0x00CEF2F0`) y liberar en el pool (`0x00CFA900`). Ninguno está reconstruido.

## Integración

| VA | Nombre | ABI del original | Referencias |
| --- | --- | --- | --- |
| `0x00CFE890` | `Constructor` | thiscall, `ret`, `EAX` = `this` | 1 `call` (`0x00CEE4AE`, fábrica) |
| `0x00CFE8D0` | `Destructor` | thiscall, `ret` (acaba en `jmp 0x00CE1160`) | 1 `call` (`0x00CFF033`) |
| `0x00CFE940` | `Initialise` (ranura 7) | thiscall, 3 argumentos, `ret 0x0C`, `AL` | vtable |
| `0x00CFF030` | `DeletingDestructor` (ranura 5) | thiscall, flags, `ret 4`, `EAX` = `this` | vtable |

Direcciones para las dependencias: `0x0171903C` (tamaño de hueco), `0x01719060` (bancos), `0x01716F18` (`this` de la fábrica), `0x01718F78` (`this` del pool), vtable `0x00DDF694`.

El original de la ranura 7 usa sus propias ranuras de argumento como temporales: la del primero acaba apuntando a `this+0x9C+4*n` (si hay hijos) y el byte bajo de la del tercero guarda el resultado. `source/` no lo reproduce y el banco no lo compara. La función solo se alcanza por la vtable (no hay llamadas directas) y quita sus argumentos con `ret 0x0C`, así que esas ranuras quedan por debajo de `ESP`; en las llamadas indirectas por `+0x1C` de `0x00CD0000`–`0x00D10000` ninguna reserva la pila de nuevo para releerlas. No se ha revisado el código fuera de ese rango. Los llamadores directos de las otras tres no leen `ECX`/`EDX` (ni `EAX` tras las `void`).

## Fuera de estas 4

`seed_analysis.csv` atribuye además `0x00CFECC0` (425 bytes, thiscall, 1 argumento, `bool`; usa `+0x48`, `+0xB0`, `+0xB4`, `+0xB5`; único `call` en `0x00CFEFD9`) y los envoltorios `0x00CFEFD0`..`0x00CFF020`. No se han reconstruido.
