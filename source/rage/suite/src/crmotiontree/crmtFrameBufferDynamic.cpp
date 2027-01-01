#include "crmtFrameBufferDynamic.h"

namespace reiv { namespace rage {
using namespace abi;

void* crmtFrameBufferDynamic::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                       const crmtFrameBufferDynamicDependencies& deps) {
    Write32(self, 0, deps.vtable00EB6FA0);
    Destroy(self, deps);
    (*deps.deleteCriticalSection)(static_cast<unsigned char*>(self) + 0x0C);
    Write32(self, 0, deps.vtable00D83F34);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

void crmtFrameBufferDynamic::Destroy(void* self, const crmtFrameBufferDynamicDependencies& deps) {
    for (unsigned head = 8; head >= 4; head -= 4)
        while (void* const node = Pointer(Read32(self, head))) {
            Write32(self, head, Read32(node, 0x14));
            deps.call0058C9C0(deps.context, node);
            Free(deps.threadSlots(deps.context), node);
        }
}

void* crmtFrameBufferDynamic::Slot1(void* self, const crmtFrameBufferDynamicDependencies& deps) {
    unsigned char* const lock = static_cast<unsigned char*>(self) + 0x0C;
    if (Read32(lock, 0) != 0) (*deps.enterCriticalSection)(lock);
    void* node = Pointer(Read32(self, 4));
    if (node) {
        Write32(self, 4, Read32(node, 0x14));
    } else {
        node = Allocate(deps.threadSlots(deps.context), 0x18, 0x10, 0);
        if (node) {
            Write32(node, 0, deps.vtable00EB94D4);
            Write32(node, 4, 0);
            Write32(node, 8, 0);
            Write32(node, 0x0C, 0);
            Write16(node, 0x10, 0);
            Write16(node, 0x12, 0);
        }
        deps.call0058CAB0(deps.context, node, Read32(self, 8), 1, 0);
    }
    Write32(node, 0x14, Read32(self, 8));
    Write32(self, 8, Address(node));
    if (Read32(lock, 0) != 0) (*deps.leaveCriticalSection)(lock);
    return node;
}

void crmtFrameBufferDynamic::Slot2(void* self, void* node, const crmtFrameBufferDynamicDependencies& deps) {
    unsigned char* const lock = static_cast<unsigned char*>(self) + 0x0C;
    if (Read32(self, 0x0C) != 0) (*deps.enterCriticalSection)(lock);
    unsigned char* link = static_cast<unsigned char*>(self) + 8;
    if (Read32(link, 0) != 0) {
        for (;;) {
            void* const current = Pointer(Read32(link, 0));
            if (current == node) {
                Write32(link, 0, Read32(current, 0x14));
                Write32(current, 0x14, Read32(self, 4));
                Write32(self, 4, Address(current));
                break;
            }
            if (Read32(current, 0x14) == 0) break;
            link = static_cast<unsigned char*>(current) + 0x14;
        }
    }
    if (Read32(lock, 0) != 0) (*deps.leaveCriticalSection)(lock);
}
} }
