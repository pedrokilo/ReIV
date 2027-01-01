#include "rageShaderMaterialUserData.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Igual que abi::Free, pero conserva EAX.
std::uint32_t Release(const rageShaderMaterialUserDataDependencies& deps, std::uint32_t memory) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
}  // namespace

std::uint32_t rageShaderMaterialUserData::Destruct(void* self, const rageShaderMaterialUserDataDependencies& deps) {
    unsigned char* const object = static_cast<unsigned char*>(self);
    Write32(self, 0, deps.vtable00EBB968);
    deps.call006703C0(deps.context, self);
    deps.destroy00670C10(object + 0x2C, nullptr);
    std::uint32_t result = deps.destroy0066F9E0(object + 0x1C, nullptr);

    // Cada campo se lee justo antes de liberarlo; ninguno se anula aquí.
    if (Read16(self, 0x1A)) {
        result = Read32(self, 0x14);
        if (result) result = Release(deps, result);
    }
    if (Read16(self, 0x12)) {
        result = Read32(self, 0x0C);
        if (result) result = Release(deps, result);
    }
    const std::uint32_t field_04 = Read32(self, 4);
    if (field_04) result = Release(deps, field_04);
    return result;
}

void* rageShaderMaterialUserData::DeletingDestructor(void* self, std::uint32_t flags,
                                                     const rageShaderMaterialUserDataDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Release(deps, Address(self));
    return self;
}

std::uint32_t rageShaderMaterialUserData::Slot1(const rageShaderMaterialUserDataDependencies& deps) {
    return *deps.global018A8794;
}
} }
