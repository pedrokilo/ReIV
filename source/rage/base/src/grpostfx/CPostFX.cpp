#include "CPostFX.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

// Los nombres de campo de los comentarios son de plugin-sdk (plugin_IV/game_IV/rage/CPostFX.h).
void* CPostFX::Construct(void* self, const CPostFXDependencies& deps) {
    Write32(self, 0, deps.vtable00D666C8);
    auto* const bytes = static_cast<unsigned char*>(self);
    deps.call00881F20(deps.context, bytes + 0x80);
    deps.call00881F20(deps.context, bytes + 0x170);
    const std::uint32_t value = *deps.global00D50398;
    Write32(self, 0x60, 0);  // m_Shader
    for (unsigned offset = 0x26C; offset <= 0x27C; offset += 4) Write32(self, offset, 0);
    Write32(self, 0x288, 0);
    Write32(self, 0x28C, 0);
    Write32(self, 0x290, 0);
    Write32(self, 0x284, 0);
    Write32(self, 0x294, 0);
    Write32(self, 0x298, 0);
    Write32(self, 0x2A8, 0);  // m_DofBlurWeightId
    Write32(self, 0x0C, 0);   // m_FSCopy
    Write32(self, 0x10, 0);   // m_FSCopy2
    Write8(self, 0x14, 0);    // solo el byte bajo
    for (unsigned offset = 0x18; offset <= 0x44; offset += 4) Write32(self, offset, 0);
    Write32(self, 0x260, 2);
    Write8(self, 0x264, 0);   // m_useHighDOF
    Write8(self, 0x265, 0);
    Write32(self, 4, 0xFFFFFFFFu);  // m_Width
    Write32(self, 8, 0xFFFFFFFFu);  // m_Height
    Write32(self, 0x268, value);
    deps.call00882800(deps.context, 1);
    *deps.global011E8F10 = 0;
    if (deps.call005A8A80(deps.context) < 0x59999980ull) *deps.global011E8F12 = 0;
    return self;
}

void CPostFX::Destruct(void* self, const CPostFXDependencies& deps) {
    void* const shader = Pointer(Read32(self, 0x60));  // m_Shader
    Write32(self, 0, deps.vtable00D666C8);
    if (shader) {
        using Delete = void(__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Delete>(Slot(shader, 0))(shader, 1);
    }
    deps.call0059BCA0(deps.context, self);
}

void* CPostFX::ScalarDeletingDestructor(void* self, std::uint32_t flags, const CPostFXDependencies& deps) {
    Destruct(self, deps);
    if (flags & 1u) deps.call005B1C10(deps.context, self);
    return self;
}
} }
