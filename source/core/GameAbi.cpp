#include "GameAbi.h"

#include <intrin.h>
#include <cstring>

namespace reiv::abi {

std::uint32_t Address(const void* pointer) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)); }
void* Pointer(std::uint32_t address) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)); }

std::uint8_t Read8(const void* base, std::size_t offset) {
    return static_cast<const std::uint8_t*>(base)[offset];
}
std::uint16_t Read16(const void* base, std::size_t offset) {
    std::uint16_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, sizeof value);
    return value;
}
std::uint32_t Read32(const void* base, std::size_t offset) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, sizeof value);
    return value;
}
void Write8(void* base, std::size_t offset, std::uint8_t value) {
    static_cast<std::uint8_t*>(base)[offset] = value;
}
void Write16(void* base, std::size_t offset, std::uint16_t value) {
    std::memcpy(static_cast<unsigned char*>(base) + offset, &value, sizeof value);
}
void Write32(void* base, std::size_t offset, std::uint32_t value) {
    std::memcpy(static_cast<unsigned char*>(base) + offset, &value, sizeof value);
}
void* Slot(const void* object, unsigned slot) {
    return Pointer(Read32(Pointer(Read32(object, 0)), slot * 4u));
}

void* const* CurrentThreadSlots(void*) {
    return reinterpret_cast<void* const*>(static_cast<std::uintptr_t>(__readfsdword(0x2C)));
}
void* ThreadAllocator(void* const* slots) { return Pointer(Read32(slots[0], 8)); }

// __fastcall con un segundo argumento sin usar equivale a thiscall (el llamado limpia).
void Free(void* const* slots, void* memory) {
    void* const allocator = ThreadAllocator(slots);
    reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
void* Allocate(void* const* slots, std::uint32_t size, std::uint32_t alignment, std::uint32_t extra) {
    void* const allocator = ThreadAllocator(slots);
    return reinterpret_cast<void*(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t)>(
        Slot(allocator, 2))(allocator, nullptr, size, alignment, extra);
}

}  // namespace reiv::abi
