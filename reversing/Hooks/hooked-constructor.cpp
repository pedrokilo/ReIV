// ../CPlayerPed/constructor-check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define PlayerPedConstruction HookedConstruction
#include "../CPlayerPed/constructor-check.cpp"
static void* BankMap(std::uint32_t va) {
    for (unsigned i = 0; i < globals.size(); ++i)
        if (globalVAs[i] == va) return &globals[i];
    switch (va) {
    case 0x8ABF10: case 0xC68B50: case 0x4475C0: case 0xB2A8F0: case 0xB29E50: case 0x817F20: case 0x920CD0:
    case 0x921050: case 0x9BE4C0: case 0xD0D21A: case 0x8631E0: case 0x447610: case 0x89E5A0: case 0x9720E0:
    case 0x797D70: case 0x4011D0: case 0x8DA9A0: case 0x878A00: return Function(va);
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(Address(va)));
    }
}
