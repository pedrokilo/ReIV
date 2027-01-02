#pragma once
#include <cstdint>
#include "core/GameAbi.h"

// Tabla global de direccionamiento abierto: entradas {clave, valor}; claves 0 y 1 = libre.
// El SDK llama CTheScripts::RegisterNativeNoChecks a 0x005A7720 (sin validar).
namespace reiv::rage {

struct atHashTableDependencies {
    void* context;
    reiv::abi::ThreadSlots threadSlots;
    std::uint32_t* entries;            // 0x01983328
    std::uint32_t* capacity;           // 0x0198332C
    const std::uint32_t* initialSize;  // 0x01983330
    std::uint32_t* count;              // 0x01983334
};

class atHashTable {
public:
    // 0x005A7660 (tamaño en ESI).
    static void Allocate(std::int32_t size, const atHashTableDependencies& deps);
    // 0x005A7720 (stdcall, ret 8). false si la clave ya está o la tabla está llena. Solo AL.
    static bool Insert(std::uint32_t key, std::uint32_t value, const atHashTableDependencies& deps);
};

}  // namespace reiv::rage
