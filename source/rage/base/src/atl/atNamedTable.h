#pragma once
#include <cstdint>

// Tabla de registros de 12 bytes cuyo primer campo es el nombre.
// +4 banderas (bit 1: ordenada), +8 registros, +0xC número (u16).
namespace reiv::rage {

class atNamedTable {
public:
    // 0x005B35B0 (thiscall, ret 4).
    static const void* Find(const void* self, const char* name);
    // 0x005B3BD0 (fin en EAX; cdecl begin, &nombre, sin usar): primer registro no menor.
    static const void* LowerBound(const void* begin, const void* end, const char* const* name);
};

}  // namespace reiv::rage
