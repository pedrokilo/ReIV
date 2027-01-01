#include "CombiningFilter.h"

namespace reiv { namespace rage { namespace crmtComposerOptimizedTypes {
using namespace abi;

void* CombiningFilter::Construct(void* self, const CombiningFilterDependencies& deps) {
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    Write32(self, 0, deps.vtable00EB6F70);
    for (unsigned offset = 0x0C; offset < 0x2C; offset += 4)
        deps.construct005133F0(static_cast<unsigned char*>(self) + offset, nullptr);
    Write32(self, 0x2C, 0);
    Write32(self, 0x30, 0);
    Write32(self, 0, deps.vtable00EB6F88);
    return self;
}

void* CombiningFilter::ScalarDeletingDestructor(void* self, std::uint32_t flags, const CombiningFilterDependencies& deps) {
    Write32(self, 0x2C, 0);
    Write32(self, 0, deps.vtable00D52950);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

// Con el bit de la entrada puesto, un hijo que acepta basta; sin él, uno que rechaza
// descarta. El resultado va en AL; el resto de EAX es el que dejó el último hijo.
std::uint32_t CombiningFilter::Slot3(void* self, std::uint32_t argument0, std::uint32_t argument1, std::uint32_t argument2) {
    using Child = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    const auto count = static_cast<std::int32_t>(Read32(self, 0x2C));
    std::uint32_t result = Address(self);
    std::uint32_t mask = 1;
    for (std::int32_t index = 0; index < count; ++index, mask += mask) {
        const bool sufficient = (Read32(self, 0x30) & mask) != 0;
        void* const child = Pointer(Read32(self, 0x0C + static_cast<std::uint32_t>(index) * 4u));
        result = reinterpret_cast<Child>(Slot(child, 3))(child, nullptr, argument0, argument1, argument2);
        const bool accepted = (result & 0xFFu) != 0;
        if (sufficient && accepted) break;
        if (!sufficient && !accepted) return result & 0xFFFFFF00u;
    }
    return (result & 0xFFFFFF00u) | 1u;
}

std::uint32_t CombiningFilter::Slot4(void* self) {
    const std::uint32_t signature = CrFrameFilters80Slot4(self);
    return Read32(self, 0x30) ^ ((signature << 16) | (signature >> 16));
}

std::uint32_t CombiningFilter::CrFrameFilters80Slot4(void* self) {
    using Child = std::uint32_t(__fastcall*)(void*, void*);
    const std::uint32_t count = Read32(self, 0x2C);
    std::uint32_t signature = 0;
    for (std::uint32_t index = 0; index < count; ++index) {
        void* const child = Pointer(Read32(self, 0x0C + index * 4u));
        const std::uint32_t value = reinterpret_cast<Child>(Slot(child, 4))(child, nullptr);
        if (value == 0) return 0;
        signature = ((signature << 7) | (signature >> 25)) ^ value;
    }
    return signature;
}

} } }
