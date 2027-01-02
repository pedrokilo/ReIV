#include "audMultitrackSound.h"
#include "core/GameAbi.h"
#include <cstring>

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Dirección del hueco `index` del pool de sonidos, en el banco del objeto.
std::uint32_t SlotAddress(const void* self, std::uint32_t index, const audMultitrackSoundDependencies& deps) {
    const std::uint32_t bank = Read8(self, 0x40) * 0x6F40u;
    return Read32(Pointer(*deps.pool01719060 + bank + 0x6F10), 0) + *deps.slotSize0171903C * index;
}
}

void* audMultitrackSound::Constructor(void* self, const audMultitrackSoundDependencies& deps) {
    deps.audSoundConstructor00CE0B00(deps.context, self);
    Write32(self, 0x00, deps.vtable00DDF694);
    for (std::uint32_t i = 0; i < 8; ++i) Write8(self, 0x48 + i, 0xFF);
    Write8(self, 0xB4, 0);
    return self;
}

void audMultitrackSound::Destructor(void* self, const audMultitrackSoundDependencies& deps) {
    Write32(self, 0x00, deps.vtable00DDF694);
    for (std::uint32_t i = 0; i < Read32(self, 0xB0); ++i) {
        const std::uint32_t child = Read8(self, 0x48 + i);
        // El original solo se salta el borrado sin índice o si la dirección del hueco resulta ser cero.
        if (child != 0xFF && SlotAddress(self, child, deps)) deps.deleteChild00CEBE90(deps.context, self, i);
    }
    deps.audSoundDestructor00CE1160(deps.context, self);
}

bool audMultitrackSound::Initialise(void* self, std::uint32_t first, std::uint32_t second, void* third,
    const audMultitrackSoundDependencies& deps) {
    if (!deps.audSoundInitialise00CE3560(deps.context, self, first, second, Address(third))) return false;
    const void* const metadata = Pointer(Read32(self, 0x94));
    Write32(self, 0xB0, Read8(metadata, 0));
    Write8(self, 0xB5, (Read32(self, 0x70) & 0xC0000) == 0x40000);
    std::uint8_t saved[24];
    std::memcpy(saved, third, sizeof saved);
    if (Read32(self, 0xB0) > 8) return false;

    bool complete = true;
    for (std::uint32_t i = 0; i < Read32(self, 0xB0); ++i) {
        std::memcpy(third, saved, sizeof saved);
        void* const child = deps.createSound00CEF2F0(deps.context, deps.factory01716F18,
            Read32(metadata, 1 + 8 * i), self, second, Address(third));
        std::uint8_t index = 0xFF;
        if (child) {
            const std::uint32_t slots = SlotAddress(self, 0, deps);
            index = static_cast<std::uint8_t>((Address(child) - slots) / *deps.slotSize0171903C);
        }
        Write8(self, 0x48 + i, index);
        if (i < 2) Write32(self, 0x9C + 4 * i, Read32(metadata, 5 + 8 * i));
        const std::uint32_t stored = Read8(self, 0x48 + i);
        if (stored == 0xFF || !SlotAddress(self, stored, deps)) complete = false;
    }
    return complete;
}

void* audMultitrackSound::DeletingDestructor(void* self, std::uint32_t flags,
    const audMultitrackSoundDependencies& deps) {
    Destructor(self, deps);
    if ((flags & 1) && self) deps.freeSound00CFA900(deps.context, deps.soundPool01718F78, self, Read8(self, 0x40));
    return self;
}
} }
