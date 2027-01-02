#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::grcIndexBufferD3D
// Some function bodies have scoped reconstruction evidence; layout remains partially unknown.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Vtable 0x00EBB4D4, padre rage::grcIndexBuffer (vtable 0x00EBB320). Campos sin nombre:
// field_04 número de índices de 16 bits, field_08 datos del padre, field_0C IDirect3DIndexBuffer9*,
// field_10 copia en memoria (sombra), field_14 D3DPOOL, field_18 últimas banderas de bloqueo,
// field_1C / field_20 siguiente y anterior de la lista de búferes.
// Nombres de función descriptivos (ranura de vtable o papel en el EXE).
struct grcIndexBufferD3DDependencies {
    void* context;
    std::uint32_t vtable00EBB4D4;
    std::uint32_t vtable00EBB320;                   // padre
    std::uint32_t vtable00D52950;                   // base del padre
    std::uint32_t queue019AF3A8;                    // cola de liberación (dirección reubicada)
    std::uint32_t function00D49250;                 // rutina de atexit (dirección reubicada)
    std::uint32_t* listHead018A8738;
    std::uint32_t* bytes018A8730;
    std::uint32_t* alignedBytes018A8734;
    const std::uint8_t* flag018A8627;
    const std::uint8_t* flag018A8634;
    const std::uint8_t* mode00FC7E7B;
    std::uint32_t* initFlags01A4FBC4;
    void* const* device0188AB48;                    // IDirect3DDevice9*
    void* const* (*threadSlots)(void* context);
    void (*sleep)(void* context, std::uint32_t milliseconds);      // IAT 0x00D4D268
    void (*copy00D10D10)(void* context, void* to, const void* from, std::uint32_t size);
    void (*call006242D0)(void* context);
    void (*call00D0CA92)(void* context, std::uint32_t function);   // atexit
    void (*call006237D0)(void* context, std::uint32_t queue, void* resource);  // EAX, EDI
    void (*call0064F0E0)(void* context, void* self);               // this en ESI
    void (*call0064F120)(void* context, void* self);               // this en EDI
};
class grcIndexBufferD3D {
public:
    static void* DeletingDestructor(void* self, std::uint32_t flags, const grcIndexBufferD3DDependencies& deps);  // 0x0064F030
    static void Create(void* self, const grcIndexBufferD3DDependencies& deps);                  // 0x0064F060
    static void Destructor(void* self, const grcIndexBufferD3DDependencies& deps);              // 0x0064F210
    static void* Lock(void* self, std::uint32_t flags, const grcIndexBufferD3DDependencies& deps);  // 0x0064F2F0
    static void* LockReadOnly(void* self, const grcIndexBufferD3DDependencies& deps);           // 0x0064F380
    static void* LockWrite(void* self, const grcIndexBufferD3DDependencies& deps);              // 0x0064F390
    static void Unlock(void* self, const grcIndexBufferD3DDependencies& deps);                  // 0x0064F3A0
    static bool Release(void* self, const grcIndexBufferD3DDependencies& deps);                 // 0x0064F410
    static bool Restore(void* self, const grcIndexBufferD3DDependencies& deps);                 // 0x0064F480
    static void Upload(void* self, const grcIndexBufferD3DDependencies& deps);                  // 0x0064F4A0
    // PADRE rage::grcIndexBuffer, ranura 0.
    static void* ParentDeletingDestructor(void* self, std::uint32_t flags,
        const grcIndexBufferD3DDependencies& deps);                                             // 0x00646030
};
} }

namespace reiv { namespace memory_map { namespace type_477ec5a6d8c22d5f {
inline constexpr char name[] = "rage::grcIndexBufferD3D";
inline constexpr char mangled[] = ".?AVgrcIndexBufferD3D@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::grcIndexBuffer;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c4f98u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc4f98u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f04850u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb4d4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_477ec5a6d8c22d5f {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 6u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0064f030u, 0x0024f030u, 0x00ebb4d4u, 0, "FUN_0064f030", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f380u, 0x0024f380u, 0x00ebb4d4u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f390u, 0x0024f390u, 0x00ebb4d4u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f3a0u, 0x0024f3a0u, 0x00ebb4d4u, 3, "FUN_0064f3a0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f410u, 0x0024f410u, 0x00ebb4d4u, 4, "FUN_0064f410", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f480u, 0x0024f480u, 0x00ebb4d4u, 5, "FUN_0064f480", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
