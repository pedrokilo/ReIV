#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::sysTimeManager
// Layout, inheritance, signatures and behavior remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

// Nombres descriptivos inferidos del código; no son símbolos confirmados. Los campos sin nombre
// se citan por desplazamiento.
namespace reiv { namespace rage {
struct sysTimeManagerDependencies {
    void* context;
    void* const* (*threadSlots)(void* context);     // tabla de fs:[0x2C]
    std::uint32_t vtable00EBA01C;
    std::uint64_t (__cdecl* ticks005AFB70)();       // contador de 64 bits (EDX:EAX)
    void (__fastcall* construct005AFDC0)(void* timer);  // thiscall sobre el subobjeto +0x38
    const float* global010C0300;                    // 1/60
    const float* constant00E86A68;                  // 60
    const float* constant00E93650;                  // 1
    const float* constant00E93B54;                  // 0
    const float* constant00E7DE90;                  // 0,1
    const float* constant00E776D8;                  // 0,0001
    const float* global018A85D8;                    // segundos por tick
    void* global019A5AB8;                           // instancia estática
};
class sysTimeManager {
public:
    // Ranura 0. thiscall(flags), ret 4; devuelve this.
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const sysTimeManagerDependencies& deps);  // 0x005C13C0
    // Ranura 1. thiscall sin argumentos, sin retorno.
    static void Reset(void* self, const sysTimeManagerDependencies& deps);                  // 0x005C13F0
    // Ranura 2. thiscall(float), ret 4, sin retorno. Un argumento >= 0 sustituye al tiempo medido.
    static void Update(void* self, float seconds, const sysTimeManagerDependencies& deps);  // 0x005C1430
    // cdecl sin argumentos; construye la instancia estática y la devuelve.
    static void* ConstructStaticInstance(const sysTimeManagerDependencies& deps);           // 0x005C12D0
private:
    // Partes x87, en sysTimeManagerX87.cpp (/arch:IA32).
    static void ElapsedSeconds(const std::int64_t& delta, const float& scale, float& stored);
    static void CopyX87(const float& from, float& to);
};
} }

namespace reiv { namespace memory_map { namespace type_41a7eadb168d9a1f {
inline constexpr char name[] = "rage::sysTimeManager";
inline constexpr char mangled[] = ".?AVsysTimeManager@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c38f8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc38f8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f029e4u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eba01cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_41a7eadb168d9a1f {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005c13c0u, 0x001c13c0u, 0x00eba01cu, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/destructors/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; ONLY flags bit0 clear; writes vtable and returns this; freeing/TLS allocator branch statically excluded and NEVER called; does not validate deleting mode", AddressOrigin::VirtualSlot, true, false, false},
    {0x005c13f0u, 0x001c13f0u, 0x00eba01cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005c1430u, 0x001c1430u, 0x00eba01cu, 2, "FUN_005c1430", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
