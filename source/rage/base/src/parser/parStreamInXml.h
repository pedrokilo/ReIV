#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::parStreamInXml
// Selected function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct parStreamInXmlDependencies {
    void* context;
    std::uint32_t vtable00EB9EAC;
    // 0x005B5080: fiStream::Read; __fastcall con el segundo argumento sin usar = thiscall.
    int(__fastcall* read005B5080)(void* stream, void* unused, void* buffer, int size);
    // 0x005B6B20 (sin reconstruir): lee la etiqueta de apertura en el nodo; AL = elemento cerrado.
    bool(__stdcall* parseElement005B6B20)(void* self, void* node);
    // 0x005B6990 (sin reconstruir): EAX = tipo, ECX = tamaño (no enlazable sin adaptador).
    std::int32_t(__cdecl* readData005B6990)(std::int32_t type, std::int32_t size, void* self, void* data);
};
// Sin fuentes de nombres:
//   +0x04 flujo (fiStream: +0x08 buffer, +0x10 posición, +0x14 bytes válidos),
//   +0x48 pila de devolución (0x400), +0x448 su cuenta, +0x44C..+0x450 estados, +0x454 tipo de datos.
// Los nombres de función son descriptivos: no hay símbolos.
class parStreamInXml {
public:
    using Deps = parStreamInXmlDependencies;
    static void* Construct(void* self, void* stream, const Deps& deps);                 // 0x005B5730

    // Ranuras de la vtable 0x00EB9EAC (la 0 es del padre rage::parStream; la 2 sin reconstruir).
    static void PushBackWord(void* self, std::uint32_t value);                          // 0x005B57B0 (1)
    static bool ReadBeginElement(void* self, void* node, const Deps& deps);             // 0x005B6EF0 (3)
    static std::uint32_t ReadEndElement(void* self, void* node, const Deps& deps);      // 0x005B6F30 (4)
    static std::int32_t ReadData(void* self, void* data, std::int32_t size,
                                 std::int32_t type, const Deps& deps);                  // 0x005B7000 (5)
    static void Slot6(void* self);                                                      // 0x005B6FE0 (6)
    static void SkipElement(void* self, const Deps& deps);                              // 0x005B7070 (7)
    static std::uint8_t Get_field_44F(const void* self);                                      // 0x005B57A0 (8)
    static void Slot9(void* self, char* name, const Deps& deps);                        // 0x005B6F90 (9)

    static std::int32_t GetChar(void* self, const Deps& deps);                          // 0x00450620
    static void PushBack(std::int32_t length, const char* text, void* self);            // 0x004505D0
    static bool Match(const char* text, void* self, bool consume, const Deps& deps);    // 0x005B5A70
    static bool Expect(const char* format, void* self, char* name, const Deps& deps);   // 0x005B5B20
    static std::int32_t ReadName(void* self, char* buffer, const Deps& deps);           // 0x005B5B80
    static void SkipUntil(const char* text, void* self, const Deps& deps);              // 0x005B5C50
    static void SkipWhitespace(void* self, const Deps& deps);                           // 0x005B5CE0
    static std::int32_t ReadText(std::int32_t size, void* self, char* buffer,
                                 const Deps& deps);                                     // 0x005B5D70
    static std::int32_t ReadDecodedChar(void* self, const Deps& deps);                  // 0x005B57E0
    static void PushBackDecoded(void* self, std::int32_t code);                         // 0x005B5910
    static void SkipProlog(void* self, const Deps& deps);                               // 0x005B71C0
};
} }

namespace reiv { namespace memory_map { namespace type_4ed0ae348b292a3e {
inline constexpr char name[] = "rage::parStreamInXml";
inline constexpr char mangled[] = ".?AVparStreamInXml@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::parStreamIn;rage::parStream";
inline constexpr std::uint32_t type_descriptor_va = 0x0108f0a8u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8f0a8u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f028d8u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb9eacu};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_4ed0ae348b292a3e {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 10u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005b5630u, 0x001b5630u, 0x00eb9eacu, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/destructors/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; ONLY flags bit0 clear; writes vtable and returns this; freeing/TLS allocator branch statically excluded and NEVER called; does not validate deleting mode", AddressOrigin::VirtualSlot, true, false, false},
    {0x005b57b0u, 0x001b57b0u, 0x00eb9eacu, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b7220u, 0x001b7220u, 0x00eb9eacu, 2, "FUN_005b7220", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b6ef0u, 0x001b6ef0u, 0x00eb9eacu, 3, "FUN_005b6ef0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b6f30u, 0x001b6f30u, 0x00eb9eacu, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b7000u, 0x001b7000u, 0x00eb9eacu, 5, "FUN_005b7000", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b6fe0u, 0x001b6fe0u, 0x00eb9eacu, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b7070u, 0x001b7070u, 0x00eb9eacu, 7, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b57a0u, 0x001b57a0u, 0x00eb9eacu, 8, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/RageFixtureValidation/evidence/runtime-summary.json; 64 calls; get_u8 at synthetic field offset/value 1103; isolated storage only; no game-owned objects; no complete class layout established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005b6f90u, 0x001b6f90u, 0x00eb9eacu, 9, "FUN_005b6f90", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
