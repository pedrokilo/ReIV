#include "rage/base/src/paging/pgBase.h"

namespace reiv { namespace rage {
void* pgBase::Constructor(void* self, const pgBaseDependencies& deps) {
    abi::Write32(self, 0, deps.vtable00DB43E8);
    const datResourceDependencies& resource = deps.resource;
    void* const* slots = resource.threadSlots(resource.context);
    const void* active = abi::Pointer(abi::Read32(slots[0], 4));
    // Se busca la dirección del propio campo: ¿está este objeto dentro del recurso?
    if (active && datResourceMap::FindNew(abi::Pointer(abi::Read32(active, 0)), abi::Address(self) + 4u) != -1) {
        const std::uint32_t blockMap = abi::Read32(self, 4);
        if (blockMap) {
            const std::uint32_t fixup = datResource::GetFixup(active, blockMap, resource);
            abi::Write32(self, 4, abi::Read32(self, 4) + fixup);
        }
    } else {
        abi::Write32(self, 4, 0);
    }
    if (const std::uint32_t blockMap = abi::Read32(self, 4)) abi::Write32(abi::Pointer(blockMap), 0, 0);
    slots = resource.threadSlots(resource.context);
    active = abi::Pointer(abi::Read32(slots[0], 4));
    if (active && abi::Read32(self, 4))
        datResourceMap::FillPageMap(abi::Pointer(abi::Read32(active, 0)), self);
    return self;
}

void pgBase::Destructor(void* self, const pgBaseDependencies& deps) {
    const std::uint32_t blockMap = abi::Read32(self, 4);
    abi::Write32(self, 0, deps.vtable00DB43E8);
    if (blockMap) abi::Free(deps.resource.threadSlots(deps.resource.context), abi::Pointer(blockMap));
    abi::Write32(self, 0, deps.vtable00D52950);
}

void* pgBase::DeletingDestructor(void* self, std::uint32_t flags, const pgBaseDependencies& deps) {
    Destructor(self, deps);
    if (flags & 1u) abi::Free(deps.resource.threadSlots(deps.resource.context), self);
    return self;
}
} }
