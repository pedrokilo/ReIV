#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// Cadena dinámica de 8 bytes: +0 puntero, +4 longitud (u16), +6 capacidad (u16).
namespace reiv::rage {

struct atStringBufferDependencies {
    void* context;
    reiv::abi::ThreadSlots threadSlots;
};

class atStringBuffer {
public:
    // 0x005AFFD0 (thiscall, ret 8): añade length bytes de text. Devuelve el punto de inserción.
    static char* Append(void* self, const char* text, std::int32_t length, const atStringBufferDependencies& deps);
};

}  // namespace reiv::rage
