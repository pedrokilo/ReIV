#include "atHashTable.h"

namespace reiv::rage {

void atHashTable::Allocate(std::int32_t size, const atHashTableDependencies& deps) {
    void* const* const slots = deps.threadSlots(deps.context);
    const std::uint64_t bytes = static_cast<std::uint64_t>(static_cast<std::uint32_t>(size)) * 8;
    *deps.capacity = static_cast<std::uint32_t>(size);
    *deps.entries = abi::Address(abi::Allocate(slots,
        bytes >> 32 ? 0xFFFFFFFFu : static_cast<std::uint32_t>(bytes), 16, 0));
    for (std::int32_t i = 0; i < size; ++i) abi::Write32(abi::Pointer(*deps.entries), i * 8u, 0);
    *deps.count = 0;
}

bool atHashTable::Insert(std::uint32_t key, std::uint32_t value, const atHashTableDependencies& deps) {
    if (!*deps.capacity) Allocate(static_cast<std::int32_t>(*deps.initialSize), deps);
    const std::uint32_t capacity = *deps.capacity;
    if (*deps.count == capacity) return false;
    std::uint32_t index = key % capacity, step = key;
    void* const entries = abi::Pointer(*deps.entries);
    for (std::uint32_t found = abi::Read32(entries, index * 8); found > 1; found = abi::Read32(entries, index * 8)) {
        if (found == key) return false;
        step = (step >> 1) + 1;
        index = (step + index) % capacity;
    }
    abi::Write32(entries, index * 8, key);
    abi::Write32(abi::Pointer(*deps.entries), index * 8 + 4, value);
    ++*deps.count;
    return true;
}

}  // namespace reiv::rage
