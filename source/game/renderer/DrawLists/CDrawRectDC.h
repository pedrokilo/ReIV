#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CDrawRectDC
// Reconstructed: the six vtable slots and the constructor (isolated comparison in reversing/CDrawRectDC).
// Other non-virtual or inline methods cannot be proven absent. Not installed in the game.
// The RTTI/address tables below remain inventory.
// Runtime VA = module base + RVA; these addresses are not instances.

#include "CBaseDC.h"

namespace reiv { namespace game {

// Field order as read by the original; names follow the IV SDK CRect.
struct DrawRectBounds { float left, bottom, right, top; };

struct DrawRectDependencies {
    std::uint32_t baseVtable;          // original 0x00D50380
    std::uint32_t vtable;              // original 0x00D55AB8
    std::uint32_t* sequence;           // original 0x00F1023C
    const float* emptyLow;             // original 0x00EBE030 (+1000000)
    const float* emptyHigh;            // original 0x00EBE02C (-1000000)
    void(__cdecl* release)(void*);     // 0x005B1C10
    void(__cdecl* submit)(const DrawRectBounds*, const std::uint32_t*);  // 0x00853210
};

class CDrawRectDC : public CBaseDC {
public:
    // 0x007C1110. The previous m_header of the storage is an input. Returns this.
    CDrawRectDC* Construct(const DrawRectBounds* rect, std::uint32_t color, const DrawRectDependencies& dependencies);
    CDrawRectDC* DeletingDestructor(std::uint32_t flags, const DrawRectDependencies& dependencies);  // slot 0
    void Draw(const DrawRectDependencies& dependencies);  // slot 1
    static std::int32_t GetSize();        // slot 2
    static std::int32_t GetSlot5Value();  // slot 5; meaning unknown

    DrawRectBounds m_rect;   // +0x08
    std::uint32_t m_color;   // +0x18
};
static_assert(sizeof(CDrawRectDC) == 0x1C, "CDrawRectDC size");
} }

namespace reiv { namespace memory_map { namespace type_efcfcd8c00c43963 {
inline constexpr char name[] = "CDrawRectDC";
inline constexpr char mangled[] = ".?AVCDrawRectDC@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CBaseDC";
inline constexpr std::uint32_t type_descriptor_va = 0x00f10868u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b10868u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00ebfe60u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d55ab8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_efcfcd8c00c43963 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 7u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x007bf810u, 0x003bf810u, 0x00d55ab8u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x007bf4a0u, 0x003bf4a0u, 0x00d55ab8u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00b54e10u, 0x00754e10u, 0x00d55ab8u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d55ab8u, 3, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d55ab8u, 4, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008c3640u, 0x004c3640u, 0x00d55ab8u, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x007c1110u, 0x003c1110u, 0x00000000u, -1, "CDrawRectDC::CDrawRectDC", "CDrawRectDC::CDrawRectDC", "contrib/IV SDK/IV-SDK-main/include/CDrawRectDC.h:9; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
