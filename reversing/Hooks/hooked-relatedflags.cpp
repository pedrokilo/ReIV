// ../CPlayerPed/check-related-flags.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedRelatedFlags HookedRelatedFlags
#include "../CPlayerPed/check-related-flags.cpp"
static void* BankMap(std::uint32_t va) {
    if (va == 0x4389D0) return reinterpret_cast<void*>(&NativeBlock);
    if (va == 0xA66B70) return reinterpret_cast<void*>(&NativeEnumerate);
    if (va == 0x1662178) return reinterpret_cast<void*>(static_cast<std::uintptr_t>(base));
    if (va == 0x16180E0) return flags;
    return nullptr;
}
