#pragma once
// Enlaces de audRandomizedSound, audMultitrackSound, sysTimeManager y grcVertexBufferD3D.
#include "ReplacementsBatch11.h"
#include "../rage/base/src/audioengine/audRandomizedSound.h"
#include "../rage/base/src/audioengine/audMultitrackSound.h"
#include "../rage/base/src/system/sysTimeManager.h"
#include "../rage/base/src/grcore/grcVertexBufferD3D.h"

namespace reiv::hooks {

rage::audRandomizedSoundDependencies MakeaudRandomizedSoundDependencies();
rage::audMultitrackSoundDependencies MakeaudMultitrackSoundDependencies();
rage::sysTimeManagerDependencies MakesysTimeManagerDependencies();
rage::grcVertexBufferD3DDependencies MakegrcVertexBufferD3DDependencies();

}  // namespace reiv::hooks
