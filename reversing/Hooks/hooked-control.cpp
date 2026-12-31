// ../CPlayerPed/check-control.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedControl HookedControl
#include "../CPlayerPed/check-control.cpp"
static void* BankMap(std::uint32_t va) {
    if (va == 0x15F73B0) return models;
    if (va == 0x18A839C) return &manager;
    return Target(va);
}
