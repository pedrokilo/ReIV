#include "cString.h"
#include <cstring>

namespace reiv::rage {

char* cString::Duplicate(const char* text, const cStringDependencies& deps) {
    if (!text) return nullptr;
    const std::uint32_t size = static_cast<std::uint32_t>(std::strlen(text)) + 1;
    void* const copy = abi::Allocate(deps.threadSlots(deps.context), size, 16, 0);
    std::memcpy(copy, text, size);
    return static_cast<char*>(copy);
}

std::uint32_t cString::Hash(const char* text) {
    std::uint32_t hash = 0;
    for (; *text; ++text) {
        hash = (hash << 4) + static_cast<std::uint32_t>(static_cast<signed char>(*text));
        const std::uint32_t high = hash & 0xF0000000u;
        if (high) hash ^= (high >> 24) ^ high;
    }
    return hash;
}

}  // namespace reiv::rage
