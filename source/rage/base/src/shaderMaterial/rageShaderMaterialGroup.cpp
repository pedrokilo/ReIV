#include "rageShaderMaterialGroup.h"

namespace reiv { namespace rage {
using namespace abi;

std::uint32_t rageShaderMaterialGroup::GetGlobal18A879C(const rageShaderMaterialGroupDependencies& deps) {
    return *deps.g018A879C;
}

void* rageShaderMaterialGroup::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                        const rageShaderMaterialGroupDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

// Dos arrays: {field_4, field_8, field_A} y {field_C, field_10, field_12}.
void rageShaderMaterialGroup::Destruct(void* self, const rageShaderMaterialGroupDependencies& deps) {
    Write32(self, 0, deps.vtable00EBB980);
    const std::uint32_t count = Read16(self, 0x0A);
    deps.call0061DE90(deps.context, Pointer(Read32(self, 4)), count);
    Write32(self, 4, 0);
    Write16(self, 8, 0);
    Write16(self, 0x0A, 0);
    const std::uint32_t array = Read32(self, 0x0C);
    const std::uint32_t capacity = Read16(self, 0x12);
    deps.call006709C0(deps.context, capacity, Pointer(array));
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    if (Read16(self, 0x0A) != 0) {
        void* const remaining = Pointer(Read32(self, 4));
        deps.call0061DE90(deps.context, remaining, Read16(self, 0x0A));
    }
}
} }
