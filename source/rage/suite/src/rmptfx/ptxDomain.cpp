#include "ptxDomain.h"
#include "core/GameAbi.h"
#include "core/X87.h"
#include <initializer_list>

namespace reiv { namespace rage {
using namespace abi;

namespace {
unsigned char* Member(void* self, unsigned offset) { return static_cast<unsigned char*>(self) + offset; }

// El original copia cada componente con FLD/FSTP (silencia los NaN señalizadores), en orden.
float* CopyVector(const void* self, unsigned offset, float* out) {
    const float* const source = reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + offset);
    for (unsigned i = 0; i < 3; ++i) out[i] = core::x87::Load(source[i]);
    return out;
}
}

void* ptxDomain::ScalarDeletingDestructor(void* self, std::uint32_t flags, const ptxDomainDependencies& deps) {
    Write32(self, 0, deps.vtable00EB85A0);
    for (unsigned offset : { 0x88u, 0x60u, 0x38u, 0x10u }) deps.call005802A0(deps.context, Member(self, offset));
    Write32(self, 0, deps.vtable00D52950);
    if (flags & 1) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t ptxDomain::Slot1(void* self, const ptxDomainDependencies& deps) {
    alignas(16) std::uint32_t bits[4] = { 0, 0, 0, 0 };
    const float* const value = reinterpret_cast<const float*>(bits);
    deps.call005803B0(deps.context, Member(self, 0x10), 0.0f, value);
    deps.call005803B0(deps.context, Member(self, 0x38), 0.0f, value);
    deps.call005803B0(deps.context, Member(self, 0x88), 0.0f, value);
    const std::uint32_t one = *deps.global00E93650;
    bits[0] = one;
    bits[1] = one;
    bits[2] = one;
    bits[3] = 0;
    return deps.call005803B0(deps.context, Member(self, 0x60), 0.0f, value);
}

float* ptxDomain::Slot2(const void* self, float* out) { return CopyVector(self, 0xF0, out); }

float* ptxDomain::Slot3(const void* self, float* out) { return CopyVector(self, 0xE0, out); }

float* ptxDomain::Slot4(float* out) {
    for (unsigned i = 0; i < 3; ++i) Write32(out, 4 * i, 0);
    return out;
}

std::uint32_t ptxDomain::Slot5(void* self, float time, std::uint32_t argument, const ptxDomainDependencies& deps) {
    const std::uint32_t selector = Read32(self, 0x08);
    if (selector > 2) return selector - 2;
    const float quiet = core::x87::Load(time);
    const auto call = selector == 0 ? deps.call00558190 : selector == 1 ? deps.call00559380 : deps.call00559A30;
    return call(deps.context, self, quiet, argument);
}

std::uint32_t ptxDomain::Slot6(const ptxDomainDependencies& deps) { return *deps.global018A8484; }
} }
