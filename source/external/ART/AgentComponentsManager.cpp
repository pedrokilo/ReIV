#include "AgentComponentsManager.h"

namespace reiv { namespace ART {
using namespace abi;

namespace {
using Allocate = void*(__cdecl*)(std::uint32_t size, std::uint32_t user, std::uint32_t, std::uint32_t, std::uint32_t);
using Release = void(__cdecl*)(void* memory, std::uint32_t user, std::uint32_t, std::uint32_t, std::uint32_t);
const void* Functions(const void* self) {
    return Pointer(Read32(Pointer(Read32(Pointer(Read32(self, 8)), 4)), 4));
}
}  // namespace

void* AgentComponentsManager::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                       const AgentComponentsManagerDependencies& deps) {
    const std::uint32_t memory = Read32(self, 0x10);
    const void* const table = Functions(self);
    Write32(self, 0, deps.vtable00EBA5FC);
    const std::uint32_t user = Read32(table, 0x18);
    const auto release = reinterpret_cast<Release>(Pointer(Read32(table, 8)));
    release(Pointer(memory), user, deps.address00E16B00, 0, deps.address00E16AFC);
    Write32(self, 0, deps.vtable00EBA5EC);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

bool AgentComponentsManager::Slot1(void* self, std::uint32_t index, std::uint32_t kind, const void* source,
                                   std::uint32_t size, const AgentComponentsManagerDependencies& deps) {
    if (kind != 3) return false;
    void* const entry = Pointer(Read32(self, 0x10) + index * 8u);
    if (Read32(entry, 0) != 0) return false;
    const void* const table = Functions(self);
    const auto allocate = reinterpret_cast<Allocate>(Pointer(Read32(table, 0)));
    void* const memory = allocate(size, Read32(table, 0x18), deps.address00E16B08, 0, deps.address00E16B04);
    Write32(entry, 0, Address(memory));
    Write32(entry, 4, size);
    deps.call00D10D10(deps.context, memory, source, size);
    return true;
}

bool AgentComponentsManager::Slot2(void* self, std::uint32_t index, const AgentComponentsManagerDependencies& deps) {
    void* const entry = Pointer(Read32(self, 0x10) + index * 8u);
    const std::uint32_t memory = Read32(entry, 0);
    if (!memory) return false;
    const void* const table = Functions(self);
    const std::uint32_t user = Read32(table, 0x18);
    reinterpret_cast<Release>(Pointer(Read32(table, 8)))(Pointer(memory), user, deps.address00E16B10, 0,
                                                          deps.address00E16B0C);
    Write32(entry, 0, 0);
    Write32(entry, 4, 0);
    return true;
}
} }
