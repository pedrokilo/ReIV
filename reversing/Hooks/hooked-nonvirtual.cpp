// ../CPlayerPed/nonvirtual-check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedNonvirtual HookedNonvirtual
#include "../CPlayerPed/nonvirtual-check.cpp"
static void* BankMap(std::uint32_t va) {
    if (va == 0x7C3900) return reinterpret_cast<void*>(&Resolve);
    if (va == 0x9A9EF0) return reinterpret_cast<void*>(&NCall);
    return nullptr;
}
