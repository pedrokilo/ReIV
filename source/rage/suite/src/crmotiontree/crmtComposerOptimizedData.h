#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtComposerOptimizedData
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtComposerOptimizedDataDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB6B88;  // la propia
    std::uint32_t vtable00EB6B78;  // rage::crmtComposerData
    std::uint32_t vtable00D52950;  // la que queda en cada elemento de 0x34 al destruirlo
    // Iterador de construcción de vectores, stdcall: (array, tamaño, número, constructor).
    void (*call00401020)(void* context, void* array, std::uint32_t size, std::uint32_t count, std::uint32_t constructor);
    std::uint32_t constructor0050A640;  // elementos de 0x30
    std::uint32_t constructor00512990;  // elementos de 0x34 (CombiningFilter)
};
// field_4: puntero a una tabla de punteros; field_8: número de entradas (16 bits).
// field_C: objeto cuya ranura 2 libera cada entrada.
// field_1C: 64 elementos de 0x30 enlazados por su offset 4; field_E1C: 64 de 0x34.
class crmtComposerOptimizedData {
public:
    static void* Construct(void* self, const crmtComposerOptimizedDataDependencies& deps);   // 0x00509A60 (this en ESI)
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtComposerOptimizedDataDependencies& deps); // 0x00509AF0
    // Los retornos reproducen el EAX que deja el original.
    static std::uint32_t Destruct(void* self, const crmtComposerOptimizedDataDependencies& deps);  // 0x00509B20
    static std::uint32_t Slot2(void* self);                                                  // 0x00509BD0
    // De la clase padre rage::crmtComposerData (destructor).
    static std::uint32_t ParentDestruct(void* self, const crmtComposerOptimizedDataDependencies& deps); // 0x005099D0
    // Auxiliar sin clase atribuida: original con el subobjeto (this+4) en ESI.
    static void ReleaseEntries00514500(void* entries);                                       // 0x00514500
};
} }

namespace reiv { namespace memory_map { namespace type_781a93fe69c34c61 {
inline constexpr char name[] = "rage::crmtComposerOptimizedData";
inline constexpr char mangled[] = ".?AVcrmtComposerOptimizedData@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtComposerData";
inline constexpr std::uint32_t type_descriptor_va = 0x010c03b4u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc03b4u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efccf8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6b88u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_781a93fe69c34c61 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00509af0u, 0x00109af0u, 0x00eb6b88u, 0, "FUN_00509af0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00509b90u, 0x00109b90u, 0x00eb6b88u, 1, "FUN_00509b90", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00509bd0u, 0x00109bd0u, 0x00eb6b88u, 2, "FUN_00509bd0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
