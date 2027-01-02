#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: rage::grcVertexBufferD3D
// Some function bodies have scoped reconstruction evidence; layout remains partially unknown.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv { namespace rage {
// Vtable 0x00EBB4F0, padre rage::grcVertexBuffer (vtable 0x00EBB2D0). Campos sin nombre:
// field_04 número de vértices (u16), field_06 bloqueado (u8), field_07 dinámico (u8),
// field_08 puntero del bloqueo, field_0C bytes por vértice, field_10 formato (su byte 4 es el paso),
// field_14 hilo que bloquea, field_18 datos de recurso, field_1C IDirect3DVertexBuffer9*,
// field_20 copia en memoria (sombra), field_24 D3DPOOL, field_28 banderas de bloqueo,
// field_2C / field_30 siguiente y anterior de la lista de búferes.
// Nombres de función descriptivos (ranura de vtable o papel en el EXE).

// Local de pila que reciben 0x00640D40 y el original de 0x0064FC00 / 0x0064F6A0.
struct grcVertexBufferD3DLockScope {
    std::uint32_t vtable;        // 0x00EB7F18
    void* buffer;
    void* lockedBuffer;
    std::uint8_t wasLocked;      // los 3 bytes siguientes no se calculan
};
struct grcVertexBufferD3DDependencies {
    void* context;
    std::uint32_t vtable00EBB4F0;
    std::uint32_t vtable00EBB2D0;                   // padre
    std::uint32_t vtable00D52950;                   // base del padre
    std::uint32_t vtable00EB7F18;                   // local de bloqueo
    std::uint32_t queue019AF3A8;                    // cola de recursos (dirección reubicada)
    std::uint32_t function00D49250;                 // rutina de atexit (dirección reubicada)
    std::uint32_t* listHead01896C6C;
    std::uint32_t* bytes018A873C;
    std::uint32_t* alignedBytes018A8740;
    const std::uint8_t* flag018A8627;
    const std::uint8_t* flag018A8634;
    const std::uint8_t* mode00FC7E7B;
    std::uint32_t* initFlags01A4FBC4;
    void* const* device0188AB48;                    // IDirect3DDevice9*
    const std::uint32_t* mutex0188ABD0;             // HANDLE
    void* const* (*threadSlots)(void* context);
    void (*sleep)(void* context, std::uint32_t milliseconds);            // IAT 0x00D4D268
    std::uint32_t (*currentThreadId)(void* context);                      // IAT 0x00D4D200
    void (*waitForSingleObject)(void* context, std::uint32_t handle, std::uint32_t milliseconds);  // IAT 0x00D4D31C
    void (*releaseMutex)(void* context, std::uint32_t handle);            // IAT 0x00D4D280
    void (*copy00D10D10)(void* context, void* to, const void* from, std::uint32_t size);
    void (*call006242D0)(void* context);
    void (*call00D0CA92)(void* context, std::uint32_t function);          // atexit
    void (*call006237D0)(void* context, std::uint32_t queue, void* resource);  // EAX, EDI
    std::uint32_t (*call00625F60)(void* context, void* resource, std::uint32_t queue);  // EAX, pila; ret 4
    void (*call00626680)(void* context, std::uint32_t queue, std::uint32_t pointer, std::uint32_t zero);  // ESI, EDX, pila; ret 4
    std::uint32_t (*call00623F10)(void* context);                         // devuelve la cola
    void (*call00640D40)(void* context, const grcVertexBufferD3DLockScope* scope,  // EAX, pila; ret 8
        const void* source, std::uint32_t size);
    std::uint32_t (*call005A89E0)(void* context, std::uint32_t size, std::uint32_t alignment);  // cdecl
    void (*call0063C770)(void* context, void* self, std::uint32_t count, std::uint32_t format,  // ESI, 3 en pila; ret 0xC
        std::uint32_t dynamic);
    void (*call0063C860)(void* context, void* self);                      // this en EDI
};
class grcVertexBufferD3D {
public:
    static bool RestoreAll(const grcVertexBufferD3DDependencies& deps);                              // 0x0064F5B0
    static void* Constructor(void* self, std::uint32_t count, std::uint32_t format, std::uint32_t dynamic,
        const grcVertexBufferD3DDependencies& deps);                                                 // 0x0064F5E0
    static void* DeletingDestructor(void* self, std::uint32_t flags, const grcVertexBufferD3DDependencies& deps);  // 0x0064F670
    static void* ResourceConstructor(void* self, const grcVertexBufferD3DDependencies& deps);        // 0x0064F6A0
    static void Destructor(void* self, const grcVertexBufferD3DDependencies& deps);                  // 0x0064F760
    static void ReleaseBuffer(void* self, const grcVertexBufferD3DDependencies& deps);               // 0x0064F830
    static void Create(void* self, const grcVertexBufferD3DDependencies& deps);                      // 0x0064F870
    static void CreateShadow(void* self, const grcVertexBufferD3DDependencies& deps);                // 0x0064F900
    static void FreeShadow(void* self, const grcVertexBufferD3DDependencies& deps);                  // 0x0064F950
    // Ranuras 1..3: devuelven field_06 en AL.
    static std::uint8_t Lock(void* self, const grcVertexBufferD3DDependencies& deps);                // 0x0064F9D0
    static std::uint8_t LockReadOnly(void* self, const grcVertexBufferD3DDependencies& deps);        // 0x0064FAC0
    static std::uint8_t LockNoWait(void* self, const grcVertexBufferD3DDependencies& deps);          // 0x0064FB70
    static bool Unlock(void* self, const grcVertexBufferD3DDependencies& deps);                      // 0x0064FC00
    static bool Release(void* self, const grcVertexBufferD3DDependencies& deps);                     // 0x0064FD30
    static bool Restore(void* self, const grcVertexBufferD3DDependencies& deps);                     // 0x0064FDA0
    static void Upload(void* self, const grcVertexBufferD3DDependencies& deps);                      // 0x0064FDC0
    // PADRE rage::grcVertexBuffer.
    static void* ParentDeletingDestructor(void* self, std::uint32_t flags,
        const grcVertexBufferD3DDependencies& deps);                                                 // 0x0063C740
    static void ParentDestructor(void* self, const grcVertexBufferD3DDependencies& deps);            // 0x0063C900
};
} }

namespace reiv { namespace memory_map { namespace type_c7aadac834213313 {
inline constexpr char name[] = "rage::grcVertexBufferD3D";
inline constexpr char mangled[] = ".?AVgrcVertexBufferD3D@rage@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "rage::grcVertexBuffer;rage::datBase";
inline constexpr std::uint32_t type_descriptor_va = 0x010c4fc0u;
inline constexpr std::uint32_t type_descriptor_rva = 0x00cc4fc0u;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00f048a0u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00ebb4f0u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_c7aadac834213313 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 8u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x0064f670u, 0x0024f670u, 0x00ebb4f0u, 0, "FUN_0064f670", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f9d0u, 0x0024f9d0u, 0x00ebb4f0u, 1, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064fac0u, 0x0024fac0u, 0x00ebb4f0u, 2, "FUN_0064fac0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064fb70u, 0x0024fb70u, 0x00ebb4f0u, 3, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064fc00u, 0x0024fc00u, 0x00ebb4f0u, 4, "FUN_0064fc00", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064fd30u, 0x0024fd30u, 0x00ebb4f0u, 5, "FUN_0064fd30", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064fda0u, 0x0024fda0u, 0x00ebb4f0u, 6, "FUN_0064fda0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0064f830u, 0x0024f830u, 0x00ebb4f0u, 7, "FUN_0064f830", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
