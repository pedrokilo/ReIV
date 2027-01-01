#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CEventGroup
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {
// Sin reconstruir. __fastcall con el segundo argumento sin usar equivale a thiscall.
struct CEventGroupDependencies {
    std::uint32_t vtable00D90084;  // CEventGroup
    std::uint8_t(__fastcall* taskCheck0049F3F0)(void* object, void* unused);
    std::uint8_t(__fastcall* query0091C370)(void* event, void* unused, void* ped, std::uint32_t value);
    void(__fastcall* call0091C230)(void* event, void* unused, void* ped);
    std::uint8_t(__fastcall* query00916AC0)(void* event, void* unused);
    void(__fastcall* call00916AD0)(void* event, void* unused, void* ped);
    void(__fastcall* call0091C4B0)(void* event, void* unused, void* ped);
    void(__fastcall* call00916B30)(void* event, void* unused, void* ped);
    void(__fastcall* notify009C2B80)(void* intelligence, void* unused, std::uint32_t type, std::uint32_t priority);
    std::uint8_t(__fastcall* accepts009164C0)(void* event, void* unused, void* ped);
    // double: recoge ST0 sin redondearlo antes a float.
    double(__fastcall* level00916520)(void* event, void* unused, const void* source, const void* position);
    double(__cdecl* combine00916670)(float sum, float level);
    void(__cdecl* free005B1C10)(void* memory);
};
// Sin fuentes de nombres:
//   field_04: ped propietario (0 en el grupo global); field_08: numero de eventos;
//   field_0C: array de 16 punteros a CEvent. Tamano 0x4C.
// Los nombres de funcion son descriptivos: no hay simbolos.
class CEventGroup {
public:
    static void* Construct(void* self, void* ped, const CEventGroupDependencies& deps);          // 0x00AA7A90
    static void Flush(void* self, std::uint8_t keepScriptCommand);                               // 0x00AA7AE0
    static void Remove(void* self, void* event);                                                 // 0x00AA7B90
    static bool HasEventOfSameType(const void* self, const void* event);                         // 0x00AA7BE0
    static bool HasEventMatching(const void* self, void* event);                                 // 0x00AA7C50
    static void* GetEventOfType(const void* self, std::uint32_t type);                           // 0x00AA7CA0
    static void RemoveEventsOfType(void* self, std::uint32_t type);                              // 0x00AA7CF0
    static bool Contains(const void* self, const void* event);                                   // 0x00AA7D40
    static void TickEvents(void* self);                                                          // 0x00AA7D70
    static void Reorganise(void* self);                                                          // 0x00AA7DA0
    static void RemoveInvalidEvents(void* self, std::uint8_t onlyScriptCommands);                // 0x00AA7E00
    static void* GetLowestPriorityEvent(const void* self);                                       // 0x00AA7E60
    static void* GetHighestPriorityEvent(void* self, const CEventGroupDependencies& deps);       // 0x00AA7ED0
    static bool HasScriptCommandOfTaskType(const void* self, std::uint32_t taskType);            // 0x00AA7FB0
    static float GetSoundLevel(void* self, const void* source, const void* position,
                               const CEventGroupDependencies& deps);                             // 0x00AA8030
    static void Destruct(void* self, const CEventGroupDependencies& deps);                       // 0x00AA80C0
    static void* Add(void* self, void* event, std::uint8_t flag, std::uint8_t replaceWhenFull,
                     const CEventGroupDependencies& deps);                                       // 0x00AA80D0
    static void RemoveType62Matching(void* self, std::uint32_t value);                           // 0x00AA8340
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const CEventGroupDependencies& deps);                  // 0x00AA83D0
};
} }

namespace reiv { namespace memory_map { namespace type_494a4802a264f2e8 {
inline constexpr char name[] = "CEventGroup";
inline constexpr char mangled[] = ".?AVCEventGroup@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "";
inline constexpr std::uint32_t type_descriptor_va = 0x00f37d8cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b37d8cu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ec9a44u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d90084u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_494a4802a264f2e8 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 1u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00aa83d0u, 0x006a83d0u, 0x00d90084u, 0, "FUN_00aa83d0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
