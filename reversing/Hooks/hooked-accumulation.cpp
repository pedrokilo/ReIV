// ../CPlayerPed/accumulation-check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedAccumulation HookedAccumulation
#define PlayerPedAccumulationGlobals CapturedAccumulation
#include "../CPlayerPed/accumulation-check.cpp"
static void* BankMap(std::uint32_t va) {
    const unsigned i = va == 0x11DDE7C ? 0 : va == 0xDCC5EC ? 1 : va == 0xD81948 ? 2 : va == 0xD81950 ? 3 : 4;
    return i < 4 ? const_cast<void*>(reiv::game::captured[i]) : nullptr;
}
