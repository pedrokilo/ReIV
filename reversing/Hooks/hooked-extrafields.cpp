// ../CPlayerPed/extra-fields-check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedExtraFields HookedExtraFields
#define PlayerPedExtraFieldsGlobals CapturedExtraFields
#include "../CPlayerPed/extra-fields-check.cpp"
static void* BankMap(std::uint32_t va) {
    const unsigned i = va == 0xDECD60 ? 0 : va == 0xD81958 ? 1 : 2;
    return i < 2 ? const_cast<void*>(reiv::game::captured[i]) : nullptr;
}
