#include "ptxModelRulePropList.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr unsigned kMembers = 10, kFirstMember = 0x31C, kMemberSize = 0x34;
unsigned char* Member(void* self, unsigned offset) { return static_cast<unsigned char*>(self) + offset; }

// Orden, identificador y valor inicial de 0x0056A5C0.
struct Property { std::uint16_t offset; std::uint8_t id; float value; };
constexpr Property kProperties[kMembers] = {
    { 0x31C, 0x16, 1.0f },
    { 0x350, 0x17, 1.0f },
    { 0x384, 0x18, 0.0f },
    { 0x3B8, 0x19, 0.0f },
    { 0x3EC, 0x1A, 0.0f },
    { 0x420, 0x1B, 0.0f },
    { 0x454, 0x1C, 0.0f },
    { 0x488, 0x1D, 0.0f },
    { 0x4BC, 0x20, 0.0f },
    { 0x4F0, 0x1E, 0.0f },
};
}

void* ptxModelRulePropList::Construct(void* self, const ptxModelRulePropListDependencies& deps) {
    ptxRulePropList::Construct(self, deps.base);
    Write32(self, 0, deps.vtable00EB8924);
    for (unsigned i = 0; i < kMembers; ++i)
        deps.base.call0055CCF0(deps.base.context, Member(self, kFirstMember + i * kMemberSize));
    return self;
}

void* ptxModelRulePropList::ResourceConstruct(void* self, void* resource, const ptxModelRulePropListDependencies& deps) {
    ptxRulePropList::ResourceConstruct(self, resource, deps.base);
    Write32(self, 0, deps.vtable00EB8924);
    for (unsigned i = 0; i < kMembers; ++i)
        deps.base.call00584610(deps.base.context, Member(self, kFirstMember + i * kMemberSize), resource);
    return self;
}

void ptxModelRulePropList::Destruct(void* self, const ptxModelRulePropListDependencies& deps) {
    for (unsigned i = kMembers; i-- > 0;)
        deps.base.call005802A0(deps.base.context, Member(self, kFirstMember + i * kMemberSize));
    ptxRulePropList::Destruct(self, deps.base);
}

void ptxModelRulePropList::Slot1(void* self, const ptxModelRulePropListDependencies& deps) {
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

std::uint32_t ptxModelRulePropList::Slot2(const ptxModelRulePropListDependencies& deps) { return *deps.global018A8578; }

void* ptxModelRulePropList::ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxModelRulePropListDependencies& deps) {
    deps.call0056A8F0(deps.base.context, self);
    if ((flags & 1) && self) Free(deps.base.threadSlots(deps.base.context), self);
    return self;
}
} }
