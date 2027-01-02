#include "atRegionTable.h"
#include "core/GameAbi.h"

namespace reiv::rage {

std::int32_t atRegionTable::IndexOf(const void* self, std::uint32_t address) {
    const std::int32_t count = abi::Read16(self, 0) + abi::Read16(self, 2);
    for (std::int32_t i = 0; i < count; ++i) {
        const std::uint32_t start = abi::Read32(self, 4 + i * 12u);
        if (address >= start && address < start + abi::Read32(self, 12 + i * 12u)) return i;
    }
    return -1;
}

}  // namespace reiv::rage
