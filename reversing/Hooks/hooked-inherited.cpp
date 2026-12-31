// ../CPlayerPed/check-inherited-slots.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#include "hooked-ped.h"
#define CPed HookedCPed
#include "../CPlayerPed/check-inherited-slots.cpp"
#undef CPed
static void* BankMap(std::uint32_t va) {
    if (va == 0x15f73b0) return typeTable;
    void* stub = Target(va);
    return stub ? stub : reinterpret_cast<void*>(va);
}
