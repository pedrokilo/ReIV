#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::rageShaderMaterialGroup
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct rageShaderMaterialGroupDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    const std::uint32_t* g018A879C;
    std::uint32_t vtable00EBB980;
    // Convenciones por registro en el original: 0x0061DE90 recibe el array en EDI y el
    // número en la pila; 0x006709C0 el número en EAX y el array en la pila.
    void (*call0061DE90)(void* context, void* array, std::uint32_t count);
    void (*call006709C0)(void* context, std::uint32_t count, void* array);
};
class rageShaderMaterialGroup {
public:
    static std::uint32_t GetGlobal18A879C(const rageShaderMaterialGroupDependencies& deps);        // 0x006707A0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const rageShaderMaterialGroupDependencies& deps);         // 0x00670920
    static void Destruct(void* self, const rageShaderMaterialGroupDependencies& deps);              // 0x00670950
};
} }

namespace reiv { namespace memory_map { namespace type_b2d7c52a17e69103 {
inline constexpr char name[] = "rage::rageShaderMaterialGroup";
inline constexpr char mangled[] = ".?AVrageShaderMaterialGroup@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c53fcu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc53fcu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f04f14u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb980u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_b2d7c52a17e69103 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00670920u, 0x00270920u, 0x00ebb980u, 0, "FUN_00670920", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x006707a0u, 0x002707a0u, 0x00ebb980u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
