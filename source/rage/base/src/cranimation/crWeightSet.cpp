#include "crWeightSet.h"

namespace reiv { namespace rage {
using namespace abi;

void* crWeightSet::Construct(void* self, const crWeightSetDependencies& deps) {
    Write32(self, 0, deps.vtable00EB94E4);
    Write32(self, 4, 0);
    Write16(self, 8, 0);
    Write16(self, 0x0A, 0);
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    Write32(self, 0x14, 0);
    return self;
}

void* crWeightSet::ScalarDeletingDestructor(void* self, std::uint32_t flags, const crWeightSetDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

void* crWeightSet::Construct(void* self, void* source, const crWeightSetDependencies& deps) {
    Construct(self, deps);
    Reset(self, source, deps);
    return self;
}

void crWeightSet::Destruct(void* self, const crWeightSetDependencies& deps) {
    Write32(self, 0, deps.vtable00EB94E4);
    Write16(self, 8, 0);
    if (const std::uint32_t values = Read32(self, 0x0C)) Free(deps.threadSlots(deps.context), Pointer(values));
    Write32(self, 0x0C, 0);
    Write16(self, 0x10, 0);
    Write16(self, 0x12, 0);
    Write32(self, 0x14, 0);
    if (Read16(self, 0x12) != 0)
        if (const std::uint32_t values = Read32(self, 0x0C)) Free(deps.threadSlots(deps.context), Pointer(values));
    if (const std::uint32_t other = Read32(self, 4)) Free(deps.threadSlots(deps.context), Pointer(other));
    Write32(self, 0, deps.vtable00D52950);
}

// field_14: origen; su palabra en 0x14 es el número de pesos. field_C/field_10: array.
void crWeightSet::Reset(void* self, void* source, const crWeightSetDependencies& deps) {
    Write32(self, 0x14, Address(source));
    const std::uint32_t wanted = Read16(source, 0x14);
    deps.call0058BB10(deps.context, static_cast<unsigned char*>(self) + 0x0C, wanted);
    const std::uint32_t count = Read16(self, 0x10);
    // El puntero al array se relee en cada escritura, como el original.
    for (std::uint32_t i = 0; i < count; ++i) Write32(Pointer(Read32(self, 0x0C)), i * 4u, 0);
}
} }
