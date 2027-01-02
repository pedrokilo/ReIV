# rage::phSleep

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

6 funciones reconstruidas en `source/rage/base/src/physics/phSleep.{h,cpp}`. Atribución en el EXE: vtable `0x00EBBCE0` (RTTI `.?AVphSleep@rage@@`, locator `0x00F051C4`), ranuras 0 a 2, escrita solo en `0x006975C0`, `0x00697E40`, `0x00697EB0` y `0x0069AD80`. `0x00697EB0` y `0x006975C0` se pasan a los iteradores de vector (`0x00697A7E`, `0x00697E51`) con elementos de `0x2C` bytes. Único nombre de campo real: `m_fMinVelocity` (`+0x04`, IV-SDK); el resto por desplazamiento.

```powershell
pwsh reversing/Classes/phSleep/run.ps1
```

20000 semillas por función sin diferencias y 6/6 mutaciones detectadas, sobre memoria sintética. Se compara `EAX` completo en `0x00697E40` y `0x0069AD80`, solo `AL` en `0x0069B1F0` y nada en las 3 `void`; no `ECX`/`EDX`/XMM/x87/flags. Las salidas locales de `0x0069AEA0` se comparan por contenido. En las copias originales se redirigen las llamadas, los globales, `[0x00EBBCE4]` y `fs:[0x2C]`. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch7.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | RVA | Nombre | ABI original | Hook |
| --- | --- | --- | --- | --- |
| `0x00697E40` | `0x00297E40` | `phSleep::DeletingDestructor` (ranura 0) | thiscall, flags (1 libera, 2 vector), `ret 4`, devuelve `this` o `this-4` | apto |
| `0x006975C0` | `0x002975C0` | `phSleep::Destructor` | thiscall, `void` | apto (7 bytes) |
| `0x00697EB0` | `0x00297EB0` | `phSleep::DefaultConstructor` | thiscall, `void` (no fija `EAX`) | apto |
| `0x0069AD80` | `0x0029AD80` | `phSleep::Constructor` | thiscall, 1 puntero, `ret 4`, devuelve `this` | apto |
| `0x0069AE90` | `0x0029AE90` | `phSleep::Slot1` | thiscall, `void` | apto (8 bytes); sustituye a su registro de fixture |
| `0x0069B1F0` | `0x0029B1F0` | `phSleep::Slot2` | thiscall(float, float), `ret 8`, `bool` en `AL` | **bloqueado**: `0x0069AEA0` recibe `this` en `ESI` y una salida en `EDI` |

Dependencias (`phSleepDependencies`): vtable `0x00EBBCE0`; destructor `0x006975C0`; globales `0x00FD2858`, `0x00FD285C`, `0x010BF564`; `slot1Entry` = `0x00EBBCE4`; `threadSlots` = `abi::CurrentThreadSlots`; `0x00401240` stdcall(array, tamaño, número, destructor); `0x0069AEA0` (sin adaptador en `source/`). `phSleep.cpp` usa `core/X87` y `core/GameAbi`.

## Sin reconstruir

- `0x0069AEA0` (838 bytes): ayudante de `Slot2`, único llamador `0x0069B221`; convención por registro (`ESI`, `EDI`, `ret 0x18`). Atribución por ese llamador (confianza baja en el catálogo).
