#include "crmtRequestFrame.h"
#include "crmtObserverFunctor.h"

namespace reiv { namespace rage {
using namespace abi;

void* crmtRequestFrame::Construct(void* self, std::uint32_t value14, std::uint32_t value18,
                                 const crmtRequestFrameDependencies& deps) {
    unsigned char* const observer = static_cast<unsigned char*>(self) + 4;
    Write32(self, 0, deps.request.vtable00EB6D64);
    Write32(observer, 4, 0);
    Write32(observer, 0, deps.request.vtable00EB6B98);
    Write32(observer, 8, 0);
    Write32(observer, 0x0C, 0);
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(observer, 1))(observer);
    Write32(self, 0x14, value14);
    Write32(self, 0, deps.vtable00EB6ED4);
    Write8(self, 0x18, static_cast<std::uint8_t>(value18));
    return self;
}

std::uint32_t crmtRequestFrame::Destruct(void* self, const crmtRequestFrameDependencies& deps) {
    unsigned char* const observer = static_cast<unsigned char*>(self) + 4;
    Write32(self, 0, deps.vtable00EB6ED4);
    Write32(self, 0x14, 0);
    if (const std::uint32_t subject = Read32(observer, 8)) crmtObserverFunctor::ParentDetach(observer, Pointer(subject));
    return crmtRequest::Destruct(self, deps.request);
}

void* crmtRequestFrame::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                 const crmtRequestFrameDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.request.threadSlots(deps.request.context), self);
    return self;
}

std::uint32_t crmtRequestFrame::Slot1(void* self) {
    Write32(self, 0x14, 0);
    return crmtRequest::Slot1(self);
}

void* crmtRequestFrame::Slot2(void* self, void* tree, void* oldNode, const crmtRequestFrameDependencies& deps) {
    void* const node = deps.call005159F0(tree);
    const std::uint8_t value18 = Read8(self, 0x18);
    const std::uint32_t value14 = Read32(self, 0x14);
    if (Read8(node, 0x20)) {
        const std::uint32_t previous = Read32(node, 0x1C);
        if (previous && previous != value14) {
            void* const object = Pointer(previous);
            reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(object, 0))(object, nullptr, 1);
        }
    }
    Write32(node, 0x1C, value14);
    Write8(node, 0x20, value18);
    if (oldNode) deps.call00510D50(oldNode, node, 1);
    return node;
}
} }
