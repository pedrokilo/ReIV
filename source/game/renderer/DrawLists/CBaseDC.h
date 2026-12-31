#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CBaseDC
// Partial reconstruction: only the members CDrawRectDC needs (see reversing/CDrawRectDC).
// Vtable slots 0, 1, 2 and 5 of CBaseDC itself are NOT reconstructed.
// The other RTTI/address tables below remain unverified inventory.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {

struct DrawCommandDependencies {
    unsigned char* arena;  // original 0x010FAF88: buffers at +0, full flags at +8, index at +0x14, offset at +0x1C
    void(__thiscall* reserve)(void* arena, std::uint32_t size, std::uint32_t argument);  // 0x007BDD50
};

// Raw 8-byte layout; the vtable is an explicit word so that bytes match the game.
class CBaseDC {
public:
    // Slot 2 of the object's vtable is called twice to compute the padded size.
    void Add();
    // Slots 3 and 4 (shared body 0x005FDCD0).
    static bool ReturnFalse();
    static void* OperatorNew(std::uint32_t size, std::uint32_t argument, const DrawCommandDependencies& dependencies);

    std::uint32_t m_vtable;  // +0x00
    std::uint32_t m_header;  // +0x04: bits 0-13 sequence, bits 14-24 size in 16-byte units
};
static_assert(sizeof(CBaseDC) == 0x8, "CBaseDC size");
} }

namespace reiv { namespace memory_map { namespace type_97b698bc46b6612c {
inline constexpr char name[] = "CBaseDC";
inline constexpr char mangled[] = ".?AVCBaseDC@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x0108edf4u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8edf4u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00ed2908u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d50380u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_97b698bc46b6612c {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 8u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00422150u, 0x00022150u, 0x00d50380u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/destructors/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; ONLY flags bit0 clear; writes vtable and returns this; freeing/TLS allocator branch statically excluded and NEVER called; does not validate deleting mode", AddressOrigin::VirtualSlot, true, false, false},
    {0x00401210u, 0x00001210u, 0x00d50380u, 1, "fatal_assertion_handler_do_not_call", "", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CCam.h:70; reversing/NMutils/evidence/00401210.txt and 005a8cb0.txt: fatal handler, never test-called; reversing/NMutils/evidence/00401210.txt; reversing/NMutils/evidence/005a8cb0.txt; process termination path excluded, never test-called", AddressOrigin::VirtualSlot, false, false, false},
    {0x00401210u, 0x00001210u, 0x00d50380u, 2, "fatal_assertion_handler_do_not_call", "", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CCam.h:70; reversing/NMutils/evidence/00401210.txt and 005a8cb0.txt: fatal handler, never test-called; reversing/NMutils/evidence/00401210.txt; reversing/NMutils/evidence/005a8cb0.txt; process termination path excluded, never test-called", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d50380u, 3, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d50380u, 4, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00401210u, 0x00001210u, 0x00d50380u, 5, "fatal_assertion_handler_do_not_call", "", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CCam.h:70; reversing/NMutils/evidence/00401210.txt and 005a8cb0.txt: fatal handler, never test-called; reversing/NMutils/evidence/00401210.txt; reversing/NMutils/evidence/005a8cb0.txt; process termination path excluded, never test-called", AddressOrigin::VirtualSlot, false, false, false},
    {0x007bdd80u, 0x003bdd80u, 0x00000000u, -1, "CBaseDC::new", "CBaseDC::new", "contrib/IV SDK/IV-SDK-main/include/CBaseDC.h:7; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
    {0x00404e90u, 0x00004e90u, 0x00000000u, -1, "CBaseDC::Add", "CBaseDC::Add", "contrib/IV SDK/IV-SDK-main/include/CBaseDC.h:12; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
