#pragma once
#include <cstdint>
#include "crmtRequest.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtRequestFrame
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtRequestFrameDependencies {
    crmtRequestDependencies request;
    std::uint32_t vtable00EB6ED4;
    void* (__cdecl* call005159F0)(void* tree);                               // crea el nodo
    void (*call00510D50)(void* oldNode, void* newNode, std::uint32_t flag);  // EAX, EDI, pila
};
// +0x14: puntero que pasa al nodo (+0x1C); +0x18: byte que pasa al nodo (+0x20).
class crmtRequestFrame {
public:
    static void* Construct(void* self, std::uint32_t value14, std::uint32_t value18,
                           const crmtRequestFrameDependencies& deps);                          // 0x00511BE0
    static std::uint32_t Destruct(void* self, const crmtRequestFrameDependencies& deps);       // 0x00511C20
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtRequestFrameDependencies& deps);           // 0x00511BB0
    static std::uint32_t Slot1(void* self);                                                    // 0x00511C80
    static void* Slot2(void* self, void* tree, void* oldNode,
                       const crmtRequestFrameDependencies& deps);                              // 0x00511CA0
};
} }

namespace reiv { namespace memory_map { namespace type_5bfd1943eac421ef {
inline constexpr char name[] = "rage::crmtRequestFrame";
inline constexpr char mangled[] = ".?AVcrmtRequestFrame@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtRequest";
inline constexpr std::uint32_t type_descriptor_va = 0x010c0904u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc0904u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd75cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6ed4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_5bfd1943eac421ef {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00511bb0u, 0x00111bb0u, 0x00eb6ed4u, 0, "FUN_00511bb0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00511c80u, 0x00111c80u, 0x00eb6ed4u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00511ca0u, 0x00111ca0u, 0x00eb6ed4u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
