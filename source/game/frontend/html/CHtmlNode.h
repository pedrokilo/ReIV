#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CHtmlNode
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {
struct CHtmlNodeDependencies {
    void* context;
    abi::ThreadSlots threadSlots;  // bloque: +4 recurso en carga, +8 asignador
    std::uint32_t vtable00E9EC78;  // CHtmlNode
    // Sin reconstruir; __fastcall con el segundo argumento sin usar equivale a thiscall (ret 4).
    // 0x0043B4C0: ecx = [recurso]; índice del tramo que contiene la dirección, o -1.
    std::int32_t(__fastcall* lookup0043B4C0)(void* table, void* unused, const void* address);
    // 0x0043B540: ecx = recurso; desplazamiento de relocalización del valor.
    std::uint32_t(__fastcall* offset0043B540)(void* resource, void* unused, std::uint32_t value);
    // 0x0043FC40: ecx = recurso; coloca el array de hijos.
    void*(__fastcall* placeArray0043FC40)(void* resource, void* unused, void* array);
    // 0x0044D760: coloca el miembro de +0x14; no lee ecx.
    void*(__fastcall* placeMember0044D760)(void* unusedThis, void* unused, void* member);
};
// Sin fuentes de nombres:
//   field_08: puntero que se relocaliza (o se anula); field_0C: array de punteros a hijos,
//   field_10: número de elementos (u16), field_12: capacidad (u16); field_14: miembro embebido.
// Los nombres de función son descriptivos: no hay símbolos.
class CHtmlNode {
public:
    static void* Construct(void* self, void* resource, const CHtmlNodeDependencies& deps);   // 0x0043B780
    static void Destruct(void* self, const CHtmlNodeDependencies& deps);                     // 0x0043B8B0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const CHtmlNodeDependencies& deps);                // 0x0043B7E0
};
} }

namespace reiv { namespace memory_map { namespace type_8c11a97400472772 {
inline constexpr char name[] = "CHtmlNode";
inline constexpr char mangled[] = ".?AVCHtmlNode@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x0108f198u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8f198u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ed30b4u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00e9ec78u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_8c11a97400472772 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 1u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0043b7e0u, 0x0003b7e0u, 0x00e9ec78u, 0, "FUN_0043b7e0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
