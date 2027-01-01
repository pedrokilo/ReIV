#include "fragTuneStruct.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Bit 17 de +0x28 del objeto apuntado por 0x019AB8DC.
bool SwitchesAllocator(const void* manager) { return ((Read32(manager, 0x28) >> 17) & 1) != 0; }

// Bloque del hilo: +0x08 asignador activo, +0x18 el alternativo, +0x4C anidamiento, +0x50 el guardado.
void EnterAllocator(const fragTuneStructDependencies& deps) {
    void* const block = deps.threadSlots(deps.context)[0];
    const std::uint32_t other = Read32(block, 0x18);
    const std::uint32_t current = Read32(block, 0x08);
    if (current == other) {
        Write32(block, 0x4C, Read32(block, 0x4C) + 1);
    } else {
        Write32(block, 0x50, current);
        Write32(block, 0x08, other);
    }
}

void LeaveAllocator(const fragTuneStructDependencies& deps) {
    void* const block = deps.threadSlots(deps.context)[0];
    const std::uint32_t depth = Read32(block, 0x4C);
    if (depth != 0) {
        Write32(block, 0x4C, depth - 1);
    } else {
        Write32(block, 0x08, Read32(block, 0x50));
        Write32(block, 0x50, 0);
    }
}

void FreeIfSet(std::uint32_t value, const fragTuneStructDependencies& deps) {
    if (value) Free(deps.threadSlots(deps.context), Pointer(value));
}

void ConstructSubobject(void* self, std::uint32_t offset, std::uint32_t vtable) {
    Write32(self, offset, vtable);
    for (std::uint32_t i = 4; i <= 8; ++i) Write8(self, offset + i, 0);
}
}  // namespace

void* fragTuneStruct::Construct(void* self, const fragTuneStructDependencies& deps) {
    Write32(self, 0x08, *deps.global00EBE668);
    const std::uint32_t value0C = *deps.global00E93650;
    Write32(self, 0x0C, value0C);
    Write32(self, 0x10, value0C);
    Write32(self, 0x18, *deps.global00EBE5EC);
    Write32(self, 0x28, value0C);
    Write32(self, 0x1C, *deps.global00E0348C);
    Write32(self, 0x30, *deps.global00E03490);
    Write32(self, 0x00, deps.vtable00EB78F8);
    Write32(self, 0x04, 0);
    const std::uint32_t value14 = *deps.global00E7DE90;
    Write32(self, 0x14, value14);
    Write32(self, 0x20, *deps.global00E91DB8);
    Write8(self, 0x24, 0);
    Write32(self, 0x2C, value14);
    Write32(self, 0x34, *deps.global0108434C);
    Write32(self, 0x38, deps.address00E7626C);
    for (std::uint32_t offset = 0x3C; offset <= 0x54; offset += 4) Write32(self, offset, 0);
    Write32(self, 0x58, 0x800);
    for (std::uint32_t offset = 0x5C; offset <= 0x68; offset += 4) Write32(self, offset, 0);

    ConstructSubobject(self, 0x81C, deps.vtable00D55F2C);
    Write32(self, 0x828, 0);
    ConstructSubobject(self, 0x82C, deps.vtable00D55F2C);
    Write32(self, 0x838, 0);
    Write8(self, 0x844, 0);

    const bool switches = SwitchesAllocator(Pointer(*deps.global019AB8DC));
    if (switches) EnterAllocator(deps);
    deps.register00534420();
    if (switches) LeaveAllocator(deps);

    // Dos entradas fijas de las tablas en +0x6C, +0x2FC y +0x58C; +0x64 es la cuenta.
    char* const bytes = static_cast<char*>(self);
    Write32(self, 0x6C, 0);
    Write32(self, 0x2FC, 0xFF000038);
    Write32(self, 0x58C, Address(bytes + 0x81C));
    Write32(self, 0x70, 3);
    Write32(self, 0x300, 0xFF000001);
    Write32(self, 0x590, Address(bytes + 0x82C));
    Write32(self, 0x64, 2);

    const std::uint32_t count = Read32(self, 0x58);
    const std::uint32_t size = count > 0x3FFFFFFF ? 0xFFFFFFFF : count * 4;
    Write32(self, 0x54, 0);
    Write32(self, 0x4C, 0);
    Write32(self, 0x60, Address(Allocate(deps.threadSlots(deps.context), size, 0x10, 0)));
    return self;
}

void fragTuneStruct::Destruct(void* self, const fragTuneStructDependencies& deps) {
    const std::uint32_t value60 = Read32(self, 0x60);
    Write32(self, 0x00, deps.vtable00EB78F8);
    FreeIfSet(value60, deps);

    // El puntero se lee antes de cambiar de asignador y el bit no se vuelve a consultar.
    void* const manager = Pointer(*deps.global019AB8DC);
    const bool switches = SwitchesAllocator(manager);
    if (switches) EnterAllocator(deps);
    deps.unregister005ADA30(manager, Pointer(*deps.global018A8448));
    if (switches) LeaveAllocator(deps);

    const std::uint32_t value838 = Read32(self, 0x838);
    Write32(self, 0x82C, deps.vtable00D55F2C);
    FreeIfSet(value838, deps);
    const std::uint32_t value828 = Read32(self, 0x828);
    Write32(self, 0x81C, deps.vtable00D55F2C);
    FreeIfSet(value828, deps);
    Write32(self, 0x00, deps.vtable00D52950);
}

void* fragTuneStruct::ScalarDeletingDestructor(void* self, std::uint32_t flags, const fragTuneStructDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t fragTuneStruct::Slot1(const fragTuneStructDependencies& deps) { return *deps.global018A8448; }
} }
