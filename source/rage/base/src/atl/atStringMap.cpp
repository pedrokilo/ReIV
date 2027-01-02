#include "atStringMap.h"
#include <cstring>
#include "atStringBuffer.h"
#include "cString.h"

namespace reiv::rage {

static void* Buckets(const void* self) { return abi::Pointer(abi::Read32(self, 0)); }

std::uint16_t atStringMap::PrimeSize(std::uint16_t minimum) {
    static const std::uint16_t primes[] = { 11, 29, 59, 107, 191, 331, 563, 953, 1609, 2729, 4621, 7841, 13297,
        22571, 38351, 65167 };
    for (std::uint16_t prime : primes)
        if (minimum < prime) return prime;
    return 0;
}

std::uint32_t atStringMap::Create(void* self, const atStringMapDependencies& deps) {
    const std::uint16_t size = PrimeSize(10);
    abi::Write16(self, 4, size);
    abi::Write32(self, 0, abi::Address(abi::Allocate(deps.threadSlots(deps.context), size * 4u, 16, 0)));
    std::uint32_t i = 0;
    for (; i < abi::Read16(self, 4); ++i) abi::Write32(Buckets(self), i * 4, 0);
    abi::Write8(self, 0xB, 1);
    return i;
}

void atStringMap::Rehash(void* self, std::uint16_t size, const atStringMapDependencies& deps) {
    if (!abi::Read8(self, 0xB)) return;
    void* const buckets = abi::Allocate(deps.threadSlots(deps.context), size * 4u, 16, 0);
    if (size) std::memset(buckets, 0, size * 4u);
    for (std::uint32_t i = 0; i < abi::Read16(self, 4); ++i) {
        std::uint32_t node = abi::Read32(Buckets(self), i * 4);
        while (node) {
            void* const current = abi::Pointer(node);
            const char* const key = static_cast<const char*>(abi::Pointer(abi::Read32(current, 0)));
            const std::uint32_t next = abi::Read32(current, 8);
            const std::uint32_t index = cString::Hash(key) % size;
            abi::Write32(current, 8, abi::Read32(buckets, index * 4));
            abi::Write32(buckets, index * 4, node);
            node = next;
        }
    }
    const std::uint32_t old = abi::Read32(self, 0);
    abi::Write16(self, 4, size);
    if (old) abi::Free(deps.threadSlots(deps.context), abi::Pointer(old));
    abi::Write32(self, 0, abi::Address(buckets));
}

void* atStringMap::NewNode(const char* const* key, const std::uint32_t* value, void* next,
    const atStringMapDependencies& deps) {
    void* const node = abi::Allocate(deps.threadSlots(deps.context), 12, 16, 0);
    if (!node) return nullptr;
    abi::Write32(node, 0, abi::Address(cString::Duplicate(*key, { deps.context, deps.threadSlots })));
    abi::Write32(node, 4, *value);
    abi::Write32(node, 8, abi::Address(next));
    return node;
}

void* atStringMap::Insert(void* self, const char* const* key, const std::uint32_t* value,
    const atStringMapDependencies& deps) {
    if (!abi::Read16(self, 4)) Create(self, deps);
    abi::Write16(self, 6, static_cast<std::uint16_t>(abi::Read16(self, 6) + 1));
    if (abi::Read16(self, 6) == abi::Read16(self, 4)) Rehash(self, PrimeSize(abi::Read16(self, 4)), deps);
    const char* const text = *key;
    const std::uint32_t index = cString::Hash(text) % abi::Read16(self, 4);
    const char* const copy = cString::Duplicate(text, { deps.context, deps.threadSlots });
    void* const next = abi::Pointer(abi::Read32(Buckets(self), index * 4));
    void* const node = NewNode(&copy, value, next, deps);
    abi::Write32(Buckets(self), index * 4, abi::Address(node));
    if (copy) abi::Free(deps.threadSlots(deps.context), const_cast<char*>(copy));
    return abi::Pointer(abi::Read32(Buckets(self), index * 4));
}

void atStringMap::InsertLowercase(const char* text, void* owner, std::uint32_t value,
    const atStringMapDependencies& deps) {
    std::uint32_t key[2] = { 0, 0 };
    char* buffer = nullptr;
    if (text) {
        atStringBuffer::Append(key, text, static_cast<std::int32_t>(std::strlen(text)),
            { deps.context, deps.threadSlots });
        buffer = static_cast<char*>(abi::Pointer(key[0]));
        if (abi::Read16(key, 4))
            for (char* c = buffer; *c; ++c)
                if (*c >= 'A' && *c <= 'Z') *c = static_cast<char>(*c + 0x20);
    }
    deps.insertBuffered(deps.context, static_cast<unsigned char*>(owner) + 0x18, key, &value);
    if (buffer) abi::Free(deps.threadSlots(deps.context), buffer);
}

}  // namespace reiv::rage
