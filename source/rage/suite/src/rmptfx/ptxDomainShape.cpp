#include "ptxDomainShape.h"
#include "core/GameAbi.h"
#include "core/X87.h"
#include <initializer_list>

namespace reiv { namespace rage { namespace ptx_domain_shape {
using namespace abi;

void* Construct(void* self, std::uint32_t argument, std::uint32_t shape, std::uint32_t vtable,
    const ptxDomainChildDependencies& deps) {
    deps.call00557300(deps.context, self, argument, shape);
    const std::uint32_t one = Read32(deps.global00E93650, 0);
    Write32(self, 0, vtable);
    Write32(self, 0xB0, one);
    for (unsigned offset : { 0xB4u, 0xB8u, 0xC0u }) Write32(self, offset, 0);
    Write32(self, 0xC4, one);
    for (unsigned offset : { 0xC8u, 0xD0u, 0xD4u }) Write32(self, offset, 0);
    Write32(self, 0xD8, one);
    for (unsigned offset : { 0xE8u, 0xE4u, 0xE0u, 0xF8u, 0xF4u, 0xF0u, 0x138u, 0x134u, 0x130u })
        Write32(self, offset, 0);
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    // Ranura 15 del asignador: retorno bool.
    if (!reinterpret_cast<bool(__fastcall*)(void*)>(Slot(allocator, 15))(allocator))
        deps.call00557F80(deps.context, self);
    return self;
}

void Evaluate(const unsigned char* keyframe, float time, float* out, bool deltaFirst) {
    const int count = Read16(keyframe, 0x1C);
    const __m128 now = Ld(&time);
    int index = 1;
    const unsigned char* data = nullptr;
    if (count > 1) {
        data = static_cast<const unsigned char*>(Pointer(Read32(keyframe, 0x18)));
        for (; index < count; ++index)
            if (_mm_cvtss_f32(Ld(data + 0x30 * index)) >= _mm_cvtss_f32(now)) break;
    } else {
        data = static_cast<const unsigned char*>(Pointer(Read32(keyframe, 0x18)));
    }
    const unsigned char* const entry = data + 0x30 * index - 0x30;
    const __m128 delta = Sub(now, Ld(entry));
    __m128 value[4];
    for (unsigned i = 0; i < 4; ++i) {
        const __m128 slope = Ld(entry + 0x20 + 4 * i);
        const __m128 product = deltaFirst && i == 0 ? Mul(delta, slope) : Mul(slope, delta);
        value[i] = Add(product, Ld(entry + 0x10 + 4 * i));
    }
    for (unsigned i = 0; i < 4; ++i) St(out + i, value[i]);
}

std::uint32_t Prepare(void* self, float time, unsigned second, bool sphere,
    const ptxDomainChildDependencies& deps) {
    St(At(self, 0x114), Ld(&time));
    float first[4], other[4];
    Evaluate(At(self, 0x10), time, first, false);
    Evaluate(At(self, second), time, other, sphere);
    std::uint32_t eax = 0;
    const std::uint32_t set = Read32(self, 0x11C);
    if (set) {
        deps.call00557230(deps.context, set, first, core::x87::Load(time), At(self, 0x100),
            Read32(self, 0x0C) + 1, 0);
        const std::uint32_t again = Read32(self, 0x11C);
        eax = deps.call00557230(deps.context, again, other, core::x87::Load(time), At(self, 0x100),
            Read32(self, 0x0C) + 1, 1);
    }
    for (unsigned i = 0; i < 3; ++i) St(F(self, 0xF0) + i, Ld(first + i));
    for (unsigned i = 0; i < 3; ++i) St(F(self, 0x130) + i, Ld(other + i));
    // El vórtice solo escala +0xF0; la esfera también +0x130, y en x la escala es el primer operando.
    const __m128 scale = Ld(At(self, 4));
    for (unsigned i = 0; i < 3; ++i) St(F(self, 0xF0) + i, Mul(Ld(F(self, 0xF0) + i), scale));
    if (sphere) {
        const __m128 reread = Ld(At(self, 4));
        float* const field = F(self, 0x130);
        St(field, Mul(reread, Ld(field)));
        for (unsigned i = 1; i < 3; ++i) St(field + i, Mul(Ld(field + i), reread));
    }
    const std::uint32_t one = Read32(deps.global00E93650, 0);
    void* const matrix = At(self, 0xB0);
    for (unsigned offset : { 0u, 4u, 8u, 0x10u, 0x14u, 0x18u, 0x20u, 0x24u, 0x28u, 0x38u, 0x34u, 0x30u })
        Write32(matrix, offset, offset == 0 || offset == 0x14 || offset == 0x28 ? one : 0);
    return eax;
}

std::uint32_t Finish(void* self, const void* matrix, std::uint32_t eax, bool vortex,
    const ptxDomainChildDependencies& deps) {
    float* const position = F(self, 0xE0);
    if (!matrix) return eax;
    const float* const translation = reinterpret_cast<const float*>(static_cast<const unsigned char*>(matrix) + 0x30);
    if (Read8(self, 0x124)) {
        for (unsigned i = 0; i < 3; ++i) {
            // Orden de operandos del original: distinto en cada clase.
            const bool matrixFirst = vortex || i != 0;
            const __m128 a = matrixFirst ? Ld(translation + i) : Ld(position + i);
            const __m128 b = matrixFirst ? Ld(position + i) : Ld(translation + i);
            St(position + i, Add(a, b));
        }
    } else {
        eax = deps.call00513430(deps.context, At(self, 0xB0), matrix);
    }
    if (Read8(self, 0x125))
        for (unsigned i = 0; i < 3; ++i) St(position + i, Sub(Ld(position + i), Ld(translation + i)));
    return eax;
}
} } }
