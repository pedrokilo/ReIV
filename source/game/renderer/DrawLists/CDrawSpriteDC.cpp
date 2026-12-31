#include "CDrawSpriteDC.h"
#include <cstring>

namespace reiv { namespace game {

namespace {
// Integer copies, one dword at a time: the original moves raw bits and each write precedes
// the next read, which is observable when a source points into the object.
void Copy32(void* destination, const void* source) {
    std::uint32_t value;
    std::memcpy(&value, source, sizeof value);
    std::memcpy(destination, &value, sizeof value);
}
}

// 0x007C0F00
CDrawSpriteDC* CDrawSpriteDC::Construct(const DrawSpriteVertex* bl, const DrawSpriteVertex* tl, const DrawSpriteVertex* br,
    const DrawSpriteVertex* tr, std::uint32_t color, std::uint32_t texture, const DrawSpriteDependencies& dependencies) {
    // Base part.
    const std::uint32_t previous = m_header;
    m_vtable = dependencies.baseVtable;
    m_header = previous ^ ((previous ^ *dependencies.sequence) & 0x3FFFu);
    ++*dependencies.sequence;

    m_vtable = dependencies.vtable;
    m_color = 0xFFFFFFFFu;  // observable when a source points at +0x2C

    const DrawSpriteVertex* const sources[4] = {bl, tl, br, tr};
    for (int i = 0; i < 4; ++i) {
        Copy32(&m_verts[i].x, &sources[i]->x);
        Copy32(&m_verts[i].y, &sources[i]->y);
    }
    m_texture = texture;
    m_color = color;
    return this;
}

// 0x007BF810 (body shared with CDrawRectDC)
CDrawSpriteDC* CDrawSpriteDC::DeletingDestructor(std::uint32_t flags, const DrawSpriteDependencies& dependencies) {
    m_vtable = dependencies.baseVtable;
    if (flags & 1u) dependencies.release(this);
    return this;
}

// 0x007BF270
void CDrawSpriteDC::Draw(const DrawSpriteDependencies& dependencies) {
    dependencies.bindTexture(m_texture);
    // m_texture is read again after each external call, as in the original.
    if (!m_texture) dependencies.beginUntextured();
    dependencies.submit(&m_verts[0], &m_verts[1], &m_verts[2], &m_verts[3], &m_color);
    if (!m_texture) dependencies.endUntextured();
}

// 0x004C85D0
std::int32_t CDrawSpriteDC::GetSize() { return 0x30; }

// 0x00918F90
std::int32_t CDrawSpriteDC::GetSlot5Value() { return 0x3E; }

} }
