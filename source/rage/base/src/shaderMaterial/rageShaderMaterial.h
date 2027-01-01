#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::rageShaderMaterial
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct rageShaderMaterialDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EBB514;                       // rage::rageShaderMaterial
    const std::uint32_t* global018A8744;                // lo devuelve la ranura 1
    std::uint32_t(__cdecl* duplicate0051F940)(const char* text);  // copia una cadena con el asignador
    const char* string00E051E8;                         // "error.template"
    const char* string00E051F8;                         // "error"
};
// Sin fuentes de nombres de campos:
//   field_04: byte; field_10, field_14, field_2C, field_34: memoria del asignador; field_1C: objeto con
//   destructor virtual en la ranura 0; field_20, field_24: cadenas copiadas; field_38 y field_40: arrays de
//   punteros a objetos con destructor virtual, con cuenta (field_3C, field_44) y palabra que decide si se
//   liberan (field_3E, field_46). Tamaño total sin verificar.
// Los nombres de función son descriptivos: no hay símbolos.
class rageShaderMaterial {
public:
    // Devuelve el EAX que deja el original (field_24, o lo que devolvió la última liberación).
    static std::uint32_t Destruct(void* self, const rageShaderMaterialDependencies& deps);   // 0x006508F0
    static void* DeletingDestructor(void* self, std::uint32_t flags,
                                    const rageShaderMaterialDependencies& deps);           // 0x006504A0
    static std::uint32_t Slot1(const rageShaderMaterialDependencies& deps);                 // 0x00650490
    // El original recibe el objeto en ESI. EAX: field_40, o lo que devolvió su liberación.
    static std::uint32_t Reset(void* self, const rageShaderMaterialDependencies& deps);      // 0x00650EE0
    // Tramo final de Destruct (no es una función del original); separado para comprobarlo en el banco.
    static std::uint32_t ReleaseBuffers(void* self, const rageShaderMaterialDependencies& deps);
};
} }

namespace reiv { namespace memory_map { namespace type_46fbb1cfda4d2346 {
inline constexpr char name[] = "rage::rageShaderMaterial";
inline constexpr char mangled[] = ".?AVrageShaderMaterial@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c4fe8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc4fe8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f048f0u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb514u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_46fbb1cfda4d2346 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x006504a0u, 0x002504a0u, 0x00ebb514u, 0, "FUN_006504a0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00650490u, 0x00250490u, 0x00ebb514u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
