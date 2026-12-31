// ../CPlayerPed/counter-check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedCounter HookedCounter
#include "../CPlayerPed/counter-check.cpp"
static void* BankMap(std::uint32_t va) {
    switch (va) {
    case 0x426910: return reinterpret_cast<void*>(&QueryNative);
    case 0x9BE5D0: return reinterpret_cast<void*>(&ResolveNative);
    case 0x9C2720: return reinterpret_cast<void*>(&StateNative);
    case 0x448330: return reinterpret_cast<void*>(&Ticks);
    case 0x8A3990: return reinterpret_cast<void*>(&BeforeNative);
    case 0xF2F067: return &threshold;
    default: return nullptr;
    }
}
