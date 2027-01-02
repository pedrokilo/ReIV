#include "audRandomizedSound.h"
#include "core/GameAbi.h"

#include <cstring>

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Dirección del hueco `child` del banco de este sonido.
std::uint32_t ChildAddress(const void* self, std::uint32_t child, const audRandomizedSoundDependencies& deps) {
    const std::uint32_t bank = Read8(self, 0x40) * 0x6F40u;
    const std::uint32_t slots = Read32(Pointer(*deps.pool01719060 + bank + 0x6F10), 0);
    return slots + *deps.slotSize0171903C * child;
}
void* Child(const void* self, const audRandomizedSoundDependencies& deps) {
    const std::uint32_t child = Read8(self, 0x48);
    return child == 0xFF ? nullptr : Pointer(ChildAddress(self, child, deps));
}
float ReadFloat(const void* base, std::size_t offset) {
    float value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, sizeof value);
    return value;
}
// El historial se compara con extensión de signo contra el byte bajo del índice: desde 128 no coincide.
bool InHistory(const void* metadata, std::uint32_t index) {
    const int length = Read8(metadata, 5);
    for (int i = 0; i < length; ++i)
        if (static_cast<std::int8_t>(Read8(metadata, 6 + i)) == static_cast<int>(static_cast<std::uint8_t>(index)))
            return true;
    return false;
}
}  // namespace

void* audRandomizedSound::Constructor(void* self, const audRandomizedSoundDependencies& deps) {
    deps.audSoundConstructor00CE0B00(deps.context, self);
    Write32(self, 0x00, deps.vtable00DDC814);
    return self;
}

void audRandomizedSound::Destructor(void* self, const audRandomizedSoundDependencies& deps) {
    Write32(self, 0x00, deps.vtable00DDC814);
    if (!(Read8(self, 0x39) & 0x40)) {
        const std::uint32_t child = Read8(self, 0x48);
        // El original solo se salta el borrado si la dirección del hueco resulta ser cero.
        if (child != 0xFF && ChildAddress(self, child, deps)) deps.deleteChild00CEBE90(deps.context, self, 0);
    }
    deps.audSoundDestructor00CE1160(deps.context, self);
}

std::uint32_t audRandomizedSound::Play(void* self, std::uint32_t argument, const audRandomizedSoundDependencies& deps) {
    const std::uint32_t value = Read32(self, 0x54);
    deps.childUpdate00CE1060(deps.context, Child(self, deps), value, 0);
    // El hijo se vuelve a localizar después de la llamada.
    deps.childPlay00CE2AC0(deps.context, Child(self, deps), argument);
    return deps.finishPlay00CE3480(deps.context, self);
}

bool audRandomizedSound::Prepare(void* self, std::uint32_t argument, const audRandomizedSoundDependencies& deps) {
    return deps.childPrepare00CE3140(deps.context, Child(self, deps), argument);
}

std::uint32_t audRandomizedSound::ChooseVariation(const void* metadata, std::uint32_t count, const void* entries,
    const audRandomizedSoundDependencies& deps) {
    // Con un historial que cubre todas las variaciones no se excluye ninguna.
    const bool useHistory = Read8(metadata, 5) < count;
    float total = 0.0f;
    for (std::uint32_t i = 0; i < count; ++i)
        if (!useHistory || !InHistory(metadata, i)) total += ReadFloat(entries, i * 8 + 4);
    float remaining = deps.randomRange00CDBCC0(deps.context, 0.0f, total);
    for (std::uint32_t i = 0; i < count; ++i) {
        if (useHistory && InHistory(metadata, i)) continue;
        remaining -= ReadFloat(entries, i * 8 + 4);
        if (0.0f >= remaining) return i;  // falso con NaN, como comiss/jae
    }
    return count & 0xFFFFFF00u;
}

void* audRandomizedSound::DeletingDestructor(void* self, std::uint32_t flags, const audRandomizedSoundDependencies& deps) {
    Destructor(self, deps);
    if ((flags & 1) && self) deps.freeSound00CFA900(deps.context, deps.soundPool01718F78, self, Read8(self, 0x40));
    return self;
}

bool audRandomizedSound::Initialise(void* self, std::uint32_t first, std::uint32_t second, std::uint32_t third,
    const audRandomizedSoundDependencies& deps) {
    if (!deps.audSoundInitialise00CE3560(deps.context, self, first, second, third)) return false;
    const std::uint32_t mode = Read32(self, 0x70) & 0xC0000;
    auto* const metadata = static_cast<unsigned char*>(Pointer(Read32(self, 0x94)));
    const std::uint32_t history = Read8(metadata, 5);
    const std::uint32_t count = Read8(metadata, history + 6);
    const unsigned char* const entries = metadata + history + 7;
    std::uint8_t chosen;
    if (mode == 0x40000) {
        // Secuencial: la variable, si existe y es negativa, hace avanzar el cursor hacia atrás.
        bool backwards = false;
        const std::uint32_t name = Read32(metadata, 0);
        if (name) {
            const auto* const variable = reinterpret_cast<const float*(__fastcall*)(void*, void*, std::uint32_t)>(
                Slot(self, 4))(self, nullptr, name);
            if (variable && 0.0f > *variable) backwards = true;
        }
        chosen = Read8(metadata, 4);
        // count == 0 divide por cero, como el original.
        const int next = backwards ? static_cast<int>(chosen + count) - 1 : chosen + 1;
        Write8(metadata, 4, static_cast<std::uint8_t>(next % static_cast<int>(count)));
    } else {
        chosen = static_cast<std::uint8_t>(ChooseVariation(metadata, count, entries, deps));
        if (Read8(metadata, 5) > 0) {
            Write8(metadata, Read8(metadata, 4) + 6u, chosen);
            const int next = Read8(metadata, 4) + 1;
            Write8(metadata, 4, static_cast<std::uint8_t>(next % static_cast<int>(Read8(metadata, 5))));
        }
    }
    void* const child = deps.createSound00CEF2F0(deps.context, deps.factory01716F18, Read32(entries, chosen * 8u),
        self, second, third);
    std::uint8_t index = 0xFF;
    if (child) {
        const std::uint32_t bank = Read8(self, 0x40) * 0x6F40u;
        const std::uint32_t slots = Read32(Pointer(*deps.pool01719060 + bank + 0x6F10), 0);
        index = static_cast<std::uint8_t>((Address(child) - slots) / *deps.slotSize0171903C);
    }
    Write8(self, 0x48, index);
    return index != 0xFF && ChildAddress(self, index, deps) != 0;
}
} }
