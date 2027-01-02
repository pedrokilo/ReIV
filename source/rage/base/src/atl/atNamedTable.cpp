#include "atNamedTable.h"
#include <cstring>
#include "core/GameAbi.h"

namespace reiv::rage {

static const char* Name(const unsigned char* record) {
    return static_cast<const char*>(abi::Pointer(abi::Read32(record, 0)));
}

const void* atNamedTable::LowerBound(const void* begin, const void* end, const char* const* name) {
    auto first = static_cast<const unsigned char*>(begin);
    std::int32_t count = static_cast<std::int32_t>(abi::Address(end) - abi::Address(begin)) / 12;
    const char* const wanted = count > 0 ? *name : nullptr;
    while (count > 0) {
        const std::int32_t half = count >> 1;
        const unsigned char* const middle = first + half * 12;
        if (std::strcmp(Name(middle), wanted) < 0) {
            first = middle + 12;
            count += -1 - half;
        } else {
            count = half;
        }
    }
    return first;
}

const void* atNamedTable::Find(const void* self, const char* name) {
    const auto* const records = static_cast<const unsigned char*>(abi::Pointer(abi::Read32(self, 8)));
    const std::int32_t count = abi::Read16(self, 0xC);
    if (abi::Read8(self, 4) & 2) {
        const unsigned char* const end = records + count * 12;
        const auto* const found = static_cast<const unsigned char*>(LowerBound(records, end, &name));
        return found != end && !std::strcmp(Name(found), name) ? found : nullptr;
    }
    for (std::int32_t i = 0; i < count; ++i)
        if (!std::strcmp(name, Name(records + i * 12))) return records + i * 12;
    return nullptr;
}

}  // namespace reiv::rage
