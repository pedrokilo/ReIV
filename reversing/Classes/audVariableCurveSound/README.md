# rage::audVariableCurveSound

3 funciones en `source/rage/base/src/audioengine/audVariableCurveSound.{h,cpp}`. Base `rage::audSound` (sin reconstruir), vtable `0x00DDF3A4`, objeto de `0xE0` bytes. Nombres descriptivos y campos por desplazamiento.

```powershell
pwsh reversing/Classes/audVariableCurveSound/run.ps1
```

50000 semillas por función sin diferencias y 17/17 mutaciones detectadas (ninguna solo por excepción), sobre memoria sintética y con los cuerpos leídos del EXE (`…- copia`, SHA-256 verificado). Las seis direcciones absolutas de los cuerpos se reubican a globales del banco (comprobado contra `.reloc`) y la vtable usa un valor distinto del literal. Compara `EAX` (solo `AL` en `Slot7`, retorno `bool`), la traza de sustitutos con `ECX`, argumentos y estado de la memoria, y la memoria; en los originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. No compara `ECX`/`EDX`/flags de salida. Ningún cuerpo usa coma flotante. **Sin probar jugando.**

Sustitutos: `0x00CE0B00`, `0x00CE4330`, `0x00CE3560`, `0x00CEF2F0`, `0x00CE1110`, `0x00CE4A50`, `0x00CE1160`, `0x00CEBE90`, `0x00CFA900` y la ranura 4 de la vtable. Todos thiscall, sin argumentos en registro salvo `ECX`.

## Hooks

Grupo `audVariableCurveSound`, tres sitios sin puente, `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch11.cpp`; enlaces en `ReplacementDepsBatch11.cpp`, todos por `Map`). `reversing/Hooks/hooked-curvesound.cpp` repite el banco a través de cada hook.

| VA | Nombre | Convención original |
| --- | --- | --- |
| `0x00CFDE20` | `audVariableCurveSound::Construct` | thiscall, `ret`, `EAX` = `this` |
| `0x00CFDE40` | `audVariableCurveSound::Slot7` (ranura 7) | thiscall, 3 argumentos, `ret 0x0C`, `AL` |
| `0x00CFE1B0` | `audVariableCurveSound::DeletingDestructor` (ranura 5) | thiscall, flags, `ret 4`, `EAX` = `this` |

El único `call` a `Construct` (`0x00CEE52F`, misma fábrica que `audWrapperSound`) no lee `ECX`/`EDX` después.

## Fuera de alcance

`seed_analysis.csv` atribuye con confianza media (no confirmada) `0x00CFDEF0`, `0x00CFDFB0`, `0x00CFE060`, `0x00CFE100` y sus envoltorios `0x00CFE160`, `0x00CFE170`, `0x00CFE190`, `0x00CFE1A0`. Usan `+0xB0`, `+0xB4` y `+0xB8` como esta clase; no se han reconstruido.
