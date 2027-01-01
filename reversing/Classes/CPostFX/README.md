# rage::CPostFX

3 funciones reconstruidas en `source/rage/base/src/grpostfx/CPostFX.h` y `.cpp`. Atribución comprobada en el EXE: vtable `0x00D666C8` (RTTI `.?AVCPostFX@rage@@`, locator `0x00EC13A0`), con una sola ranura (`0x00882C70`) y escrita solo en `0x0088259A` y `0x00882B77`.

```powershell
pwsh reversing/Classes/CPostFX/run.ps1
```

Resultado (`evidence/validation-summary.json`): 4000 semillas por función sin diferencias y 4/4 mutaciones detectadas, sobre memoria sintética. Integrado en la DLL con los hooks en `off`. **Sin probar en el juego.** No se compara `EAX` en el destructor (`void`; su único llamador, `0x00882C73`, lo sobrescribe) ni `ECX`/`EDX`.

## Para el integrador

| VA | RVA | Nombre | ABI | Hook |
| --- | --- | --- | --- | --- |
| `0x00882590` | `0x00482590` | `CPostFX::Destruct` | thiscall, `void` | apto |
| `0x00882B70` | `0x00482B70` | `CPostFX::Construct` | thiscall, devuelve `this` | apto |
| `0x00882C70` | `0x00482C70` | `CPostFX::ScalarDeletingDestructor` (vtable, ranura 0) | thiscall, `ret 4`, devuelve `this` | apto |

Dependencias del hook (`CPostFXDependencies`): `vtable00D666C8`; globales `0x00D50398` (float 1.0), `0x011E8F10`, `0x011E8F12`; llamadas a `0x00881F20` (thiscall), `0x00882800` (cdecl, 1 argumento), `0x005A8A80` (cdecl, devuelve en `EDX:EAX` la memoria física total), `0x005B1C10` (cdecl) y `0x0059BCA0` (thiscall). Ninguna usa convención por registro.

## Fuera de esta clase (marcado, sin reconstruir)

- **Padre:** `0x0059BCA0` es el destructor de `rage::datBase` (escribe la vtable `0x00D52950`). El destructor de `CPostFX` salta a él; se usa como externo.
- `0x00881F20` inicializa los dos miembros de `0xF0` bytes en `+0x80` y `+0x170`; tipo sin identificar.
- `0x00882800` y otros métodos cercanos (p. ej. `0x008825B0`, llamado con el puntero global `0x011E8F0C`) podrían ser de `CPostFX`, pero no hay evidencia por vtable; no se atribuyen. La creación del objeto (`0x390` bytes) está en `0x00883C20`.

Nombres de campo en comentarios: `plugin-sdk` (`plugin_IV/game_IV/rage/CPostFX.h`).
