#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CReplayButton
// Own function bodies have scoped reconstruction evidence; see reversing/Classes/CReplayButton.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {
struct CReplayButtonDependencies {
    std::uint32_t vtable00DBBDEC;  // CReplayButton
    std::uint32_t vtable00DBAE0C;  // CReplayWidget
    std::uint32_t* global016D8260;  // puntero compartido a la textura de fondo
    std::uint32_t name00DBBB4C;     // "replay_button_base"
    // Ancho y alto en píxeles según el resultado de 0x006220F0 (verdadero / falso).
    const std::int32_t* global00FDCEA4;
    const std::int32_t* global00FDCEAC;
    const std::int32_t* global00FDCEA8;
    const std::int32_t* global00FDCEB0;
    // Sin reconstruir. __fastcall con el segundo argumento sin usar equivale a thiscall.
    void*(__cdecl* allocate004011D0)(std::uint32_t size);
    void(__cdecl* free005B1C10)(void* memory);
    void(__fastcall* load008534A0)(void* sprite, void* unused, std::uint32_t name);
    void(__fastcall* release008523E0)(void* sprite);
    void(__fastcall* assign00852440)(void* sprite, void* unused, void* texture);
    void(__fastcall* bind00852480)(void* sprite);
    void(__cdecl* end00852500)();
    void(__cdecl* draw00853160)(const std::uint32_t* rect, const std::uint32_t* color);
    std::uint32_t*(__cdecl* color00869CA0)(std::uint32_t* out, std::int32_t index);
    std::uint8_t(__cdecl* select006220F0)();
    void(__fastcall* call00C3BDE0)(void* controller, void* unused, std::uint32_t value, std::uint32_t flag);
    void(__fastcall* call00C3BEA0)(void* controller, void* unused, std::uint32_t flag);
};
// Sin fuentes de nombres (tamaño 0x4C, pedido por 0x00C3B960):
//   de CReplayWidget: field_04 controlador, field_08/0C posición, field_10/14 tamaño (float), field_18 u8;
//   field_1C: textura propia; field_20, field_21, field_22: u8; field_24 y field_34: 4 float cada uno;
//   field_44: tipo; field_48: u16 derivado de field_44.
// Los nombres de función son descriptivos: no hay símbolos.
class CReplayButton {
public:
    // Del padre CReplayWidget (ranuras 1 y 2 puras). Recibe los float como bits.
    static void* ConstructWidget(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t width,
                                 std::uint32_t height, std::uint32_t controller,
                                 const CReplayButtonDependencies& deps);                  // 0x00CD77E0
    static void* Construct(void* self, const void* position, const void* size, const void* rect24,
                           const void* rect34, std::uint32_t textureName, std::uint32_t type,
                           std::uint32_t flag22, std::uint32_t controller,
                           const CReplayButtonDependencies& deps);                        // 0x00C3A6E0
    static void Destruct(void* self, const CReplayButtonDependencies& deps);              // 0x00C3A7F0
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const CReplayButtonDependencies& deps);         // 0x00C3AA10
    static void UpdateField48(void* self);                                                // 0x00C3A560
    static void SetTexture(void* self, void* texture, const CReplayButtonDependencies& deps);  // 0x00C3A5C0
    static void Slot1(void* self, const CReplayButtonDependencies& deps);                 // 0x00C3A5E0
    static void Slot2(void* self, const CReplayButtonDependencies& deps);                 // 0x00C3A850
};
} }

namespace reiv { namespace memory_map { namespace type_11d6756fb3438acf {
inline constexpr char name[] = "CReplayButton";
inline constexpr char mangled[] = ".?AVCReplayButton@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CReplayWidget";
inline constexpr std::uint32_t type_descriptor_va = 0x00f3fcc8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b3fcc8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ecead8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00dbbdecu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_11d6756fb3438acf {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00c3aa10u, 0x0083aa10u, 0x00dbbdecu, 0, "FUN_00c3aa10", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00c3a5e0u, 0x0083a5e0u, 0x00dbbdecu, 1, "FUN_00c3a5e0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00c3a850u, 0x0083a850u, 0x00dbbdecu, 2, "FUN_00c3a850", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
