#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CDrawSpriteDC
// Reconstructed: the six vtable slots and the constructor (isolated comparison in reversing/CDrawSpriteDC).
// Other non-virtual or inline methods cannot be proven absent. Not installed in the game.
// The RTTI/address tables below remain inventory.
// Runtime VA = module base + RVA; these addresses are not instances.

#include "CBaseDC.h"

namespace reiv { namespace game {

// Four pairs in constructor order; the IV SDK names them bl, tl, br, tr.
struct DrawSpriteVertex { float x, y; };

// The meaning of the four render calls is inferred from how Draw uses them.
struct DrawSpriteDependencies {
    std::uint32_t baseVtable;          // original 0x00D50380
    std::uint32_t vtable;              // original 0x00D55A64
    std::uint32_t* sequence;           // original 0x00F1023C
    void(__cdecl* release)(void*);     // 0x005B1C10
    void(__cdecl* bindTexture)(std::uint32_t texture);   // 0x00627FB0
    void(__cdecl* beginUntextured)();                    // 0x00852540
    void(__cdecl* submit)(const DrawSpriteVertex*, const DrawSpriteVertex*, const DrawSpriteVertex*,
        const DrawSpriteVertex*, const std::uint32_t*);  // 0x00852590
    void(__cdecl* endUntextured)();                      // 0x00852570
};

class CDrawSpriteDC : public CBaseDC {
public:
    // 0x007C0F00. The previous m_header of the storage is an input. Returns this.
    CDrawSpriteDC* Construct(const DrawSpriteVertex* bl, const DrawSpriteVertex* tl, const DrawSpriteVertex* br,
        const DrawSpriteVertex* tr, std::uint32_t color, std::uint32_t texture, const DrawSpriteDependencies& dependencies);
    CDrawSpriteDC* DeletingDestructor(std::uint32_t flags, const DrawSpriteDependencies& dependencies);  // slot 0
    void Draw(const DrawSpriteDependencies& dependencies);  // slot 1
    static std::int32_t GetSize();        // slot 2
    static std::int32_t GetSlot5Value();  // slot 5; meaning unknown

    DrawSpriteVertex m_verts[4];  // +0x08
    std::uint32_t m_texture;      // +0x28: 32-bit texture pointer (CSprite2d in the IV SDK)
    std::uint32_t m_color;        // +0x2C
};
static_assert(sizeof(CDrawSpriteDC) == 0x30, "CDrawSpriteDC size");
} }

namespace reiv { namespace memory_map { namespace type_5c9797be78a890d0 {
inline constexpr char name[] = "CDrawSpriteDC";
inline constexpr char mangled[] = ".?AVCDrawSpriteDC@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CBaseDC";
inline constexpr std::uint32_t type_descriptor_va = 0x00f10800u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b10800u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00ebfd7cu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d55a64u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_5c9797be78a890d0 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 7u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x007bf810u, 0x003bf810u, 0x00d55a64u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x007bf270u, 0x003bf270u, 0x00d55a64u, 1, "FUN_007bf270", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x004c85d0u, 0x000c85d0u, 0x00d55a64u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d55a64u, 3, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d55a64u, 4, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00918f90u, 0x00518f90u, 0x00d55a64u, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x007c0f00u, 0x003c0f00u, 0x00000000u, -1, "CDrawSpriteDC::CDrawSpriteDC", "CDrawSpriteDC::CDrawSpriteDC", "contrib/IV SDK/IV-SDK-main/include/CDrawSpriteDC.h:10; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
