#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::rageShaderMaterialTemplate
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct rageShaderMaterialTemplateDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EBB520;               // rage::rageShaderMaterialTemplate
    const std::uint32_t* global018A874C;        // lo devuelve la ranura 1
    // Destructores de los subobjetos (thiscall, sin argumentos), fuera de esta clase.
    void(__fastcall* destroy00670C10)(void* member, void* unused);  // +0x68, rage::rsmRunTimeVertexColourDescriptions
    void(__fastcall* destroy0066F9E0)(void* member, void* unused);  // +0x58, rage::rsmSourceVertexColourDescriptions
    void(__fastcall* destroy006508F0)(void* member, void* unused);  // +0x10, sin clase atribuida
};
// Sin fuentes de nombres de campos:
//   field_04, field_08, field_0C: memoria del asignador; field_10: subobjeto (vtable 0x00EBB514);
//   field_58 y field_68: subobjetos de los tipos RTTI de arriba. Tamaño total sin verificar.
// Los nombres de función son descriptivos: no hay símbolos.
class rageShaderMaterialTemplate {
public:
    // Devuelve el EAX que deja el original (field_08, o lo que devolvió la última liberación).
    static std::uint32_t Destruct(void* self, const rageShaderMaterialTemplateDependencies& deps);  // 0x00653A20
    static void* DeletingDestructor(void* self, std::uint32_t flags,
                                    const rageShaderMaterialTemplateDependencies& deps);          // 0x00652A40
    static std::uint32_t Slot1(const rageShaderMaterialTemplateDependencies& deps);                // 0x00652A30
};
} }

namespace reiv { namespace memory_map { namespace type_e1b861de15f9ad5b {
inline constexpr char name[] = "rage::rageShaderMaterialTemplate";
inline constexpr char mangled[] = ".?AVrageShaderMaterialTemplate@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c5010u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc5010u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f04938u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb520u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_e1b861de15f9ad5b {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00652a40u, 0x00252a40u, 0x00ebb520u, 0, "FUN_00652a40", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00652a30u, 0x00252a30u, 0x00ebb520u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
