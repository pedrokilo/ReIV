#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crCreatureComponentBlendShapes
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage { namespace crCreatureComponentBlendShapesTypes {
// Local que Initialize entrega a 0x0044EF60: recorrido de la tabla de cubetas de map.
struct BucketIterator { std::uint32_t bucket; void* node; void* map; };

struct BlendShapesDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB951C;    // rage::crCreatureComponentBlendShapes
    std::uint32_t vtable00EB94EC;    // rage::crCreatureComponent
    std::uint32_t descriptor01089FAC;
    // Externas sin reconstruir con ABI enlazable desde C++ (thiscall / stdcall).
    std::uint32_t (__fastcall* call0043B4C0)(void* self, void*, const void* address);
    std::uint32_t (__fastcall* call0043B540)(void* self, void*, std::uint32_t value);
    void (__stdcall* call00635C50)(std::uint32_t argument0, std::uint32_t argument1);
    void (__stdcall* call00635B80)(std::uint32_t argument0, std::uint32_t argument1);
    // Externas que reciben argumentos en registro (indicado): en el juego no se pueden enlazar
    // solo con C++.
    void (*call006461B0)(void* object, float value);                                   // ESI = object
    void (*call00659830)(void* mesh);                                                  // EDI
    void (*call006597B0)(void* mesh);                                                  // EDI
    void (*call006597F0)(void* mesh);                                                  // EDI
    void (*call00659880)(void* mesh);                                                  // EDI
    void (*call0044EF60)(BucketIterator* iterator);                                    // EAX
    void* (*call0058D7C0)(void* frame, std::uint16_t id, std::uint32_t type);          // EAX, CX
    bool (*call0058D6C0)(void* frame, void* entry);                                    // EDI = frame
    std::uint32_t (*call0058E020)(void* frame);                                        // EDX
};

// field_4 y field_8: de la clase base. field_C: entradas de 0x14 bytes (u16 en +0, cuatro float
// desde +4); field_10 / field_12: u16 usadas / reservadas.
class crCreatureComponentBlendShapes {
public:
    static void DefaultConstruct(void* self, const BlendShapesDependencies& deps);                 // 0x0059AB10
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const BlendShapesDependencies& deps); // 0x0059ABC0
    static void* Construct(void* self, std::uint32_t argument0, std::uint32_t argument1, void* source,
                           const BlendShapesDependencies& deps);                                   // 0x0059AC20
    static void* ResourceConstruct(void* self, void* resource, const BlendShapesDependencies& deps); // 0x0059ACF0
    static void* Create(const BlendShapesDependencies& deps);                                      // 0x0059ADA0
    static void* PlacementConstruct(void* resource, void* memory, const BlendShapesDependencies& deps); // 0x0059ADD0
    static void* Clone(const void* self, const BlendShapesDependencies& deps);                     // 0x0059ADF0
    static void* CopyConstruct(void* self, const void* source, const BlendShapesDependencies& deps); // 0x0059AE20
    static std::uint32_t Slot10(const BlendShapesDependencies& deps);                              // 0x0059AEC0
    // 0x0059AED0: sin retorno propio. Con la tabla vacia el EAX original es la direccion de un local.
    static std::uint32_t Initialize(void* self, std::uint32_t argument, std::uint32_t field18, void* field14,
                                    const BlendShapesDependencies& deps);
    static std::uint32_t Release(void* self, const BlendShapesDependencies& deps);                 // 0x0059B030
    static std::uint32_t Slot3(void* self, const BlendShapesDependencies& deps);                   // 0x0059B080
    // 0x0059B3A0, B3F0, B440, B4D0: con field_10 == 0 la original no calcula EAX.
    static std::uint32_t Slot4(void* self, void* frame, const BlendShapesDependencies& deps);      // 0x0059B3A0
    static std::uint32_t Slot5(void* self, void* frame, const BlendShapesDependencies& deps);      // 0x0059B3F0
    static std::uint32_t Slot6(void* self, void* frame, const BlendShapesDependencies& deps);      // 0x0059B440
    static std::uint32_t Slot7(void* self, void* frame, const BlendShapesDependencies& deps);      // 0x0059B4D0
    static std::uint32_t Slot8(void* self);                                                        // 0x0059B520
    static void* AllocateEntries(std::uint32_t count, const BlendShapesDependencies& deps);        // 0x0059B550
    static std::uint32_t CopyEntries(void* destination, const void* source,
                                     const BlendShapesDependencies& deps);                         // 0x0059B5B0
    // Constructor de recurso de la clase padre rage::crCreatureComponent.
    static void* BaseResourceConstruct(void* self, const BlendShapesDependencies& deps);           // 0x0059B970
};
} } }

namespace reiv { namespace memory_map { namespace type_b54ba1df180287b0 {
inline constexpr char name[] = "rage::crCreatureComponentBlendShapes";
inline constexpr char mangled[] = ".?AVcrCreatureComponentBlendShapes@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::crCreatureComponent";
inline constexpr std::uint32_t type_descriptor_va = 0x010c32e0u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc32e0u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f01e58u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb951cu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_b54ba1df180287b0 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 12u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0059abc0u, 0x0019abc0u, 0x00eb951cu, 0, "FUN_0059abc0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b9c0u, 0x0019b9c0u, 0x00eb951cu, 1, "FUN_0059b9c0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageWriteValidation/evidence/runtime-summary.json; 64 calls; set_u32 at synthetic field offset/value 8; isolated storage only; no game-owned objects; no complete class layout established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059b030u, 0x0019b030u, 0x00eb951cu, 2, "FUN_0059b030", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b080u, 0x0019b080u, 0x00eb951cu, 3, "FUN_0059b080", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b3a0u, 0x0019b3a0u, 0x00eb951cu, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b3f0u, 0x0019b3f0u, 0x00eb951cu, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b440u, 0x0019b440u, 0x00eb951cu, 6, "FUN_0059b440", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b4d0u, 0x0019b4d0u, 0x00eb951cu, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059b520u, 0x0019b520u, 0x00eb951cu, 8, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0059ba10u, 0x0019ba10u, 0x00eb951cu, 9, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059aec0u, 0x0019aec0u, 0x00eb951cu, 10, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0059adf0u, 0x0019adf0u, 0x00eb951cu, 11, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
