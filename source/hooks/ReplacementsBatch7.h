#pragma once
// Enlaces de la séptima tanda de clases.
#include "ReplacementsBatch6.h"
#include "../rage/base/src/physics/phSleep.h"
#include "../rage/base/src/physics/phRopeContact.h"
#include "../rage/base/src/parser/parStreamOutRbf.h"
#include "../rage/base/src/parser/parStreamInXml.h"

namespace reiv::hooks {

rage::phSleepDependencies MakephSleepDependencies();
rage::phRopeContactDependencies MakephRopeContactDependencies();
rage::parStreamOutRbfDependencies MakeparStreamOutRbfDependencies();
rage::parStreamInXmlDependencies MakeparStreamInXmlDependencies();

}  // namespace reiv::hooks
