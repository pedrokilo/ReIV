#pragma once
#include <cstdint>

// Flujo de bits sobre un búfer (parte 5 de la base del motor). Los bits van del más significativo al
// menos significativo de cada byte. Nombre descriptivo: no hay símbolos; probablemente es
// rage::datBitBuffer (datBitBuffer.h), sin confirmar porque no hay vtable ni RTTI que lo una.
// Objeto: +0x00 datos, +0x04 bit inicial, +0x08 máximo de bits, +0x0C cursor, +0x10 bits escritos,
// +0x14 bits leídos, +0x18 banderas (bit 0: solo lectura; la lectura llega entonces hasta +0x08).
namespace reiv::rage {

class datBitStream {
public:
    // 0x00441C30 (thiscall, ret 8): escribe los numBits bits bajos de value y avanza el cursor.
    // Falso, sin escribir, si es de solo lectura o no cabe.
    static bool Write(void* self, std::uint32_t value, std::int32_t numBits);

    // 0x00441D00 (thiscall, ret 8): lee numBits bits en *out y avanza el cursor. Si no caben pone
    // *out a 0 y devuelve falso.
    static bool Read(void* self, std::uint32_t* out, std::int32_t numBits);

    // 0x005B8D50 (cdecl): copia los numBits bits bajos de value a data, desde el bit bitOffset.
    // Con numBits == 0 el original modifica igualmente el primer byte.
    static void CopyBitsIn(std::uint8_t* data, std::uint32_t value, std::int32_t numBits, std::int32_t bitOffset);

    // 0x005B8CE0 (cdecl): extrae numBits bits de data desde el bit bitOffset. Lee siempre un byte
    // más del último que recorre, aunque no aporte bits.
    static void ExtractBits(const std::uint8_t* data, std::uint32_t* out, std::int32_t numBits, std::int32_t bitOffset);
};

}  // namespace reiv::rage
