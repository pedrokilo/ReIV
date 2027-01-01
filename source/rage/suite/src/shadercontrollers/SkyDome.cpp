#include "SkyDome.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

// Patrón repetido en el destructor: contador u16 en +0x0A y tipo u8 en +0x08 del objeto apuntado.
// Al llegar a cero, solo los tipos 2 y 4 se borran (ranura 0, flags 1). El puntero no se anula.
static void ReleaseReference(void* self, std::uint32_t offset) {
    void* const object = Pointer(Read32(self, offset));
    if (!object) return;
    std::uint16_t count = Read16(object, 0x0A);
    if (count == 0) return;
    const std::uint8_t type = Read8(object, 0x08);
    --count;
    Write16(object, 0x0A, count);
    if (count == 0 && (type == 2 || type == 4))
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(object, 0))(object, nullptr, 1);
}

void* SkyDome::Construct(void* self, const SkyDomeDependencies& deps) {
    char* const bytes = static_cast<char*>(self);
    Write32(self, 0, deps.vtable00DC4D64);
    deps.construct0052C1B0(bytes + 0x10);
    deps.construct0054A220(bytes + 0x250);
    const std::uint32_t value2D0 = *deps.global00D8F340;
    Write32(self, 0x2C4, 0);
    Write32(self, 0x2D0, value2D0);
    Write32(self, 0x2CC, 0);
    for (std::uint32_t offset = 0x2D4; offset <= 0x2E8; offset += 4) Write32(self, offset, 0);
    Write32(self, 0x2EC, 0);
    const std::uint32_t value2F0 = *deps.global00DC4D5C;
    for (std::uint32_t offset = 0x2F8; offset <= 0x308; offset += 4) Write32(self, offset, 0);
    Write8(self, 0x314, 0);
    Write32(self, 0x2F0, value2F0);
    const std::uint32_t value2F4 = *deps.global00D7817C;
    Write8(self, 0x328, 1);
    Write8(self, 0x329, 1);
    Write32(self, 0x32C, 1);
    Write32(self, 0x2F4, value2F4);
    return self;
}

void SkyDome::Destruct(void* self, const SkyDomeDependencies& deps) {
    void* const object2CC = Pointer(Read32(self, 0x2CC));
    Write32(self, 0, deps.vtable00DC4D64);
    if (object2CC) deps.destroy0052E8B0(object2CC);
    // Cada campo se lee después de las llamadas anteriores.
    for (std::uint32_t offset = 0x2E8; offset >= 0x2D4; offset -= 4) ReleaseReference(self, offset);
    if (void* const object = Pointer(Read32(self, 0x2C4))) {
        deps.release0061FEE0(object);
        Write32(self, 0x2C4, 0);
    }
    char* const bytes = static_cast<char*>(self);
    deps.destruct0054A2E0(bytes + 0x250);
    deps.destruct0052C330(bytes + 0x10);
    Write32(self, 0, deps.vtable00D52950);
}

void* SkyDome::ScalarDeletingDestructor(void* self, std::uint32_t flags, const SkyDomeDependencies& deps) {
    deps.destruct0052E6F0(self);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}
} }
