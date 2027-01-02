# rage::audWrapperSound

4 funciones (2 virtuales propias y 2 no virtuales) en `source/rage/base/src/audioengine/audWrapperSound.{h,cpp}`. Atribución: vtable `0x00DDFF6C` (RTTI `.?AVaudWrapperSound@rage@@`, base `audSound`); el constructor y el destructor la escriben y son las únicas referencias en el EXE. Nombres descriptivos y campos por desplazamiento: no hay símbolos.

```powershell
pwsh reversing/Classes/audWrapperSound/run.ps1
```

20000 semillas por función sin diferencias y 13/13 mutaciones detectadas, sobre memoria sintética y con los cuerpos leídos del EXE (SHA-256 verificado). Compara `EAX` (solo `AL` en `Initialise`, retorno `bool`; nada en `Destructor`), la traza de llamadas con argumentos y 128 KB; en los originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. Las 8 direcciones absolutas de los cuerpos se localizan con `.reloc` y se sustituyen. **Sin probar jugando.** Los hooks están abajo.

Sustitutos: constructor (`0x00CE0B00`), destructor (`0x00CE1160`) y ranura 7 (`0x00CE3560`) de `audSound`, borrar hijo (`0x00CEBE90`), fábrica de sonidos (`0x00CEF2F0`) y liberar en el pool (`0x00CFA900`). Ninguno está reconstruido; la base del motor no cubre estas rutinas de audio.

## Integración

| VA | Nombre | ABI del original | Referencias |
| --- | --- | --- | --- |
| `0x00D02AB0` | `Constructor` | thiscall, `ret`, `EAX` = `this` | 1 `call` (`0x00CEE381`, fábrica) |
| `0x00D02AD0` | `Destructor` | thiscall, `ret` (acaba en `jmp 0x00CE1160`) | 1 `call` (`0x00D02D43`) |
| `0x00D02B30` | `Initialise` (ranura 7) | thiscall, 3 argumentos, `ret 0x0C`, `AL` | vtable |
| `0x00D02D40` | `DeletingDestructor` (ranura 5) | thiscall, flags, `ret 4`, `EAX` = `this` | vtable |

## Hooks

Grupo `audWrapperSound`, cuatro sitios sin puente, `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch11.cpp`; enlaces en `ReplacementDepsBatch11.cpp`, todos por `Map`). `reversing/Hooks/hooked-wrappersound.cpp` repite este banco a través de cada hook.

El constructor original deja `ECX` = 0 y `EDX` = -1 (heredados de `0x00CE0B00`) y el puente devuelve los de entrada. Recorrido estático: ningún llamador lee esos registros, ni tras la llamada (`0x00CEE381`), ni tras volver la fábrica `0x00CEE270` a su único llamador (`0x00CEE72A`). No se siguió más arriba de ese `call`.

Direcciones para las dependencias: `0x0171903C` (tamaño de hueco), `0x01719060` (bancos), `0x01716F18` (`this` de la fábrica), `0x01718F78` (`this` del pool), vtable `0x00DDFF6C`.

Fuera de esta clase: `seed_analysis.csv` le atribuye además `0x00D02BB0`, `0x00D02C50`, `0x00D02CB0` y los tres envoltorios `0x00D02D10`/`20`/`30` (confianza media; los referencia la ranura 7 como señal). No son de las 4 confirmadas y no se han reconstruido.
