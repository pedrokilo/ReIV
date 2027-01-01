#include "crFrame.h"

namespace reiv { namespace rage {
using namespace abi;

void* crFrame::Construct(void* self, const crFrameDependencies& deps) {
    Write32(self, 0, deps.vtable00EB94D4);
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    return self;
}

void* crFrame::ScalarDeletingDestructor(void* self, std::uint32_t flags, const crFrameDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t crFrame::Destruct(void* self, const crFrameDependencies& deps) {
    Write32(self, 0, deps.vtable00EB94D4);
    Write32(self, 4, 0);
    ReleaseDofs(self);
    std::uint32_t result = Read32(self, 0x0C);
    if (result) {
        void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
        result = reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(allocator, 3))(
            allocator, nullptr, result);
    }
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    return result;
}

std::uint32_t crFrame::ReleaseDofs(void* self) {
    const std::uint32_t count = Read16(self, 0x10);
    std::uint32_t result = 0;  // con count == 0 el original no toca EAX
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t dof = Read32(Pointer(Read32(self, 0x0C)), i * 4);
        result = reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(self, 2))(self, nullptr, dof);
        Write32(Pointer(Read32(self, 0x0C)), i * 4, 0);
    }
    Write32(self, 8, 0);
    return result;
}

void* crFrame::Slot1(std::uint32_t type, const crFrameDependencies& deps) {
    return CreateDof(type, deps);
}

std::uint32_t crFrame::Slot2(void* dof) {
    if (!dof) return 0;  // el original no toca EAX
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(dof, 0))(dof, nullptr, 1);
}

void* crFrame::CreateDof(std::uint32_t type, const crFrameDependencies& deps) {
    const std::uint8_t kind = static_cast<std::uint8_t>(type);
    if (kind > 3) return nullptr;
    void* const dof = Allocate(deps.threadSlots(deps.context), 0x20, 0x10, 0);
    if (!dof) return nullptr;
    const std::uint32_t vtables[4] = { deps.vtable00D61B88, deps.vtable00D61BC4, deps.vtable00DB8EEC, deps.vtable00EB9494 };
    Write8(dof, 4, static_cast<std::uint8_t>(0x10 + kind));
    Write32(dof, 0, vtables[kind]);
    return dof;
}
} }
