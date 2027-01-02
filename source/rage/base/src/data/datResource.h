#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// GTA IV PC 1.0.7.0, x86. Reubicación de recursos (docs/MemoryMap/EngineBase.md, P4).
// Sin RTTI: los nombres de clase y de función son descriptivos, no símbolos confirmados.
//   datResourceMap: +0 u16 y +2 u16 (cuentas de regiones); desde +4, regiones de 12 bytes
//                   {dirección antigua, dirección nueva, tamaño}.
//   datResource:    field_00 = mapa; field_0C = byte que, si no es 0, silencia el aviso de fallo.

namespace reiv { namespace rage {
struct datResourceDependencies {
    void* context;
    abi::ThreadSlots threadSlots;            // entrada 0 + 4: datResource activo
    void(__cdecl* report005A8CB0)(const void*, std::uint32_t, std::uint32_t);
    const void* data00E9EC6C;                // primer argumento del aviso
};

class datResourceMap {
public:
    // Índice de la primera región [inicio, inicio + tamaño) que contiene el puntero, o -1.
    static std::int32_t FindOld(const void* self, std::uint32_t pointer);   // 0x0043B470
    static std::int32_t FindNew(const void* self, std::uint32_t pointer);   // 0x0043B4C0
    // Escribe en el BlockMap de `object` (+4) la cuenta y, por región, dirección nueva | log2(tamaño).
    // Original: mapa en EAX, objeto en la pila, ret 4.
    static void FillPageMap(const void* self, void* object);                // 0x005B4E30
};

class datResource {
public:
    // Desplazamiento que hay que sumar a un puntero antiguo; 0 (con aviso) si no está en el mapa.
    static std::uint32_t GetFixup(const void* self, std::uint32_t pointer,
                                  const datResourceDependencies& deps);     // 0x0043B540
};
} }
