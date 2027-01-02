# rage::rageShaderMaterial

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución en el EXE: vtable `0x00EBB514` (RTTI `.?AVrageShaderMaterial@rage@@`, sin base registrada, ranuras `0x006504A0` y `0x00650490`). `0x006508F0` escribe esa vtable; `0x00650EE0` lo llaman `0x006508F0` y el constructor `0x00650890` (que también la escribe) con el objeto en ESI. Código: `source/rage/base/src/shaderMaterial/rageShaderMaterial.{h,cpp}`. Nombres de función descriptivos y campos `field_<offset>`: no hay fuentes.

```powershell
pwsh reversing/Classes/rageShaderMaterial/run.ps1
```

4 cuerpos completos (633 bytes): las 3 candidatas de `class_targets.csv` y `0x00650EE0`. 5 casos (el quinto es el tramo final de `0x006508F0` sin la llamada a `0x00650EE0`, porque tras ella las ramas de `field_2C`–`field_46` no se recorren), 4000 semillas cada uno, y un byte alterado en cada caso. Compara EAX completo, bytes desapilados, traza (con el objeto y los arrays en cada llamada) y 64 KB, sin relajaciones. El copiador de cadenas `0x0051F940`, los destructores virtuales, el asignador, TLS y el global son sustitutos. No compara ECX/EDX ni flags al salir. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch6.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

Dependencias (`rageShaderMaterialDependencies`): `threadSlots`, vtable `0x00EBB514`, global `0x018A8744`, `0x0051F940` (cdecl, `const char*`) y las cadenas `0x00E051E8` (`error.template`) y `0x00E051F8` (`error`).

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x006508F0` | `Destruct` | thiscall, 0 args; EAX residual | apto (llama al `Reset` C++, no a `0x00650EE0`) |
| `0x006504A0` | `DeletingDestructor` | thiscall, flags (1 libera); `ret 4`; ranura 0 | apto |
| `0x00650490` | `Slot1` | sin argumentos ni uso de ECX; EAX = `[0x018A8744]`; ranura 1 (6 bytes) | apto |
| `0x00650EE0` | `Reset` | objeto en **ESI**, 0 args; conserva EBX y EDI | bloqueado: convención propia, sin adaptador en `source/` |

`ReleaseBuffers` es un auxiliar, no una dirección del EXE. `.cpp` nuevo que añadir a la compilación: `rageShaderMaterial.cpp`.

El `destroy006508F0` de `rageShaderMaterialTemplate` (subobjeto en `+0x10`, «sin clase atribuida») es este `Destruct`.

`0x00650EE0` no figura en `class_analysis.csv`; `seed_analysis.csv` lo da a esta clase con confianza baja y la evidencia es la de arriba.

## Pendiente (no reconstruida)

`0x00650890` (constructor, `this` en EAX) y `0x006509C0` (copia, `this` en EDI): fuera de las candidatas.
