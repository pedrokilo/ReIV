#include "ptxDomainVortex.h"
#include "core/GameAbi.h"
#include "core/X87.h"

namespace reiv { namespace rage {
using namespace abi;
using namespace ptx_domain_shape;

void* ptxDomainVortex::Construct(void* self, std::uint32_t argument, const ptxDomainChildDependencies& deps) {
    return ptx_domain_shape::Construct(self, argument, 3, deps.vtable00EB85C0, deps);
}

float* ptxDomainVortex::Slot4(const void* self, float* out, const float* point, const ptxDomainChildDependencies& deps) {
    if (!point) {
        for (unsigned i = 0; i < 3; ++i) Write32(out, 4 * i, 0);
        return out;
    }
    unsigned char* const object = static_cast<unsigned char*>(const_cast<void*>(self));
    const __m128 x = Ld(point), y = Ld(point + 1), z = Ld(point + 2);
    float n[3];
    St(n, Sub(x, Ld(object + 0xE0)));
    St(n + 1, Sub(y, Ld(object + 0xE4)));
    St(n + 2, Sub(z, Ld(object + 0xE8)));
    deps.call0042F5D0(deps.context, n);
    const __m128 c0 = Ld(object + 0xC0), c1 = Ld(object + 0xC4), c2 = Ld(object + 0xC8);
    const __m128 n0 = Ld(n), n1 = Ld(n + 1), n2 = Ld(n + 2);
    St(out, Sub(Mul(c2, n1), Mul(c1, n2)));
    St(out + 1, Sub(Mul(c0, n2), Mul(c2, n0)));
    St(out + 2, Sub(Mul(c1, n0), Mul(c0, n1)));
    return out;
}

std::uint32_t ptxDomainVortex::Slot5(void* self, float time, const void* matrix, const ptxDomainChildDependencies& deps) {
    std::uint32_t eax = Prepare(self, time, 0x38, false, deps);
    float rotation[12] = {};
    void* const own = At(self, 0xB0);
    for (unsigned i = 0; i < 3; ++i) {  // giros X, Y, Z en grados (+0x130)
        float axis[4] = {};
        St(axis + i, Ld(deps.global00E93650));
        const __m128 angle = Mul(Ld(F(self, 0x130) + i), Ld(deps.global00EBE128));
        deps.call00528550(deps.context, rotation, axis, _mm_cvtss_f32(angle));
        eax = deps.call00424CA0(deps.context, own, rotation);
    }
    for (unsigned i = 0; i < 3; ++i) *(F(self, 0xE0) + i) = core::x87::Load(*(F(self, 0xF0) + i));
    return Finish(self, matrix, eax, true, deps);
}

std::uint32_t ptxDomainVortex::Slot6(const ptxDomainChildDependencies& deps) { return *deps.global018A848C; }
} }
