#pragma once
// Enlaces de crFrame, rmPtfxShader, grmShaderPreset, ptxRulePropList, ExtraDofs y crmtRequest*.
#include "ReplacementsBatch2.h"
#include "../rage/base/src/cranimation/crFrame.h"
#include "../rage/suite/src/rmptfx/rmPtfxShader.h"
#include "../rage/base/src/grmodel/grmShaderPreset.h"
#include "../rage/suite/src/rmptfx/ptxRulePropList.h"
#include "../rage/base/src/creature/crCreatureComponentExtraDofs.h"
#include "../rage/suite/src/crmotiontree/crmtRequestExtrapolate.h"
#include "../rage/suite/src/crmotiontree/crmtRequestFrame.h"

namespace reiv::hooks {

rage::crFrameDependencies MakecrFrameDependencies();
rage::rmPtfxShaderDependencies MakermPtfxShaderDependencies();
rage::grmShaderPresetDependencies MakegrmShaderPresetDependencies();
rage::ptxRulePropListDependencies MakeptxRulePropListDependencies();
rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies MakeExtraDofsDependencies();
rage::crmtRequestDependencies MakecrmtRequestDependencies();
rage::crmtRequestExtrapolateDependencies MakecrmtRequestExtrapolateDependencies();
rage::crmtRequestFrameDependencies MakecrmtRequestFrameDependencies();

}  // namespace reiv::hooks
