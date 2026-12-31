// ../CPlayerPed/initialization-check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedNonvirtual HookedNonvirtual
#include "../CPlayerPed/initialization-check.cpp"
static void* BankMap(std::uint32_t va) {
    switch (va) {
    case 0x1662170: return reinterpret_cast<void*>(0x60000000);
    case 0xA677D0: return reinterpret_cast<void*>(&NReset);
    case 0xA66F20: return reinterpret_cast<void*>(&Create);
    case 0xA67AA0: return reinterpret_cast<void*>(&NLink);
    case 0xA67D70: return reinterpret_cast<void*>(&NStart);
    default: return nullptr;
    }
}
