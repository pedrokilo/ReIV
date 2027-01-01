#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::phRopeContact
// Own function bodies have scoped reconstruction evidence; layout and signatures remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct phRopeContactDependencies {
    void* context;
    abi::ThreadSlots threadSlots;      // bloque: +8 asignador (ranura 3 libera)
    std::uint32_t vtable00EBCA64;      // rage::phRopeContact
    const float* threshold00DCC5D0;    // 1e-6; cuadrado mínimo de la fuerza
};
// Sin fuentes de nombres de campos ni de funciones (los nombres son descriptivos).
//   phRopeContact: +0x00 vtable; base phContact en +0x10 (RTTI, mdisp 16), 0xB0 bytes;
//     +0xC0 entradas de 0x40 bytes; +0x940 cuenta con signo.
//   phContact: vectores en +0x30..+0x78; field_A0 puntero a datos (dos extremos: +0x34/+0x38
//     objeto, +0x3C/+0x40 colisionador, +0x68/+0x70 índice); byte field_A4 (3 y 4 cambian la ranura).
//   Entrada: +0x00 colisionador, +0x04 objeto, +0x10 dirección, +0x20 punto, +0x30 escala,
//     +0x38 índice.
//   Colisionador: ranuras virtuales 22, 23, 35, 37, 38 y 39. Objeto: ranura 7. Sin reconstruir.
// Los argumentos `contact` apuntan al subobjeto phContact (this + 0x10).
class phRopeContact {
public:
    using Deps = phRopeContactDependencies;

    static void* DeletingDestructor(void* self, std::uint32_t flags, const Deps& deps);   // 0x0070BB60
    static std::uint32_t Reset(void* self);                                               // 0x0070D5A0
    static std::uint32_t GetIndex(const void* self, std::int32_t end);                    // 0x0070D5C0
    static std::uint32_t GetVector60(const void* self, std::int32_t end);                 // 0x0070D5F0
    static std::uint32_t GetVector40(const void* self, std::int32_t end);                 // 0x0070D620
    static std::int32_t FindObject(const void* self, std::uint32_t object, std::int32_t from);  // 0x0070D650
    static void ApplyForce(void* self, const Deps& deps);                                 // 0x0070D6F0
    static void ApplyForceWith(void* self, std::uint32_t argument, const float* force,
                               const Deps& deps);                                         // 0x0070D8A0
    static float SumVelocity6955F0(void* self, float time);                               // 0x0070DB60
    static float SumVelocity6956B0(void* self, float time);                               // 0x0070DC20
    static bool Slot10();                                                                 // 0x005FDCD0
    static std::int32_t GetCount(const void* self);                                       // 0x0070DD40
    static std::uint32_t GetEndObject(const void* self, std::int32_t end);                   // 0x0070DD50
    // EAX no se usa.
    static void GetEnd(void* self, std::int32_t end, std::uint32_t* object, std::uint32_t* collider,
                       std::uint32_t* index, float* point);                               // 0x0070DD80
    static float GetScale(const void* self, std::int32_t end);                            // 0x0070DDF0

    // Del padre rage::phContact (sin vtable) y sus auxiliares.
    static void ParentReset(void* contact);                                               // 0x00694780
    static void ParentGetEnd(void* contact, std::int32_t end, std::uint32_t* object,
                             std::uint32_t* collider, std::uint32_t* index, float* point);  // 0x00695770
    static void ParentApply(const void* contact, void* collider, const float* force,
                            const float* point, std::uint32_t index);                     // 0x00695080
    static void ParentApplyWith(const void* contact, void* collider, std::uint32_t argument,
                                const float* force, const float* point, std::uint32_t index);  // 0x006950D0
    static float* ParentVelocity6954C0(void* collider, void* object, float* out, float time,
                                       const float* point, std::uint32_t index);          // 0x006954C0
    static float* ParentVelocity695570(void* collider, void* object, float* out, float time,
                                       const float* point, std::uint32_t index);          // 0x00695570
    static float ParentNormalVelocity6955F0(const void* contact, float time);             // 0x006955F0
    static float ParentNormalVelocity6956B0(const void* contact, float time);             // 0x006956B0
};
} }

namespace reiv { namespace memory_map { namespace type_20e2a73c448b497d {
inline constexpr char name[] = "rage::phRopeContact";
inline constexpr char mangled[] = ".?AVphRopeContact@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::phContact";
inline constexpr std::uint32_t type_descriptor_va = 0x010c59f0u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc59f0u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f05bf0u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebca64u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_20e2a73c448b497d {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 15u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0070bb60u, 0x0030bb60u, 0x00ebca64u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/destructors/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; ONLY flags bit0 clear; writes vtable and returns this; freeing/TLS allocator branch statically excluded and NEVER called; does not validate deleting mode", AddressOrigin::VirtualSlot, true, false, false},
    {0x0070d5a0u, 0x0030d5a0u, 0x00ebca64u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070d5c0u, 0x0030d5c0u, 0x00ebca64u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070d5f0u, 0x0030d5f0u, 0x00ebca64u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/rage/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; complete forward CFG reviewed; defined EAX mask only; expected_nodes_mask describes model paths, not instrumented native coverage", AddressOrigin::VirtualSlot, true, false, false},
    {0x0070d620u, 0x0030d620u, 0x00ebca64u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/rage/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; complete forward CFG reviewed; defined EAX mask only; expected_nodes_mask describes model paths, not instrumented native coverage", AddressOrigin::VirtualSlot, true, false, false},
    {0x0070d650u, 0x0030d650u, 0x00ebca64u, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070d6f0u, 0x0030d6f0u, 0x00ebca64u, 6, "FUN_0070d6f0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070d8a0u, 0x0030d8a0u, 0x00ebca64u, 7, "FUN_0070d8a0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070db60u, 0x0030db60u, 0x00ebca64u, 8, "FUN_0070db60", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070dc20u, 0x0030dc20u, 0x00ebca64u, 9, "FUN_0070dc20", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00ebca64u, 10, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0070dd40u, 0x0030dd40u, 0x00ebca64u, 11, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/rage-art/evidence/runtime-summary.json; 64 isolated-storage calls; straight-line scalar body; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction; integer return validates only mask-defined EAX bits; EDX/high return and class semantics not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0070dd50u, 0x0030dd50u, 0x00ebca64u, 12, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070dd80u, 0x0030dd80u, 0x00ebca64u, 13, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0070ddf0u, 0x0030ddf0u, 0x00ebca64u, 14, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
