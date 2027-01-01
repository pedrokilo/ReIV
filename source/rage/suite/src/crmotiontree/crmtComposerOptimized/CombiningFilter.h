#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtComposerOptimized::CombiningFilter
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage { namespace crmtComposerOptimizedTypes {
struct CombiningFilterDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB6F70;  // rage::crFrameFilters<8,0>
    std::uint32_t vtable00EB6F88;
    std::uint32_t vtable00D52950;  // rage::datBase
    // Constructor de cada entrada de field_C (0x005133F0, this en ECX, sin reconstruir).
    void* (__fastcall* construct005133F0)(void* element, void* unused);
};
// field_C: 8 punteros a filtros; field_2C: número de entradas; field_30: máscara por entrada.
class CombiningFilter {
public:
    static void* Construct(void* self, const CombiningFilterDependencies& deps);                // 0x00512990
    // 0x005129D0: cuerpo compartido con la vtable de rage::crFrameFilters<8,0>.
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const CombiningFilterDependencies& deps);
    // 0x00512A00: devuelve bool en AL. Los 24 bits altos de EAX dependen de lo que deje
    // cada filtro hijo y no se comparan.
    static std::uint32_t Slot3(void* self, std::uint32_t argument0, std::uint32_t argument1, std::uint32_t argument2);
    static std::uint32_t Slot4(void* self);                                                     // 0x00512A90
    // Función del padre rage::crFrameFilters<8,0> que llama Slot4.
    static std::uint32_t CrFrameFilters80Slot4(void* self);                                     // 0x005133B0
};
} } }

namespace reiv { namespace memory_map { namespace type_cf10036d61265065 {
inline constexpr char name[] = "rage::crmtComposerOptimized::CombiningFilter";
inline constexpr char mangled[] = ".?AVCombiningFilter@crmtComposerOptimized@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crFrameFilters<8,0>;rage::crFrameFilter;rage::atReferenceCounter;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c0928u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc0928u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd7a8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6f88u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_cf10036d61265065 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 5u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005129d0u, 0x001129d0u, 0x00eb6f88u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050b6e0u, 0x0010b6e0u, 0x00eb6f88u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0050b6f0u, 0x0010b6f0u, 0x00eb6f88u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00512a00u, 0x00112a00u, 0x00eb6f88u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00512a90u, 0x00112a90u, 0x00eb6f88u, 4, "FUN_00512a90", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
