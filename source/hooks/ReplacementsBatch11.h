#pragma once
// Enlaces de audWrapperSound, audVariableCurveSound, fragDrawable, CVehicleFactoryNY y CAnimPlayer.
#include "ReplacementsBatch10.h"
#include "../rage/base/src/audioengine/audWrapperSound.h"
#include "../rage/base/src/audioengine/audVariableCurveSound.h"
#include "../rage/suite/src/fragment/fragDrawable.h"
#include "../game/Vehicles/CVehicleFactoryNY.h"
#include "../game/animation/CAnimPlayer.h"

namespace reiv::hooks {

rage::audWrapperSoundDependencies MakeaudWrapperSoundDependencies();
rage::audVariableCurveSoundDependencies MakeaudVariableCurveSoundDependencies();
rage::fragDrawableDependencies MakefragDrawableDependencies();
game::CVehicleFactoryNYDependencies MakeCVehicleFactoryNYDependencies();
game::CAnimPlayerDependencies MakeCAnimPlayerDependencies();

}  // namespace reiv::hooks
