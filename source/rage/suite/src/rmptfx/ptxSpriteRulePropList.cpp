#include "ptxSpriteRulePropList.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr unsigned kMembers = 9, kFirstMember = 0x31C, kMemberSize = 0x34;
unsigned char* Member(void* self, unsigned offset) { return static_cast<unsigned char*>(self) + offset; }

// Orden, identificador y valor inicial de 0x0055D710.
struct Property { std::uint16_t offset; std::uint8_t id; float value; };
constexpr Property kProperties[kMembers] = {
    { 0x31C, 0x04, 1.0f },
    { 0x350, 0x05, 0.0f },
    { 0x384, 0x06, 0.0f },
    { 0x3B8, 0x07, 0.0f },
    { 0x3EC, 0x08, 0.0f },
    { 0x420, 0x0E, 1.0f },
    { 0x454, 0x0F, 0.0f },
    { 0x488, 0x10, 0.0f },
    { 0x4BC, 0x21, 5.0f },
};
}

void* ptxSpriteRulePropList::Construct(void* self, const ptxSpriteRulePropListDependencies& deps) {
    ptxRulePropList::Construct(self, deps.base);
    Write32(self, 0, deps.vtable00EB8760);
    for (unsigned i = 0; i < kMembers; ++i)
        deps.base.call0055CCF0(deps.base.context, Member(self, kFirstMember + i * kMemberSize));
    return self;
}

void* ptxSpriteRulePropList::ResourceConstruct(void* self, void* resource, const ptxSpriteRulePropListDependencies& deps) {
    ptxRulePropList::ResourceConstruct(self, resource, deps.base);
    Write32(self, 0, deps.vtable00EB8760);
    for (unsigned i = 0; i < kMembers; ++i)
        deps.base.call00584610(deps.base.context, Member(self, kFirstMember + i * kMemberSize), resource);
    return self;
}

void ptxSpriteRulePropList::Destruct(void* self, const ptxSpriteRulePropListDependencies& deps) {
    for (unsigned i = kMembers; i-- > 0;)
        deps.base.call005802A0(deps.base.context, Member(self, kFirstMember + i * kMemberSize));
    ptxRulePropList::Destruct(self, deps.base);
}

void ptxSpriteRulePropList::Slot1(void* self, const ptxSpriteRulePropListDependencies& deps) {
    ptxRulePropList::SetupProperties(self, deps.base);
    for (const Property& property : kProperties) {
        unsigned char* const member = Member(self, property.offset);
        Write32(member, 0x28, property.id);
        deps.base.call00584880(deps.base.context, self, member);
        if (Read16(member, 0x1C) == 0) {
            const float v = property.value;
            alignas(16) const float value[4] = { v, v, v, v };
            deps.base.call005803B0(deps.base.context, member, 0.0f, value);
        }
    }
}

std::uint32_t ptxSpriteRulePropList::Slot2(const ptxSpriteRulePropListDependencies& deps) { return *deps.global018A8574; }

void* ptxSpriteRulePropList::ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxSpriteRulePropListDependencies& deps) {
    deps.call0055DA20(deps.base.context, self);
    if ((flags & 1) && self) Free(deps.base.threadSlots(deps.base.context), self);
    return self;
}
} }
