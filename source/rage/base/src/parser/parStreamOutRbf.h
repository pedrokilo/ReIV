#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::parStreamOutRbf
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct parStreamOutRbfDependencies {
    void* context;
    abi::ThreadSlots threadSlots;        // bloque: +8 asignador
    std::uint32_t vtable00EBA3D8;        // parStreamOutRbf
    std::uint32_t vtable00EB9EA4;        // parStream (padre)
    // 0x0051F8B0: destruye el mapa de nombres (+0x1C).
    void(__stdcall* destroyMap0051F8B0)(void* map);
    // __fastcall con el segundo argumento sin usar = thiscall.
    int(__fastcall* write005B5180)(void* stream, void* unused, const void* data, int size);
    int(__fastcall* flush005B52F0)(void* stream, void* unused);
    // 0x005B35B0: atributo del nodo por nombre, o nulo.
    const void*(__fastcall* findAttribute005B35B0)(const void* node, void* unused, const char* name);
    void(__cdecl* report005A8CB0)(const char* message, int a, int b);
    // Sin reconstruir y con convención por registro (no enlazables sin adaptador):
    // 0x005CF940: EDI = mapa, [esp+4] = &nombre, ret 4; puntero al valor o nulo.
    const std::uint32_t*(__cdecl* mapFind005CF940)(void* map, const char* const* name);
    // 0x005CF9C0: EAX = mapa, [esp+4] = &nombre, ret 4; puntero al valor (lo inserta).
    std::uint32_t*(__cdecl* mapInsert005CF9C0)(void* map, const char* const* name);
    // 0x005B95E0: EAX = nombre de tipo; devuelve el código de codificación.
    std::uint32_t(__cdecl* encodingFromName005B95E0)(const char* name);
};
// Campos sin nombres de origen:
//   +0x04 flujo, +0x0C codificación del elemento, +0x10 posición del tamaño pendiente,
//   +0x14 byte de bloque abierto, +0x18 bytes del bloque, +0x1C mapa nombre->índice
//   (+0x22 u16 entradas, +0x27 byte). Tamaño 0x28.
// Nodo: +0x00 nombre, +0x08 atributos de 12 bytes {nombre, valor, tipo}, +0x0C u16 cuenta,
//   +0x10 u32 (bits 6-15), +0x12 u16.
// Los nombres de función son descriptivos: no hay símbolos.
class parStreamOutRbf {
public:
    using Deps = parStreamOutRbfDependencies;
    static void* Create(void* stream, const Deps& deps);                                   // 0x005ADDB0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags, const Deps& deps);  // 0x005CF1A0
    static void WriteHeader(void* self, const Deps& deps);                                 // 0x005CF1E0
    static void WriteComment(void* self, const char* text, const Deps& deps);              // 0x005CF200
    static void FlushData(void* self, const Deps& deps);                                   // 0x005CF270
    static void WriteEncoded(void* self, const void* data, std::uint32_t size,
                             std::uint32_t encoding, const Deps& deps);                    // 0x005CF2F0
    static void WriteData(void* self, const void* data, std::int32_t size, bool complete,
                          std::uint32_t encoding, const Deps& deps);                       // 0x005CF3A0
    static void WriteTag(void* self, std::uint32_t type, const char* name, const Deps& deps);  // 0x005CF4D0
    static void BeginElement(void* self, const void* node, const Deps& deps);              // 0x005CF5B0
    static void EndElement(void* self, const Deps& deps);                                  // 0x005CF780
    static void LeafElement(void* self, const void* node, const Deps& deps);               // 0x005CF7B0
};
} }

namespace reiv { namespace memory_map { namespace type_3077d7059fbdf8dd {
inline constexpr char name[] = "rage::parStreamOutRbf";
inline constexpr char mangled[] = ".?AVparStreamOutRbf@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::parStreamOut;rage::parStream";
inline constexpr std::uint32_t type_descriptor_va = 0x010c3b08u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc3b08u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f02e00u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eba3d8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_3077d7059fbdf8dd {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 7u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005cf1a0u, 0x001cf1a0u, 0x00eba3d8u, 0, "FUN_005cf1a0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005cf1e0u, 0x001cf1e0u, 0x00eba3d8u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005cf200u, 0x001cf200u, 0x00eba3d8u, 2, "FUN_005cf200", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005cf5b0u, 0x001cf5b0u, 0x00eba3d8u, 3, "FUN_005cf5b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005cf7b0u, 0x001cf7b0u, 0x00eba3d8u, 4, "FUN_005cf7b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005cf3a0u, 0x001cf3a0u, 0x00eba3d8u, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005cf780u, 0x001cf780u, 0x00eba3d8u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
