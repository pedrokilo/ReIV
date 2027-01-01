#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::parStreamOutXml
// Own function bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
struct parStreamOutXmlDependencies {
    void* context;
    abi::ThreadSlots threadSlots;        // bloque: +8 asignador
    std::uint32_t vtable00EB9ED8;        // parStreamOutXml
    std::uint32_t vtable00EB9EA4;        // parStream (padre)
    const void* const* settings019AB8DC; // puntero global; lee +0x24 y +0x28
    const char* base64Alphabet00FE7738;  // 64 caracteres
    // 0x005B5180: escritura del flujo; __fastcall con el segundo argumento sin usar = thiscall.
    int(__fastcall* write005B5180)(void* stream, void* unused, const void* data, int size);
    // 0x005B5360: formato sobre el flujo.
    void(__cdecl* print005B5360)(void* stream, const char* format, ...);
    // Sin reconstruir y con convención por registro (no enlazables sin adaptador):
    // 0x005B8C50: EAX = atributo, ESI = buffer de 64 bytes; devuelve el texto o el buffer.
    const char*(__cdecl* formatValue005B8C50)(const void* attribute, char* buffer);
    // 0x005B95E0: EAX = nombre de tipo; devuelve el código de codificación.
    std::uint32_t(__cdecl* encodingFromName005B95E0)(const char* name);
};
// Sin fuentes de nombres:
//   +0x04 flujo, +0x08 byte (bit 1 de los ajustes), +0x0C sangría, +0x10 elemento con datos,
//   +0x14/+0x18 acumulador base64 y su cuenta, +0x1C columna base64, +0x20 codificación,
//   +0x24 escribir cabecera, +0x28 atributos antes de partir líneas. Tamaño 0x30.
// Nodo: +0x00 nombre, +0x08 atributos de 12 bytes {nombre, valor, tipo}, +0x0C u16 cuenta,
//   +0x10 u32 (bits 6-15 versión mayor), +0x12 u16 versión menor.
// Los nombres de función son descriptivos: no hay símbolos.
class parStreamOutXml {
public:
    using Deps = parStreamOutXmlDependencies;
    // Del padre rage::parStream (cuerpo de la ranura 0).
    static void* ParentScalarDeletingDestructor(void* self, std::uint32_t flags, const Deps& deps);  // 0x005B5630

    static void* Create(void* stream, const Deps& deps);                                  // 0x005ACDD0
    static void WriteHeader(void* self, const Deps& deps);                                // 0x005B7E60
    static void WriteComment(void* self, const char* text, const Deps& deps);             // 0x005B7E80
    static void Slot3(void* self, const void* node, const Deps& deps);                    // 0x005B81D0
    static void Slot4(void* self, const void* node, const Deps& deps);                    // 0x005B8290
    static void WriteData(void* self, const void* data, std::uint32_t size,
                          std::uint32_t encoding, const Deps& deps);                      // 0x005B82B0
    static void EndElement(void* self, const void* node, const Deps& deps);               // 0x005B81E0

    static void EscapeChar(char value, void* self, bool quotes, const Deps& deps);        // 0x005B74F0
    static void WriteString(std::int32_t length, void* self, const char* text,
                            bool quotes, const Deps& deps);                               // 0x005B75F0
    static void WriteWideString(std::int32_t length, void* self, const void* text,
                                const Deps& deps);                                        // 0x005B7640
    static void WriteFloats(void* stream, std::int32_t depth, const void* data,
                            std::int32_t count, const Deps& deps);                        // 0x005B7760
    static void WriteVector2s(void* stream, std::int32_t depth, const void* data,
                              std::int32_t count, const Deps& deps);                      // 0x005B7840
    static void WriteVector3s(void* stream, std::int32_t depth, const void* data,
                              std::int32_t count, const Deps& deps);                      // 0x005B7930
    static void WriteVector4s(void* stream, std::int32_t depth, const void* data,
                              std::int32_t count, const Deps& deps);                      // 0x005B7A30
    static void WriteBase64(void* self, const void* data, std::int32_t size, const Deps& deps);  // 0x005B7B40
    static void FlushBase64(void* self, const Deps& deps);                                // 0x005B7D40
    static void Indent(void* stream, std::int32_t count, const Deps& deps);               // 0x005B7EA0
    static void BeginElement(void* self, const void* node, bool closed, const Deps& deps);  // 0x005B7EE0
    static void WriteInts(void* stream, std::int32_t depth, const void* data,
                          std::int32_t count, const Deps& deps);                          // 0x005B87C0
    static void WriteChars(void* stream, std::int32_t depth, const void* data,
                           std::int32_t count, const Deps& deps);                         // 0x005B88A0
    static void WriteShorts(void* stream, std::int32_t depth, const void* data,
                            std::int32_t count, const Deps& deps);                        // 0x005B8980
};
} }

namespace reiv { namespace memory_map { namespace type_cf20fd9d275d7105 {
inline constexpr char name[] = "rage::parStreamOutXml";
inline constexpr char mangled[] = ".?AVparStreamOutXml@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::parStreamOut;rage::parStream";
inline constexpr std::uint32_t type_descriptor_va = 0x010c3870u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc3870u;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00f02888u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00eb9ed8u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_cf20fd9d275d7105 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 7u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x005b5630u, 0x001b5630u, 0x00eb9ed8u, 0, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/destructors/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; ONLY flags bit0 clear; writes vtable and returns this; freeing/TLS allocator branch statically excluded and NEVER called; does not validate deleting mode", AddressOrigin::VirtualSlot, true, false, false},
    {0x005b7e60u, 0x001b7e60u, 0x00eb9ed8u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b7e80u, 0x001b7e80u, 0x00eb9ed8u, 2, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b81d0u, 0x001b81d0u, 0x00eb9ed8u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b8290u, 0x001b8290u, 0x00eb9ed8u, 4, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b82b0u, 0x001b82b0u, 0x00eb9ed8u, 5, "FUN_005b82b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005b81e0u, 0x001b81e0u, 0x00eb9ed8u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
