#include "CAnimPlayer.h"

#include <xmmintrin.h>

#include "core/GameAbi.h"

namespace reiv { namespace game {
using namespace abi;

namespace {
// Copia de bits, como movss: no altera NaN señalizadores.
std::uint32_t Bits(const float* value) { return Read32(value, 0); }
}

std::uint32_t CAnimPlayer::Reset(void* self, const CAnimPlayerDependencies& deps) {
    const std::uint32_t minusOne = Bits(deps.constant00EBDED4);
    const std::uint32_t one = Bits(deps.constant00D50398);
    Write32(self, 0x2C, minusOne);
    Write32(self, 0x30, minusOne);
    Write32(self, 0x64, 0);
    Write32(self, 0x6C, 0);
    Write32(self, 0x34, 0);
    Write32(self, 0x38, 0);
    Write32(self, 0x4C, 0);
    Write32(self, 0x50, 0);
    Write32(self, 0x5C, 0);
    Write32(self, 0x60, 0);
    const std::uint32_t minusFour = Bits(deps.constant00D886BC);
    Write32(self, 0x04, 0);
    Write32(self, 0x08, 0);
    Write32(self, 0x0C, 0xFFFFFFFFu);
    Write32(self, 0x10, 0xFFFFFFFFu);
    Write32(self, 0x14, 0xFFFFFFFFu);
    Write32(self, 0x18, 0);
    Write32(self, 0x1C, 0);
    Write32(self, 0x20, deps.function00C28820);
    Write32(self, 0x24, 0);
    Write32(self, 0x28, 0xFFFFFFFFu);
    Write32(self, 0x74, 0);
    Write32(self, 0x68, one);
    Write32(self, 0x70, one);
    Write32(self, 0x80, 0);
    Write32(self, 0x48, 0);
    Write16(self, 0x46, 0);
    Write32(self, 0x54, one);
    Write32(self, 0x58, one);
    Write16(self, 0x44, 0);
    Write32(self, 0x3C, minusFour);
    return 0;
}

void* CAnimPlayer::Construct(void* self, const CAnimPlayerDependencies& deps) {
    Write32(self, 0, deps.vtable00D8ACB8);
    Reset(self, deps);
    // 0x0096D520 es otra instancia en línea de CPool::New (0x00439CB0).
    void* const observer = (*deps.global016397C8)->New();
    if (observer) {
        deps.construct0050B710(observer);
        Write32(observer, 0, deps.vtable00D8ACA4);
    }
    Write32(self, 0x84, Address(observer));
    // Con el pool lleno el original también lee la vtable de un puntero nulo y falla aquí.
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(observer, 1))(observer);
    return self;
}

std::uint32_t CAnimPlayer::Destruct(void* self, const CAnimPlayerDependencies& deps) {
    const std::uint32_t index = Read32(self, 0x14);
    Write32(self, 0, deps.vtable00D8ACB8);
    std::uint32_t result = index;
    if (index != 0xFFFFFFFFu) result = deps.release009C0A70(static_cast<std::int32_t>(index));
    void* const observer = Pointer(Read32(self, 0x84));
    if (observer) {
        result = reinterpret_cast<std::uint32_t(__fastcall*)(void*)>(Slot(observer, 2))(observer);
        Write32(self, 0x84, 0);
    }
    return result;
}

void* CAnimPlayer::ScalarDeletingDestructor(void* self, std::uint32_t flags, const CAnimPlayerDependencies& deps) {
    Destruct(self, deps);
    if (flags & 1u) rage::engineMemory::Delete(self, deps.memory);
    return self;
}

bool CAnimPlayer::IsEqual(const float& value, const float& other) { return value == other; }

// mulss/addss/subss/comiss en el orden del original: (rate * scale + one) - one, mínimo one.
void CAnimPlayer::ClampedRate(const float& rate, const float& scale, const float& one, float& result) {
    const __m128 limit = _mm_load_ss(&one);
    __m128 value = _mm_mul_ss(_mm_load_ss(&rate), _mm_load_ss(&scale));
    value = _mm_sub_ss(_mm_add_ss(value, limit), limit);
    _mm_store_ss(&result, _mm_comigt_ss(limit, value) ? limit : value);
}
} }
