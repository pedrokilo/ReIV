#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crWeightSet
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crWeightSetDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB94E4;
    std::uint32_t vtable00D52950;  // rage::datBase
    void (*call0058BB10)(void* context, void* array, std::uint32_t count);  // thiscall
};
class crWeightSet {
public:
    static void* Construct(void* self, const crWeightSetDependencies& deps);                          // 0x0059A8E0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const crWeightSetDependencies& deps); // 0x0059A910
    static void* Construct(void* self, void* source, const crWeightSetDependencies& deps);            // 0x0059A940
    static void Destruct(void* self, const crWeightSetDependencies& deps);                            // 0x0059A980 (this en ESI)
    static void Reset(void* self, void* source, const crWeightSetDependencies& deps);                 // 0x0059AA00
};
} }

namespace reiv { namespace memory_map { namespace type_fabdbf5e40532d7e {
inline constexpr char name[] = "rage::crWeightSet";
inline constexpr char mangled[] = ".?AVcrWeightSet@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c32c0u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc32c0u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f01e0cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb94e4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_fabdbf5e40532d7e {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 1u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0059a910u, 0x0019a910u, 0x00eb94e4u, 0, "FUN_0059a910", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
