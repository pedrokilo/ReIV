#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::fragTuneStruct
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Dependencias externas. Los nombres llevan la dirección original: no hay símbolos.
struct fragTuneStructDependencies {
    void* context;
    std::uint32_t vtable00EB78F8;         // vtable de rage::fragTuneStruct
    std::uint32_t vtable00D52950;         // vtable de rage::datBase
    std::uint32_t vtable00D55F2C;         // vtable de los dos subobjetos en +0x81C y +0x82C
    std::uint32_t address00E7626C;        // cadena "$/tune/types/fragments"
    const std::uint32_t* global00EBE668;  // los ocho siguientes se copian como bits (float)
    const std::uint32_t* global00E93650;
    const std::uint32_t* global00E7DE90;
    const std::uint32_t* global00EBE5EC;
    const std::uint32_t* global00E0348C;
    const std::uint32_t* global00E03490;
    const std::uint32_t* global00E91DB8;
    const std::uint32_t* global0108434C;
    const std::uint32_t* global018A8448;  // puntero que devuelve la ranura 1
    const std::uint32_t* global019AB8DC;  // puntero; el bit 17 de su +0x28 cambia de asignador
    void* const* (*threadSlots)(void* context);                             // tabla TLS del hilo (fs:[0x2C])
    void (__cdecl* register00534420)();
    void (__stdcall* unregister005ADA30)(void* manager, void* structure);
};
// Objeto de 0x848 bytes (reserva en 0x00A73F21). Se accede por desplazamiento: field_<desplazamiento>.
class fragTuneStruct {
public:
    static void* Construct(void* self, const fragTuneStructDependencies& deps);                                       // 0x00534560
    static void Destruct(void* self, const fragTuneStructDependencies& deps);                                         // 0x005347A0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const fragTuneStructDependencies& deps);   // 0x00534770
    static std::uint32_t Slot1(const fragTuneStructDependencies& deps);                                               // 0x00534410
};
} }

namespace reiv { namespace memory_map { namespace type_9cd8892d0126b91f {
inline constexpr char name[] = "rage::fragTuneStruct";
inline constexpr char mangled[] = ".?AVfragTuneStruct@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c12acu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc12acu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efe7f8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb78f8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_9cd8892d0126b91f {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 2u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00534770u, 0x00134770u, 0x00eb78f8u, 0, "FUN_00534770", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00534410u, 0x00134410u, 0x00eb78f8u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
