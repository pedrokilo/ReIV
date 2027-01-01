#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtMotionTree
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtMotionTreeDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB6C5C;
    std::uint32_t vtable00D52950;  // rage::datBase
    // Original: objeto en ESI y un argumento en la pila.
    void (*call0050C890)(void* context, void* object, void* argument);
};
class crmtMotionTree {
public:
    static void* Construct(void* self, const crmtMotionTreeDependencies& deps);                      // 0x0050CB40
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const crmtMotionTreeDependencies& deps); // 0x0050CB70
    static void Destruct(void* self, const crmtMotionTreeDependencies& deps);                        // 0x0050CBB0
    static void Reset(void* self, const crmtMotionTreeDependencies& deps);                           // 0x0050CC10
};
} }

namespace reiv { namespace memory_map { namespace type_5f042a41ed3a65a0 {
inline constexpr char name[] = "rage::crmtMotionTree";
inline constexpr char mangled[] = ".?AVcrmtMotionTree@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::atReferenceCounter;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c0590u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc0590u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd088u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6c5cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_5f042a41ed3a65a0 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0050cb70u, 0x0010cb70u, 0x00eb6c5cu, 0, "FUN_0050cb70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050b6e0u, 0x0010b6e0u, 0x00eb6c5cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0050b6f0u, 0x0010b6f0u, 0x00eb6c5cu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
