#include "datBase.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
void* datBase::DeletingDestructor(void* self, std::uint32_t flags, const engineMemoryDependencies& deps) {
    abi::Write32(self, 0x00, deps.vtable00D52950);
    if (flags & 1) abi::Free(deps.threadSlots(deps.context), self);
    return self;
}
} }
