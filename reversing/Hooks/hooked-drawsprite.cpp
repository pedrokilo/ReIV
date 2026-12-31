// ../CDrawSpriteDC/check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define CDrawSpriteDC HookedSpriteDC
#define CBaseDC HookedBaseDC
#include "../CDrawSpriteDC/check.cpp"
#undef CDrawSpriteDC
#undef CBaseDC
static void* BankMap(std::uint32_t va) {
    switch (va) {
    case 0x00F1023C: return &sequence;
    case 0x005B1C10: return reinterpret_cast<void*>(&Release);
    case 0x00627FB0: return reinterpret_cast<void*>(&Bind);
    case 0x00852540: return reinterpret_cast<void*>(&Begin);
    case 0x00852590: return reinterpret_cast<void*>(&Submit);
    case 0x00852570: return reinterpret_cast<void*>(&End);
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
