#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::audWrapperSound
// Own function bodies have scoped reconstruction evidence; inheritance remains unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Sonido que crea y posee un sonido hijo. Objeto de 0xB0 bytes, vtable 0x00DDFF6C. Sin símbolos:
// campos por desplazamiento y nombres de función descriptivos (ranura de vtable o papel en el EXE).
// Campos de rage::audSound usados aquí: +0x39 (bit 0x40: el destructor no borra el hijo), +0x40 (byte,
// banco del pool), +0x48 (byte, índice del hijo en el pool; 0xFF = sin hijo), +0x94 (puntero cuyo primer
// dword identifica el sonido que hay que crear).
struct audWrapperSoundDependencies {
    void* context;
    std::uint32_t vtable00DDFF6C;
    const std::uint32_t* slotSize0171903C;       // tamaño de un hueco del pool de sonidos
    const std::uint32_t* pool01719060;           // dirección de los bancos; cada uno mide 0x6F40
    void* factory01716F18;                       // this de 0x00CEF2F0
    void* soundPool01718F78;                     // this de 0x00CFA900
    // rage::audSound, sin reconstruir. Todas thiscall.
    void (*audSoundConstructor00CE0B00)(void* context, void* self);
    void (*audSoundDestructor00CE1160)(void* context, void* self);
    bool (*audSoundInitialise00CE3560)(void* context, void* self, std::uint32_t first, std::uint32_t second,
        std::uint32_t third);
    void (*deleteChild00CEBE90)(void* context, void* self, std::uint32_t child);
    void* (*createSound00CEF2F0)(void* context, void* factory, std::uint32_t metadata, void* parent,
        std::uint32_t second, std::uint32_t third);
    void (*freeSound00CFA900)(void* context, void* pool, void* sound, std::uint32_t bank);
};
class audWrapperSound {
public:
    static void* Constructor(void* self, const audWrapperSoundDependencies& deps);                  // 0x00D02AB0
    static void Destructor(void* self, const audWrapperSoundDependencies& deps);                    // 0x00D02AD0
    // Ranura 7 (thiscall, ret 0xC).
    static bool Initialise(void* self, std::uint32_t first, std::uint32_t second, std::uint32_t third,
        const audWrapperSoundDependencies& deps);                                                   // 0x00D02B30
    // Ranura 5 (thiscall, ret 4).
    static void* DeletingDestructor(void* self, std::uint32_t flags, const audWrapperSoundDependencies& deps);  // 0x00D02D40
};
} }

namespace reiv { namespace memory_map { namespace type_673b928f05e4341e {
inline constexpr char name[] = "rage::audWrapperSound";
inline constexpr char mangled[] = ".?AVaudWrapperSound@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::audSound";
inline constexpr std::uint32_t type_descriptor_va = 0x00f43bccu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b43bccu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ed21ccu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ddff6cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_673b928f05e4341e {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 10u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00ce1ec0u, 0x008e1ec0u, 0x00ddff6cu, 0, "FUN_00ce1ec0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fa0u, 0x008e0fa0u, 0x00ddff6cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1000u, 0x008e1000u, 0x00ddff6cu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fd0u, 0x008e0fd0u, 0x00ddff6cu, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1e60u, 0x008e1e60u, 0x00ddff6cu, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00d02d40u, 0x00902d40u, 0x00ddff6cu, 5, "FUN_00d02d40", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0bc0u, 0x008e0bc0u, 0x00ddff6cu, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00d02b30u, 0x00902b30u, 0x00ddff6cu, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1220u, 0x008e1220u, 0x00ddff6cu, 8, "FUN_00ce1220", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0092c4d0u, 0x0052c4d0u, 0x00ddff6cu, 9, "FUN_0092c4d0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only_stack_pop machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
