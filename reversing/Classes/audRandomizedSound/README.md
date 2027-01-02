# rage::audRandomizedSound

7 funciones (2 virtuales propias y 5 no virtuales) en `source/rage/base/src/audioengine/audRandomizedSound.{h,cpp}`. Vtable `0x00DDC814` (RTTI `.?AVaudRandomizedSound@rage@@`, base `audSound`). Nombres descriptivos y campos por desplazamiento: no hay símbolos.

```powershell
pwsh reversing/Classes/audRandomizedSound/run.ps1
```

20000 semillas por función sin diferencias y 34/34 mutaciones detectadas, sobre memoria sintética y con los cuerpos leídos del EXE (SHA-256 verificado). Compara `EAX` (solo `AL` en `Prepare` e `Initialise`, retorno `bool`; nada en `Destructor`), la traza de llamadas con argumentos y 128 KB; en los originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. No compara `ECX`/`EDX`/flags. Las 16 direcciones absolutas de los cuerpos se localizan con `.reloc` y se sustituyen. Integrada en hooks (`audRandomizedSound.*`, todos en `off`); el banco se repite a través de ellos (`reversing/Hooks/hooked-randomizedsound.cpp`). **Sin probar jugando.**

Sustitutos: constructor (`0x00CE0B00`), destructor (`0x00CE1160`), ranura 7 (`0x00CE3560`) y `0x00CE3480` de `audSound`; `0x00CE1060`, `0x00CE2AC0`, `0x00CE3140` sobre el hijo; borrar hijo (`0x00CEBE90`), fábrica (`0x00CEF2F0`), liberar en el pool (`0x00CFA900`), número al azar (`0x00CDBCC0`) y la ranura 4 virtual del objeto.

No cubierto: en modo secuencial con 0 variaciones el original divide por cero; `source/` divide igual y el banco no lo ejercita en `Initialise`.

## Atribución

- Alta: constructor, destructor, ranuras 5 y 7.
- `0x00CF2EA0` y `0x00CF2F40` (`seed_analysis.csv`: media): solo las llaman los envoltorios `0x00CF30A0`/`0x00CF3090`, que ocupan el índice 13 de las tablas de `0x00CEEA5C`/`0x00CEE94C`; el caso 13 de la fábrica `0x00CEE270` construye esta clase.
- `0x00CF2F90` (baja): su única llamada está en la ranura 7.
- Sin reconstruir: envoltorios cdecl `0x00CF3090`/`0x00CF30A0`. `seed_analysis.csv` también propone `0x00CF2DA0`/`0x00CF2DB0` (ocupan el índice 14 y llaman a `0x00CF2B00`: no hay indicio de que sean de esta clase) y `0x00CF2E20` (lectura de metadatos llamada desde `0x00AD52FC` y `0x00AD7499`).

## Integración

| VA | Nombre | ABI del original | Referencias |
| --- | --- | --- | --- |
| `0x00CF2E00` | `Constructor` | thiscall, `ret`, `EAX` = `this` | 1 `call` (`0x00CEE4D9`, fábrica) |
| `0x00CF2E40` | `Destructor` | thiscall, `ret` (acaba en `jmp 0x00CE1160`) | 1 `call` (`0x00CF30B3`) |
| `0x00CF2EA0` | `Play` | thiscall, 1 argumento, `ret 4`, `EAX` de `0x00CE3480` | 1 `call` (`0x00CF30A9`) |
| `0x00CF2F40` | `Prepare` | thiscall, 1 argumento, `ret 4`, `AL` | 1 `call` (`0x00CF3099`) |
| `0x00CF2F90` | `ChooseVariation` | thiscall sin usar `this`, (metadatos, cuántas, entradas), `ret 0x0C`, `AL` | 1 `call` (`0x00CF3175`) |
| `0x00CF30B0` | `DeletingDestructor` (ranura 5) | thiscall, flags, `ret 4`, `EAX` = `this` | vtable |
| `0x00CF30E0` | `Initialise` (ranura 7) | thiscall, 3 argumentos, `ret 0x0C`, `AL` | vtable |

Dependencias: `0x00CE1060` thiscall `ret 8`; `0x00CE2AC0` y `0x00CE3140` thiscall `ret 4` (`ECX` puede ser 0: sin hijo); `0x00CE3480` thiscall sin argumentos; `0x00CDBCC0` cdecl `(float min, float max)` con retorno en `st0`. Direcciones: `0x0171903C` (tamaño de hueco), `0x01719060` (bancos), `0x01716F18` (`this` de la fábrica), `0x01718F78` (`this` del pool), vtable `0x00DDC814`.

Revisados los llamadores directos: ninguno lee `ECX`/`EDX`/XMM (ni `EAX` tras las `void`) que dejen estas funciones.
