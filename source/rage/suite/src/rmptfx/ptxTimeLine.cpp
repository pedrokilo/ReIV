#include "ptxTimeLine.h"

namespace reiv { namespace rage {
using namespace abi;

std::uint32_t ptxTimeLine::GetGlobal18A857C(const ptxTimeLineDependencies& deps) { return *deps.g018A857C; }

void* ptxTimeLine::ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxTimeLineDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

// field_10: array de punteros; field_14/field_16: contadores de 16 bits.
void ptxTimeLine::Destruct(void* self, const ptxTimeLineDependencies& deps) {
    int index = static_cast<int>(Read16(self, 0x14)) - 1;
    Write32(self, 0, deps.vtable00EB89C4);
    for (; index >= 0; --index) {
        void* const item = Pointer(Read32(Pointer(Read32(self, 0x10)), static_cast<unsigned>(index) * 4u));
        if (item) reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(item, 0))(item, nullptr, 1u);
    }
    if (const std::uint32_t array = Read32(self, 0x10)) Free(deps.threadSlots(deps.context), Pointer(array));
    Write32(self, 0x10, 0);
    Write16(self, 0x14, 0);
    Write16(self, 0x16, 0);
    Write32(self, 0x1C, 0xFFFFFFFFu);
    if (Read16(self, 0x16) != 0)
        if (const std::uint32_t array = Read32(self, 0x10)) Free(deps.threadSlots(deps.context), Pointer(array));
}
} }
