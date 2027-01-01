#include "crmtRequest.h"
#include "crmtObserverFunctor.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
unsigned char* At(void* self, unsigned offset) { return static_cast<unsigned char*>(self) + offset; }
}  // namespace

std::uint32_t crmtRequest::Destruct(void* self, const crmtRequestDependencies& deps) {
    void* const observer = At(self, 4);
    Write32(self, 0, deps.vtable00EB6D64);
    if (const std::uint32_t subject = Read32(observer, 8)) crmtObserverFunctor::ParentDetach(observer, Pointer(subject));
    std::uint32_t result = Read32(observer, 8);
    Write32(observer, 0, deps.vtable00EB6B98);
    if (result) result = crmtObserverFunctor::ParentDetach(observer, Pointer(result));
    Write32(observer, 0, deps.vtable00D52950);
    return result;
}

void* crmtRequest::ScalarDeletingDestructor(void* self, std::uint32_t flags, const crmtRequestDependencies& deps) {
    Destruct(self, deps);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t crmtRequest::Slot1(void* self) {
    const std::uint32_t subject = Read32(self, 0x0C);
    return subject ? crmtObserverFunctor::ParentDetach(At(self, 4), Pointer(subject)) : 0;
}

void* crmtRequest::GenerateNode(void* oldNode, void* tree, void* request, const crmtRequestDependencies& deps) {
    const auto generate = reinterpret_cast<void*(__fastcall*)(void*, void*, void*, void*)>(Slot(request, 2));
    void* const node = generate(request, nullptr, tree, oldNode);
    if (node)
        deps.call00510DF0(At(request, 4), node);
    else if (const std::uint32_t subject = Read32(request, 0x0C))
        crmtObserverFunctor::ParentDetach(At(request, 4), Pointer(subject));
    return node;
}
} }
