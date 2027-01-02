# `rage::fragDrawable` (base `rage::rmcDrawable`)

4 funciones confirmadas. Código: `source/rage/suite/src/fragment/fragDrawable.{h,cpp}`. Vtable `0x00EB813C`
comprobada por RTTI, igual que las ranuras 0, 5 y 22. Los nombres de función son descriptivos.

```powershell
pwsh reversing/Classes/fragDrawable/run.ps1
```

20000 semillas por función sin diferencias y 9/9 mutaciones detectadas (una, `jmp` → `call`, por excepción),
sobre memoria sintética y con los cuerpos leídos del EXE (`…- copia`, SHA-256 verificado). `GetFixup` y
`FindOld` son también los originales en el lado original; TLS, asignador, `0x005A8CB0` y las demás
dependencias son sustitutos que anotan cada llamada. Compara `EAX` completo, traza y 16 KB; en los
originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. Ninguna tiene instrucciones x87. No compara
`ECX`/`EDX`/flags. Única relajación: la clave que `FindByName` pasa a `0x00553560` es un local del llamador y
se compara por contenido. **Sin probar jugando.** Los hooks están abajo.

## Integración

| VA | Nombre | Convención original | Sitios `call` |
| --- | --- | --- | ---: |
| `0x00552200` | `fragDrawable::DeletingDestructor` | thiscall, flags (bit 0 libera), `ret 4`, devuelve `this` | 0 (vtable) |
| `0x005524E0` | `fragDrawable::FindByName` | thiscall, 1 argumento, `ret 4`, `EAX` de `0x00553560` | 0 (vtable) |
| `0x00552E80` | `fragDrawable::Load` | `jmp 0x00635500`; thiscall, 3 argumentos, `ret 0xC` | 0 (vtable) |
| `0x00552F20` | `fragDrawable::ResourceConstructor` | **registros**: `ECX` = `this`, `EAX` = argumento, `EDI` = `datResource*`, `ret`, devuelve `this`; conserva `EBX`/`ESI`/`EDI` | 3 (`0x00550BA9`, `0x00550C27`, `0x00550C8E`) |

## Hooks

Grupo `fragDrawable`, cuatro sitios, `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch11.cpp`; enlaces en `ReplacementDepsBatch11.cpp`, todos por `Map`). `reversing/Hooks/hooked-fragdrawable.cpp` repite el banco a través de cada hook, con mutaciones de registros.

- Puente de entrada solo para `0x00552F20` (manejador). Sus tres llamadores no leen `EAX`/`ECX`/`EDX` heredados tras el `call`.
- Externos con registros por `RegCall`: `0x00552230` (`EDI`), `0x006361C0` (`ESI`), `0x00553350` y `0x00553660` (`EAX`), `0x00553560` (`EAX` y `ECX`). Un análisis estático de registros vivos a la entrada (llamadas directas; no sigue virtuales) no encontró más entradas, tampoco el `datResource*` que la original mantiene en `EDI`.
- `0x00552E80` mide 5 bytes (un `jmp rel32`): el desvío cabe justo.

- `ResourceConstructor` usa `datResource::GetFixup` reconstruido. Al fallar, este consulta el `datResource` del
  TLS (no el de `EDI`) para decidir el aviso.
- No reconstruidas (no confirmadas): `0x00552230` (destructor), `0x00552FE0`, `0x00553350`, `0x00553660`,
  `0x00553560`, `0x005535D0`.
- Compilar `fragDrawable.cpp` junto a `datResource.cpp` y `core/GameAbi.cpp`; añadir `hooks.csv`, catálogo y la
  fila en `reversing/Classes/README.md`. `fragDrawable.h` conserva su bloque generado de hooks pendientes.
