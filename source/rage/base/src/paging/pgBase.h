#pragma once
#include <cstdint>
#include "rage/base/src/data/datResource.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::pgBase
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct pgBaseDependencies {
    datResourceDependencies resource;      // su TLS da también el asignador (entrada 0 + 8)
    std::uint32_t vtable00DB43E8;          // rage::pgBase
    std::uint32_t vtable00D52950;          // rage::datBase
};
// +4 blockMap (Plugin SDK: pgPtr<BlockMap>).
class pgBase {
public:
    static void* DeletingDestructor(void* self, std::uint32_t flags, const pgBaseDependencies& deps);  // 0x005B4D30
    static void* Constructor(void* self, const pgBaseDependencies& deps);                              // 0x005B4D80
    static void Destructor(void* self, const pgBaseDependencies& deps);                                // 0x005B4E00
};
} }

namespace reiv { namespace memory_map { namespace type_c86622e1317e4696 {
inline constexpr char name[] = "rage::pgBase";
inline constexpr char mangled[] = ".?AVpgBase@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x0108f128u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8f128u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f02874u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00db43e8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_c86622e1317e4696 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005b4d30u, 0x001b4d30u, 0x00db43e8u, 0, "FUN_005b4d30", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00549100u, 0x00149100u, 0x00db43e8u, 1, "FUN_00549100", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00db43e8u, 2, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only_stack_pop machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
