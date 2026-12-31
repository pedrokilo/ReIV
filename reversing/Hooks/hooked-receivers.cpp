// ../CPlayerPed/check-receiver-helpers.cpp sin cambios, con la reconstrucción llamada a través de su hook.
#include "hooked-player.h"
#include "../CPlayerPed/receiver-helpers-fixture.h"
#define player_receiver_helpers hooked_receiver
#include "../CPlayerPed/check-receiver-helpers.cpp"
#undef player_receiver_helpers
static void* BankMap(std::uint32_t va) { return Stub(va); }
