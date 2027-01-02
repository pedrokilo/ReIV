#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// Mapa de cadena a valor de 32 bits con encadenamiento.
// Mapa: +0 cubos, +4 tamaño (u16), +6 elementos (u16), +0xB admite crecer (u8).
// Nodo (12 bytes): +0 clave propia, +4 valor, +8 siguiente.
namespace reiv::rage {

struct atStringMapDependencies {
    void* context;
    reiv::abi::ThreadSlots threadSlots;
    // 0x004503C0, sin reconstruir (EAX=clave atStringBuffer, ECX=mapa, pila=valor, ret 4).
    void (*insertBuffered)(void* context, void* map, void* key, const std::uint32_t* value);
};

class atStringMap {
public:
    // 0x005B4BE0: primer primo de la tabla mayor que minimum (o el último, o 0). Solo AX.
    static std::uint16_t PrimeSize(std::uint16_t minimum);
    // 0x00450440 (this en ESI). Devuelve el número de cubos.
    static std::uint32_t Create(void* self, const atStringMapDependencies& deps);
    // 0x0051FEF0 (stdcall, ret 8).
    static void Rehash(void* self, std::uint16_t size, const atStringMapDependencies& deps);
    // 0x00520000 (stdcall, ret 0xC).
    static void* NewNode(const char* const* key, const std::uint32_t* value, void* next,
        const atStringMapDependencies& deps);
    // 0x005ADF50 (this en EAX, ret 8). Devuelve el nodo insertado.
    static void* Insert(void* self, const char* const* key, const std::uint32_t* value,
        const atStringMapDependencies& deps);
    // 0x00450180 (texto en EDX, ret 8): inserta en owner+0x18 una copia en minúsculas ASCII.
    static void InsertLowercase(const char* text, void* owner, std::uint32_t value, const atStringMapDependencies& deps);
};

}  // namespace reiv::rage
