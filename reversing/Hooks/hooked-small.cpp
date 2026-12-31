// check-small-slots.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-ped.h"
#define CPed HookedCPed
#include "../CPed/check-small-slots.cpp"
#undef CPed

static void* BankMap(u32 va) {
    void* found = nullptr;
    for (const auto& t : originals)
        if (!found && t.first == va) found = t.second;
    if (found) return found;
    void* data = Global(va);
#ifdef REIV_MUTATE_VA
    if (va == REIV_MUTATE_VA) data = static_cast<unsigned char*>(data) + 4;
#endif
    return data ? data : reinterpret_cast<void*>(va);
}
