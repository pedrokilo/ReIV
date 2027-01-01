#pragma once
// Enlaces de la quinta tanda de clases.
#include "ReplacementsBatch4.h"
#include "../rage/base/src/shaderMaterial/rageShaderMaterialUserData.h"
#include "../game/event/CEventGroup.h"
#include "../rage/suite/src/rmptfx/ptxDomain.h"
#include "../rage/suite/src/rmptfx/ptxSpriteRulePropList.h"
#include "../rage/suite/src/rmptfx/ptxModelRulePropList.h"
#include "../game/Peds/PedIntelligence/CPedIntelligenceNY.h"
#include "../rage/suite/src/fragment/fragTuneStruct.h"

namespace reiv::hooks {

rage::rageShaderMaterialUserDataDependencies MakeUserDataDependencies();
game::CEventGroupDependencies MakeEventGroupDependencies();
rage::ptxDomainDependencies MakeptxDomainDependencies();
rage::ptxSpriteRulePropListDependencies MakeptxSpriteRulePropListDependencies();
rage::ptxModelRulePropListDependencies MakeptxModelRulePropListDependencies();
game::CPedIntelligenceDependencies MakeCPedIntelligenceDependencies();
game::CPedIntelligenceNYDependencies MakeCPedIntelligenceNYDependencies();
rage::fragTuneStructDependencies MakefragTuneStructDependencies();

}  // namespace reiv::hooks
