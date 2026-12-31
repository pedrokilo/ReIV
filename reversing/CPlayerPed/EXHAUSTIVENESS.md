# CPlayerPed: alcance del inventario (31 de diciembre de 2026)

La clase no está completa. La enumeración de la vtable es exacta para el binario canónico (82 slots, 77 destinos distintos, 64 compartidos con CPed) y los destinos conocidos están reconstruidos (101 de 101, [ReversedClasses.md](../../docs/ReversedClasses.md)). La enumeración no cubre todos los métodos no virtuales.

## Trabajo pendiente

- No virtuales sin adjudicar y candidatos: lista en [Pending.md](Pending.md) y recuento en [Inventory_CPed.md](../../docs/MemoryMap/Inventory_CPed.md).
- `9BEE90`, `9BF360`, `9C0A70`: auxiliares (parámetro explícito o sin receptor); no se atribuyen al jugador por cercanía.
- `88F660`: recibe el miembro embebido `+E7C` (desde `A606F3` y `9B431A`); es una dependencia de componente, sin reconstruir.
- `Update`, `Adjust` e `InputSelection` siguen en ensamblador en `CPlayerPed.h`.

Ya reconstruidos desde la versión anterior de esta nota: `9BF250` (`UpdateRelatedFlagsRaw`) y los receptores vecinos `9BE5F0`, `9BE790`, `9BEEF0`, `9BEF20`, `9BEF70`. `9C2680`, `9C2960` y `9C3090` se excluyen: sus llamadores pasan en ECX el puntero de `+0x224`. Las entradas históricas con `reconstructed:false` en la evidencia no indican que falte el código.

## Outside-range search

A canonical executable-section scan found397 candidate memory operands E7C..EF4 outside9BE000..9C4000. Exact instruction matches from old candidate entries retain316 hits across119 candidatefunctions;81 unaligned or stale-boundary hits remain excluded. This is a bounded candidate search, not an exhaustive class scan.

Fresh provider boundaries distinguish player consumers from members. Script wrappers `B92A00` and `B92B90` resolve817F20(index), read PlayerInfo+58C, and write EA7/EF4. `9C56E0` reads playerEF4 from getter817F40 while its explicit argument accesses another object's295C..296E. None preserves an incoming player thiscall receiver, so none is attributed as a new CPlayerPed member.

No new outside-range own player method is confirmed by this search. Additional offset matches require complete caller/receiver analysis; the absence of confirmation does not prove that no such methods exist.

## What blocks complete native ABI

The CPed base constructor8ABF10 and destructor8AC1E0 remain dependency contracts; their complete bodies and transitive lifetimes are required. Native callbacks must prove argument cleanup, AL/EAX returns, x87 ST0, preserved registers, globals and live ownership. Pool strideF00 and observedminimumEF8 are storage facts; they do not recover the original base extent or complete C++ inheritance layout. Embedded E80 extent and protected/playerlink/component lifetimes remain unresolved.

Original readable method/field names are optional for equivalent behavior: offset or VA labels can remain. Actual calling conventions, access widths, lifetime/ownership, exact layout boundaries and dependency behavior are required. A semantic name alone cannot close an ABI gap.

Evidence: `evidence/neighbor-receiver-adjudication.json`, `evidence/outside-range-adjudication.json`, `evidence/native-abi-completion-gaps.json`, and fresh provider records `rea-outside-instructions.json` / `rea-seven-player-callers.json`. No hooks, common sources or runtime probe were edited.
