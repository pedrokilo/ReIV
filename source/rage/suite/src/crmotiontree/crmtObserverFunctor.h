#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtObserverFunctor
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtObserverFunctorDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB6BAC;  // rage::crmtObserverFunctor
    std::uint32_t vtable00EB6B98;  // rage::crmtObserver
    std::uint32_t vtable00D52950;  // rage::datBase
};
// field_4: contador de referencias (atReferenceCounter); field_8: objeto observado.
// field_10/field_14/field_16: array (datos, número, capacidad) de entradas de 0x14 bytes:
//   +0 clave; +4 functor de 0x10 bytes, cuya palabra +0xC (entrada +0x10) es la función
//   cdecl(functor, evento, observador).
// Los nombres de función son descriptivos: no hay símbolos.
class crmtObserverFunctor {
public:
    static void* Construct(void* self, const crmtObserverFunctorDependencies& deps);                  // 0x0050B7F0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtObserverFunctorDependencies& deps);              // 0x0050B810
    static std::uint32_t Destruct(void* self, const crmtObserverFunctorDependencies& deps);           // 0x0050B840
    static std::uint32_t Slot3(void* self, const void* event);                                        // 0x0050B8C0
    static void* Add(void* self, std::uint32_t key, const void* functor,
                     const crmtObserverFunctorDependencies& deps);                                    // 0x0050B900
    static std::uint32_t Reset(void* self, const crmtObserverFunctorDependencies& deps);              // 0x0050B930
    static void* GrowEntries(void* array, const crmtObserverFunctorDependencies& deps);               // 0x0050B970 (array en ESI)
    static void* AllocateEntries(std::uint32_t count, const crmtObserverFunctorDependencies& deps);   // 0x0050BA00 (count en EAX)
    // Función del padre rage::crmtObserver, incluida porque Destruct la necesita.
    static std::uint32_t ParentDetach(void* observer, void* subject);                                 // 0x00510E40 (subject en EAX)
};
} }

namespace reiv { namespace memory_map { namespace type_8a9aed56cb91f39a {
inline constexpr char name[] = "rage::crmtObserverFunctor";
inline constexpr char mangled[] = ".?AVcrmtObserverFunctor@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtObserver;rage::atReferenceCounter;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c044cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc044cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efce20u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6bacu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_8a9aed56cb91f39a {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 4u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0050b810u, 0x0010b810u, 0x00eb6bacu, 0, "FUN_0050b810", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050b6e0u, 0x0010b6e0u, 0x00eb6bacu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0050b6f0u, 0x0010b6f0u, 0x00eb6bacu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050b8c0u, 0x0010b8c0u, 0x00eb6bacu, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
