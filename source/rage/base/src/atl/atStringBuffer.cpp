#include "atStringBuffer.h"
#include <cstring>

namespace reiv::rage {

char* atStringBuffer::Append(void* self, const char* text, std::int32_t length, const atStringBufferDependencies& deps) {
    const auto need = static_cast<std::int32_t>(abi::Read16(self, 4) + static_cast<std::uint32_t>(length) + 1);
    if (need > abi::Read16(self, 6)) {
        const std::uint32_t capacity = (static_cast<std::uint32_t>(need) + 15) & ~15u;
        void* const buffer = abi::Allocate(deps.threadSlots(deps.context), capacity, 16, 0);
        if (abi::Read32(self, 0)) std::memcpy(buffer, abi::Pointer(abi::Read32(self, 0)), abi::Read16(self, 6));
        const std::uint32_t old = abi::Read32(self, 0);
        abi::Write16(self, 6, static_cast<std::uint16_t>(capacity));
        if (old) abi::Free(deps.threadSlots(deps.context), abi::Pointer(old));
        abi::Write32(self, 0, abi::Address(buffer));
    }
    std::memcpy(static_cast<char*>(abi::Pointer(abi::Read32(self, 0))) + abi::Read16(self, 4), text,
        static_cast<std::size_t>(length));
    char* const end = static_cast<char*>(abi::Pointer(abi::Read32(self, 0))) + abi::Read16(self, 4);
    end[length] = 0;
    abi::Write16(self, 4, static_cast<std::uint16_t>(abi::Read16(self, 4) + length));
    return end;
}

}  // namespace reiv::rage
