#include "crmtRequestAnimation.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Resta una referencia; al llegar a cero llama a la ranura 0 del objeto con 1.
void ReleaseReference(void* object) {
    Write16(object, 4, static_cast<std::uint16_t>(Read16(object, 4) - 1));
    if (Read16(object, 4) == 0)
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(object, 0))(object, nullptr, 1);
}
// El original pasa el float por x87 (fld/fstp): un NaN señalizador sale silenciado.
std::uint32_t ThroughX87(std::uint32_t value) {
    if ((value & 0x7F800000u) == 0x7F800000u && (value & 0x007FFFFFu)) value |= 0x00400000u;
    return value;
}
}  // namespace

void* crmtRequestAnimation::Construct(void* self, void* value14, std::uint32_t value18, std::uint32_t value1C,
                                      const crmtRequestAnimationDependencies& deps) {
    unsigned char* const observer = static_cast<unsigned char*>(self) + 4;
    Write32(self, 0, deps.request.vtable00EB6D64);
    Write32(observer, 4, 0);
    Write32(observer, 0, deps.request.vtable00EB6B98);
    Write32(observer, 8, 0);
    Write32(observer, 0x0C, 0);
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(observer, 1))(observer);
    Write32(self, 0x18, 0);
    Write32(self, 0, deps.vtable00EB6D84);
    Write32(self, 0x14, 0);
    Write32(self, 0x1C, *deps.value00E93650);
    Write8(self, 0x20, 0);
    Write8(self, 0x21, 0);
    Write8(self, 0x22, 0);
    if (value14) Write16(value14, 4, static_cast<std::uint16_t>(Read16(value14, 4) + 1));
    if (const std::uint32_t previous = Read32(self, 0x14)) ReleaseReference(Pointer(previous));
    Write32(self, 0x14, Address(value14));
    Write32(self, 0x18, value18);
    Write32(self, 0x1C, value1C);
    return self;
}

std::uint32_t crmtRequestAnimation::Destruct(void* self, const crmtRequestAnimationDependencies& deps) {
    const std::uint32_t value14 = Read32(self, 0x14);
    Write32(self, 0, deps.vtable00EB6D84);
    if (value14) ReleaseReference(Pointer(value14));
    Write32(self, 0x14, 0);
    crmtRequest::Slot1(self);
    return crmtRequest::Destruct(self, deps.request);
}

void* crmtRequestAnimation::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                     const crmtRequestAnimationDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.request.threadSlots(deps.request.context), self);
    return self;
}

std::uint32_t crmtRequestAnimation::Slot1(void* self) {
    if (const std::uint32_t value14 = Read32(self, 0x14)) ReleaseReference(Pointer(value14));
    Write32(self, 0x14, 0);
    return crmtRequest::Slot1(self);
}

std::uint32_t crmtRequestAnimation::Set20_21(void* self, std::uint32_t value20, std::uint32_t value21) {
    Write8(self, 0x20, static_cast<std::uint8_t>(value20));
    Write8(self, 0x21, static_cast<std::uint8_t>(value21));
    return value20;  // la original deja AL = primer argumento
}

void* crmtRequestAnimation::Slot2(void* self, void* tree, void* oldNode,
                                  const crmtRequestAnimationDependencies& deps) {
    void* const node = deps.call0050EED0(tree);
    const std::uint32_t value1C = ThroughX87(Read32(self, 0x1C));
    const std::uint32_t value14 = Read32(self, 0x14);
    const std::uint32_t value18 = ThroughX87(Read32(self, 0x18));
    deps.call0050F020(node, Pointer(value14), value18, value1C);
    const std::uint8_t value20 = Read8(self, 0x20);
    const std::uint8_t value21 = Read8(self, 0x21);
    Write32(node, 0x1C, Read32(node, 0x1C) & ~3u);
    if (value20) Write32(node, 0x1C, Read32(node, 0x1C) | (value21 ? 3u : 1u));
    Write8(node, 0x38, Read8(self, 0x22));
    if (oldNode) deps.call00510D50(oldNode, node, 1);
    return node;
}
} }
