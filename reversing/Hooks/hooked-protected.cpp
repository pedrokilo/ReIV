// ../PlayerPedProtectedValue/check.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
namespace reiv::game::hooked_protected {
using reiv::game::player_detail::UpdateValueFlags;
using reiv::game::player_detail::WriteProtected;
using reiv::game::player_detail::ReadProtected;
}
#define player_detail hooked_protected
#include "../PlayerPedProtectedValue/check.cpp"
#undef player_detail
static void* BankMap(std::uint32_t va) {
    if (va == 0xD30318) return reinterpret_cast<void*>(&WriteMock);
    if (va == 0xD3031E) return reinterpret_cast<void*>(&ReadMock);
    return nullptr;
}
