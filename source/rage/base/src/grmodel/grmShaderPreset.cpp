#include "grmShaderPreset.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr std::uint32_t Size = 0x1C;

// Igual que abi::Free, pero conserva EAX.
std::uint32_t Release(const grmShaderPresetDependencies& deps, std::uint32_t memory) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
}  // namespace

void* grmShaderPreset::Construct(void* self, const grmShaderPresetDependencies& deps) {
    Write32(self, 0, deps.vtable00EBB2F4);
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    Write32(self, 0x0C, 0);
    Write8(self, 0x18, 0);
    Write8(self, 0x19, 0);
    Write32(self, 0x14, 0);
    return self;
}

std::uint32_t grmShaderPreset::Destruct(void* self, const grmShaderPresetDependencies& deps) {
    std::uint32_t result = Read32(self, 8);
    Write32(self, 0, deps.vtable00EBB2F4);
    if (result) Release(deps, result);

    result = Read32(self, 0x14);
    if (result) result = Release(deps, result);

    const std::uint32_t node = Read32(self, 4);
    if (node) {
        deps.destroy0064FED0(Pointer(node), nullptr);
        result = Release(deps, node);
    }

    void* const child = Pointer(Read32(self, 0x0C));
    if (child)
        result = reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(child, 0))(child, nullptr, 1);

    Write32(self, 0, deps.vtable00D52950);
    return result;
}

void* grmShaderPreset::DeletingDestructor(void* self, std::uint32_t flags, const grmShaderPresetDependencies& deps) {
    if (flags & 2) {
        // Array: el número de elementos precede al primero; se destruyen del último al primero.
        unsigned char* const first = static_cast<unsigned char*>(self);
        unsigned char* const block = first - 4;
        for (int i = static_cast<int>(Read32(block, 0) - 1); i >= 0; --i) Destruct(first + i * Size, deps);
        if ((flags & 1) && block) Release(deps, Address(block));
        return block;
    }
    Destruct(self, deps);
    if ((flags & 1) && self) Release(deps, Address(self));
    return self;
}
} }
