#pragma once
#include <cstdint>
#include "crmtRequest.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtRequestAnimation
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtRequestAnimationDependencies {
    crmtRequestDependencies request;
    std::uint32_t vtable00EB6D84;
    const std::uint32_t* value00E93650;         // constante 1.0f de .rdata
    void* (__cdecl* call0050EED0)(void* tree);  // crea el nodo
    // 0x0050F020: nodo en ESI, field_14 en EDI, dos floats en la pila (ret 8).
    void (*call0050F020)(void* node, void* value14, std::uint32_t value18, std::uint32_t value1C);
    void (*call00510D50)(void* oldNode, void* newNode, std::uint32_t flag);  // EAX, EDI, pila
};
// +0x14: puntero con contador de referencias de 16 bits en su +4; +0x18, +0x1C: floats;
// +0x20, +0x21, +0x22: bytes.
class crmtRequestAnimation {
public:
    static void* Construct(void* self, void* value14, std::uint32_t value18, std::uint32_t value1C,
                           const crmtRequestAnimationDependencies& deps);                      // 0x00510020
    static std::uint32_t Destruct(void* self, const crmtRequestAnimationDependencies& deps);   // 0x005100C0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtRequestAnimationDependencies& deps);       // 0x0050FFF0
    static std::uint32_t Slot1(void* self);                                                    // 0x00510140
    static std::uint32_t Set20_21(void* self, std::uint32_t value20, std::uint32_t value21);            // 0x00510180
    static void* Slot2(void* self, void* tree, void* oldNode,
                       const crmtRequestAnimationDependencies& deps);                          // 0x005101B0
};
} }

namespace reiv { namespace memory_map { namespace type_8fdd2347e758e20c {
inline constexpr char name[] = "rage::crmtRequestAnimation";
inline constexpr char mangled[] = ".?AVcrmtRequestAnimation@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtRequest";
inline constexpr std::uint32_t type_descriptor_va = 0x010c079cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc079cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd47cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6d84u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_8fdd2347e758e20c {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0050fff0u, 0x0010fff0u, 0x00eb6d84u, 0, "FUN_0050fff0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00510140u, 0x00110140u, 0x00eb6d84u, 1, "FUN_00510140", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005101b0u, 0x001101b0u, 0x00eb6d84u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
