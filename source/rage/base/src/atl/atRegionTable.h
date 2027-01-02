#pragma once
#include <cstdint>

// +0 y +2: dos contadores (u16) cuya suma son las entradas; desde +4, registros de 12 bytes
// {inicio, sin usar, tamaño}.
namespace reiv::rage {

class atRegionTable {
public:
    // 0x0043B470 (thiscall, ret 4): índice de la región que contiene address, o -1.
    static std::int32_t IndexOf(const void* self, std::uint32_t address);
};

}  // namespace reiv::rage
