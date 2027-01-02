#include "atStringArray.h"

namespace reiv::rage {

std::uint32_t atStringArray::Fill(void* self, const void* const* items, const atStringArrayDependencies& deps) {
    std::uint32_t count = 0;
    while (items[count]) ++count;
    void* const array = count ? abi::Allocate(deps.threadSlots(deps.context), count * 4, 16, 0) : nullptr;
    abi::Write16(self, 0x1A, static_cast<std::uint16_t>(count));
    abi::Write32(self, 0x14, abi::Address(array));
    std::uint32_t i = 0;
    for (const void* item = items[0]; item; item = items[++i]) {
        void* const element = deps.create(deps.context, item);
        const std::uint16_t used = abi::Read16(self, 0x18);
        void* const target = abi::Pointer(abi::Read32(self, 0x14));
        abi::Write16(self, 0x18, static_cast<std::uint16_t>(used + 1));
        abi::Write32(target, used * 4u, abi::Address(element));
    }
    return 0;
}

}  // namespace reiv::rage
