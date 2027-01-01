#include "rmPtfxShader.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

// Disposición observada: +0x14 punteros, +0x18 número (u16), +0x1A capacidad (u16).
void* rmPtfxShader::Create(const rmPtfxShaderDependencies& deps) {
    void* const self = Allocate(deps.threadSlots(deps.context), 0x20, 0x10, 0);
    if (!self) return nullptr;
    Write32(self, 0, deps.vtable00EB858C);
    Write32(self, 0x04, 0);  // field_4
    Write32(self, 0x08, 0);  // field_8
    Write32(self, 0x14, 0);  // field_14
    Write16(self, 0x18, 0);  // field_18
    Write16(self, 0x1A, 0);  // field_1A
    Write32(self, 0x10, 0);  // field_10
    Write32(self, 0x0C, 0);  // field_C
    Write8(self, 0x1C, 1);   // field_1C
    return self;
}

void rmPtfxShader::Destruct(void* self, const rmPtfxShaderDependencies& deps) {
    Write32(self, 0, deps.vtable00EB858C);
    // El número y el puntero al array se releen tras cada borrado.
    for (std::uint32_t i = 0; i < Read16(self, 0x18); ++i) {
        void* const element = Pointer(Read32(Pointer(Read32(self, 0x14)), i * 4u));
        if (element)
            reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(element, 0))(element, nullptr, 1);
    }
    if (Read16(self, 0x1A) != 0) {
        void* const array = Pointer(Read32(self, 0x14));
        if (array) Free(deps.threadSlots(deps.context), array);
    }
    if (void* const memory = Pointer(Read32(self, 0x08))) Free(deps.threadSlots(deps.context), memory);
    if (void* const memory = Pointer(Read32(self, 0x04))) Free(deps.threadSlots(deps.context), memory);
}

std::uint32_t rmPtfxShader::Slot1(const rmPtfxShaderDependencies& deps) { return *deps.global018A847C; }

void* rmPtfxShader::ScalarDeletingDestructor(void* self, std::uint32_t flags, const rmPtfxShaderDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}
} }
