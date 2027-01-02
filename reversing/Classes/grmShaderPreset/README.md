# rage::grmShaderPreset

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución en el EXE: vtable `0x00EBB2F4` (RTTI `.?AVgrmShaderPreset@rage@@`, base `rage::datBase`, una ranura: `0x00642830`). `0x006422D0` y `0x006422F0` escriben esa vtable. Código: `source/rage/base/src/grmodel/grmShaderPreset.{h,cpp}`. Nombres de función descriptivos y campos `field_<offset>`: no hay fuentes. Tamaño `0x1C`.

```powershell
pwsh reversing/Classes/grmShaderPreset/run.ps1
```

3 cuerpos completos, 4000 semillas cada uno, y un byte alterado en cada original. Compara EAX completo, bytes desapilados, traza y 64 KB, sin relajaciones. El iterador de arrays `0x00401240` (CRT) corre como copia original; `0x0064FED0`, el asignador y el objeto de `field_0C` son sustitutos. No compara ECX/EDX ni flags al salir. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch3.*`) y en el catálogo, con todos los hooks en `off`. Los sitios marcados como bloqueados abajo no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

Dependencias (`grmShaderPresetDependencies`): `threadSlots`, vtables `0x00EBB2F4` y `0x00D52950`, `destroy0064FED0` = `0x0064FED0` (thiscall sin argumentos).

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x006422D0` | `Construct` | thiscall, 0 args; EAX=this | apto |
| `0x006422F0` | `Destruct` | thiscall, 0 args | apto |
| `0x00642830` | `DeletingDestructor` | thiscall, flags (1 libera, 2 array); `ret 4`; ranura 0 | apto |

## Pendiente (no reconstruida)

`0x00642370` (1041 bytes, `ret 4`, nombre en EAX y objeto en la pila; único `call` en `0x00642A87`) guarda el nombre en `+0x08` y usa `+0x04`, `+0x0C` y `+0x14`: parece la carga del preset. No figura en las 3 candidatas de `class_targets.csv` y `function_classification.csv` no le asigna clase.
