#pragma once
// Enlaces de CPostFX, crmtComposerOptimizedData, CombiningFilter y crmtObserverFunctor.
#include "ReplacementsBatch1.h"
#include "../rage/base/src/grpostfx/CPostFX.h"
#include "../rage/suite/src/crmotiontree/crmtComposerOptimizedData.h"
#include "../rage/suite/src/crmotiontree/crmtComposerOptimized/CombiningFilter.h"
#include "../rage/suite/src/crmotiontree/crmtObserverFunctor.h"

namespace reiv::hooks {

rage::CPostFXDependencies MakeCPostFXDependencies();
rage::crmtComposerOptimizedDataDependencies MakecrmtComposerOptimizedDataDependencies();
rage::crmtComposerOptimizedTypes::CombiningFilterDependencies MakeCombiningFilterDependencies();
rage::crmtObserverFunctorDependencies MakecrmtObserverFunctorDependencies();

}  // namespace reiv::hooks
