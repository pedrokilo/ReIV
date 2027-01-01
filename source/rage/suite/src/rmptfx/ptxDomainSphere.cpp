#include "ptxDomainSphere.h"
#include "core/GameAbi.h"
#include "core/X87.h"

namespace reiv { namespace rage {
using namespace abi;
using namespace ptx_domain_shape;

namespace {
// Multiplicador con acarreo: (bajo, alto) = bajo * 0x5CDCFAA7 + alto.
std::uint64_t Next(std::uint64_t state) {
    return static_cast<std::uint64_t>(static_cast<std::uint32_t>(state)) * 0x5CDCFAA7u + (state >> 32);
}
__m128 Integer(std::uint64_t state) {
    return _mm_cvtsi32_ss(_mm_setzero_ps(), static_cast<int>(state & 0x7FFFFF));
}
}

void* ptxDomainSphere::Construct(void* self, std::uint32_t argument, const ptxDomainChildDependencies& deps) {
    return ptx_domain_shape::Construct(self, argument, 1, deps.vtable00EB8600, deps);
}

float* ptxDomainSphere::Slot4(const void* self, float* out, const float* origin, const ptxDomainChildDependencies& deps) {
    unsigned char* const object = static_cast<unsigned char*>(const_cast<void*>(self));
    std::uint32_t* const seed = deps.global0108BCB0;
    std::uint64_t state = seed[0] | static_cast<std::uint64_t>(seed[1]) << 32;
    const __m128 scale = Ld(deps.global00EBE440), one = Ld(deps.global00E93650);
    float direction[3];
    for (unsigned i = 0; i < 3; ++i) {
        state = Next(state);
        St(direction + i, Sub(Mul(Integer(state), scale), one));
    }
    seed[0] = static_cast<std::uint32_t>(state);
    seed[1] = static_cast<std::uint32_t>(state >> 32);
    deps.call0042F5D0(deps.context, direction);
    const __m128 inner = Ld(object + 0x134);
    __m128 radius = Sub(Ld(object + 0x130), inner);
    state = Next(state);
    seed[0] = static_cast<std::uint32_t>(state);
    radius = Add(Mul(Mul(radius, Integer(state)), Ld(deps.global00EBE274)), inner);
    const __m128 x = Mul(radius, Ld(direction));
    const __m128 z = Mul(radius, Ld(direction + 2));
    const __m128 y = Mul(radius, Ld(direction + 1));
    seed[1] = static_cast<std::uint32_t>(state >> 32);
    const auto field = [object](unsigned offset) { return Ld(object + offset); };
    const __m128 px = Add(Add(Add(Mul(field(0xD0), z), Mul(field(0xC0), y)), Mul(field(0xB0), x)), field(0xE0));
    const __m128 py = Add(Add(Add(Mul(field(0xD4), z), Mul(field(0xC4), y)), Mul(field(0xB4), x)), field(0xE4));
    const __m128 pz = Add(Add(Add(Mul(field(0xD8), z), Mul(field(0xC8), y)), Mul(field(0xB8), x)), field(0xE8));
    St(out, px);
    St(out + 1, py);
    St(out + 2, pz);
    Write32(out, 12, 0);
    if (origin && !Read8(self, 0x125)) {
        const __m128 a = Sub(px, Ld(origin)), b = Sub(py, Ld(origin + 1)), c = Sub(pz, Ld(origin + 2));
        St(out, a);
        St(out + 1, b);
        St(out + 2, c);
    }
    return out;
}

std::uint32_t ptxDomainSphere::Slot5(void* self, float time, const void* matrix, const ptxDomainChildDependencies& deps) {
    const std::uint32_t eax = Prepare(self, time, 0x60, true, deps);
    for (unsigned i = 0; i < 3; ++i) *(F(self, 0xE0) + i) = core::x87::Load(*(F(self, 0xF0) + i));
    return Finish(self, matrix, eax, false, deps);
}

std::uint32_t ptxDomainSphere::Slot6(const ptxDomainChildDependencies& deps) { return *deps.global018A8490; }
} }
