#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::audVariableCurveSound
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Sin reconstruir: las rutinas de la base rage::audSound y de su entorno. Todas son thiscall;
// __fastcall con un segundo argumento sin usar es equivalente.
struct audVariableCurveSoundDependencies {
    std::uint32_t vtable00DDF3A4;          // rage::audVariableCurveSound
    void* object01716F18;                  // this de 0x00CEF2F0
    void* object01718F78;                  // this de 0x00CFA900
    const std::uint32_t* global0171903C;   // tamaño de una ranura de sonido
    const std::uint32_t* global01719060;   // base de los bancos (0x6F40 bytes cada uno)
    void(__fastcall* audSoundConstruct)(void* self, void*);                                   // 0x00CE0B00
    void(__fastcall* curveConstruct)(void* curve, void*);                                     // 0x00CE4330
    std::uint8_t(__fastcall* audSoundInit)(void* self, void*, std::uint32_t, std::uint32_t,
                                           std::uint32_t);                                    // 0x00CE3560
    std::uint32_t(__fastcall* create00CEF2F0)(void* factory, void*, std::uint32_t metadata, void* parent,
                                              std::uint32_t, std::uint32_t);                  // 0x00CEF2F0
    void(__fastcall* setChild)(void* self, void*, std::uint32_t index, std::uint32_t child);  // 0x00CE1110
    void(__fastcall* curveInit)(void* curve, void*, std::uint32_t metadata);                  // 0x00CE4A50
    void(__fastcall* audSoundDestruct)(void* self, void*);                                    // 0x00CE1160
    void(__fastcall* deleteChild)(void* self, void*, std::uint32_t index);                    // 0x00CEBE90
    void(__fastcall* release00CFA900)(void* pool, void*, void* sound, std::uint32_t bank);    // 0x00CFA900
};
// Sin fuentes de nombres (campos por desplazamiento):
//   +0x40 byte: banco; +0x48 byte: ranura del sonido hijo (0xFF = ninguno); +0x94: metadatos;
//   +0xB0/+0xB4: las dos variables que devuelve la ranura 4 de la vtable; +0xB8: curva (0x28 bytes),
//   con su byte +0x26 (objeto +0xDE) como indicador. En los metadatos: +0 hijo, +4 y +8 variables,
//   +0xC curva. El objeto mide 0xE0.
class audVariableCurveSound {
public:
    static void* Construct(void* self, const audVariableCurveSoundDependencies& deps);       // 0x00CFDE20
    // Ranura 7. Devuelve bool: la original solo define AL.
    static bool Slot7(void* self, std::uint32_t argument1, std::uint32_t argument2, std::uint32_t argument3,
                      const audVariableCurveSoundDependencies& deps);                        // 0x00CFDE40
    static void* DeletingDestructor(void* self, std::uint32_t flags,
                                    const audVariableCurveSoundDependencies& deps);          // 0x00CFE1B0 (ranura 5)
};
} }

namespace reiv { namespace memory_map { namespace type_c9a78293082ad392 {
inline constexpr char name[] = "rage::audVariableCurveSound";
inline constexpr char mangled[] = ".?AVaudVariableCurveSound@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::audSound";
inline constexpr std::uint32_t type_descriptor_va = 0x00f43a60u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b43a60u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ed1f6cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ddf3a4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_c9a78293082ad392 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 10u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00ce1ec0u, 0x008e1ec0u, 0x00ddf3a4u, 0, "FUN_00ce1ec0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fa0u, 0x008e0fa0u, 0x00ddf3a4u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1000u, 0x008e1000u, 0x00ddf3a4u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fd0u, 0x008e0fd0u, 0x00ddf3a4u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1e60u, 0x008e1e60u, 0x00ddf3a4u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cfe1b0u, 0x008fe1b0u, 0x00ddf3a4u, 5, "FUN_00cfe1b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0bc0u, 0x008e0bc0u, 0x00ddf3a4u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cfde40u, 0x008fde40u, 0x00ddf3a4u, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1220u, 0x008e1220u, 0x00ddf3a4u, 8, "FUN_00ce1220", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0092c4d0u, 0x0052c4d0u, 0x00ddf3a4u, 9, "FUN_0092c4d0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only_stack_pop machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
