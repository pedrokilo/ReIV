#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crExpressionProcessor::ExpressionFilter
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage { namespace crExpressionProcessorTypes {
struct ExpressionFilterDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00D52950;  // rage::datBase
};
// RTTI rage::crExpressionProcessor::ExpressionFilter.
class ExpressionFilter {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const ExpressionFilterDependencies& deps); // 0x0050ECC0
    static bool Slot3(const void* self, std::uint8_t kind, std::uint16_t value);                    // 0x0050ECF0
    static std::uint32_t Slot4(const void* self);                                                   // 0x0050ED70
};
} } }

namespace reiv { namespace memory_map { namespace type_6e12e1955cfddb66 {
inline constexpr char name[] = "rage::crExpressionProcessor::ExpressionFilter";
inline constexpr char mangled[] = ".?AVExpressionFilter@crExpressionProcessor@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crFrameFilter;rage::atReferenceCounter;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c05d8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc05d8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd0d8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6c7cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_6e12e1955cfddb66 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 5u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0050ecc0u, 0x0010ecc0u, 0x00eb6c7cu, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050b6e0u, 0x0010b6e0u, 0x00eb6c7cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0050b6f0u, 0x0010b6f0u, 0x00eb6c7cu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050ecf0u, 0x0010ecf0u, 0x00eb6c7cu, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050ed70u, 0x0010ed70u, 0x00eb6c7cu, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
