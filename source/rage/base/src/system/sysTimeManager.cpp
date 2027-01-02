#include "sysTimeManager.h"

#include <xmmintrin.h>
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
float& Single(void* base, std::size_t offset) {
    return *reinterpret_cast<float*>(static_cast<std::uint8_t*>(base) + offset);
}
// MOVSS de memoria a memoria en el original: copia de bits.
void CopyBits(void* base, std::size_t offset, const float& value) { Write32(base, offset, Read32(&value, 0)); }
// El primer operando es el destino del original: decide qué NaN se propaga. El resultado se guarda
// por referencia: devolver float pasa por ST0 si la función no se expande y altera el estado x87.
void Multiply(float& result, const float& destination, const float& source) {
    _mm_store_ss(&result, _mm_mul_ss(_mm_load_ss(&destination), _mm_load_ss(&source)));
}
void Add(float& result, const float& destination, const float& source) {
    _mm_store_ss(&result, _mm_add_ss(_mm_load_ss(&destination), _mm_load_ss(&source)));
}
void Divide(float& result, const float& destination, const float& source) {
    _mm_store_ss(&result, _mm_div_ss(_mm_load_ss(&destination), _mm_load_ss(&source)));
}
}

void* sysTimeManager::ScalarDeletingDestructor(void* self, std::uint32_t flags, const sysTimeManagerDependencies& deps) {
    Write32(self, 0x00, deps.vtable00EBA01C);
    if (flags & 1) Free(deps.threadSlots(deps.context), self);
    return self;
}

void sysTimeManager::Reset(void* self, const sysTimeManagerDependencies& deps) {
    CopyBits(self, 0x08, *deps.global010C0300);
    CopyBits(self, 0x0C, *deps.constant00E86A68);
    Write32(self, 0x14, 0);
    Write32(self, 0x10, 0);
    Write8(self, 0x30, 1);
    Write32(self, 0x28, 0);
    CopyBits(self, 0x4C, *deps.constant00E93650);
}

void sysTimeManager::Update(void* self, float seconds, const sysTimeManagerDependencies& deps) {
    const std::uint64_t now = deps.ticks005AFB70();
    const std::uint64_t last = Read32(self, 0x38) | static_cast<std::uint64_t>(Read32(self, 0x3C)) << 32;
    const std::int64_t delta = static_cast<std::int64_t>(now - last);
    const float rate = Single(self, 0x4C);
    ElapsedSeconds(delta, *deps.global018A85D8, Single(self, 0x54));
    Multiply(Single(self, 0x58), rate, Single(self, 0x54));
    if (!(seconds >= *deps.constant00E93B54)) seconds = Single(self, 0x54);
    bool accumulate = Read8(self, 0x40) != 0;
    Single(self, 0x50) = seconds;
    Multiply(Single(self, 0x08), rate, seconds);

    const std::uint64_t restart = deps.ticks005AFB70();
    const float one = *deps.constant00E93650;
    Write32(self, 0x38, static_cast<std::uint32_t>(restart));
    Write32(self, 0x3C, static_cast<std::uint32_t>(restart >> 32));

    if (Read8(self, 0x30) == 0) {
        const float total = Single(self, 0x14);
        Single(self, 0x10) = total;
        if (Read8(self, 0x32) == 0 && Read32(self, 0x34) == 0) {
            if (Read8(self, 0x40) == 0) Add(Single(self, 0x14), Single(self, 0x08), total);
            const float fixed = Single(self, 0x1C);
            if (fixed != *deps.constant00E93B54) {
                if (fixed > Single(self, 0x08)) {
                    Write32(self, 0x2C, 1);
                } else {
                    float scaled;
                    Multiply(scaled, Single(self, 0x4C), fixed);
                    Single(self, 0x50) = fixed;
                    Single(self, 0x08) = scaled;
                }
            }
        } else {
            const float fixed = Single(self, 0x1C);
            float scaled;
            Multiply(scaled, Single(self, 0x4C), fixed);
            Single(self, 0x08) = scaled;
            Single(self, 0x50) = fixed;
            Add(Single(self, 0x14), scaled, total);
            accumulate = false;
        }
    } else {
        if (Read8(self, 0x40) == 0) Add(Single(self, 0x14), Single(self, 0x08), Single(self, 0x14));
        if (Read32(self, 0x34) == 0) {
            float first = Single(self, 0x1C);
            if (first == *deps.constant00E93B54) Divide(first, one, Single(self, 0x18));
            Single(self, 0x08) = first;
        } else {
            CopyX87(Single(self, 0x1C), Single(self, 0x08));
        }
        Write8(self, 0x30, 0);
        CopyX87(Single(self, 0x08), Single(self, 0x50));
    }

    Write32(self, 0x28, Read32(self, 0x28) + 1);
    const float step = Single(self, 0x08);
    const float minimum = Single(self, 0x24);
    const float maximum = Single(self, 0x20);
    float clamped = maximum;
    if (minimum > step) clamped = minimum;
    else if (!(step > maximum)) clamped = step;
    const float raw = Single(self, 0x50);
    Single(self, 0x08) = clamped;
    // Se elige qué copiar en vez de calcular un mínimo: MINSS no conserva un denormal con DAZ.
    const float* bounded = &raw;
    if (minimum > raw) bounded = &minimum;
    else if (raw > maximum) bounded = &maximum;
    CopyBits(self, 0x50, *bounded);
    if (accumulate) Add(Single(self, 0x14), Single(self, 0x14), clamped);
    Divide(Single(self, 0x0C), one, clamped);
}

void* sysTimeManager::ConstructStaticInstance(const sysTimeManagerDependencies& deps) {
    void* const self = deps.global019A5AB8;
    CopyBits(self, 0x08, *deps.global010C0300);
    CopyBits(self, 0x1C, *deps.global010C0300);
    CopyBits(self, 0x20, *deps.constant00E7DE90);
    CopyBits(self, 0x24, *deps.constant00E776D8);
    Write32(self, 0x00, deps.vtable00EBA01C);
    CopyBits(self, 0x0C, *deps.constant00E86A68);
    Write32(self, 0x10, 0);
    CopyBits(self, 0x18, *deps.constant00E86A68);
    Write32(self, 0x28, 0);
    Write32(self, 0x2C, 1);
    Write8(self, 0x30, 1);
    Write8(self, 0x31, 0);
    Write8(self, 0x32, 0);
    Write32(self, 0x34, 0);
    deps.construct005AFDC0(static_cast<std::uint8_t*>(self) + 0x38);
    Write32(self, 0x48, 0);
    CopyBits(self, 0x4C, *deps.constant00E93650);
    Write8(self, 0x40, 0);
    Write8(self, 0x41, 0);
    Write32(self, 0x44, 0);
    CopyBits(self, 0x50, *deps.global010C0300);
    CopyBits(self, 0x54, *deps.global010C0300);
    CopyBits(self, 0x58, *deps.global010C0300);
    return self;
}
} }
