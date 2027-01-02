#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::pgBasicScheduler
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct pgBasicSchedulerDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EBA17C;        // rage::pgBasicScheduler
    std::uint32_t* global018A860C;       // puntero a la instancia actual
    const float* constant00EBDECC;       // prioridad que queda al vaciar la petición pendiente
    // 0x005C9930: recibe la petición en EAX y el búfer en EDI; devuelve un identificador o 0.
    // No está reconstruida y su convención necesita un adaptador.
    std::uint32_t(*issue005C9930)(void* request, void* buffer);
};
// Sin fuentes de nombres:
//   field_04: petición activa; field_08: float (prioridad de la pendiente); field_0C: petición pendiente;
//   field_10: petición cuya retrollamada queda por hacer; field_14/field_18: retrollamadas (activa,
//   pendiente), cdecl(petición, búfer, argumento); field_1C/field_20/field_24: su argumento (pendiente,
//   activa, por hacer); +0x28: dos búferes de 0x604 bytes; field_C30: índice del siguiente búfer;
//   field_C34: lo que devolvió 0x005C9930. En la petición: field_04 identificador, field_08 bits de estado.
// Los nombres de función son la ranura de la vtable 0x00EBA17C.
class pgBasicScheduler {
public:
    static void* DeletingDestructor(void* self, std::uint32_t flags,
                                    const pgBasicSchedulerDependencies& deps);           // 0x005C95C0
    // Los argumentos cuarto y quinto del original no se usan. Devuelve el EAX que deja el original.
    static std::uint32_t Slot1(void* self, void* request, float priority, std::uint32_t callback,
                               std::uint32_t, std::uint32_t, std::uint32_t argument);    // 0x005C9600
    static std::uint32_t Slot2(void* self, std::uint32_t request,
                               const pgBasicSchedulerDependencies& deps);                // 0x005C96A0
    static std::uint32_t Slot3(void* self);                                              // 0x005C9680
    static std::uint32_t Slot4(void* self, void* request,
                               const pgBasicSchedulerDependencies& deps);                // 0x005C97C0
    static std::uint32_t Slot5(void* self, const pgBasicSchedulerDependencies& deps);    // 0x005C9720
    static std::uint32_t Slot6(void* self);                                              // 0x005C96D0
    static std::uint32_t Slot7(const void* self);                                        // 0x005C9700
    static void Slot8(void* self, std::uint32_t request);                                // 0x005C9830
};
} }

namespace reiv { namespace memory_map { namespace type_e33c51b767336ce0 {
inline constexpr char name[] = "rage::pgBasicScheduler";
inline constexpr char mangled[] = ".?AVpgBasicScheduler@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c3960u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc3960u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f02ac8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eba17cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_e33c51b767336ce0 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 9u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005c95c0u, 0x001c95c0u, 0x00eba17cu, 0, "FUN_005c95c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c9600u, 0x001c9600u, 0x00eba17cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c96a0u, 0x001c96a0u, 0x00eba17cu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c9680u, 0x001c9680u, 0x00eba17cu, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/rage/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; complete forward CFG reviewed; defined EAX mask only; expected_nodes_mask describes model paths, not instrumented native coverage", AddressOrigin::VirtualSlot, true, false, false},
    {0x005c97c0u, 0x001c97c0u, 0x00eba17cu, 4, "FUN_005c97c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c9720u, 0x001c9720u, 0x00eba17cu, 5, "FUN_005c9720", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c96d0u, 0x001c96d0u, 0x00eba17cu, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c9700u, 0x001c9700u, 0x00eba17cu, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/rage/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; complete forward CFG reviewed; defined EAX mask only; expected_nodes_mask describes model paths, not instrumented native coverage", AddressOrigin::VirtualSlot, true, false, false},
    {0x005c9830u, 0x001c9830u, 0x00eba17cu, 8, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/rage/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; complete forward CFG reviewed; defined EAX mask only; expected_nodes_mask describes model paths, not instrumented native coverage", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
