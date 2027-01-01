#pragma once
#include <cstdint>
#include "crmtRequestSource_1_77ed73fe66fd.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtRequestExtrapolate
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtRequestExtrapolateDependencies {
    crmtRequestSource1Dependencies source;
    std::uint32_t vtable00EB6EC4;
    void* (__cdecl* call0050BB60)(void* tree);  // crea el nodo
    // 0x0050BC30: nodo en ESI, field_1C en ECX, cuatro argumentos en la pila (ret 0x10).
    void (*call0050BC30)(void* node, std::uint32_t value1C, std::uint32_t value18,
                         std::uint32_t value20, std::uint32_t value24, std::uint32_t value25);
};
// +0x14: origen (crmtRequestSource<1>); +0x18 float; +0x1C, +0x20 dwords; +0x24, +0x25 bytes.
class crmtRequestExtrapolate {
public:
    static void* Construct(void* self, std::uint32_t value18, std::uint32_t value1C, std::uint32_t value20,
                           std::uint32_t value24, std::uint32_t value25,
                           const crmtRequestExtrapolateDependencies& deps);                     // 0x00511AA0
    static std::uint32_t Destruct(void* self, const crmtRequestExtrapolateDependencies& deps);  // 0x00511B00
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtRequestExtrapolateDependencies& deps);      // 0x00511A70
    static std::uint32_t Slot1(void* self);                                                     // 0x00511B50
    static void* Slot2(void* self, void* tree, void* oldNode,
                       const crmtRequestExtrapolateDependencies& deps);                         // 0x00511B60
};
} }

namespace reiv { namespace memory_map { namespace type_a6029068e329c271 {
inline constexpr char name[] = "rage::crmtRequestExtrapolate";
inline constexpr char mangled[] = ".?AVcrmtRequestExtrapolate@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtRequestSource<1>;rage::crmtRequest";
inline constexpr std::uint32_t type_descriptor_va = 0x010c08d8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc08d8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd70cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6ec4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_a6029068e329c271 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00511a70u, 0x00111a70u, 0x00eb6ec4u, 0, "FUN_00511a70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00511b50u, 0x00111b50u, 0x00eb6ec4u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x00511b60u, 0x00111b60u, 0x00eb6ec4u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
