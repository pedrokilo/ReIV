#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::rmPtfxShader
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct rmPtfxShaderDependencies {
    void* context;
    std::uint32_t vtable00EB858C;
    const std::uint32_t* global018A847C;
    void* const* (*threadSlots)(void* context);  // tabla TLS del hilo (fs:[0x2C])
};
// Objeto de 0x20 bytes. Sin nombres de fuente real: field_<desplazamiento>.
class rmPtfxShader {
public:
    static void* Create(const rmPtfxShaderDependencies& deps);                                                    // 0x00556740
    static void Destruct(void* self, const rmPtfxShaderDependencies& deps);                                       // 0x00554B30
    static std::uint32_t Slot1(const rmPtfxShaderDependencies& deps);                                             // 0x00554BC0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const rmPtfxShaderDependencies& deps); // 0x00554BD0
};
} }

namespace reiv { namespace memory_map { namespace type_1d616d440ec19af1 {
inline constexpr char name[] = "rage::rmPtfxShader";
inline constexpr char mangled[] = ".?AVrmPtfxShader@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c2288u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc2288u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efffd4u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb858cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_1d616d440ec19af1 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00554bd0u, 0x00154bd0u, 0x00eb858cu, 0, "FUN_00554bd0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00554bc0u, 0x00154bc0u, 0x00eb858cu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
