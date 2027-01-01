#pragma once
#include <cstdint>
#include "ptxRulePropList.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::ptxSpriteRulePropList
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Deriva de ptxRulePropList (0x31C bytes). Objeto de 0x4F0 bytes: 9 miembros
// rage::rmPtfxKeyframe de 0x34 bytes desde +0x31C. Nombres de función descriptivos.
struct ptxSpriteRulePropListDependencies {
    ptxRulePropListDependencies base;   // su context sirve a todos los externos
    std::uint32_t vtable00EB8760;
    const std::uint32_t* global018A8574;
    void (*call0055DA20)(void* context, void* self);   // this en EDI, Destruct
};
class ptxSpriteRulePropList {
public:
    static void* Construct(void* self, const ptxSpriteRulePropListDependencies& deps);                        // 0x0055D690
    static void* ResourceConstruct(void* self, void* resource, const ptxSpriteRulePropListDependencies& deps); // 0x00584740
    static void Destruct(void* self, const ptxSpriteRulePropListDependencies& deps);                          // 0x0055DA20
    static void Slot1(void* self, const ptxSpriteRulePropListDependencies& deps);                             // 0x0055D710
    static std::uint32_t Slot2(const ptxSpriteRulePropListDependencies& deps);                                // 0x0055D9E0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxSpriteRulePropListDependencies& deps); // 0x0055D9F0
};
} }

namespace reiv { namespace memory_map { namespace type_f0e336d3d47c8d51 {
inline constexpr char name[] = "rage::ptxSpriteRulePropList";
inline constexpr char mangled[] = ".?AVptxSpriteRulePropList@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::ptxRulePropList;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c2560u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc2560u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f00518u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb8760u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_f0e336d3d47c8d51 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0055d9f0u, 0x0015d9f0u, 0x00eb8760u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0055d710u, 0x0015d710u, 0x00eb8760u, 1, "FUN_0055d710", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0055d9e0u, 0x0015d9e0u, 0x00eb8760u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
