#pragma once
#include <cstdint>
#include "crmtRequest.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::crmtRequestSource<2>
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// rage::crmtRequestSource<2>: lo usan crmtRequestBlend y crmtRequestAddSubtract.
struct crmtRequestSource2Dependencies {
    crmtRequestDependencies request;
    void (*call00510D50)(void* oldNode, void* newNode, std::uint32_t flag);  // EAX, EDI, pila
    void (*call00510CC0)(void* node);                                        // EAX
    void (*call0050CB00)(void* node);                                        // EAX
};
// +0x14 y +0x18: peticiones de origen.
class crmtRequestSource2 {
public:
    // 0x00511280: hijo en ESI, padre en EDI, `append` en la pila (ret 4; solo cuenta el byte bajo).
    static void AddChild(void* child, void* parent, std::uint32_t append,
                         const crmtRequestSource2Dependencies& deps);
    // 0x00511810: this en ECX, nodo nuevo en EAX, árbol y nodo anterior en la pila (ret 8).
    static void GenerateSources(void* self, void* tree, void* oldNode, void* node,
                                const crmtRequestSource2Dependencies& deps);
};
} }

namespace reiv { namespace memory_map { namespace type_82f63e95f63be846 {
inline constexpr char name[] = "rage::crmtRequestSource<2>";
inline constexpr char mangled[] = ".?AV?$crmtRequestSource@$01@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_type";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x010c085cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc085cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0u};
inline constexpr std::uint32_t locators_count = 0u;
inline constexpr std::uint32_t vtables[] = {0u};
inline constexpr std::uint32_t vtables_count = 0u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_82f63e95f63be846 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 0u;
// No function destinations associated by exact owner name in the available CSVs.
inline constexpr const PendingHook* pending_hooks = nullptr;
} } }
// END GENERATED PENDING HOOK ADDRESSES
