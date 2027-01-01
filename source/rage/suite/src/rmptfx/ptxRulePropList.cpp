#include "ptxRulePropList.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr unsigned kMembers = 15, kFirstMember = 0x10, kMemberSize = 0x34;
unsigned char* Member(void* self, unsigned offset) { return static_cast<unsigned char*>(self) + offset; }

// Orden e identificadores de 0x0055CF00; `one` indica el valor inicial 1.0 en vez de 0.0.
struct Property { std::uint16_t offset; std::uint8_t id; bool one; };
constexpr Property kProperties[kMembers] = {
    { 0x010, 0x00, true },  { 0x044, 0x01, true },  { 0x1B0, 0x13, true },  { 0x078, 0x09, false },
    { 0x0AC, 0x0A, false }, { 0x0E0, 0x0B, false }, { 0x114, 0x0C, false }, { 0x148, 0x0D, false },
    { 0x17C, 0x11, true },  { 0x1E4, 0x14, false }, { 0x218, 0x15, false }, { 0x24C, 0x02, false },
    { 0x280, 0x03, false }, { 0x2B4, 0x12, false }, { 0x2E8, 0x1F, true },
};
}

void* ptxRulePropList::Construct(void* self, const ptxRulePropListDependencies& deps) {
    Write32(self, 0, deps.vtable00EB8750);
    Write32(self, 0x04, 0);
    Write16(self, 0x08, 0);
    Write16(self, 0x0A, 0);
    for (unsigned i = 0; i < kMembers; ++i)
        deps.call0055CCF0(deps.context, Member(self, kFirstMember + i * kMemberSize));
    return self;
}

void* ptxRulePropList::ResourceConstruct(void* self, void* resource, const ptxRulePropListDependencies& deps) {
    Write32(self, 0, deps.vtable00EB8750);
    deps.call00585000(deps.context, Member(self, 0x04), resource);
    for (unsigned i = 0; i < kMembers; ++i)
        deps.call00584610(deps.context, Member(self, kFirstMember + i * kMemberSize), resource);
    return self;
}

void ptxRulePropList::Destruct(void* self, const ptxRulePropListDependencies& deps) {
    Write32(self, 0, deps.vtable00EB8750);
    for (unsigned i = kMembers; i-- > 0;)
        deps.call005802A0(deps.context, Member(self, kFirstMember + i * kMemberSize));
    const std::uint16_t capacity = Read16(self, 0x0A);
    if (capacity) deps.call00566A00(deps.context, capacity, Pointer(Read32(self, 0x04)));
    Write32(self, 0, deps.vtable00D52950);
}

void ptxRulePropList::SetupProperties(void* self, const ptxRulePropListDependencies& deps) {
    for (const Property& property : kProperties) {
        unsigned char* const member = Member(self, property.offset);
        Write32(member, 0x28, property.id);
        deps.call00584880(deps.context, self, member);
        if (Read16(member, 0x1C) == 0) {
            const float v = property.one ? 1.0f : 0.0f;
            alignas(16) const float value[4] = { v, v, v, v };
            deps.call005803B0(deps.context, member, 0.0f, value);
        }
    }
}

void ptxRulePropList::Slot1(void* self, const ptxRulePropListDependencies& deps) { SetupProperties(self, deps); }

std::uint32_t ptxRulePropList::Slot2(const ptxRulePropListDependencies& deps) { return *deps.global018A8570; }

void* ptxRulePropList::ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxRulePropListDependencies& deps) {
    deps.call0055CE20(deps.context, self);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}
} }
