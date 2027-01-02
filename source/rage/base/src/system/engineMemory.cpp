#include "engineMemory.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
void FreeIfSet(std::uint32_t memory, const engineMemoryDependencies& deps) {
    if (memory) Free(deps.threadSlots(deps.context), Pointer(memory));
}
}

void* engineMemory::New(std::uint32_t size, const engineMemoryDependencies& deps) {
    return Allocate(deps.threadSlots(deps.context), size, 0x10, 0);
}

void* engineMemory::NewFromAllocator18(std::uint32_t size, const engineMemoryDependencies& deps) {
    void* const allocator = Pointer(Read32(deps.threadSlots(deps.context)[0], 0x18));
    // Ranura 2; __fastcall con EDX de relleno equivale a thiscall.
    return reinterpret_cast<void*(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t)>(
        Slot(allocator, 2))(allocator, nullptr, size, 0x10, 0);
}

void engineMemory::Delete(void* memory, const engineMemoryDependencies& deps) { FreeIfSet(Address(memory), deps); }

void engineMemory::FreeMember00(const void* self, const engineMemoryDependencies& deps) {
    FreeIfSet(Read32(self, 0x00), deps);
}
void engineMemory::FreeMemberF4(const void* self, const engineMemoryDependencies& deps) {
    FreeIfSet(Read32(self, 0xF4), deps);
}
void engineMemory::FreeMember04(const void* self, const engineMemoryDependencies& deps) {
    FreeIfSet(Read32(self, 0x04), deps);
}

std::uint32_t engineMemory::Destructor0050E980(void* self, const engineMemoryDependencies& deps) {
    Write32(self, 0x0C, 0);
    Write32(self, 0x6C, 0);
    Write32(self, 0x60, deps.vtable00D52950);
    Write32(self, 0x00, deps.vtable00D52950);
    return 0;
}
} }
