#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Rutinas base de memoria (parte P1 de docs/MemoryMap/EngineBase.md).
// Nombres descriptivos inferidos del código; no son símbolos confirmados. Los campos sin nombre
// se citan por desplazamiento.
namespace reiv { namespace rage {
struct engineMemoryDependencies {
    void* context;
    void* const* (*threadSlots)(void* context);  // tabla de fs:[0x2C]
    std::uint32_t vtable00D52950;                // vtable de rage::datBase
};
class engineMemory {
public:
    // cdecl. Asignador en +0x08 del bloque TLS, ranura 2: (size, 16, 0).
    static void* New(std::uint32_t size, const engineMemoryDependencies& deps);                  // 0x004011D0
    // cdecl. Igual con el asignador en +0x18.
    static void* NewFromAllocator18(std::uint32_t size, const engineMemoryDependencies& deps);   // 0x005D4FE0
    // cdecl. Si memory no es nulo, ranura 3 del asignador de +0x08.
    static void Delete(void* memory, const engineMemoryDependencies& deps);                      // 0x005B1C10
    // thiscall sin argumentos: liberan el puntero del miembro sin ponerlo a cero.
    static void FreeMember00(const void* self, const engineMemoryDependencies& deps);            // 0x005ABB60
    static void FreeMemberF4(const void* self, const engineMemoryDependencies& deps);            // 0x004018F0
    static void FreeMember04(const void* self, const engineMemoryDependencies& deps);            // 0x00401910
    // thiscall sin argumentos. Destructor de una clase no identificada (único llamador: 0x009EE683);
    // pone a cero +0x0C y +0x6C y deja la vtable de datBase en +0x60 y +0x00. Devuelve 0 en EAX.
    static std::uint32_t Destructor0050E980(void* self, const engineMemoryDependencies& deps);   // 0x0050E980
};
} }
