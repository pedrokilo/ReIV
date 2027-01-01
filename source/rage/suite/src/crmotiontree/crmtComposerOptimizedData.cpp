#include "crmtComposerOptimizedData.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
unsigned char* At(void* self, std::uint32_t offset) { return static_cast<unsigned char*>(self) + offset; }

// field_1C: cada elemento apunta al siguiente en su offset 4; el último, a nada.
void LinkElements(void* self) {
    for (unsigned i = 0; i < 63; ++i) Write32(self, 0x20 + i * 0x30, Address(At(self, 0x4C + i * 0x30)));
}

// field_4..field_18 a su estado inicial, liberando antes la memoria de field_4.
void ClearHeader(void* self, const crmtComposerOptimizedDataDependencies& deps) {
    if (const std::uint32_t memory = Read32(self, 4)) Free(deps.threadSlots(deps.context), Pointer(memory));
    Write32(self, 4, 0);
    Write16(self, 8, 0);
    Write16(self, 0xA, 0);
    Write32(self, 0xC, 0);
    Write32(self, 0x10, 0);
    Write32(self, 0x14, 0xFFFFFFFFu);
}
}  // namespace

void* crmtComposerOptimizedData::Construct(void* self, const crmtComposerOptimizedDataDependencies& deps) {
    Write32(self, 4, 0);
    Write16(self, 8, 0);
    Write16(self, 0xA, 0);
    Write32(self, 0xC, 0);
    Write32(self, 0x10, 0);
    Write32(self, 0x14, 0xFFFFFFFFu);
    Write32(self, 0x18, 0);
    Write32(self, 0, deps.vtable00EB6B88);
    deps.call00401020(deps.context, At(self, 0x1C), 0x30, 0x40, deps.constructor0050A640);
    deps.call00401020(deps.context, At(self, 0xE1C), 0x34, 0x40, deps.constructor00512990);
    for (unsigned i = 0; i < 64; ++i) {
        void* const element = At(self, 0xE1C + i * 0x34);
        reinterpret_cast<void(__fastcall*)(void*, void*)>(Slot(element, 1))(element, nullptr);
    }
    LinkElements(self);
    Write32(self, 0xBF0, 0);
    return self;
}

void* crmtComposerOptimizedData::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                          const crmtComposerOptimizedDataDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t crmtComposerOptimizedData::Destruct(void* self, const crmtComposerOptimizedDataDependencies& deps) {
    Write32(self, 0, deps.vtable00EB6B88);
    ClearHeader(self, deps);
    Write32(self, 0x18, 0);
    for (unsigned i = 64; i-- > 0;) {
        Write32(self, 0xE1C + i * 0x34 + 0x2C, 0);
        Write32(self, 0xE1C + i * 0x34, deps.vtable00D52950);
    }
    return ParentDestruct(self, deps);
}

// El original libera y limpia dos veces; la segunda ya encuentra field_4 a cero.
std::uint32_t crmtComposerOptimizedData::ParentDestruct(void* self,
                                                        const crmtComposerOptimizedDataDependencies& deps) {
    Write32(self, 0, deps.vtable00EB6B78);
    ClearHeader(self, deps);
    Write32(self, 0x18, 0);
    ClearHeader(self, deps);
    return Read32(self, 4);
}

std::uint32_t crmtComposerOptimizedData::Slot2(void* self) {
    ReleaseEntries00514500(At(self, 4));
    for (unsigned i = 0; i < 64; ++i) {
        Write32(self, 0xE1C + i * 0x34 + 0x2C, 0);
        Write32(self, 0xE1C + i * 0x34 + 0x30, 0);
    }
    LinkElements(self);
    Write32(self, 0xBF0, 0);
    return Address(At(self, 0xBF0));
}

// entries: +0 tabla, +4 número (16 bits), +8 objeto liberador, +0xC, +0x10.
void crmtComposerOptimizedData::ReleaseEntries00514500(void* entries) {
    if (!Read32(entries, 8)) return;
    const unsigned count = Read16(entries, 4);
    for (unsigned i = 0; i < count; ++i) {
        void* const entry = Pointer(Read32(Pointer(Read32(entries, 0)), i * 4));
        if (!entry) continue;
        Write32(entry, 4, 0);
        void* const owner = Pointer(Read32(entries, 8));
        const std::uint32_t argument = Read32(Pointer(Read32(entries, 0)), i * 4);
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(owner, 2))(owner, nullptr, argument);
        Write32(Pointer(Read32(entries, 0)), i * 4, 0);
    }
    Write32(entries, 8, 0);
    Write32(entries, 0xC, 0);
    Write32(entries, 0x10, 0xFFFFFFFFu);
}
} }
