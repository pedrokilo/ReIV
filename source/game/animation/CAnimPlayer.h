#pragma once
#include <cstdint>
#include "game/templates/CPool.h"
#include "rage/base/src/system/engineMemory.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CAnimPlayer
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {
struct CAnimPlayerDependencies {
    rage::engineMemoryDependencies memory;
    std::uint32_t vtable00D8ACB8;    // CAnimPlayer
    std::uint32_t vtable00D8ACA4;    // crmtObserverPooledObject
    std::uint32_t function00C28820;  // puntero a código que se guarda en +0x20
    const float* constant00EBDED4;   // -1.0
    const float* constant00D50398;   // 1.0
    const float* constant00D886BC;   // -4.0
    const float* constant00D50978;   // 30.0
    const float* global011DDE7C;     // float global (sin nombre)
    reiv::CPool* const* global016397C8;  // pool de observadores
    // cdecl. Su EAX puede ser el retorno de Destruct.
    std::uint32_t(__cdecl* release009C0A70)(std::int32_t index);
    // thiscall sin argumentos (constructor de rage::crmtObserver, no reconstruido).
    void(__fastcall* construct0050B710)(void* self);
};
// Nombres de función descriptivos (no hay símbolos); campos sin nombre, por desplazamiento.
class CAnimPlayer {
public:
    static std::uint32_t Reset(void* self, const CAnimPlayerDependencies& deps);               // 0x00A4C280
    static void* Construct(void* self, const CAnimPlayerDependencies& deps);                   // 0x00A4D920
    static std::uint32_t Destruct(void* self, const CAnimPlayerDependencies& deps);            // 0x00A4D980
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const CAnimPlayerDependencies& deps);                // 0x00A4DC50
    // Devuelven un float en ST0 sin redondear a simple; double conserva ese valor.
    // Definidas en CAnimPlayerX87.cpp (x87, /arch:IA32).
    static double Slot1(const void* self, const CAnimPlayerDependencies& deps);                // 0x00A4C3B0
    static double Slot2(const void* self, const CAnimPlayerDependencies& deps);                // 0x00A4D670
    // Partes SSE de Slot1/Slot2 (dependen de MXCSR); definidas en CAnimPlayer.cpp.
    static bool IsEqual(const float& value, const float& other);                               // ucomiss
    static void ClampedRate(const float& rate, const float& scale, const float& one, float& result);
};
} }

namespace reiv { namespace memory_map { namespace type_bc80406d92556d05 {
inline constexpr char name[] = "CAnimPlayer";
inline constexpr char mangled[] = ".?AVCAnimPlayer@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x00f366e0u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b366e0u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ec7d6cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d8acb8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_bc80406d92556d05 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00a4dc50u, 0x0064dc50u, 0x00d8acb8u, 0, "FUN_00a4dc50", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a4c3b0u, 0x0064c3b0u, 0x00d8acb8u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a4d670u, 0x0064d670u, 0x00d8acb8u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
