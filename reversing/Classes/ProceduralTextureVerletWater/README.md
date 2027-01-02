# rage::ProceduralTextureVerletWater

10 funciones (8 de la clase y 2 del padre `rage::ProceduralTexture`) en `source/rage/suite/src/shadercontrollers/ProceduralTextureVerletWater.{h,cpp}`. Atribución en el EXE: vtable `0x00EB807C` (RTTI `.?AVProceduralTextureVerletWater@rage@@`, locator `0x00EFF968`, 6 ranuras, ninguna compartida en las ranuras 1-5); padre vtable `0x00EB7FE0`. No hay nombres de campo reales: `field_<desplazamiento>`.

```powershell
pwsh reversing/Classes/ProceduralTextureVerletWater/run.ps1
```

4000 semillas por función sin diferencias y 10/10 mutaciones detectadas (una excepción con el cuerpo mutado cuenta como detección), sobre memoria sintética. En las copias originales se redirigen llamadas, globales y `fs:[0x2C]`; las convenciones por registros usan adaptadores de bytes en el banco. No se comparan `ECX`/`EDX`/flags; `EAX` no se compara en las `void` y en `Slot2` solo `AL` (`bool`). No se comparan `+0x94`/`+0xA4` tras el constructor ni el `+4` del delegado local de `Slot2`: el original copia pila sin inicializar. **Sin probar en el juego.**

## Fuera

`0x00549B60` (dibujo, float/SIMD, solo lo llama la ranura 4): **no reconstruida**; queda como dependencia.

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch8.*`) y en el catálogo, con todos los hooks en `off`. Los sitios y externos con argumentos en registro pasan por los puentes (`docs/Hooks.md`). Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00549690` | `0x00149690` | `Construct` | `this` en EAX, devuelve EAX | apto (manejador de registros) |
| `0x00549810` | `0x00149810` | `Destruct` | `this` en ESI, `void` | apto (manejador de registros) |
| `0x005497E0` | `0x001497E0` | `ScalarDeletingDestructor` (ranura 0) | thiscall, `ret 4` | apto |
| `0x00549860` | `0x00149860` | `Slot1` | thiscall, `void` | apto |
| `0x00549A80` | `0x00149A80` | `Slot2` | thiscall, `bool` | apto |
| `0x00549AF0` | `0x00149AF0` | `Slot3` | thiscall, `void` | apto |
| `0x00549B50` | `0x00149B50` | `Slot4` | thiscall, `void` | apto |
| `0x00548B40` | `0x00148B40` | `Slot5` | sin `this`, devuelve `[0x018A8454]` | apto |
| `0x00575C00` | `0x00175C00` | `ParentDestruct` (**padre**) | thiscall, `void` | apto |
| `0x00575E00` | `0x00175E00` | `ParentLoad` (**padre**; la llaman la ranura 2 de padre e hija) | `this` en ESI, `void` | apto (manejador de registros) |

Dependencias (`ProceduralTextureVerletWaterDependencies`):

- Vtables `0x00EB807C`, `0x00EB7FE0`, `0x00D52950`, `0x00EB7FFC`, `0x00EB801C`, `0x00EB803C`; punteros a función `0x00549100`, `0x0054B230`, `0x0054B240`.
- Globales `0x00DCE034`, `0x01084450`, `0x00E03490`, `0x00E93650`, `0x00EBE13C`, `0x00EBDFE4`, `0x00E91DB4`, `0x018A8630`, `0x019AC988`, `0x018A8454`; `threadSlots` = `abi::CurrentThreadSlots`.
- Por registros (puentes en `ReplacementDepsBatch8.cpp`): `0x0054AEE0`, `0x0054AF90`, `0x0054B040` (EAX, EDI); `0x00548C70` y `0x00575FD0` (EAX + 1 en pila, `ret 4`).
- Convención normal: `0x005AFA50` (cdecl, 2), `0x00575E60` (thiscall, 1), `0x00549B60` (1 en pila, `ret 4`).
