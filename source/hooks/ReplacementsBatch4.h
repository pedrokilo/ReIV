#pragma once
// Enlaces de la cuarta tanda de clases.
#include "ReplacementsBatch3.h"
#include "../rage/base/src/shaderMaterial/rageShaderMaterialTemplate.h"
#include "../game/frontend/html/CHtmlNode.h"
#include "../rage/suite/src/crmotiontree/crmtRequestAddSubtract.h"
#include "../rage/suite/src/crmotiontree/crmtRequestBlend.h"
#include "../rage/suite/src/crmotiontree/crmtRequestAnimation.h"
#include "../rage/suite/src/shadercontrollers/SkyDome.h"

namespace reiv::hooks {

rage::rageShaderMaterialTemplateDependencies MakeMaterialTemplateDependencies();
game::CHtmlNodeDependencies MakeHtmlNodeDependencies();
rage::crmtRequestAddSubtractDependencies MakecrmtRequestAddSubtractDependencies();
rage::crmtRequestBlendDependencies MakecrmtRequestBlendDependencies();
rage::crmtRequestAnimationDependencies MakecrmtRequestAnimationDependencies();
rage::SkyDomeDependencies MakeSkyDomeDependencies();

}  // namespace reiv::hooks
