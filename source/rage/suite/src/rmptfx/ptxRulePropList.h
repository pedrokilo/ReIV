#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::ptxRulePropList
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Objeto de 0x31C bytes: vtable, array en +0x04 (puntero, cuenta +0x08, capacidad +0x0A) y
// 15 miembros rage::rmPtfxKeyframe de 0x34 bytes desde +0x10. Nombres de función descriptivos.
struct ptxRulePropListDependencies {
    void* context;
    std::uint32_t vtable00EB8750;
    std::uint32_t vtable00D52950;                 // rage::datBase
    void* const* (*threadSlots)(void* context);
    const std::uint32_t* global018A8570;
    void (*call0055CCF0)(void* context, void* member);                  // this en ESI
    void (*call005802A0)(void* context, void* member);                  // this en ESI
    void (*call00566A00)(void* context, std::uint32_t capacity, void* elements);  // EAX + pila
    void (*call00585000)(void* context, void* array, void* resource);   // EDI + pila
    void (*call00584610)(void* context, void* member, void* resource);  // EDI, EAX
    void (*call00584880)(void* context, void* self, void* member);      // stdcall
    void (*call005803B0)(void* context, void* member, float key, const float* value);  // stdcall
    void (*call0055CE20)(void* context, void* self);                    // thiscall, Destruct
};
class ptxRulePropList {
public:
    static void* Construct(void* self, const ptxRulePropListDependencies& deps);                        // 0x0055CD60
    static void* ResourceConstruct(void* self, void* resource, const ptxRulePropListDependencies& deps); // 0x00584660
    static void Destruct(void* self, const ptxRulePropListDependencies& deps);                          // 0x0055CE20
    static void SetupProperties(void* self, const ptxRulePropListDependencies& deps);                   // 0x0055CF00
    static void Slot1(void* self, const ptxRulePropListDependencies& deps);                             // 0x0055CEF0
    static std::uint32_t Slot2(const ptxRulePropListDependencies& deps);                                // 0x0055D650
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxRulePropListDependencies& deps); // 0x0055D660
};
} }

namespace reiv { namespace memory_map { namespace type_70673756397289e3 {
inline constexpr char name[] = "rage::ptxRulePropList";
inline constexpr char mangled[] = ".?AVptxRulePropList@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c258cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc258cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f00568u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb8750u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_70673756397289e3 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0055d660u, 0x0015d660u, 0x00eb8750u, 0, "FUN_0055d660", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0055cef0u, 0x0015cef0u, 0x00eb8750u, 1, "FUN_0055cef0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0055d650u, 0x0015d650u, 0x00eb8750u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
