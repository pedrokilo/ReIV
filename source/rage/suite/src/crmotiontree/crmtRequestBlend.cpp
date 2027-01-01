#include "crmtRequestBlend.h"
#include <cstring>

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Llamada thiscall sin argumentos a una ranura de la vtable.
void Call(std::uint32_t object, unsigned slot) {
    void* const target = Pointer(object);
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(target, slot))(target);
}
// Suelta +0x28 y +0x2C y pone a cero +0x28, +0x2C, +0x18 y +0x14.
void Release(void* self) {
    if (const std::uint32_t object = Read32(self, 0x28)) Call(object, 2);
    const std::uint32_t other = Read32(self, 0x2C);
    Write32(self, 0x28, 0);
    if (other) Call(other, 2);
    Write32(self, 0x2C, 0);
    Write32(self, 0x18, 0);
    Write32(self, 0x14, 0);
}
// Limita a [0, 1]; un NaN y -0.0 se conservan bit a bit.
std::uint32_t Clamp(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    if (0.0f > value) return 0;
    return value > 1.0f ? 0x3F800000u : bits;
}
// El original pasa estos float por x87 (fld/fstp): un NaN señalizador sale silenciado.
std::uint32_t Quiet(std::uint32_t bits) {
    return (bits & 0x7F800000u) == 0x7F800000u && (bits & 0x007FFFFFu) ? bits | 0x00400000u : bits;
}
}  // namespace

void* crmtRequestBlend::Construct(void* self, std::uint32_t field14, std::uint32_t field18, std::uint32_t field1C,
                                  std::uint32_t field20, const crmtRequestBlendDependencies& deps) {
    unsigned char* const observer = static_cast<unsigned char*>(self) + 4;
    Write32(self, 0, deps.source.request.vtable00EB6D64);
    Write32(observer, 4, 0);
    Write32(observer, 0, deps.source.request.vtable00EB6B98);
    Write32(observer, 8, 0);
    Write32(observer, 0x0C, 0);
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(observer, 1))(observer);
    Write32(self, 0, deps.vtable00EB6EA4);
    Write32(self, 0x1C, 0);
    Write32(self, 0x20, 0);
    Write8(self, 0x24, 0);
    Write32(self, 0x28, 0);
    Write32(self, 0x2C, 0);
    Write32(self, 0x14, field14);
    Write32(self, 0x18, field18);
    Write32(self, 0x1C, Clamp(field1C));
    Write32(self, 0x20, field20);
    // Distinto de +0.0 y -0.0 (un NaN también).
    float value20;
    std::memcpy(&value20, &field20, sizeof value20);
    if (value20 != 0.0f) Write8(self, 0x24, 1);
    return self;
}

std::uint32_t crmtRequestBlend::Destruct(void* self, const crmtRequestBlendDependencies& deps) {
    Write32(self, 0, deps.vtable00EB6EA4);
    Release(self);
    return crmtRequest::Destruct(self, deps.source.request);
}

void* crmtRequestBlend::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                 const crmtRequestBlendDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.source.request.threadSlots(deps.source.request.context), self);
    return self;
}

void crmtRequestBlend::Slot1(void* self) { Release(self); }

void crmtRequestBlend::SetField1C(void* self, std::uint32_t value) { Write32(self, 0x1C, Clamp(value)); }

void crmtRequestBlend::SetField28(void* self, void* object) {
    if (object) Call(Address(object), 1);
    if (const std::uint32_t old = Read32(self, 0x28)) Call(old, 2);
    Write32(self, 0x28, Address(object));
}

void* crmtRequestBlend::Slot2(void* self, void* tree, void* oldNode, const crmtRequestBlendDependencies& deps) {
    if (!Read32(self, 0x14) && !Read32(self, 0x18)) return oldNode;
    void* const node = deps.call00515FF0(tree);
    deps.call005160F0(node, Read32(self, 0x28), Quiet(Read32(self, 0x1C)), Quiet(Read32(self, 0x20)),
                      Read8(self, 0x24), Read32(self, 0x2C));
    crmtRequestSource2::GenerateSources(self, tree, oldNode, node, deps.source);
    return node;
}
} }
