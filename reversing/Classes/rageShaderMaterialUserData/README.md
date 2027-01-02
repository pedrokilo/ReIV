# rage::rageShaderMaterialUserData

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

Atribución en el EXE: vtable `0x00EBB968` (RTTI `.?AVrageShaderMaterialUserData@rage@@`, sin base registrada, ranuras `0x00670310` y `0x00670140`). `0x00670340` escribe esa vtable y su único `call`/`jmp` relativo está en `0x00670313`. Código: `source/rage/base/src/shaderMaterial/rageShaderMaterialUserData.{h,cpp}`. Nombres de función descriptivos y campos `field_<offset>`: no hay fuentes.

```powershell
pwsh reversing/Classes/rageShaderMaterialUserData/run.ps1
```

3 cuerpos completos (177 bytes), 4000 semillas cada uno, y un byte alterado en cada original. Compara EAX completo, bytes desapilados, traza y 64 KB, sin relajaciones. `0x006703C0`, los destructores de subobjetos, el asignador, TLS y el global son sustitutos. No compara ECX/EDX ni flags al salir. **Sin probar en el juego** ni a través de hooks. El banco usa `__asm` para llamar a los originales, como los demás.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch5.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

Dependencias (`rageShaderMaterialUserDataDependencies`): `threadSlots`, vtable `0x00EBB968`, global `0x018A8794`, `0x00670C10` y `0x0066F9E0` (thiscall sin argumentos; el EAX de `0x0066F9E0` se conserva) y `0x006703C0`, que **recibe el objeto en ESI**: no hay adaptador en `source/`, así que `Destruct` y `DeletingDestructor` quedan bloqueados.

| VA | Nombre | Firma original | Hook |
| --- | --- | --- | --- |
| `0x00670340` | `Destruct` | thiscall, 0 args; EAX residual | bloqueado: llama a `0x006703C0` (ESI) |
| `0x00670310` | `DeletingDestructor` | thiscall, flags (1 libera); `ret 4`; ranura 0 | bloqueado: igual que `Destruct` |
| `0x00670140` | `Slot1` | sin argumentos ni uso de ECX; EAX = `[0x018A8794]`; ranura 1 (6 bytes) | apto |

`function_classification.csv` marca `0x00670340` como `Sin procedencia identificada`; la evidencia es la de arriba.

## Pendiente (no reconstruida)

No figuran entre las 3 candidatas de `class_targets.csv`: `0x006703C0` (`this` en ESI; libera y reinicia campos) y `0x006702C0` (constructor, `this` en EAX, escribe la vtable). La vtable se escribe también en `0x00670741`, sin analizar.
