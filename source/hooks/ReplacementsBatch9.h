#pragma once
// Enlaces de la base del motor.
#include "ReplacementsBatch8.h"
#include "../rage/base/src/system/engineMemory.h"
#include "../rage/base/src/data/datBase.h"
#include "../rage/base/src/data/datResource.h"
#include "../rage/base/src/paging/pgBase.h"
#include "../rage/base/src/atl/cString.h"
#include "../rage/base/src/atl/atStringBuffer.h"
#include "../rage/base/src/atl/atStringMap.h"
#include "../rage/base/src/atl/atHashTable.h"
#include "../rage/base/src/atl/atStringArray.h"
#include "../rage/base/src/atl/atNamedTable.h"
#include "../rage/base/src/atl/atRegionTable.h"
#include "../game/templates/CPool.h"
#include "../game/templates/ReferenceList.h"

namespace reiv::hooks {

rage::engineMemoryDependencies MakeengineMemoryDependencies();
ReferenceListDependencies MakeReferenceListDependencies();
rage::cStringDependencies MakecStringDependencies();
rage::atStringBufferDependencies MakeatStringBufferDependencies();
rage::atStringMapDependencies MakeatStringMapDependencies();
rage::atHashTableDependencies MakeatHashTableDependencies();
rage::atStringArrayDependencies MakeatStringArrayDependencies();
rage::datResourceDependencies MakedatResourceDependencies();
rage::pgBaseDependencies MakepgBaseDependencies();

}  // namespace reiv::hooks
