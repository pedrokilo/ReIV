#include "AssetManager.h"

namespace reiv { namespace ART {
using namespace abi;

namespace {
using Allocate = void*(__cdecl*)(std::uint32_t size, std::uint32_t user, std::uint32_t, std::uint32_t, std::uint32_t);
using Release = void(__cdecl*)(void* memory, std::uint32_t user, std::uint32_t, std::uint32_t, std::uint32_t);
const void* Functions(const void* self) {
    return Pointer(Read32(Pointer(Read32(Pointer(Read32(self, 8)), 4)), 4));
}
}  // namespace

void* AssetManager::ScalarDeletingDestructor(void* self, std::uint32_t flags, const AssetManagerDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

void AssetManager::Destruct(void* self, const AssetManagerDependencies& deps) {
    void* const member = Pointer(Read32(self, 0x24));
    Write32(self, 0, deps.vtable00EBA60C);
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(member, 0))(member, nullptr, 0u);

    const void* table = Functions(self);
    std::uint32_t user = Read32(table, 0x18);
    std::uint32_t block = Read32(self, 0x24);
    auto release = reinterpret_cast<Release>(Pointer(Read32(table, 8)));
    release(Pointer(block), user, deps.address00E16A94, 0, deps.address00E16A90);

    const void* const base = Pointer(Read32(self, 8));
    Write32(self, 0x24, 0);
    table = Pointer(Read32(Pointer(Read32(base, 4)), 4));
    user = Read32(table, 0x18);
    block = Read32(self, 0x18);
    reinterpret_cast<Release>(Pointer(Read32(table, 8)))(Pointer(block), user, 0, 0, 0);

    table = Functions(self);
    user = Read32(table, 0x18);
    block = Read32(self, 0x14);
    reinterpret_cast<Release>(Pointer(Read32(table, 8)))(Pointer(block), user, 0, 0, 0);
    Write32(self, 0, deps.vtable00EBA5EC);
}

bool AssetManager::Slot1(void* self, std::uint32_t index, std::uint32_t kind, const void* source,
                         std::uint32_t size, const AssetManagerDependencies& deps) {
    void* const entry = Pointer(Read32(self, 0x14) + index * 28u);
    if (kind != 4 || Read32(entry, 0x14) != 0) return false;
    const void* const table = Functions(self);
    const std::uint32_t user = Read32(table, 0x18);
    const auto allocate = reinterpret_cast<Allocate>(Pointer(Read32(table, 0)));
    void* const memory = allocate(size, user, deps.address00E16A9C, 0, deps.address00E16A98);
    Write32(entry, 0x14, Address(memory));
    deps.call00D10D10(deps.context, memory, source, size);
    return true;
}

bool AssetManager::Slot2(void* self, std::uint32_t index, std::uint32_t kind, const AssetManagerDependencies& deps) {
    (void)deps;
    void* const entry = Pointer(Read32(self, 0x14) + index * 28u);
    if (kind != 4) return false;
    const std::uint32_t memory = Read32(entry, 0x14);
    if (!memory) return false;
    const void* const table = Functions(self);
    const std::uint32_t user = Read32(table, 0x18);
    reinterpret_cast<Release>(Pointer(Read32(table, 8)))(Pointer(memory), user, 0, 0, 0);
    Write32(entry, 0x14, 0);
    return true;
}
} }
