#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: ART::AssetManager
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace ART {
struct AssetManagerDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    // Dirección del juego de cada cadena que el original pasa al asignador de ART.
    std::uint32_t address00E16A90, address00E16A94, address00E16A98, address00E16A9C;
    std::uint32_t vtable00EBA60C;
    std::uint32_t vtable00EBA5EC;  // ART::SegmentLoader
    void (*call00D10D10)(void* context, void* destination, const void* source, std::uint32_t size);  // cdecl
};
// field_8: como en AgentComponentsManager. field_14: entradas de 28 bytes (puntero en
// 0x14). field_18 y field_24: otros bloques propios.
class AssetManager {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const AssetManagerDependencies& deps); // 0x005D7B90
    static void Destruct(void* self, const AssetManagerDependencies& deps);                           // 0x005D7BC0
    static bool Slot1(void* self, std::uint32_t index, std::uint32_t kind, const void* source,
                      std::uint32_t size, const AssetManagerDependencies& deps);                      // 0x005D7C40
    static bool Slot2(void* self, std::uint32_t index, std::uint32_t kind, const AssetManagerDependencies& deps); // 0x005D7CB0
};
} }

namespace reiv { namespace memory_map { namespace type_0793e273d6594100 {
inline constexpr char name[] = "ART::AssetManager";
inline constexpr char mangled[] = ".?AVAssetManager@ART@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "ART::SegmentLoader";
inline constexpr std::uint32_t type_descriptor_va = 0x010c3da4u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc3da4u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f033acu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eba60cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_0793e273d6594100 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005d7b90u, 0x001d7b90u, 0x00eba60cu, 0, "FUN_005d7b90", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005d7c40u, 0x001d7c40u, 0x00eba60cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005d7cb0u, 0x001d7cb0u, 0x00eba60cu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
