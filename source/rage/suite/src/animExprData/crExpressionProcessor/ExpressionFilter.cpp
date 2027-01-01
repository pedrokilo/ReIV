#include "ExpressionFilter.h"

namespace reiv { namespace rage { namespace crExpressionProcessorTypes {
using namespace abi;

void* ExpressionFilter::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                 const ExpressionFilterDependencies& deps) {
    Write32(self, 0x0C, 0);
    Write32(self, 0, deps.vtable00D52950);
    if (flags & 1u) Free(deps.threadSlots(deps.context), self);
    return self;
}

// field_C: tabla de punteros que el original recorre desde su inicio, con el número en
// la segunda palabra de esa misma tabla.
bool ExpressionFilter::Slot3(const void* self, std::uint8_t kind, std::uint16_t value) {
    const void* const list = Pointer(Read32(self, 0x0C));
    if (!list) return false;
    const auto count = static_cast<std::int32_t>(Read32(list, 4));
    for (std::int32_t i = 0; i < count; ++i) {
        const void* const entry = Pointer(Read32(list, static_cast<std::uint32_t>(i) * 4u));
        if (!Read8(entry, 0) || !Read8(entry, 2)) continue;
        if (Read8(entry, 0x0A) && kind == 1 && value == 0) return true;
        if (!Read8(entry, 0x0B) && (kind == 1 || kind == 0) && value == 0) return true;
        if ((kind == 6 || kind == 5) && value == 0) return true;
    }
    return false;
}

std::uint32_t ExpressionFilter::Slot4(const void* self) {
    const void* const list = Pointer(Read32(self, 0x0C));
    if (!list) return 0;
    const auto count = static_cast<std::int32_t>(Read32(list, 4));
    std::uint32_t hash = ~static_cast<std::uint32_t>(count);
    for (std::int32_t i = 0; i < count; ++i) {
        const void* const entry = Pointer(Read32(list, static_cast<std::uint32_t>(i) * 4u));
        if (!Read8(entry, 0)) continue;
        std::uint32_t bits = Read8(entry, 0x0A);
        bits = (bits + bits) | Read8(entry, 0x0B);
        bits = (bits + bits) | Read8(entry, 2);
        hash = (hash << 7) | (hash >> 25);
        hash ^= bits << 13;
    }
    return hash;
}
} } }
