# rage::rageShaderMaterialTemplate

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución en el EXE: vtable `0x00EBB520` (RTTI `.?AVrageShaderMaterialTemplate@rage@@`, sin base registrada, ranuras `0x00652A40` y `0x00652A30`). `0x00653A20` escribe esa vtable y su único `call` está en `0x00652A43`. Código: `source/rage/base/src/shaderMaterial/rageShaderMaterialTemplate.{h,cpp}`. Nombres de función descriptivos y campos `field_<offset>`: no hay fuentes.

```powershell
pwsh reversing/Classes/rageShaderMaterialTemplate/run.ps1
```

3 cuerpos completos (166 bytes), 4000 semillas cada uno, y un byte alterado en cada original. Compara EAX completo, bytes desapilados, traza y 64 KB, sin relajaciones. Los destructores de subobjetos, el asignador, TLS y el global son sustitutos. No compara ECX/EDX ni flags al salir. **Sin probar en el juego.** El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch4.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

Dependencias (`rageShaderMaterialTemplateDependencies`): `threadSlots`, vtable `0x00EBB520`, global `0x018A874C`, y `0x00670C10`, `0x0066F9E0`, `0x006508F0` (thiscall sin argumentos).

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x00653A20` | `Destruct` | thiscall, 0 args; EAX residual | apto |
| `0x00652A40` | `DeletingDestructor` | thiscall, flags (1 libera); `ret 4`; ranura 0 | apto |
| `0x00652A30` | `Slot1` | sin argumentos ni uso de ECX; EAX = `[0x018A874C]`; ranura 1 (6 bytes) | apto |

La clasificación no asigna clase con confianza alta a `0x00653A20` (`Sin procedencia identificada`); la evidencia es la de arriba.

## Pendiente (no reconstruida)

`0x00653970` (constructor: `this` en EDI, convención propia) escribe la vtable; no figura en las 3 candidatas de `class_targets.csv` y no le busqué llamadores. `0x00652A70` usa el global `0x018A874C`; sin clase atribuida.
