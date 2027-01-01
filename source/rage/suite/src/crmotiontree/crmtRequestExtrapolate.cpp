#include "crmtRequestExtrapolate.h"

namespace reiv { namespace rage {
using namespace abi;

void* crmtRequestExtrapolate::Construct(void* self, std::uint32_t value18, std::uint32_t value1C,
                                       std::uint32_t value20, std::uint32_t value24, std::uint32_t value25,
                                       const crmtRequestExtrapolateDependencies& deps) {
    const crmtRequestDependencies& request = deps.source.request;
    unsigned char* const observer = static_cast<unsigned char*>(self) + 4;
    Write32(self, 0, request.vtable00EB6D64);
    Write32(observer, 4, 0);
    Write32(observer, 0, request.vtable00EB6B98);
    Write32(observer, 8, 0);
    Write32(observer, 0x0C, 0);
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(observer, 1))(observer);
    Write32(self, 0x14, 0);
    Write32(self, 0x1C, value1C);
    Write8(self, 0x25, static_cast<std::uint8_t>(value25));
    Write32(self, 0, deps.vtable00EB6EC4);
    Write32(self, 0x18, value18);
    Write8(self, 0x24, static_cast<std::uint8_t>(value24));
    Write32(self, 0x20, value20);
    return self;
}

std::uint32_t crmtRequestExtrapolate::Destruct(void* self, const crmtRequestExtrapolateDependencies& deps) {
    Write32(self, 0x1C, 0);
    Write32(self, 0x20, 0);
    Write32(self, 0x14, 0);
    return crmtRequest::Destruct(self, deps.source.request);
}

void* crmtRequestExtrapolate::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                       const crmtRequestExtrapolateDependencies& deps) {
    Destruct(self, deps);
    const crmtRequestDependencies& request = deps.source.request;
    if ((flags & 1u) && self) Free(request.threadSlots(request.context), self);
    return self;
}

std::uint32_t crmtRequestExtrapolate::Slot1(void* self) {
    Write32(self, 0x1C, 0);
    Write32(self, 0x20, 0);
    Write32(self, 0x14, 0);
    return 0;
}

void* crmtRequestExtrapolate::Slot2(void* self, void* tree, void* oldNode,
                                    const crmtRequestExtrapolateDependencies& deps) {
    void* const node = deps.call0050BB60(tree);
    std::uint32_t value18 = Read32(self, 0x18);
    // El original pasa el float por x87 (fld/fstp): un NaN señalizador sale silenciado.
    if ((value18 & 0x7F800000u) == 0x7F800000u && (value18 & 0x007FFFFFu)) value18 |= 0x00400000u;
    deps.call0050BC30(node, Read32(self, 0x1C), value18, Read32(self, 0x20), Read8(self, 0x24), Read8(self, 0x25));
    if (Read32(self, 0x14)) crmtRequestSource1::GenerateSource(self, tree, oldNode, node, deps.source);
    return node;
}
} }
