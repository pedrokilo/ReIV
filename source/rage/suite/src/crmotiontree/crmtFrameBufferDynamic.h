#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtFrameBufferDynamic
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtFrameBufferDynamicDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB6FA0;
    std::uint32_t vtable00D83F34;  // rage::crmtFrameBuffer
    std::uint32_t vtable00EB94D4;  // el de los nodos que reserva
    // Importaciones del ejecutable: se leen de la tabla de importación.
    void (__stdcall* const* deleteCriticalSection)(void*);
    void (__stdcall* const* enterCriticalSection)(void*);
    void (__stdcall* const* leaveCriticalSection)(void*);
    void (*call0058C9C0)(void* context, void* node);  // thiscall
    // Original: nodo en EDI y tres argumentos en la pila.
    void (*call0058CAB0)(void* context, void* node, std::uint32_t source, std::uint32_t first, std::uint32_t second);
};
// field_4: lista de nodos libres; field_8: lista de nodos en uso; enlace en node+0x14.
// field_C: CRITICAL_SECTION (se usa si su primera palabra no es cero).
class crmtFrameBufferDynamic {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtFrameBufferDynamicDependencies& deps);            // 0x00513EE0
    static void Destroy(void* self, const crmtFrameBufferDynamicDependencies& deps);                  // 0x00514030 (this en ESI)
    static void* Slot1(void* self, const crmtFrameBufferDynamicDependencies& deps);                   // 0x005140A0
    static void Slot2(void* self, void* node, const crmtFrameBufferDynamicDependencies& deps);        // 0x00514130
};
} }

namespace reiv { namespace memory_map { namespace type_579994503d6e3600 {
inline constexpr char name[] = "rage::crmtFrameBufferDynamic";
inline constexpr char mangled[] = ".?AVcrmtFrameBufferDynamic@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crmtFrameBuffer";
inline constexpr std::uint32_t type_descriptor_va = 0x010c09fcu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc09fcu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd924u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6fa0u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_579994503d6e3600 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00513ee0u, 0x00113ee0u, 0x00eb6fa0u, 0, "FUN_00513ee0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005140a0u, 0x001140a0u, 0x00eb6fa0u, 1, "FUN_005140a0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00514130u, 0x00114130u, 0x00eb6fa0u, 2, "FUN_00514130", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
