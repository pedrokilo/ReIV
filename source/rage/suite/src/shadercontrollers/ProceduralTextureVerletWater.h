#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::ProceduralTextureVerletWater
// Function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Dependencias externas. Los nombres llevan la dirección original: no hay símbolos.
struct ProceduralTextureVerletWaterDependencies {
    void* context;
    std::uint32_t vtable00EB807C;        // rage::ProceduralTextureVerletWater
    std::uint32_t vtable00EB7FE0;        // rage::ProceduralTexture
    std::uint32_t vtable00D52950;        // rage::datBase
    std::uint32_t vtable00EB7FFC;        // objeto de +0x84 (0x28 bytes)
    std::uint32_t vtable00EB801C;        // objeto de +0x88 (0x18 bytes)
    std::uint32_t vtable00EB803C;        // objeto de +0x8C (0x24 bytes)
    std::uint32_t function00549100;      // punteros que el constructor guarda en +0x90..+0xAC
    std::uint32_t function0054B230;
    std::uint32_t function0054B240;
    const std::uint32_t* global00DCE034;  // los seis primeros se copian como bits (float)
    const std::uint32_t* global01084450;
    const std::uint32_t* global00E03490;
    const std::uint32_t* global00E93650;
    const std::uint32_t* global00EBE13C;
    const std::uint32_t* global00EBDFE4;
    const std::uint32_t* global00E91DB4;
    void* const* global018A8630;         // objeto gráfico (se lee antes de cada llamada virtual)
    const std::uint32_t* global019AC988;
    const std::uint32_t* global018A8454;
    void* const* (*threadSlots)(void* context);  // tabla TLS del hilo (fs:[0x2C])
    void (__cdecl* register0054AEE0)(void* object, std::uint32_t global);  // original: EAX, EDI
    void (__cdecl* register0054AF90)(void* object, std::uint32_t global);  // original: EAX, EDI
    void (__cdecl* register0054B040)(void* object, std::uint32_t global);  // original: EAX, EDI
    void (__cdecl* call00548C70)(std::uint32_t global, std::uint32_t value);  // original: EAX + pila, ret 4
    bool (__cdecl* compare005AFA50)(void* delegate, const void* candidate);
    void (__stdcall* render00549B60)(void* self);  // no reconstruida (float/SIMD)
    void (__fastcall* load00575E60)(void* item, void* edx, void* owner);  // thiscall, ret 4
    void (__cdecl* load00575FD0)(void* item, void* owner);  // original: EAX + pila, ret 4
};
// Se accede por desplazamiento: field_<desplazamiento>.
class ProceduralTextureVerletWater {
    using Deps = ProceduralTextureVerletWaterDependencies;
public:
    static void* Construct(void* self, const Deps& deps);                                       // 0x00549690 (EAX)
    static void Destruct(void* self, const Deps& deps);                                         // 0x00549810 (ESI)
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const Deps& deps);   // 0x005497E0, ranura 0
    static void Slot1(void* self, const Deps& deps);                                            // 0x00549860
    static bool Slot2(void* self, const Deps& deps);                                            // 0x00549A80
    static void Slot3(void* self);                                                              // 0x00549AF0
    static void Slot4(void* self, const Deps& deps);                                            // 0x00549B50
    static std::uint32_t Slot5(const Deps& deps);                                               // 0x00548B40
    // Funciones del PADRE rage::ProceduralTexture, necesarias para las anteriores.
    static void ParentDestruct(void* self, const Deps& deps);                                   // 0x00575C00
    static void ParentLoad(void* self, const Deps& deps);                                       // 0x00575E00 (ESI)
};
} }

namespace reiv { namespace memory_map { namespace type_c2b6bfa2c66a2286 {
inline constexpr char name[] = "rage::ProceduralTextureVerletWater";
inline constexpr char mangled[] = ".?AVProceduralTextureVerletWater@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::ProceduralTexture;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c1e3cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc1e3cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00eff968u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb807cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_c2b6bfa2c66a2286 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 6u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005497e0u, 0x001497e0u, 0x00eb807cu, 0, "FUN_005497e0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00549860u, 0x00149860u, 0x00eb807cu, 1, "FUN_00549860", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00549a80u, 0x00149a80u, 0x00eb807cu, 2, "FUN_00549a80", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00549af0u, 0x00149af0u, 0x00eb807cu, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00549b50u, 0x00149b50u, 0x00eb807cu, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00548b40u, 0x00148b40u, 0x00eb807cu, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
