#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::CPostFX
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct CPostFXDependencies {
    void* context;
    std::uint32_t vtable00D666C8;
    const std::uint32_t* global00D50398;  // bits de un float constante
    std::uint8_t* global011E8F10;
    std::uint8_t* global011E8F12;
    void (*call00881F20)(void* context, void* self);            // thiscall, miembro de 0xF0 bytes
    void (*call00882800)(void* context, std::uint32_t value);   // cdecl
    std::uint64_t (*call005A8A80)(void* context);               // cdecl, EDX:EAX
    void (*call005B1C10)(void* context, void* memory);          // cdecl, libera
    void (*call0059BCA0)(void* context, void* self);            // thiscall, destructor de rage::datBase
};
class CPostFX {
public:
    static void* Construct(void* self, const CPostFXDependencies& deps);                                        // 0x00882B70
    static void Destruct(void* self, const CPostFXDependencies& deps);                                          // 0x00882590
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const CPostFXDependencies& deps);    // 0x00882C70
};
} }

namespace reiv { namespace memory_map { namespace type_c3ad12857a2e3741 {
inline constexpr char name[] = "rage::CPostFX";
inline constexpr char mangled[] = ".?AVCPostFX@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x00f21714u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b21714u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ec13a0u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d666c8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_c3ad12857a2e3741 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 1u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00882c70u, 0x00482c70u, 0x00d666c8u, 0, "FUN_00882c70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
