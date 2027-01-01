#include "rageShaderMaterialTemplate.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Igual que abi::Free, pero conserva EAX.
std::uint32_t Release(const rageShaderMaterialTemplateDependencies& deps, std::uint32_t memory) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
}  // namespace

std::uint32_t rageShaderMaterialTemplate::Destruct(void* self, const rageShaderMaterialTemplateDependencies& deps) {
    unsigned char* const object = static_cast<unsigned char*>(self);
    Write32(self, 0, deps.vtable00EBB520);
    deps.destroy00670C10(object + 0x68, nullptr);
    deps.destroy0066F9E0(object + 0x58, nullptr);
    deps.destroy006508F0(object + 0x10, nullptr);

    // Cada campo se lee justo antes de liberarlo; ninguno se anula.
    const std::uint32_t field_0C = Read32(self, 0x0C);
    if (field_0C) Release(deps, field_0C);

    std::uint32_t result = Read32(self, 8);
    if (result) result = Release(deps, result);

    const std::uint32_t field_04 = Read32(self, 4);
    if (field_04) result = Release(deps, field_04);
    return result;
}

void* rageShaderMaterialTemplate::DeletingDestructor(void* self, std::uint32_t flags,
                                                     const rageShaderMaterialTemplateDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Release(deps, Address(self));
    return self;
}

std::uint32_t rageShaderMaterialTemplate::Slot1(const rageShaderMaterialTemplateDependencies& deps) {
    return *deps.global018A874C;
}
} }
