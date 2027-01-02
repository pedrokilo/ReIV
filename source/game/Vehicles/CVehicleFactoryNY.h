#pragma once
#include <cstdint>
#include "rage/base/src/system/engineMemory.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CVehicleFactoryNY
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace game {
// Dependencias externas, sin reconstruir; los nombres llevan la dirección original.
// __fastcall con el segundo argumento sin usar equivale a thiscall (el llamado limpia la pila).
struct CVehicleFactoryNYDependencies {
    rage::engineMemoryDependencies memory;      // operator delete del hilo (fs:[0x2C])
    std::uint32_t vtable00E9ED50;               // vtable de CVehicleFactoryNY
    const std::uint32_t* global0108E010;        // array indexado por las ranuras 3 y 4
    void* const* modelInfos015F73B0;            // CModelInfo::ms_modelInfoPtrs
    const std::uint32_t* constant00E93650;      // 1.0f, copiado como bits
    const char* constant00E93F30;               // "bmx"
    const std::uint8_t* global018A82FD;
    void* object011DC4B0;                       // ECX de 0x00833900
    void* object018EDB70;                       // this de 0x00443FB0
    void (__fastcall* destruct00973BE0)(void* self);  // destructor de CVehicleFactory
    void* (__fastcall* create00973AF0)(void* self, void*, std::uint32_t vehicleType, std::uint32_t createdBy);
    std::uint8_t (__cdecl* query00462F90)();
    std::uint8_t (__fastcall* call00443FB0)(void* object, void*, void* vehicle, std::uint32_t zero0,
                                            std::uint32_t flags, std::uint32_t zero1);
    float (__fastcall* value00833900)(void* object);
    std::uint8_t (__fastcall* call009E6BD0)(void* vehicle, void*, std::uint32_t flag);
    std::uint32_t (__fastcall* parse00973990)(void* self, void*, const char* name, std::uint32_t* a,
                                              std::uint32_t* b);  // ranura 5 del padre
};

// Nombre de CreateVehicle y de sus parámetros: IV-SDK. Los demás son descriptivos.
class CVehicleFactoryNY {
public:
    static void* ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                          const CVehicleFactoryNYDependencies& deps);            // 0x00443D30
    // De bNetwork solo se prueba el byte bajo; los tres altos llegan a 0x00443FB0.
    static void* CreateVehicle(void* self, std::uint32_t model, std::uint32_t createdBy, void* matrix,
                               std::uint32_t bNetwork, const CVehicleFactoryNYDependencies& deps); // 0x00443D60
    static std::uint32_t Slot3(std::uint32_t unused, const CVehicleFactoryNYDependencies& deps);  // 0x00443F50
    static std::uint32_t Slot4(std::uint32_t index, const CVehicleFactoryNYDependencies& deps);   // 0x00443F60
    // Devuelve el EAX que deja 0x00973990 (bool en AL).
    static std::uint32_t Slot5(void* self, const char* name, std::uint32_t* a, std::uint32_t* b,
                               const CVehicleFactoryNYDependencies& deps);                       // 0x00443F70
};
} }

namespace reiv { namespace memory_map { namespace type_69d8ca5855de086a {
inline constexpr char name[] = "CVehicleFactoryNY";
inline constexpr char mangled[] = ".?AVCVehicleFactoryNY@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CVehicleFactory";
inline constexpr std::uint32_t type_descriptor_va = 0x0108f430u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8f430u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00ed35d8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00e9ed50u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_69d8ca5855de086a {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 6u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x00443d30u, 0x00043d30u, 0x00e9ed50u, 0, "FUN_00443d30", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00443d60u, 0x00043d60u, 0x00e9ed50u, 1, "unknown_entry", "CVehicleFactoryNY::CreateVehicle", "docs/MemoryMap/virtual_slots.csv; sdk_exact_owner_slot contrib/IV SDK/IV-SDK-main/include/CVehicleFactoryNY.h:13", AddressOrigin::VirtualSlot, false, false, false},
    {0x00973aa0u, 0x00573aa0u, 0x00e9ed50u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00443f50u, 0x00043f50u, 0x00e9ed50u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00443f60u, 0x00043f60u, 0x00e9ed50u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00443f70u, 0x00043f70u, 0x00e9ed50u, 5, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
