#include "crmtMotionTree.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
void Delete(void* object) {
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(object, 0))(object, nullptr, 1u);
}
}  // namespace

void* crmtMotionTree::Construct(void* self, const crmtMotionTreeDependencies& deps) {
    Write32(self, 4, 0);
    Write32(self, 0, deps.vtable00EB6C5C);
    for (unsigned offset = 8; offset <= 0x20; offset += 4) Write32(self, offset, 0);
    return self;
}

void* crmtMotionTree::ScalarDeletingDestructor(void* self, std::uint32_t flags, const crmtMotionTreeDependencies& deps) {
    Destruct(self, deps);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

void crmtMotionTree::Destruct(void* self, const crmtMotionTreeDependencies& deps) {
    Write32(self, 0, deps.vtable00EB6C5C);
    Reset(self, deps);
    Write32(self, 0, deps.vtable00D52950);
}

// field_8: objeto con contador de referencias de 16 bits en 4 y field_18 propio.
void crmtMotionTree::Reset(void* self, const crmtMotionTreeDependencies& deps) {
    if (void* object = Pointer(Read32(self, 8))) {
        reinterpret_cast<void(__fastcall*)(void*, void*)>(Slot(object, 1))(object, nullptr);
        object = Pointer(Read32(self, 8));
        Write16(object, 4, static_cast<std::uint16_t>(Read16(object, 4) + 0xFFFFu));
        if (Read16(object, 4) == 0) {
            if (const std::uint32_t argument = Read32(object, 0x18))
                deps.call0050C890(deps.context, object, Pointer(argument));
            else
                Delete(object);
        }
        Write32(self, 8, 0);
    }
    for (unsigned offset = 0x0C; offset <= 0x10; offset += 4)
        if (void* const object = Pointer(Read32(self, offset))) {
            Delete(object);
            Write32(self, offset, 0);
        }
    Write32(self, 0x1C, 0);
    Write32(self, 0x18, 0);
}
} }
