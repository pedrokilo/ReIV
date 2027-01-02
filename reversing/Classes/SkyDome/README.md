# rage::SkyDome

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

3 funciones reconstruidas en `source/rage/suite/src/shadercontrollers/SkyDome.{h,cpp}`. Atribución en el EXE: vtable `0x00DC4D64` (RTTI `.?AVSkyDome@rage@@`, locator `0x00EFE4CC`), 1 ranura; padre `rage::datBase` (vtable `0x00D52950`, externo). Objeto de `0x330` bytes (IV SDK, `SkyDome.h`). Se accede por desplazamiento (`field_<desplazamiento>`); el IV SDK nombra `+0x10` `m_sSkyhatMiniNoise` y `+0x2F8`..`+0x310` como identificadores de técnica.

```powershell
pwsh reversing/Classes/SkyDome/run.ps1
```

4000 semillas por función sin diferencias y 5/5 mutaciones detectadas, sobre memoria sintética. En las copias originales del banco se redirigen las llamadas, las 3 constantes float y `fs:[0x2C]`; las dos externas con objeto en ESI usan un adaptador de bytes de código máquina. No se compara `EAX` en el destructor (`void`) ni `ECX`/`EDX`/flags. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch4.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00C826B0` | `0x008826B0` | `SkyDome::Construct` | thiscall sin argumentos, devuelve `this` | apto |
| `0x0052E6F0` | `0x0012E6F0` | `SkyDome::Destruct` | thiscall, `void` | **bloqueado**: `0x0052E8B0` y `0x0054A2E0` reciben el objeto en ESI |
| `0x0052DA30` | `0x0012DA30` | `SkyDome::ScalarDeletingDestructor` (ranura 0) | thiscall, `ret 4`, devuelve `this` | apto, con `destruct0052E6F0` apuntando al original `0x0052E6F0` |

Dependencias (`SkyDomeDependencies`):

- Vtables `0x00DC4D64` y `0x00D52950`; globales (bits de float) `0x00D8F340`, `0x00DC4D5C`, `0x00D7817C`.
- `threadSlots` = `abi::CurrentThreadSlots`.
- ECX, sin argumentos: `0x0052C1B0` y `0x0052C330` (`SkyhatMiniNoise`, `+0x10`), `0x0054A220` (`ProceduralTextureSkyhat`, `+0x250`), `0x0061FEE0` (objeto de `+0x2C4`), `0x0052E6F0`.
- ESI (punteros cdecl en la C++; sin adaptador en `source/`): `0x0052E8B0` (objeto de `+0x2CC`), `0x0054A2E0` (`+0x250`).

Sin atribuir y sin reconstruir: el código de `0x00C827C0` que llama al constructor y guarda el puntero en `0x0170B040`.
