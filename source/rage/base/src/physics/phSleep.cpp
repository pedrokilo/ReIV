#include "phSleep.h"
#include "core/GameAbi.h"
#include "core/X87.h"
#include <cstring>

namespace reiv { namespace rage {
using namespace abi;

void* phSleep::DeletingDestructor(void* self, std::uint32_t flags, const phSleepDependencies& deps) {
    if (flags & 2) {
        // Vector: el número de elementos está justo antes del primero.
        unsigned char* const block = static_cast<unsigned char*>(self) - 4;
        deps.call00401240(deps.context, self, 0x2C, Read32(block, 0), deps.destructor006975C0);
        if ((flags & 1) && block) Free(deps.threadSlots(deps.context), block);
        return block;
    }
    Write32(self, 0x00, deps.vtable00EBBCE0);
    if (flags & 1) Free(deps.threadSlots(deps.context), self);
    return self;
}

void phSleep::Destructor(void* self, const phSleepDependencies& deps) { Write32(self, 0x00, deps.vtable00EBBCE0); }

void phSleep::DefaultConstructor(void* self, const phSleepDependencies& deps) {
    Write32(self, 0x00, deps.vtable00EBBCE0);
    Write32(self, 0x04, *deps.global00FD2858);  // m_fMinVelocity
    Write32(self, 0x08, *deps.global00FD285C);
    Write32(self, 0x0C, *deps.global010BF564);
    Write32(self, 0x10, 0xF);
    Write32(self, 0x14, 0x14);
    Write32(self, 0x1C, 0);
}

void* phSleep::Constructor(void* self, std::uint32_t pointer, const phSleepDependencies& deps) {
    DefaultConstructor(self, deps);
    Write32(self, 0x1C, pointer);
    if (pointer) {
        Write32(self, 0x20, 0xD);
        Write32(self, 0x24, 0x12);
        Write8(self, 0x28, 0);
        // Llamada virtual a la ranura 1, leída de la vtable; __fastcall con un argumento es thiscall.
        reinterpret_cast<void(__fastcall*)(void*)>(const_cast<void*>(*deps.slot1Entry00EBBCE4))(self);
    }
    return self;
}

void phSleep::Slot1(void* self) { Write32(self, 0x18, 1); }

bool phSleep::Slot2(const void* self, const float& first, const float& second, const phSleepDependencies& deps) {
    // El original carga ambos argumentos con FLD (silencia los NaN señalizadores).
    const float quietSecond = core::x87::Load(second);
    const float quietFirst = core::x87::Load(first);
    std::uint32_t firstBits, secondBits;
    std::memcpy(&firstBits, &quietFirst, 4);
    std::memcpy(&secondBits, &quietSecond, 4);
    // 0x0069AEA0 escribe las cinco salidas antes de leerlas.
    float out1 = 0, out2 = 0, out3 = 0, out4 = 0, out5 = 0;
    deps.call0069AEA0(deps.context, const_cast<void*>(self), &out1, firstBits, secondBits, &out2, &out3, &out4, &out5);
    const float* const fields = static_cast<const float*>(self);
    // Con NaN ninguna comparación es cierta, como COMISS + JA.
    if (out2 > fields[0x08 / 4]) return false;
    if (out1 > fields[0x04 / 4]) return false;
    if (out3 > fields[0x08 / 4]) return false;
    if (out4 > fields[0x04 / 4]) return false;
    return !(out5 > fields[0x0C / 4]);
}
} }
