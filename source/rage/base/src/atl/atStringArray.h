#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// Objeto con un array de punteros en +0x14, +0x18 usados (u16) y +0x1A capacidad (u16).
namespace reiv::rage {

struct atStringArrayDependencies {
    void* context;
    reiv::abi::ThreadSlots threadSlots;
    // 0x005C9D10, sin reconstruir (cdecl): crea el elemento a partir de una entrada de la lista.
    void* (*create)(void* context, const void* item);
};

class atStringArray {
public:
    // 0x005C9C90 (this en ESI, ret 4): items termina en nullptr. EAX queda siempre a 0.
    static std::uint32_t Fill(void* self, const void* const* items, const atStringArrayDependencies& deps);
};

}  // namespace reiv::rage
