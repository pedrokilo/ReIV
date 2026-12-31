// ../CPlayerPed/check-model-reset.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedModelReset HookedModelReset
#include "../CPlayerPed/check-model-reset.cpp"
static void* BankMap(std::uint32_t va) {
    if (va == 0xD50398) return &sourceGlobal;
    if (va == 0xF1D9D8) return &destinationGlobal;
    return Target(va);
}
