#include "CDrawRectDC.h"
#include <cstring>

namespace reiv { namespace game {

namespace {
// Integer copies: the original moves raw bits (no floating-point conversion).
// The temporary keeps the read-then-write order when source and destination overlap.
void Copy64(void* destination, const void* source) {
    std::uint64_t value;
    std::memcpy(&value, source, sizeof value);
    std::memcpy(destination, &value, sizeof value);
}
}

// 0x007C1110
CDrawRectDC* CDrawRectDC::Construct(const DrawRectBounds* rect, std::uint32_t color, const DrawRectDependencies& dependencies) {
    std::uint32_t low, high;
    std::memcpy(&low, dependencies.emptyLow, sizeof low);

    // Base part.
    const std::uint32_t previous = m_header;
    m_vtable = dependencies.baseVtable;
    m_header = previous ^ ((previous ^ *dependencies.sequence) & 0x3FFFu);
    ++*dependencies.sequence;

    // Empty rectangle and white colour, observable when rect points into this object.
    m_vtable = dependencies.vtable;
    std::memcpy(&m_rect.left, &low, sizeof low);
    std::memcpy(&m_rect.top, &low, sizeof low);
    std::memcpy(&high, dependencies.emptyHigh, sizeof high);
    std::memcpy(&m_rect.right, &high, sizeof high);
    std::memcpy(&m_rect.bottom, &high, sizeof high);
    m_color = 0xFFFFFFFFu;

    Copy64(&m_rect.left, rect);
    Copy64(&m_rect.right, reinterpret_cast<const unsigned char*>(rect) + 8);
    m_color = color;
    return this;
}

// 0x007BF810
CDrawRectDC* CDrawRectDC::DeletingDestructor(std::uint32_t flags, const DrawRectDependencies& dependencies) {
    m_vtable = dependencies.baseVtable;
    if (flags & 1u) dependencies.release(this);
    return this;
}

// 0x007BF4A0
void CDrawRectDC::Draw(const DrawRectDependencies& dependencies) {
    dependencies.submit(&m_rect, &m_color);
}

// 0x00B54E10
std::int32_t CDrawRectDC::GetSize() { return 0x1C; }

// 0x008C3640
std::int32_t CDrawRectDC::GetSlot5Value() { return 0x40; }

} }
