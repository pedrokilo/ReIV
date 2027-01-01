#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::ptxDomain
// Own vtable function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Dominio de partículas, base rage::datBase. Campos sin nombre: +0x08 selector de forma,
// cuatro rage::rmPtfxKeyframe en +0x10/+0x38/+0x60/+0x88 y vectores en +0xE0 y +0xF0.
// Nombres de función descriptivos (número de ranura de la vtable 0x00EB85A0).
struct ptxDomainDependencies {
    void* context;
    std::uint32_t vtable00EB85A0;
    std::uint32_t vtable00D52950;                          // rage::datBase
    void* const* (*threadSlots)(void* context);
    const std::uint32_t* global00E93650;                   // bits de float
    const std::uint32_t* global018A8484;
    void (*call005802A0)(void* context, void* member);     // this en ESI
    std::uint32_t (*call005803B0)(void* context, void* member, float key, const float* value);  // stdcall
    // thiscall(float, uint32), ret 8; ranura 5 de Box, Sphere y Cylinder.
    std::uint32_t (*call00558190)(void* context, void* self, float time, std::uint32_t argument);
    std::uint32_t (*call00559380)(void* context, void* self, float time, std::uint32_t argument);
    std::uint32_t (*call00559A30)(void* context, void* self, float time, std::uint32_t argument);
};
class ptxDomain {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxDomainDependencies& deps); // 0x00557500
    static std::uint32_t Slot1(void* self, const ptxDomainDependencies& deps);                               // 0x00557F80
    static float* Slot2(const void* self, float* out);                                                       // 0x00557450
    static float* Slot3(const void* self, float* out);                                                       // 0x00557480
    static float* Slot4(float* out);                                                                         // 0x005574B0
    // Devuelve EAX tal como queda en el original (retorno del externo, o selector - 2).
    static std::uint32_t Slot5(void* self, float time, std::uint32_t argument, const ptxDomainDependencies& deps); // 0x00558030
    static std::uint32_t Slot6(const ptxDomainDependencies& deps);                                           // 0x005574D0
};
} }

namespace reiv { namespace memory_map { namespace type_fd8302bd1f354a5f {
inline constexpr char name[] = "rage::ptxDomain";
inline constexpr char mangled[] = ".?AVptxDomain@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c248cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc248cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f003d8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb85a0u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_fd8302bd1f354a5f {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 7u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00557500u, 0x00157500u, 0x00eb85a0u, 0, "FUN_00557500", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00557f80u, 0x00157f80u, 0x00eb85a0u, 1, "FUN_00557f80", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00557450u, 0x00157450u, 0x00eb85a0u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00557480u, 0x00157480u, 0x00eb85a0u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005574b0u, 0x001574b0u, 0x00eb85a0u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00558030u, 0x00158030u, 0x00eb85a0u, 5, "FUN_00558030", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005574d0u, 0x001574d0u, 0x00eb85a0u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
