#include "crmtObserverFunctor.h"

#include <cstring>

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Igual que abi::Free, pero conserva EAX: Reset lo deja tal como lo devuelve el asignador.
std::uint32_t Release(const crmtObserverFunctorDependencies& deps, std::uint32_t memory) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
void Copy8(void* to, const void* from) {
    std::uint64_t value;
    std::memcpy(&value, from, sizeof value);
    std::memcpy(to, &value, sizeof value);
}
unsigned char* Bytes(std::uint32_t address) { return static_cast<unsigned char*>(Pointer(address)); }
}  // namespace

void* crmtObserverFunctor::Construct(void* self, const crmtObserverFunctorDependencies& deps) {
    Write32(self, 4, 0);
    Write32(self, 8, 0);
    Write32(self, 0x0C, 0);
    Write32(self, 0, deps.vtable00EB6BAC);
    Write32(self, 0x10, 0);
    Write16(self, 0x14, 0);
    Write16(self, 0x16, 0);
    return self;
}

void* crmtObserverFunctor::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                    const crmtObserverFunctorDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1u) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t crmtObserverFunctor::Destruct(void* self, const crmtObserverFunctorDependencies& deps) {
    Write32(self, 0, deps.vtable00EB6BAC);
    if (const std::uint32_t entries = Read32(self, 0x10)) Release(deps, entries);
    Write32(self, 0x10, 0);
    Write16(self, 0x14, 0);
    Write16(self, 0x16, 0);
    // El original repite aquí la destrucción del array.
    if (Read16(self, 0x16) != 0)
        if (const std::uint32_t entries = Read32(self, 0x10)) Release(deps, entries);
    std::uint32_t result = Read32(self, 8);
    Write32(self, 0, deps.vtable00EB6B98);
    if (result) result = ParentDetach(self, Pointer(result));
    Write32(self, 0, deps.vtable00D52950);
    return result;
}

std::uint32_t crmtObserverFunctor::Slot3(void* self, const void* event) {
    const std::uint32_t count = Read16(self, 0x14);
    const std::uint32_t key = Read32(event, 0);
    if (count == 0) return 0;
    unsigned char* entry = Bytes(Read32(self, 0x10));
    for (std::uint32_t i = 0; i < count; ++i, entry += 0x14)
        if (Read32(entry, 0) == key) {
            const auto invoke = reinterpret_cast<std::uint32_t(__cdecl*)(void*, const void*, void*)>(Pointer(Read32(entry, 0x10)));
            return invoke(entry + 4, event, self);
        }
    return count;
}

void* crmtObserverFunctor::Add(void* self, std::uint32_t key, const void* functor,
                               const crmtObserverFunctorDependencies& deps) {
    unsigned char* const entry = static_cast<unsigned char*>(GrowEntries(static_cast<unsigned char*>(self) + 0x10, deps));
    Write32(entry, 0, key);
    Copy8(entry + 4, functor);
    Copy8(entry + 0x0C, static_cast<const unsigned char*>(functor) + 8);
    return entry;
}

std::uint32_t crmtObserverFunctor::Reset(void* self, const crmtObserverFunctorDependencies& deps) {
    std::uint32_t result = Read32(self, 0x10);
    if (result) result = Release(deps, result);
    Write32(self, 0x10, 0);
    Write16(self, 0x14, 0);
    Write16(self, 0x16, 0);
    return result;
}

void* crmtObserverFunctor::GrowEntries(void* array, const crmtObserverFunctorDependencies& deps) {
    std::uint16_t capacity = Read16(array, 6);
    if (Read16(array, 4) == capacity) {
        capacity = static_cast<std::uint16_t>(capacity + 0x10);
        Write16(array, 6, capacity);
        unsigned char* const grown = static_cast<unsigned char*>(AllocateEntries(capacity, deps));
        for (std::uint16_t i = 0; i < Read16(array, 4); ++i) {
            const std::uint32_t offset = i * 0x14u;
            const unsigned char* const from = Bytes(Read32(array, 0)) + offset;
            Copy8(grown + offset, from);
            Copy8(grown + offset + 8, from + 8);
            Write32(grown, offset + 0x10, Read32(from, 0x10));
        }
        if (const std::uint32_t old = Read32(array, 0)) Release(deps, old);
        Write32(array, 0, Address(grown));
    }
    const std::uint16_t count = Read16(array, 4);
    void* const entry = Pointer(Read32(array, 0) + count * 0x14u);
    Write16(array, 4, static_cast<std::uint16_t>(count + 1));
    return entry;
}

void* crmtObserverFunctor::AllocateEntries(std::uint32_t count, const crmtObserverFunctorDependencies& deps) {
    void* const memory = Allocate(deps.threadSlots(deps.context), count * 0x14u, 0x10, 0);
    std::uint32_t field = Address(memory) + 4;
    for (std::int32_t left = static_cast<std::int32_t>(count); left > 0; --left, field += 0x14)
        if (field != 4) {
            Write32(Pointer(field), 0, 0);
            Write32(Pointer(field), 8, 0);
        }
    return memory;
}

std::uint32_t crmtObserverFunctor::ParentDetach(void* observer, void* subject) {
    const std::uint32_t failed = Address(subject) & ~0xFFu;  // solo se anula AL
    if (Read32(observer, 8) != Address(subject)) return failed;
    unsigned char* link = static_cast<unsigned char*>(subject) + 0x14;
    std::uint32_t node = Read32(link, 0);
    while (node != 0 && node != Address(observer)) {
        link = Bytes(node) + 0x0C;
        node = Read32(link, 0);
    }
    if (node == 0) return failed;
    const std::uint32_t message[2] = { 0x00010002u, 0 };
    reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(Slot(observer, 3))(observer, nullptr, message);
    void* const found = Pointer(node);
    Write32(link, 0, Read32(found, 0x0C));
    const auto release = reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(Slot(found, 2));
    Write32(found, 0x0C, 0);
    Write32(found, 8, 0);
    return (release(found, nullptr) & ~0xFFu) | 1u;
}
} }
