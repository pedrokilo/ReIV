#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// Rutinas de cadenas C del motor. Nombres descriptivos: no hay símbolos.
namespace reiv::rage {

struct cStringDependencies {
    void* context;
    reiv::abi::ThreadSlots threadSlots;
};

class cString {
public:
    // 0x0051F940: copia en memoria del asignador del hilo; nullptr si text es nullptr.
    static char* Duplicate(const char* text, const cStringDependencies& deps);
    // 0x005B4CA0: hash con caracteres con signo, distinto de atStringHash.
    static std::uint32_t Hash(const char* text);
};

}  // namespace reiv::rage
