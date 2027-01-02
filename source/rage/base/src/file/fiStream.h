#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Stream de fichero con búfer (docs/MemoryMap/EngineBase.md, P6).
// Sin RTTI: los nombres de clase, función y campo son descriptivos, no símbolos confirmados.
//   fiStream: +0x00 dispositivo, +0x04 handle, +0x08 búfer, +0x0C posición en el fichero del inicio
//             del búfer, +0x10 cursor en el búfer, +0x14 bytes leídos válidos (0 = no hay lectura
//             en curso; con cursor != 0, hay escritura pendiente), +0x18 tamaño del búfer.
//   dispositivo (vtable): +0x14 leer, +0x20 escribir, +0x24 posicionar, +0x34 vaciar.
// Sin bloqueos: cada llamada lee y escribe los campos en el mismo orden que el original.

namespace reiv { namespace rage {
class fiStream {
public:
    // Devuelven los bytes tratados o -1. `size` no puede ser negativo.
    static std::int32_t Read(void* self, void* destination, std::int32_t size);    // 0x005B5080
    static std::int32_t Write(void* self, const void* source, std::int32_t size);  // 0x005B5180
    // Escribe lo pendiente o reposiciona tras una lectura y devuelve lo que devuelva el vaciado.
    static std::int32_t Flush(void* self);                                         // 0x005B52F0
    // Repite la escritura del dispositivo hasta completar `length`; false si alguna devuelve error.
    // Original: longitud en EDI; dispositivo, handle y búfer en la pila, ret 0x0C.
    static bool WriteAll(void* device, void* handle, const void* buffer, std::int32_t length);  // 0x005AC2D0
};
} }
