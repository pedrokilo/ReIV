#include "CHtmlNode.h"

namespace reiv { namespace game {
using namespace abi;

void* CHtmlNode::Construct(void* self, void* resource, const CHtmlNodeDependencies& deps) {
    Write32(self, 0, deps.vtable00E9EC78);
    void* const current = Pointer(Read32(deps.threadSlots(deps.context)[0], 4));
    unsigned char* const field08 = static_cast<unsigned char*>(self) + 8;
    if (current && deps.lookup0043B4C0(Pointer(Read32(current, 0)), nullptr, field08) != -1) {
        const std::uint32_t value = Read32(field08, 0);
        if (value) {
            const std::uint32_t offset = deps.offset0043B540(current, nullptr, value);
            Write32(field08, 0, Read32(field08, 0) + offset);
        }
    } else {
        Write32(field08, 0, 0);
    }
    deps.placeArray0043FC40(resource, nullptr, static_cast<unsigned char*>(self) + 0x0C);
    deps.placeMember0044D760(nullptr, nullptr, static_cast<unsigned char*>(self) + 0x14);
    return self;
}

void CHtmlNode::Destruct(void* self, const CHtmlNodeDependencies& deps) {
    Write32(self, 0, deps.vtable00E9EC78);
    // Número y array se releen en cada vuelta: el destructor de un hijo puede cambiarlos.
    if (Read16(self, 0x10)) {
        std::uint32_t i = 0;
        do {
            void* const child = Pointer(Read32(Pointer(Read32(self, 0x0C)), i * 4));
            if (child)
                reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(child, 0))(child, nullptr, 1);
            Write32(Pointer(Read32(self, 0x0C)), i * 4, 0);
            ++i;
        } while (i < Read16(self, 0x10));
    }
    if (Read16(self, 0x12)) {
        void* const array = Pointer(Read32(self, 0x0C));
        if (array) Free(deps.threadSlots(deps.context), array);
    }
}

void* CHtmlNode::ScalarDeletingDestructor(void* self, std::uint32_t flags, const CHtmlNodeDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}
} }
