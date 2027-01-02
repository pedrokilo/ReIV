#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::audMultitrackSound
// Layout, inheritance, signatures and behavior remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Sonido que crea hasta 8 sonidos hijos a partir de sus metadatos. Objeto de 0xB8 bytes, vtable
// 0x00DDF694. Sin símbolos: campos por desplazamiento y nombres de función descriptivos (ranura de vtable
// o papel en el EXE). Campos usados aquí: +0x40 (byte, banco del pool), +0x48 (8 bytes, índice de cada
// hijo en el pool; 0xFF = sin hijo), +0x70 (bits 0xC0000), +0x94 (puntero a los metadatos: byte 0 = número
// de hijos; entradas de 8 bytes desde el byte 1: identificador y un segundo dword), +0x9C (segundo dword
// de las 2 primeras entradas), +0xB0 (número de hijos), +0xB4 y +0xB5 (bytes de estado).
struct audMultitrackSoundDependencies {
    void* context;
    std::uint32_t vtable00DDF694;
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
class audMultitrackSound {
public:
    static void* Constructor(void* self, const audMultitrackSoundDependencies& deps);               // 0x00CFE890
    static void Destructor(void* self, const audMultitrackSoundDependencies& deps);                 // 0x00CFE8D0
    // Ranura 7 (thiscall, ret 0xC). third apunta a 24 bytes que se reponen antes de crear cada hijo.
    static bool Initialise(void* self, std::uint32_t first, std::uint32_t second, void* third,
        const audMultitrackSoundDependencies& deps);                                                // 0x00CFE940
    // Ranura 5 (thiscall, ret 4).
    static void* DeletingDestructor(void* self, std::uint32_t flags,
        const audMultitrackSoundDependencies& deps);                                                // 0x00CFF030
};
} }

namespace reiv { namespace memory_map { namespace type_be8cae99ada46557 {
inline constexpr char name[] = "rage::audMultitrackSound";
inline constexpr char mangled[] = ".?AVaudMultitrackSound@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::audSound";
inline constexpr std::uint32_t type_descriptor_va = 0x00f43ab8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b43ab8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ed2004u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ddf694u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_be8cae99ada46557 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 10u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00ce1ec0u, 0x008e1ec0u, 0x00ddf694u, 0, "FUN_00ce1ec0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fa0u, 0x008e0fa0u, 0x00ddf694u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1000u, 0x008e1000u, 0x00ddf694u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fd0u, 0x008e0fd0u, 0x00ddf694u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1e60u, 0x008e1e60u, 0x00ddf694u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cff030u, 0x008ff030u, 0x00ddf694u, 5, "FUN_00cff030", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0bc0u, 0x008e0bc0u, 0x00ddf694u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cfe940u, 0x008fe940u, 0x00ddf694u, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1220u, 0x008e1220u, 0x00ddf694u, 8, "FUN_00ce1220", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0092c4d0u, 0x0052c4d0u, 0x00ddf694u, 9, "FUN_0092c4d0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only_stack_pop machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
