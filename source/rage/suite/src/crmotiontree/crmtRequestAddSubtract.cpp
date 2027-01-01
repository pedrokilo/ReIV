#include "crmtRequestAddSubtract.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
void CallSlot(void* object, unsigned slot) {
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(object, slot))(object);
}
}  // namespace

void* crmtRequestAddSubtract::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                       const crmtRequestAddSubtractDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.source.request.threadSlots(deps.source.request.context), self);
    return self;
}

void* crmtRequestAddSubtract::Construct(void* self, std::uint32_t value18, std::uint32_t value1C,
                                        const crmtRequestAddSubtractDependencies& deps) {
    unsigned char* const observer = static_cast<unsigned char*>(self) + 4;
    Write32(self, 0, deps.source.request.vtable00EB6D64);
    Write32(observer, 4, 0);
    Write32(observer, 0, deps.source.request.vtable00EB6B98);
    Write32(observer, 8, 0);
    Write32(observer, 0x0C, 0);
    CallSlot(observer, 1);
    Write32(self, 0x14, 0);
    Write32(self, 0x20, 0);
    Write32(self, 0, deps.vtable00EB6EB4);
    Write32(self, 0x18, value18);
    Write32(self, 0x1C, value1C);
    return self;
}

std::uint32_t crmtRequestAddSubtract::Destruct(void* self, const crmtRequestAddSubtractDependencies& deps) {
    const std::uint32_t object = Read32(self, 0x20);
    Write32(self, 0, deps.vtable00EB6EB4);
    if (object) CallSlot(Pointer(object), 2);
    Write32(self, 0x20, 0);
    Write32(self, 0x18, 0);
    Write32(self, 0x14, 0);
    return crmtRequest::Destruct(self, deps.source.request);
}

void crmtRequestAddSubtract::Slot1(void* self) {
    if (const std::uint32_t object = Read32(self, 0x20)) CallSlot(Pointer(object), 2);
    Write32(self, 0x20, 0);
    Write32(self, 0x18, 0);
    Write32(self, 0x14, 0);
}

void crmtRequestAddSubtract::SetField1C(void* self, std::uint32_t value) { Write32(self, 0x1C, value); }

void* crmtRequestAddSubtract::Slot2(void* self, void* tree, void* oldNode,
                                    const crmtRequestAddSubtractDependencies& deps) {
    if (!Read32(self, 0x14) && !Read32(self, 0x18)) return oldNode;
    void* const node = deps.call00515840(tree);
    std::uint32_t value = Read32(self, 0x1C);
    const std::uint32_t object = Read32(self, 0x20);
    // El original pasa el float por x87 (fld/fstp): un NaN señalizador sale silenciado.
    if ((value & 0x7F800000u) == 0x7F800000u && (value & 0x007FFFFFu)) value |= 0x00400000u;
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(node, 14))(node, nullptr, value);
    if (object) CallSlot(Pointer(object), 1);
    if (const std::uint32_t previous = Read32(node, 0x28)) CallSlot(Pointer(previous), 2);
    Write32(node, 0x28, object);
    crmtRequestSource2::GenerateSources(self, tree, oldNode, node, deps.source);
    return node;
}
} }
