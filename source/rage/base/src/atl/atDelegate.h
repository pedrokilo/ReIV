#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Enlace de un delegado (docs/MemoryMap/EngineBase.md, P6, 0x005AF9F0).
// EngineBase.md lo describe como "abrir sobre búfer", pero el cuerpo y sus llamadores muestran un
// delegado: no toca ningún stream. Nombres descriptivos, no símbolos confirmados.
//   atDelegate: +0x00 función libre, o hasta 8 bytes de puntero a miembro; +0x08 objeto (0 = libre).

namespace reiv { namespace rage {
class atDelegate {
public:
    // Con objeto, copia `memberSize` bytes de `member` y rellena con ceros hasta 8 (sin recortar:
    // más de 8 pisa +8). Sin objeto, guarda `function` y no toca +4. Devuelve `self`.
    static void* Bind(void* self, void* object, std::uint32_t function, const void* member,
                      std::uint32_t memberSize);  // 0x005AF9F0
};
} }
