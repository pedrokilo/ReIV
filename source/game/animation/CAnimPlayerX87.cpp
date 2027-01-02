#include "CAnimPlayer.h"

#include "core/GameAbi.h"

// Las dos virtuales devuelven en ST0 el resultado x87 sin almacenarlo como simple.
#if defined(_M_IX86_FP) && _M_IX86_FP != 0
#error CAnimPlayerX87.cpp must be compiled with /arch:IA32.
#endif

namespace reiv { namespace game {
namespace {
const float& Single(const void* base, std::size_t offset) {
    return *reinterpret_cast<const float*>(static_cast<const std::uint8_t*>(base) + offset);
}
// El orden de las cargas fija las excepciones x87 (denormal frente a NaN): con parámetros por
// referencia y sin expandir en línea, MSVC emite FLD/FDIV/FMUL en el orden escrito, con /Od y /O2.
__declspec(noinline) double Product(const float& left, const float& right) {
    return static_cast<double>(left) * right;
}
__declspec(noinline) double Rate(const float& frames, const float& count, const float& scale, const float& step) {
    return static_cast<double>(frames) / count * scale * step;
}
}

double CAnimPlayer::Slot1(const void* self, const CAnimPlayerDependencies& deps) {
    const float& value = Single(self, 0x2C);
    if (!IsEqual(value, *deps.constant00EBDED4)) return value;
    return Product(Single(self, 0x60), *deps.global011DDE7C);
}

double CAnimPlayer::Slot2(const void* self, const CAnimPlayerDependencies& deps) {
    const float& value = Single(self, 0x30);
    if (!IsEqual(value, *deps.constant00EBDED4)) return value;
    const void* const animation = abi::Pointer(abi::Read32(self, 0x40));
    float rate;
    ClampedRate(Single(animation, 0x0C), *deps.constant00D50978, *deps.constant00D50398, rate);
    return Rate(*deps.constant00D50978, rate, Single(self, 0x54), *deps.global011DDE7C);
}
} }
