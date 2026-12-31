// ../CPlayerPed/check-destructor.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedDestruction HookedDestruction
#include "../CPlayerPed/check-destructor.cpp"
static void* BankMap(std::uint32_t va) {
    if (va == 0x1548F88) return &manager;
    if (va == 0x18A82AC) return &allocator;
    void* stub = Address(va, nullptr);
    return stub ? stub : reinterpret_cast<void*>(va);
}
