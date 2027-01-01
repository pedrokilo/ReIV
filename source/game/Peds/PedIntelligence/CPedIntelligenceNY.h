#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CPedIntelligenceNY
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {
// Dependencias externas. Los nombres llevan la dirección original: no hay símbolos.
// fastcall con un segundo argumento sin usar equivale a thiscall (el llamado limpia).
struct CPedIntelligenceDependencies {
    std::uint32_t vtable00D81CE8;           // vtable de CPedIntelligence
    std::uint32_t vtable00D81CD8;           // vtable de CObjectScanner
    std::uint32_t callback00C88280;         // dirección de código guardada en +0x260
    const std::uint32_t* global00D50960;    // se copian como bits (float)
    const std::uint32_t* global00D7817C;
    const std::uint32_t* global011DDE74;
    const std::uint32_t* global00D81CE0;
    const std::uint32_t* global00D81C60;
    void (__fastcall* construct009C2DD0)(void* object);
    void (__fastcall* construct009E55A0)(void* object, void*, void* owner);
    void (__fastcall* construct00AA7A90)(void* object, void*, void* owner);
    void (__fastcall* construct00A52920)(void* object);
    void (__fastcall* construct00A52960)(void* object);
    void (__fastcall* construct00A50CA0)(void* object, void*, std::uint32_t value);
    void (__fastcall* construct00A50C80)(void* object);
    void (__fastcall* construct0089DEB0)(void* object, void*, std::uint32_t value);
    void (__cdecl* register0089DED0)(void* object);
    void (__fastcall* construct009A44A0)(void* object);
    void (__fastcall* destruct009A69C0)(void* object);
    void (__cdecl* unregister0089DF30)(void* object);
    void (__fastcall* destruct008A5690)(void* object);
    void (__fastcall* destruct00A52900)(void* object);
    void (__fastcall* destruct00A52980)(void* object);
    void (__fastcall* destruct00A52940)(void* object);
    void (__fastcall* destruct00AA80C0)(void* object);
    void (__fastcall* destruct009E55E0)(void* object);
    void (__fastcall* destruct009C3660)(void* object);
};

struct CPedIntelligenceNYDependencies {
    std::uint32_t vtable00E9F3DC;           // vtable de CPedIntelligenceNY
    std::uint32_t vtable00E9F274;           // vtable de CEventHandlerNY
    std::uint32_t vtable00E9F3C8;           // vtable de CEventScannerNY
    void* const* pool018A82B0;              // CPools::ms_pPedIntelligencePool
    void* const* global01618014;            // this de 0x00439CB0 en las ranuras 3
    void* const* global0164B01C;            // this de 0x00439CB0 en la ranura 4
    const float* constant00E86A64;
    void (__fastcall* parentConstruct009C3F40)(void* self, void*, void* owner);  // CPedIntelligence::Construct
    void (__fastcall* parentDestruct009C4160)(void* self);                       // CPedIntelligence::Destruct
    void (__fastcall* construct00A6DD10)(void* object, void*, void* owner);
    void (__fastcall* destruct00A6DD90)(void* object);
    void (__fastcall* construct00A53980)(void* object);
    void (__fastcall* destruct00A53AD0)(void* object);
    void* (__fastcall* allocate00439CB0)(void* pool);
    std::uint32_t (__fastcall* construct009A02C0)(void* object);
    std::uint32_t (__fastcall* construct009A0BF0)(void* object, void*, std::uint32_t a, std::uint32_t b,
                                                  std::uint32_t c, std::uint32_t flag);
    // Los tres siguientes reciben el objeto en ESI en el original.
    std::uint32_t (__cdecl* construct00449B60)(void* object, std::uint32_t a, std::uint32_t b);
    std::uint32_t (__cdecl* construct0044A4D0)(void* object, std::uint32_t a, std::uint32_t b);
    std::uint32_t (__cdecl* construct0044B2A0)(void* object);
    // El original recibe `position` en EAX y cuatro argumentos cdecl en la pila.
    std::uint32_t (__cdecl* query00449A50)(void* position, float radius, void* a, void* b, std::uint32_t c);
    std::uint32_t (__fastcall* find00426850)(void* tasks, void*, std::uint32_t id);
    std::uint32_t (__fastcall* test009EBF50)(void* object, void*, std::uint32_t id);
};

// Objeto padre (0x2F0 bytes según plugin-sdk). Solo las dos funciones que exige CPedIntelligenceNY.
class CPedIntelligence {
public:
    static void* Construct(void* self, void* owner, const CPedIntelligenceDependencies& deps);   // 0x009C3F40
    static void Destruct(void* self, const CPedIntelligenceDependencies& deps);                  // 0x009C4160
};

// Objeto de 0x460 bytes (plugin-sdk). Se accede por desplazamiento: field_<desplazamiento>.
class CPedIntelligenceNY {
public:
    static void* Construct(void* self, void* owner, const CPedIntelligenceNYDependencies& deps);                     // 0x00451A20
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const CPedIntelligenceNYDependencies& deps); // 0x00451A70
    static void* GetField330(void* self);   // 0x00451A10, ranuras 1 y 2
    static void* GetField2F0(void* self);   // 0x00451A00, ranuras 7 y 8
    static std::uint32_t Slot3(void* self, void* event, const CPedIntelligenceNYDependencies& deps);   // 0x00451AE0
    static std::uint32_t Slot4(void* self, void* event, const CPedIntelligenceNYDependencies& deps);   // 0x00451B50
    static std::uint32_t Slot5(void* self, void* argument, const CPedIntelligenceNYDependencies& deps); // 0x00451BD0
    static std::uint32_t Slot6(void* self, void* argument, void* ped, const CPedIntelligenceNYDependencies& deps); // 0x00451C00
};
} }

namespace reiv { namespace memory_map { namespace type_dacb5ad68c2f6ee1 {
inline constexpr char name[] = "CPedIntelligenceNY";
inline constexpr char mangled[] = ".?AVCPedIntelligenceNY@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CPedIntelligence";
inline constexpr std::uint32_t type_descriptor_va = 0x0108f958u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8f958u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ed3fd4u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00e9f3dcu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_dacb5ad68c2f6ee1 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 9u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00451a70u, 0x00051a70u, 0x00e9f3dcu, 0, "FUN_00451a70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00451a10u, 0x00051a10u, 0x00e9f3dcu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; address_offset; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00451a10u, 0x00051a10u, 0x00e9f3dcu, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; address_offset; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00451ae0u, 0x00051ae0u, 0x00e9f3dcu, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00451b50u, 0x00051b50u, 0x00e9f3dcu, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00451bd0u, 0x00051bd0u, 0x00e9f3dcu, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00451c00u, 0x00051c00u, 0x00e9f3dcu, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00451a00u, 0x00051a00u, 0x00e9f3dcu, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; address_offset; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00451a00u, 0x00051a00u, 0x00e9f3dcu, 8, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; address_offset; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
