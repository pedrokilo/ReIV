#include "rage/base/src/atl/atDelegate.h"
#include <cstring>
#include "core/GameAbi.h"

namespace reiv { namespace rage {
void* atDelegate::Bind(void* self, void* object, std::uint32_t function, const void* member,
                       std::uint32_t memberSize) {
    if (!object) {
        abi::Write32(self, 8, 0);
        abi::Write32(self, 0, function);
        return self;
    }
    abi::Write32(self, 8, abi::Address(object));
    std::memcpy(self, member, memberSize);
    if (memberSize < 8) std::memset(static_cast<std::uint8_t*>(self) + memberSize, 0, 8 - memberSize);
    return self;
}
} }
