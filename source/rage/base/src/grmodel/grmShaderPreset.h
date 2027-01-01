#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::grmShaderPreset
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct grmShaderPresetDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EBB2F4;  // rage::grmShaderPreset
    std::uint32_t vtable00D52950;  // rage::datBase
    // 0x0064FED0 (thiscall, sin argumentos): destructor del nodo de field_04, sin clase atribuida.
    void(__fastcall* destroy0064FED0)(void* node, void* unused);
};
// Tamaño 0x1C (paso del iterador de arrays). Sin fuentes de nombres:
//   field_04: nodo con destructor 0x0064FED0; field_08 y field_14: memoria del asignador;
//   field_0C: objeto con destructor virtual en la ranura 0; field_18, field_19: bytes.
//   field_10 no lo escribe el constructor.
// Los nombres de función son descriptivos: no hay símbolos.
class grmShaderPreset {
public:
    static void* Construct(void* self, const grmShaderPresetDependencies& deps);                       // 0x006422D0
    // Devuelve el EAX que deja el original (residuo de la última llamada o lectura).
    static std::uint32_t Destruct(void* self, const grmShaderPresetDependencies& deps);                // 0x006422F0
    static void* DeletingDestructor(void* self, std::uint32_t flags,
                                    const grmShaderPresetDependencies& deps);                          // 0x00642830
};
} }

namespace reiv { namespace memory_map { namespace type_19eb5f822e9b71b1 {
inline constexpr char name[] = "rage::grmShaderPreset";
inline constexpr char mangled[] = ".?AVgrmShaderPreset@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c4d7cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc4d7cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f04544u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb2f4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_19eb5f822e9b71b1 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 1u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00642830u, 0x00242830u, 0x00ebb2f4u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
