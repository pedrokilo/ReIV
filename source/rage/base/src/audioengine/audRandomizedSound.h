#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::audRandomizedSound
// Own function bodies have scoped reconstruction evidence; inheritance remains unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Sonido que elige una de varias variaciones (al azar con pesos e historial, o en secuencia) y crea y posee
// el sonido hijo elegido. Vtable 0x00DDC814. Sin símbolos: campos por desplazamiento y nombres de función
// descriptivos (ranura de vtable o papel en el EXE).
// Campos usados: +0x39 (bit 0x40: el destructor no borra el hijo), +0x40 (byte, banco del pool), +0x48 (byte,
// índice del hijo en el pool; 0xFF = sin hijo), +0x54 (dword que Play pasa al hijo), +0x70 (bits 0xC0000
// iguales a 0x40000 = modo secuencial), +0x94 (puntero a los metadatos).
// Metadatos: +0 dword (nombre de variable; solo modo secuencial), +4 byte cursor, +5 byte n = longitud del
// historial, +6 n bytes de historial, +6+n byte de cuántas variaciones hay, +7+n entradas de 8 bytes
// {dword sonido, float peso}.
struct audRandomizedSoundDependencies {
    void* context;
    std::uint32_t vtable00DDC814;
    const std::uint32_t* slotSize0171903C;       // tamaño de un hueco del pool de sonidos
    const std::uint32_t* pool01719060;           // dirección de los bancos; cada uno mide 0x6F40
    void* factory01716F18;                       // this de 0x00CEF2F0
    void* soundPool01718F78;                     // this de 0x00CFA900
    // rage::audSound, sin reconstruir. Todas thiscall.
    void (*audSoundConstructor00CE0B00)(void* context, void* self);
    void (*audSoundDestructor00CE1160)(void* context, void* self);
    bool (*audSoundInitialise00CE3560)(void* context, void* self, std::uint32_t first, std::uint32_t second,
        std::uint32_t third);
    void (*deleteChild00CEBE90)(void* context, void* self, std::uint32_t child);
    void (*childUpdate00CE1060)(void* context, void* child, std::uint32_t first, std::uint32_t second);
    void (*childPlay00CE2AC0)(void* context, void* child, std::uint32_t argument);
    std::uint32_t (*finishPlay00CE3480)(void* context, void* self);
    bool (*childPrepare00CE3140)(void* context, void* child, std::uint32_t argument);
    void* (*createSound00CEF2F0)(void* context, void* factory, std::uint32_t sound, void* parent,
        std::uint32_t second, std::uint32_t third);
    void (*freeSound00CFA900)(void* context, void* pool, void* sound, std::uint32_t bank);
    // cdecl (mínimo, máximo); el original devuelve en st0.
    float (*randomRange00CDBCC0)(void* context, float minimum, float maximum);
};
class audRandomizedSound {
public:
    static void* Constructor(void* self, const audRandomizedSoundDependencies& deps);               // 0x00CF2E00
    static void Destructor(void* self, const audRandomizedSoundDependencies& deps);                 // 0x00CF2E40
    // thiscall, ret 4. Devuelve el EAX de 0x00CE3480.
    static std::uint32_t Play(void* self, std::uint32_t argument,
        const audRandomizedSoundDependencies& deps);                                                // 0x00CF2EA0
    // thiscall, ret 4.
    static bool Prepare(void* self, std::uint32_t argument, const audRandomizedSoundDependencies& deps);  // 0x00CF2F40
    // thiscall sin usar this, ret 0xC. El resultado útil es el byte bajo (índice elegido); los altos
    // son los que deja el original.
    static std::uint32_t ChooseVariation(const void* metadata, std::uint32_t count, const void* entries,
        const audRandomizedSoundDependencies& deps);                                                // 0x00CF2F90
    // Ranura 5 (thiscall, ret 4).
    static void* DeletingDestructor(void* self, std::uint32_t flags,
        const audRandomizedSoundDependencies& deps);                                                // 0x00CF30B0
    // Ranura 7 (thiscall, ret 0xC). Llama a la ranura 4 de la vtable del propio objeto en modo secuencial.
    static bool Initialise(void* self, std::uint32_t first, std::uint32_t second, std::uint32_t third,
        const audRandomizedSoundDependencies& deps);                                                // 0x00CF30E0
};
} }

namespace reiv { namespace memory_map { namespace type_099cb1847732fc30 {
inline constexpr char name[] = "rage::audRandomizedSound";
inline constexpr char mangled[] = ".?AVaudRandomizedSound@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::audSound";
inline constexpr std::uint32_t type_descriptor_va = 0x00f434b8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b434b8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ed196cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ddc814u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_099cb1847732fc30 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 10u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00ce1ec0u, 0x008e1ec0u, 0x00ddc814u, 0, "FUN_00ce1ec0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fa0u, 0x008e0fa0u, 0x00ddc814u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1000u, 0x008e1000u, 0x00ddc814u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0fd0u, 0x008e0fd0u, 0x00ddc814u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1e60u, 0x008e1e60u, 0x00ddc814u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cf30b0u, 0x008f30b0u, 0x00ddc814u, 5, "FUN_00cf30b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce0bc0u, 0x008e0bc0u, 0x00ddc814u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cf30e0u, 0x008f30e0u, 0x00ddc814u, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00ce1220u, 0x008e1220u, 0x00ddc814u, 8, "FUN_00ce1220", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0092c4d0u, 0x0052c4d0u, 0x00ddc814u, 9, "FUN_0092c4d0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageValidation/evidence/runtime-summary.json; 64 calls of complete return_only_stack_pop machine-code body; return mask checked; synthetic stack arguments when RET n; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
