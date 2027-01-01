#include "CReplayButton.h"
#include <cstring>
#include "core/GameAbi.h"

namespace reiv { namespace game {
using namespace abi;

namespace {
// El original pasa estos float por x87 (fld/fstp): un NaN señalizador sale silenciado.
std::uint32_t LoadedFloat(const void* base, std::size_t offset) {
    const std::uint32_t bits = Read32(base, offset);
    return (bits & 0x7FFFFFFFu) > 0x7F800000u ? bits | 0x00400000u : bits;
}
float ReadFloat(const void* base, std::size_t offset) {
    float value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, 4);
    return value;
}
std::uint32_t Bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    return bits;
}
void Copy8(void* to, std::size_t toOffset, const void* from, std::size_t fromOffset) {
    unsigned char bytes[8];
    std::memcpy(bytes, static_cast<const unsigned char*>(from) + fromOffset, 8);
    std::memcpy(static_cast<unsigned char*>(to) + toOffset, bytes, 8);
}
void* NewSprite(std::uint32_t name, const CReplayButtonDependencies& deps) {
    void* const sprite = deps.allocate004011D0(4);
    if (sprite) {
        Write32(sprite, 0, 0);
        deps.load008534A0(sprite, nullptr, name);
    }
    return sprite;
}
void ReleaseSprite(void* sprite, const CReplayButtonDependencies& deps) {
    deps.release008523E0(sprite);
    deps.free005B1C10(sprite);
}
}  // namespace

void* CReplayButton::ConstructWidget(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t width,
                                     std::uint32_t height, std::uint32_t controller,
                                     const CReplayButtonDependencies& deps) {
    Write32(self, 0x00, deps.vtable00DBAE0C);
    Write32(self, 0x04, controller);
    Write32(self, 0x08, x);
    Write32(self, 0x0C, y);
    Write32(self, 0x10, width);
    Write32(self, 0x14, height);
    Write8(self, 0x18, 0);
    return self;
}

void* CReplayButton::Construct(void* self, const void* position, const void* size, const void* rect24,
                               const void* rect34, std::uint32_t textureName, std::uint32_t type,
                               std::uint32_t flag22, std::uint32_t controller,
                               const CReplayButtonDependencies& deps) {
    ConstructWidget(self, LoadedFloat(position, 0), LoadedFloat(position, 4), LoadedFloat(size, 0),
                    LoadedFloat(size, 4), controller, deps);
    Write32(self, 0x00, deps.vtable00DBBDEC);
    Write8(self, 0x22, static_cast<std::uint8_t>(flag22));
    Write8(self, 0x20, 0);
    Write32(self, 0x24, 0);
    Write32(self, 0x2C, 0);
    Write32(self, 0x34, 0);
    Write32(self, 0x3C, 0);
    Write32(self, 0x44, type);
    Copy8(self, 0x24, rect24, 0);
    Copy8(self, 0x2C, rect24, 8);
    Copy8(self, 0x34, rect34, 0);
    Copy8(self, 0x3C, rect34, 8);
    if (!*deps.global016D8260)
        *deps.global016D8260 = Address(NewSprite(deps.name00DBBB4C, deps));
    Write32(self, 0x1C, Address(NewSprite(textureName, deps)));
    UpdateField48(self);
    return self;
}

void CReplayButton::Destruct(void* self, const CReplayButtonDependencies& deps) {
    void* const sprite = Pointer(Read32(self, 0x1C));
    Write32(self, 0x00, deps.vtable00DBBDEC);
    if (sprite) {
        ReleaseSprite(sprite, deps);
        Write32(self, 0x1C, 0);
    }
    if (void* const shared = Pointer(*deps.global016D8260)) {
        ReleaseSprite(shared, deps);
        *deps.global016D8260 = 0;
    }
    Write32(self, 0x00, deps.vtable00DBAE0C);
}

void* CReplayButton::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                              const CReplayButtonDependencies& deps) {
    Destruct(self, deps);
    if (flags & 1) deps.free005B1C10(self);
    return self;
}

void CReplayButton::UpdateField48(void* self) {
    Write16(self, 0x48, 0);
    switch (Read32(self, 0x44)) {
    case 4: Write16(self, 0x48, 4); break;
    case 5: Write16(self, 0x48, 5); break;
    case 6: Write16(self, 0x48, 6); break;
    case 7: Write16(self, 0x48, Read8(self, 0x22) ? 7 : 0x25); break;
    case 8: Write16(self, 0x48, 8); break;
    }
}

void CReplayButton::SetTexture(void* self, void* texture, const CReplayButtonDependencies& deps) {
    if (texture) deps.assign00852440(Pointer(Read32(self, 0x1C)), nullptr, texture);
}

void CReplayButton::Slot1(void* self, const CReplayButtonDependencies& deps) {
    if (!Read8(self, 0x21)) return;
    deps.call00C3BDE0(Pointer(Read32(self, 0x04)), nullptr, Read16(self, 0x48), 1);
    deps.call00C3BEA0(Pointer(Read32(self, 0x04)), nullptr, 1);
}

void CReplayButton::Slot2(void* self, const CReplayButtonDependencies& deps) {
    std::uint32_t rect[4];
    std::uint32_t color = 0xFFFFFFFFu, iconColor = 0xFFFFFFFFu, temporary;
    // Cada global se lee después de su llamada a 0x006220F0.
    const auto pick = [&deps](const std::int32_t* first, const std::int32_t* second) {
        return static_cast<float>(*(deps.select006220F0() ? first : second));
    };
    const float left = pick(deps.global00FDCEA4, deps.global00FDCEAC);
    rect[0] = Bits(left * ReadFloat(self, 0x08));
    const float right = pick(deps.global00FDCEA4, deps.global00FDCEAC);
    rect[2] = Bits((ReadFloat(self, 0x10) + ReadFloat(self, 0x08)) * right);
    const float top = pick(deps.global00FDCEA8, deps.global00FDCEB0);
    rect[1] = Bits(top * ReadFloat(self, 0x0C));
    const float bottom = pick(deps.global00FDCEA8, deps.global00FDCEB0);
    rect[3] = Bits((ReadFloat(self, 0x14) + ReadFloat(self, 0x0C)) * bottom);

    iconColor = *deps.color00869CA0(&temporary, Read8(self, 0x20) ? 1 : 0x3E);
    color = Read8(self, 0x21) ? 0xFF4B4B4Bu : *deps.color00869CA0(&temporary, 2);

    if (void* const shared = Pointer(*deps.global016D8260)) {
        deps.bind00852480(shared);
        deps.draw00853160(rect, &color);
        deps.end00852500();
    }
    if (void* const sprite = Pointer(Read32(self, 0x1C))) {
        deps.bind00852480(sprite);
        deps.draw00853160(rect, &iconColor);
        deps.end00852500();
    }
}
} }
