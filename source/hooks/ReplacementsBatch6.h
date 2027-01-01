#pragma once
// Enlaces de la sexta tanda de clases.
#include "ReplacementsBatch5.h"
#include "../rage/base/src/shaderMaterial/rageShaderMaterial.h"
#include "../rage/base/src/parser/parStreamOutXml.h"
#include "../game/control/replay/CReplayButton.h"
#include "../rage/suite/src/rmptfx/ptxDomainVortex.h"
#include "../rage/suite/src/rmptfx/ptxDomainSphere.h"
#include "../rage/base/src/creature/crCreatureComponentBlendShapes.h"

namespace reiv::hooks {

rage::rageShaderMaterialDependencies MakeShaderMaterialDependencies();
rage::parStreamOutXmlDependencies MakeparStreamOutXmlDependencies();
game::CReplayButtonDependencies MakeCReplayButtonDependencies();
rage::ptxDomainChildDependencies MakeptxDomainChildDependencies();
rage::crCreatureComponentBlendShapesTypes::BlendShapesDependencies MakeBlendShapesDependencies();

}  // namespace reiv::hooks
