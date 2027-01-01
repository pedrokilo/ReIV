#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtRequest
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct crmtRequestDependencies {
    void* context;
    abi::ThreadSlots threadSlots;
    std::uint32_t vtable00EB6D64;  // rage::crmtRequest
    std::uint32_t vtable00EB6B98;  // rage::crmtObserver (subobjeto en +4)
    std::uint32_t vtable00D52950;  // rage::datBase
    // 0x00510DF0: observador en ESI, sujeto en EDI. Externo sin reconstruir.
    void (*call00510DF0)(void* observer, void* subject);
};
// +4: subobjeto crmtObserver (+8, +0x0C sujeto observado, +0x10 siguiente).
// Los nombres de función son descriptivos: no hay símbolos.
class crmtRequest {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const crmtRequestDependencies& deps);               // 0x0050FE40
    static std::uint32_t Slot1(void* self);                                                   // 0x0050FEA0
    // Pide el nodo a la petición (ranura 2) y lo enlaza como sujeto, o la desenlaza.
    static void* GenerateNode(void* oldNode, void* tree, void* request,
                              const crmtRequestDependencies& deps);                           // 0x0050FEB0
    // Cuerpo del destructor, en línea en el original (sin dirección propia).
    static std::uint32_t Destruct(void* self, const crmtRequestDependencies& deps);
};
} }

namespace reiv { namespace memory_map { namespace type_f2d437773e99b43f {
inline constexpr char name[] = "rage::crmtRequest";
inline constexpr char mangled[] = ".?AVcrmtRequest@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c06b4u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc06b4u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00efd468u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb6d64u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_f2d437773e99b43f {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 3u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0050fe40u, 0x0010fe40u, 0x00eb6d64u, 0, "FUN_0050fe40", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0050fea0u, 0x0010fea0u, 0x00eb6d64u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00401210u, 0x00001210u, 0x00eb6d64u, 2, "fatal_assertion_handler_do_not_call", "", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CCam.h:70; reversing/NMutils/evidence/00401210.txt and 005a8cb0.txt: fatal handler, never test-called; reversing/NMutils/evidence/00401210.txt; complete fatal handler excluded; no runtime call attempted; reversing/NMutils/evidence/00401210.txt; reversing/NMutils/evidence/005a8cb0.txt; process termination path excluded, never test-called", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
