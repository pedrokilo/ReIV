#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::SkyDome
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Dependencias externas. Los nombres llevan la dirección original: no hay símbolos.
struct SkyDomeDependencies {
    void* context;
    std::uint32_t vtable00DC4D64;        // vtable de rage::SkyDome
    std::uint32_t vtable00D52950;        // vtable de rage::datBase
    const std::uint32_t* global00D8F340;  // se copian como bits (float)
    const std::uint32_t* global00DC4D5C;
    const std::uint32_t* global00D7817C;
    void* const* (*threadSlots)(void* context);              // tabla TLS del hilo (fs:[0x2C])
    void (__fastcall* construct0052C1B0)(void* object);      // rage::SkyhatMiniNoise, this en ECX
    void (__fastcall* construct0054A220)(void* object);      // rage::ProceduralTextureSkyhat, this en ECX
    void (__fastcall* destruct0052C330)(void* object);       // rage::SkyhatMiniNoise, this en ECX
    void (__fastcall* release0061FEE0)(void* object);        // this en ECX
    void (__cdecl* destroy0052E8B0)(void* object);           // el original recibe el objeto en ESI
    void (__cdecl* destruct0054A2E0)(void* object);          // el original recibe el objeto en ESI
    void (__fastcall* destruct0052E6F0)(void* self);         // SkyDome::Destruct (ECX)
};
// Objeto de 0x330 bytes (IV SDK, SkyDome.h). Se accede por desplazamiento: field_<desplazamiento>.
class SkyDome {
public:
    static void* Construct(void* self, const SkyDomeDependencies& deps);                                        // 0x00C826B0
    static void Destruct(void* self, const SkyDomeDependencies& deps);                                          // 0x0052E6F0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const SkyDomeDependencies& deps);    // 0x0052DA30
};
} }

namespace reiv { namespace memory_map { namespace type_6bda372d48e8c571 {
inline constexpr char name[] = "rage::SkyDome";
inline constexpr char mangled[] = ".?AVSkyDome@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c10a4u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc10a4u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00efe4ccu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00dc4d64u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_6bda372d48e8c571 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 1u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0052da30u, 0x0012da30u, 0x00dc4d64u, 0, "FUN_0052da30", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
