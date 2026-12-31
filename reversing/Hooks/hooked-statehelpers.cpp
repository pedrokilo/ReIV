// ../PlayerPedStateHelpers/check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#include "../../source/game/Peds/CPlayerPed.h"
#define player_detail hooked_detail
#define StateHelperDependencies CapturedState
#include "../PlayerPedStateHelpers/check.cpp"
#undef player_detail
static void* BankMap(std::uint32_t va) {
    const unsigned i = va == 0xD50398 ? 0 : va == 0xF1D9D8 ? 1 : va == 0x962B20 ? 2 : 3;
    return i < 3 ? const_cast<void*>(reiv::game::captured[i]) : nullptr;
}
