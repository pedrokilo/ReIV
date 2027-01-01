#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::rageShaderMaterialUserData
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct rageShaderMaterialUserDataDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EBB968;               // rage::rageShaderMaterialUserData
    const std::uint32_t* global018A8794;        // lo devuelve la ranura 1
    // En el original 0x006703C0 recibe el objeto en ESI y no tiene argumentos en la pila.
    void (*call006703C0)(void* context, void* self);
    // Destructores de los subobjetos (thiscall, sin argumentos), fuera de esta clase.
    void(__fastcall* destroy00670C10)(void* member, void* unused);          // +0x2C
    std::uint32_t(__fastcall* destroy0066F9E0)(void* member, void* unused); // +0x1C; su EAX puede ser el retorno
};
// Sin fuentes de nombres de campos:
//   field_04, field_0C, field_14: memoria del asignador; field_12 y field_1A: palabras de 16 bits
//   que condicionan liberar field_0C y field_14; field_1C y field_2C: subobjetos. Tamaño sin verificar.
// Los nombres de función son descriptivos: no hay símbolos.
class rageShaderMaterialUserData {
public:
    // Devuelve el EAX que deja el original (destructor de field_1C, campo leído o última liberación).
    static std::uint32_t Destruct(void* self, const rageShaderMaterialUserDataDependencies& deps); // 0x00670340
    static void* DeletingDestructor(void* self, std::uint32_t flags,
                                    const rageShaderMaterialUserDataDependencies& deps);          // 0x00670310
    static std::uint32_t Slot1(const rageShaderMaterialUserDataDependencies& deps);                // 0x00670140
};
} }

namespace reiv { namespace memory_map { namespace type_70ef3106060b5a39 {
inline constexpr char name[] = "rage::rageShaderMaterialUserData";
inline constexpr char mangled[] = ".?AVrageShaderMaterialUserData@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c5398u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc5398u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f04e84u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb968u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_70ef3106060b5a39 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00670310u, 0x00270310u, 0x00ebb968u, 0, "FUN_00670310", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00670140u, 0x00270140u, 0x00ebb968u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
