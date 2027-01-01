#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crFrame
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crFrameDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB94D4;  // rage::crFrame
    std::uint32_t vtable00D61B88;  // rage::crFrameDofVector3
    std::uint32_t vtable00D61BC4;  // rage::crFrameDofQuaternion
    std::uint32_t vtable00DB8EEC;  // rage::crFrameDofFloat
    std::uint32_t vtable00EB9494;  // rage::crFrameDofInt
};
// field_4, field_8: palabras sin nombre conocido. field_C/field_10/field_12: array
// (punteros a rage::crFrameDof, número, capacidad). Los nombres de función son descriptivos.
class crFrame {
public:
    static void* Construct(void* self, const crFrameDependencies& deps);                              // 0x0058C850
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crFrameDependencies& deps);                          // 0x0058C870
    static std::uint32_t Destruct(void* self, const crFrameDependencies& deps);                       // 0x0058C9C0
    static std::uint32_t ReleaseDofs(void* self);                                                     // 0x0058CA20 (this en ESI)
    static void* Slot1(std::uint32_t type, const crFrameDependencies& deps);                          // 0x0058DA30
    static std::uint32_t Slot2(void* dof);                                                            // 0x0058DA40
    static void* CreateDof(std::uint32_t type, const crFrameDependencies& deps);                      // 0x0058C660 (tipo en AL)
};
} }

namespace reiv { namespace memory_map { namespace type_90986c160192d13e {
inline constexpr char name[] = "rage::crFrame";
inline constexpr char mangled[] = ".?AVcrFrame@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c325cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc325cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f01d2cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb94d4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_90986c160192d13e {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0058c870u, 0x0018c870u, 0x00eb94d4u, 0, "FUN_0058c870", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0058da30u, 0x0018da30u, 0x00eb94d4u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0058da40u, 0x0018da40u, 0x00eb94d4u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
