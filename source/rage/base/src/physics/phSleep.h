#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::phSleep
// Own function bodies have scoped reconstruction evidence; inheritance remains unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Objeto de 0x2C bytes, vtable 0x00EBBCE0. Campos: +0x04 m_fMinVelocity (IV-SDK); el resto sin
// nombre: field_08/0C (float), field_10/14 (enteros), field_18 (lo pone la ranura 1),
// field_1C (puntero recibido por el constructor), field_20/24 (enteros), field_28 (byte).
// Nombres de función descriptivos (ranura de vtable o papel en el EXE).
struct phSleepDependencies {
    void* context;
    std::uint32_t vtable00EBBCE0;
    std::uint32_t destructor006975C0;                     // argumento del iterador de destructores
    const std::uint32_t* global00FD2858;                  // bits de float
    const std::uint32_t* global00FD285C;
    const std::uint32_t* global010BF564;
    const void* const* slot1Entry00EBBCE4;                // thiscall sin argumentos
    void* const* (*threadSlots)(void* context);
    // 0x00401240: iterador de destructores de vector (stdcall de 4 argumentos).
    void (*call00401240)(void* context, void* array, std::uint32_t size, std::uint32_t count, std::uint32_t destructor);
    // 0x0069AEA0, sin reconstruir: this en ESI, out1 en EDI, ret 0x18. first/second son bits de float.
    void (*call0069AEA0)(void* context, void* self, float* out1, std::uint32_t first, std::uint32_t second,
        float* out2, float* out3, float* out4, float* out5);
};
class phSleep {
public:
    static void* DeletingDestructor(void* self, std::uint32_t flags, const phSleepDependencies& deps);  // 0x00697E40
    static void Destructor(void* self, const phSleepDependencies& deps);                                // 0x006975C0
    static void DefaultConstructor(void* self, const phSleepDependencies& deps);                        // 0x00697EB0
    static void* Constructor(void* self, std::uint32_t pointer, const phSleepDependencies& deps);       // 0x0069AD80
    static void Slot1(void* self);                                                                      // 0x0069AE90
    static bool Slot2(const void* self, const float& first, const float& second,
        const phSleepDependencies& deps);                                                               // 0x0069B1F0
};
} }

namespace reiv { namespace memory_map { namespace type_210cdffabc93189b {
inline constexpr char name[] = "rage::phSleep";
inline constexpr char mangled[] = ".?AVphSleep@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c5548u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc5548u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00f051c4u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebbce0u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_210cdffabc93189b {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00697e40u, 0x00297e40u, 0x00ebbce0u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0069ae90u, 0x0029ae90u, 0x00ebbce0u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0069b1f0u, 0x0029b1f0u, 0x00ebbce0u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
