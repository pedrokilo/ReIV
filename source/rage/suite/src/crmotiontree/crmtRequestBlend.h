#pragma once
#include <cstdint>
#include "crmtRequestSource_2_2416d6ba70dd.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtRequestBlend
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtRequestBlendDependencies {
    crmtRequestSource2Dependencies source;
    std::uint32_t vtable00EB6EA4;
    void* (__cdecl* call00515FF0)(void* tree);  // crea el nodo
    // 0x005160F0: nodo en ESI, objeto en EDI, cuatro valores en la pila (ret 0x10).
    void (__cdecl* call005160F0)(void* node, std::uint32_t field28, std::uint32_t field1C,
                                 std::uint32_t field20, std::uint32_t field24, std::uint32_t field2C);
};
// +0x1C y +0x20: float (se pasan como bits), +0x24: byte, +0x28 y +0x2C: objetos con referencias
// (ranura 1 añade, ranura 2 suelta). Los nombres de función son descriptivos: no hay símbolos.
class crmtRequestBlend {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtRequestBlendDependencies& deps);          // 0x005115C0
    static void* Construct(void* self, std::uint32_t field14, std::uint32_t field18, std::uint32_t field1C,
                           std::uint32_t field20, const crmtRequestBlendDependencies& deps);  // 0x005115F0
    static std::uint32_t Destruct(void* self, const crmtRequestBlendDependencies& deps);      // 0x00511690
    static void Slot1(void* self);                                                            // 0x00511700
    static void SetField1C(void* self, std::uint32_t value);                                  // 0x00511740
    static void SetField28(void* self, void* object);                                         // 0x00511770
    static void* Slot2(void* self, void* tree, void* oldNode,
                       const crmtRequestBlendDependencies& deps);                             // 0x005117A0
};
} }

namespace reiv { namespace memory_map { namespace type_b95a1b28d1d1d8df {
inline constexpr char name[] = "rage::crmtRequestBlend";
inline constexpr char mangled[] = ".?AVcrmtRequestBlend@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtRequestSource<2>;rage::crmtRequest";
inline constexpr std::uint32_t type_descriptor_va = 0x010c0888u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc0888u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd634u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6ea4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_b95a1b28d1d1d8df {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005115c0u, 0x001115c0u, 0x00eb6ea4u, 0, "FUN_005115c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00511700u, 0x00111700u, 0x00eb6ea4u, 1, "FUN_00511700", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005117a0u, 0x001117a0u, 0x00eb6ea4u, 2, "FUN_005117a0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
