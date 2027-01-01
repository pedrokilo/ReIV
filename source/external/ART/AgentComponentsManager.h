#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: ART::AgentComponentsManager
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace ART {
struct AgentComponentsManagerDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    // Dirección del juego de cada cadena que el original pasa al asignador de ART.
    std::uint32_t address00E16AF4, address00E16AF8, address00E16AFC, address00E16B00,
        address00E16B04, address00E16B08, address00E16B0C, address00E16B10;
    std::uint32_t vtable00EBA5FC;
    std::uint32_t vtable00EBA5EC;  // ART::SegmentLoader
    void (*call00D10D10)(void* context, void* destination, const void* source, std::uint32_t size);  // cdecl
};
// field_8 lleva a una tabla de funciones de memoria ([[field_8+4]+4]): 0 reservar,
// 8 liberar, 0x18 su dato de usuario. field_10: pares {puntero, tamaño}.
class AgentComponentsManager {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const AgentComponentsManagerDependencies& deps);            // 0x005D7090
    static bool Slot1(void* self, std::uint32_t index, std::uint32_t kind, const void* source,
                      std::uint32_t size, const AgentComponentsManagerDependencies& deps);            // 0x005D70F0
    static bool Slot2(void* self, std::uint32_t index, const AgentComponentsManagerDependencies& deps); // 0x005D7160
};
} }

namespace reiv { namespace memory_map { namespace type_2b4835eddf975561 {
inline constexpr char name[] = "ART::AgentComponentsManager";
inline constexpr char mangled[] = ".?AVAgentComponentsManager@ART@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "ART::SegmentLoader";
inline constexpr std::uint32_t type_descriptor_va = 0x010c3d58u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc3d58u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f03318u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eba5fcu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_2b4835eddf975561 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005d7090u, 0x001d7090u, 0x00eba5fcu, 0, "FUN_005d7090", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005d70f0u, 0x001d70f0u, 0x00eba5fcu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005d7160u, 0x001d7160u, 0x00eba5fcu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
