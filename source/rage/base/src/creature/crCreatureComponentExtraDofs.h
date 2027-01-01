#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crCreatureComponentExtraDofs
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage { namespace crCreatureComponentExtraDofsTypes {
struct ExtraDofsDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB9550;    // rage::crCreatureComponentExtraDofs
    std::uint32_t vtable00EB94EC;    // rage::crCreatureComponent
    std::uint32_t vtable00EB94D4;    // objeto de 0x14 bytes que crea Initialize
    std::uint32_t descriptor01089FBC;
    // Externas sin reconstruir. Las originales reciben argumentos en registro (indicado),
    // así que en el juego no se pueden enlazar solo con C++.
    std::uint32_t (*call00524C80)(void* reference);                                      // EAX
    std::uint32_t (*call0058E1F0)(void* const* holder, void* argument, void* filter);    // EDI = filter
    std::uint32_t (*call0058CAB0)(void* destination, void* source, std::uint32_t flag,
                                  std::uint32_t argument);                              // EDI = destination
    std::uint32_t (*call00592200)(void* const* destinationHolder, void* source);         // EAX = holder
    std::uint32_t (*call005922D0)(void* source, void* const* destinationHolder);         // EAX = source
};
// field_4 y field_8: de la clase base; field_C y field_10: objetos propios (destructor virtual).
class crCreatureComponentExtraDofs {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const ExtraDofsDependencies& deps); // 0x0059B620
    static void* Create(const ExtraDofsDependencies& deps);                                  // 0x0059B680
    static std::uint32_t PlacementConstruct(void* memory, const ExtraDofsDependencies& deps); // 0x0059B6D0
    static void* Clone(const void* self, const ExtraDofsDependencies& deps);                 // 0x0059B700
    static std::uint32_t Slot10(const ExtraDofsDependencies& deps);                          // 0x0059B750
    static std::uint32_t Initialize(void* self, std::uint32_t argument, void* source,
                                    const ExtraDofsDependencies& deps);                      // 0x0059B760
    // 0x0059B870: sin retorno propio; EAX es el del último destructor hijo (0 aquí si no hay).
    static std::uint32_t Release(void* self);
    static std::uint32_t Slot4(void* self, void* argument0, void* argument1, const ExtraDofsDependencies& deps); // 0x0059B8B0
    static std::uint32_t Slot5(void* self, void* argument0, void* argument1, const ExtraDofsDependencies& deps); // 0x0059B8E0
    static std::uint32_t Slot6(void* self, void* argument0, std::uint32_t argument1, const ExtraDofsDependencies& deps); // 0x0059B900
    static std::uint32_t Slot7(void* self, void* argument0, void* argument1, const ExtraDofsDependencies& deps); // 0x0059B920
    static std::uint32_t Slot8(void* self, const ExtraDofsDependencies& deps);               // 0x0059B940
};
} } }

namespace reiv { namespace memory_map { namespace type_2d0eddfdb63e9c0c {
inline constexpr char name[] = "rage::crCreatureComponentExtraDofs";
inline constexpr char mangled[] = ".?AVcrCreatureComponentExtraDofs@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crCreatureComponent";
inline constexpr std::uint32_t type_descriptor_va = 0x010c333cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc333cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f01eecu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb9550u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_2d0eddfdb63e9c0c {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 12u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0059b620u, 0x0019b620u, 0x00eb9550u, 0, "FUN_0059b620", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b9c0u, 0x0019b9c0u, 0x00eb9550u, 1, "FUN_0059b9c0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageWriteValidation/evidence/runtime-summary.json; 64 calls; set_u32 at synthetic field offset/value 8; isolated storage only; no game-owned objects; no complete class layout established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059b870u, 0x0019b870u, 0x00eb9550u, 2, "FUN_0059b870", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00eb9550u, 3, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only_stack_pop machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059b8b0u, 0x0019b8b0u, 0x00eb9550u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b8e0u, 0x0019b8e0u, 0x00eb9550u, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b900u, 0x0019b900u, 0x00eb9550u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b920u, 0x0019b920u, 0x00eb9550u, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b940u, 0x0019b940u, 0x00eb9550u, 8, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059ba10u, 0x0019ba10u, 0x00eb9550u, 9, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059b750u, 0x0019b750u, 0x00eb9550u, 10, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059b700u, 0x0019b700u, 0x00eb9550u, 11, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
