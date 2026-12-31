// ../CDrawRectDC/check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#define CDrawRectDC HookedRectDC
#define CBaseDC HookedBaseDC
#include "../CDrawRectDC/check.cpp"
#undef CDrawRectDC
#undef CBaseDC
static void* BankMap(std::uint32_t va) {
    switch (va) {
    case 0x00F1023C: return &sequence;
    case 0x00EBE030: return &emptyLow;
    case 0x00EBE02C: return &emptyHigh;
    case 0x005B1C10: return reinterpret_cast<void*>(&Release);
    case 0x00853210: return reinterpret_cast<void*>(&Submit);
    case 0x010FAF88: return arena;
    case 0x007BDD50: return reinterpret_cast<void*>(&Reserve);
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
