#pragma once
// Enlaces de las clases de la tanda 1 (docs/ReversedClasses.md).
#include "../core/Hooks.h"
#include "../rage/suite/src/rmptfx/ptxTimeLine.h"
#include "../rage/base/src/shaderMaterial/rageShaderMaterialGroup.h"
#include "../rage/suite/src/animExprData/crExpressionProcessor/ExpressionFilter.h"
#include "../rage/base/src/cranimation/crWeightSet.h"
#include "../rage/suite/src/crmotiontree/crmtMotionTree.h"
#include "../external/ART/AgentComponentsManager.h"
#include "../external/ART/AssetManager.h"
#include "../rage/suite/src/crmotiontree/crmtFrameBufferDynamic.h"
#include "../game/frontend/CMediaStreamReaderCallback.h"

namespace reiv::hooks {

// Tabla TLS del hilo; los bancos la sustituyen.
extern abi::ThreadSlots ThreadSlotsBinding;

rage::ptxTimeLineDependencies MakeptxTimeLineDependencies();
rage::rageShaderMaterialGroupDependencies MakerageShaderMaterialGroupDependencies();
rage::crExpressionProcessorTypes::ExpressionFilterDependencies MakeExpressionFilterDependencies();
rage::crWeightSetDependencies MakecrWeightSetDependencies();
rage::crmtMotionTreeDependencies MakecrmtMotionTreeDependencies();
ART::AgentComponentsManagerDependencies MakeAgentComponentsManagerDependencies();
ART::AssetManagerDependencies MakeAssetManagerDependencies();
rage::crmtFrameBufferDynamicDependencies MakecrmtFrameBufferDynamicDependencies();
game::CMediaStreamReaderCallbackDependencies MakeCMediaStreamReaderCallbackDependencies();

}  // namespace reiv::hooks
