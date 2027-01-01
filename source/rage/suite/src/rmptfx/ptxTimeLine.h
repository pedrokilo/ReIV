#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::ptxTimeLine
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct ptxTimeLineDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    const std::uint32_t* g018A857C;
    std::uint32_t vtable00EB89C4;
};
// self: objeto nativo; los nombres field_N son su desplazamiento.
class ptxTimeLine {
public:
    static std::uint32_t GetGlobal18A857C(const ptxTimeLineDependencies& deps);                   // 0x0056F960
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxTimeLineDependencies& deps); // 0x0056F970
    static void Destruct(void* self, const ptxTimeLineDependencies& deps);                        // 0x00585360
};
} }

namespace reiv { namespace memory_map { namespace type_3269f6653a178957 {
inline constexpr char name[] = "rage::ptxTimeLine";
inline constexpr char mangled[] = ".?AVptxTimeLine@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c2670u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc2670u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f007e4u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb89c4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_3269f6653a178957 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0056f970u, 0x0016f970u, 0x00eb89c4u, 0, "FUN_0056f970", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0056f960u, 0x0016f960u, 0x00eb89c4u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
