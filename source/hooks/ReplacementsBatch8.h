#pragma once
// Enlaces de la octava tanda de clases.
#include "ReplacementsBatch7.h"
#include "../rage/base/src/paging/pgBasicScheduler.h"
#include "../rage/base/src/grcore/grcIndexBufferD3D.h"
#include "../rage/suite/src/shadercontrollers/ProceduralTextureVerletWater.h"

namespace reiv::hooks {

rage::pgBasicSchedulerDependencies MakepgBasicSchedulerDependencies();
rage::grcIndexBufferD3DDependencies MakegrcIndexBufferD3DDependencies();
rage::ProceduralTextureVerletWaterDependencies MakeProceduralTextureVerletWaterDependencies();

}  // namespace reiv::hooks
