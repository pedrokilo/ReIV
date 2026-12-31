// ../CPlayerPed/check-reference-clear.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedReferenceClear HookedReferenceClear
#include "../CPlayerPed/check-reference-clear.cpp"
static void* BankMap(std::uint32_t va) {
    return va == 0x9E6580 ? reinterpret_cast<void*>(&NativeRelease) : nullptr;
}
