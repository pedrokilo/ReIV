#pragma once
// Enlace entre las reconstrucciones y el juego: cada Make* rellena una estructura de
// dependencias con las direcciones originales, resueltas por Map.
#include "../core/Hooks.h"
#include "../game/Peds/CPed.h"
#include "../game/Peds/CPlayerPed.h"
#include "../game/renderer/DrawLists/CDrawRectDC.h"
#include "../game/renderer/DrawLists/CDrawSpriteDC.h"
#include "../rage/AtStringHash.h"

namespace reiv::hooks {

// Dirección en este proceso de una dirección original (base 0x400000), de código o de
// datos. En el juego es módulo + (va - 0x400000); los bancos la sustituyen.
using Resolver = void* (*)(std::uint32_t va);
extern Resolver Map;

game::PedSlotDependencies MakePedSlotDependencies();
game::PedMethodDependencies MakePedMethodDependencies();
game::PlayerPedInfoFlagDependencies MakeInfoFlagDependencies();
game::PedRoutineDependencies MakePedRoutineDependencies();
game::PlayerPedScanDependencies MakeScanDependencies();
game::PlayerPedDestructionDependencies MakeDestructionDependencies();
game::PlayerPedControlDependencies MakeControlDependencies();
game::PlayerPedCounterDependencies MakeCounterDependencies();
game::player_detail::ProtectedCallbacks MakeProtectedCallbacks();
game::PlayerPedConstructionDependencies MakeConstructionDependencies();
game::PlayerPedNonvirtualDependencies MakeNonvirtualDependencies();
game::PlayerPedInitializationDependencies MakeInitializationDependencies();
game::PlayerPedAccumulationGlobals MakeAccumulationGlobals();
game::PlayerPedExtraFieldsGlobals MakeExtraFieldsGlobals();
game::PlayerPedModelResetDependencies MakeModelResetDependencies();
game::PlayerPedReferenceClearDependencies MakeReferenceClearDependencies();
game::player_detail::StateHelperDependencies MakeStateHelperDependencies();
game::PlayerPedRelatedFlagDependencies MakeRelatedFlagDependencies();
game::DrawRectDependencies MakeDrawRectDependencies();
game::DrawSpriteDependencies MakeDrawSpriteDependencies();
game::DrawCommandDependencies MakeDrawCommandDependencies();
// Los punteros de player_receiver_helpers son globales del módulo, no una estructura.
void BindReceiverHelpers();

}  // namespace reiv::hooks
