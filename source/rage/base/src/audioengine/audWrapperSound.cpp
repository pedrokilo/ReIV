#include "audWrapperSound.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

void* audWrapperSound::Constructor(void* self, const audWrapperSoundDependencies& deps) {
    deps.audSoundConstructor00CE0B00(deps.context, self);
    Write32(self, 0x00, deps.vtable00DDFF6C);
    return self;
}

void audWrapperSound::Destructor(void* self, const audWrapperSoundDependencies& deps) {
    Write32(self, 0x00, deps.vtable00DDFF6C);
    if (!(Read8(self, 0x39) & 0x40)) {
        const std::uint32_t child = Read8(self, 0x48);
        if (child != 0xFF) {
            const std::uint32_t bank = Read8(self, 0x40) * 0x6F40u;
            const std::uint32_t slots = Read32(Pointer(*deps.pool01719060 + bank + 0x6F10), 0);
            // El original solo se salta el borrado si la dirección del hueco resulta ser cero.
            if (slots + *deps.slotSize0171903C * child) deps.deleteChild00CEBE90(deps.context, self, 0);
        }
    }
    deps.audSoundDestructor00CE1160(deps.context, self);
}

bool audWrapperSound::Initialise(void* self, std::uint32_t first, std::uint32_t second, std::uint32_t third,
    const audWrapperSoundDependencies& deps) {
    if (!deps.audSoundInitialise00CE3560(deps.context, self, first, second, third)) return false;
    const std::uint32_t metadata = Read32(Pointer(Read32(self, 0x94)), 0);
    void* const child = deps.createSound00CEF2F0(deps.context, deps.factory01716F18, metadata, self, second, third);
    std::uint8_t index = 0xFF;
    if (child) {
        const std::uint32_t bank = Read8(self, 0x40) * 0x6F40u;
        const std::uint32_t slots = Read32(Pointer(*deps.pool01719060 + bank + 0x6F10), 0);
        index = static_cast<std::uint8_t>((Address(child) - slots) / *deps.slotSize0171903C);
    }
    Write8(self, 0x48, index);
    return true;
}

void* audWrapperSound::DeletingDestructor(void* self, std::uint32_t flags, const audWrapperSoundDependencies& deps) {
    Destructor(self, deps);
    if ((flags & 1) && self) deps.freeSound00CFA900(deps.context, deps.soundPool01718F78, self, Read8(self, 0x40));
    return self;
}
} }
