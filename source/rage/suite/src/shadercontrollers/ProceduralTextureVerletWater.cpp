#include "ProceduralTextureVerletWater.h"
#include "core/X87.h"
#include <cstddef>
#include <cstring>
#include <initializer_list>

namespace reiv { namespace rage {
namespace {
using u8 = unsigned char;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
u8* At(void* base, std::ptrdiff_t offset) { return static_cast<u8*>(base) + offset; }
template <class T> T Get(void* base, std::ptrdiff_t offset) { T v; std::memcpy(&v, At(base, offset), sizeof v); return v; }
template <class T> void Set(void* base, std::ptrdiff_t offset, T v) { std::memcpy(At(base, offset), &v, sizeof v); }
void* Ptr(void* base, std::ptrdiff_t offset) { return Get<void*>(base, offset); }
u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
void* Virtual(void* object, std::ptrdiff_t offset) { return Ptr(Ptr(object, 0), offset); }
void DeletingDestroy(void* object) {
    reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(Virtual(object, 0))(object, nullptr, 1);
}
void* Allocator(const ProceduralTextureVerletWaterDependencies& deps) {
    return Ptr(deps.threadSlots(deps.context)[0], 8);
}
void Free(void* memory, const ProceduralTextureVerletWaterDependencies& deps) {
    void* const allocator = Allocator(deps);
    reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(Virtual(allocator, 0x0C))(allocator, nullptr, memory);
}
// Reserva y enlaza consigo mismo el nodo de +8.
void* Allocate(u32 size, const ProceduralTextureVerletWaterDependencies& deps) {
    void* const allocator = Allocator(deps);
    void* const memory = reinterpret_cast<void*(__fastcall*)(void*, void*, u32, u32, u32)>(
        Virtual(allocator, 8))(allocator, nullptr, size, 0x10, 0);
    if (memory) {
        Set<u32>(memory, 8, U(memory) + 8);
        Set<u32>(memory, 0x0C, U(memory) + 8);
    }
    return memory;
}
// Elemento de la tabla de +0x14; el índice es con signo.
u32 Entry14(void* self, std::int32_t index, std::ptrdiff_t bias) { return Get<u32>(Ptr(self, 0x14), index * 4 + bias); }
std::int32_t Index(void* self) { return Get<std::int32_t>(self, 0x2C); }
void UpdateRing(void* self) {
    const u32 previous = Entry14(self, static_cast<std::int32_t>(Get<u32>(self, 0x2C) - 1) % 3, 8);
    Set<u32>(Ptr(self, 0x84), 0x1C, previous);
    const u32 current = Entry14(self, Index(self) % 3, 8);
    Set<u32>(Ptr(self, 0x84), 0x20, current);
}
// Destruye los elementos no nulos y deja la cuenta de 16 bits a cero.
void DeleteAll(void* self, std::ptrdiff_t array, std::ptrdiff_t count) {
    for (std::int32_t i = 0; i < Get<u16>(self, count); ++i) {
        void* const item = Ptr(Ptr(self, array), i * 4);
        if (item) DeletingDestroy(item);
    }
    Set<u16>(self, count, 0);
}
void FreeArray(void* self, std::ptrdiff_t array, std::ptrdiff_t capacity,
    const ProceduralTextureVerletWaterDependencies& deps) {
    if (Get<u16>(self, capacity) && Ptr(self, array)) Free(Ptr(self, array), deps);
}
}

void* ProceduralTextureVerletWater::Construct(void* self, const Deps& deps) {
    for (std::ptrdiff_t array = 4; array <= 0x1C; array += 8) {
        Set<u32>(self, array, 0);
        Set<u16>(self, array + 4, 0);
        Set<u16>(self, array + 6, 0);
    }
    Set<u32>(self, 0x34, *deps.global00DCE034);
    Set<u32>(self, 0x3C, *deps.global01084450);
    Set<u32>(self, 0x28, 0);
    Set<u32>(self, 0x38, 0);
    Set<u8>(self, 0x24, 0);
    Set<u32>(self, 0, deps.vtable00EB807C);
    Set<u32>(self, 0x2C, 2);
    Set<u8>(self, 0x30, 0);
    Set<u32>(self, 0x84, 0);
    Set<u32>(self, 0x88, 0);
    // Dos delegados de 16 bytes; el original copia +4 del primero desde pila sin inicializar.
    Set<u32>(self, 0x90, deps.function00549100);
    Set<u32>(self, 0x98, 0);
    Set<u32>(self, 0x9C, deps.function0054B230);
    Set<u32>(self, 0xA0, deps.function00549100);
    Set<u32>(self, 0xA8, 0);
    Set<u32>(self, 0xAC, deps.function0054B240);
    for (std::ptrdiff_t offset : { 0x40, 0x44, 0x48, 0x54, 0x70, 0x78 }) Set<u32>(self, offset, 0);
    const u32 value34 = Get<u32>(self, 0x34);
    Set<u32>(self, 0x4C, value34);
    const float stored = core::x87::Load(*reinterpret_cast<const float*>(At(self, 0x34)));
    Set<float>(self, 0x50, stored);
    Set<u32>(self, 0x58, value34);
    Set<u32>(self, 0x5C, value34);
    Set<u32>(self, 0x60, *deps.global00E03490);
    Set<u32>(self, 0x64, *deps.global00E03490);
    Set<u32>(self, 0x74, *deps.global00E93650);
    Set<u32>(self, 0x7C, *deps.global00EBE13C);
    Set<u32>(self, 0x80, *deps.global00EBDFE4);
    return self;
}

void ProceduralTextureVerletWater::Destruct(void* self, const Deps& deps) {
    void* object = Ptr(self, 0x84);
    Set<u32>(self, 0, deps.vtable00EB807C);
    if (object) {
        DeletingDestroy(object);
        Set<u32>(self, 0x84, 0);
    }
    object = Ptr(self, 0x88);
    if (object) {
        DeletingDestroy(object);
        Set<u32>(self, 0x88, 0);
    }
    ParentDestruct(self, deps);
}

void* ProceduralTextureVerletWater::ScalarDeletingDestructor(void* self, std::uint32_t flags, const Deps& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Free(self, deps);
    return self;
}

void ProceduralTextureVerletWater::Slot1(void* self, const Deps& deps) {
    void* object = Allocate(0x28, deps);
    if (object) {
        Set<u32>(object, 0, deps.vtable00EB7FFC);
        Set<u32>(object, 0x10, 0x100);
        Set<u32>(object, 0x14, 0x100);
        Set<u32>(object, 0x18, 0);
        Set<u32>(object, 0x1C, 0);
        Set<u32>(object, 0x20, 0);
        Set<u8>(object, 0x24, 1);
    }
    Set<void*>(self, 0x84, object);
    void* target = nullptr;
    // +0x84 se relee antes de la llamada virtual, como en el original.
    {
        void* name = Ptr(Ptr(Ptr(self, 0x0C), 0), 0xC8);
        *static_cast<u8*>(Ptr(name, 0x10)) = 0;
        if (Get<u32>(name, 0x14) != U(name) + 0x10) name = Ptr(name, 0);
        void* const device = *deps.global018A8630;
        target = Ptr(self, 0x84);
        const u32 texture = reinterpret_cast<u32(__fastcall*)(void*, void*, void*, u32)>(
            Virtual(device, 0x0C))(device, nullptr, name, 0);
        Set<u32>(target, 0x18, texture);
    }
    UpdateRing(self);
    deps.register0054AEE0(Ptr(self, 0x84), *deps.global019AC988);
    u32 value = Get<u32>(Ptr(self, 0x1C), 0);
    deps.call00548C70(*deps.global019AC988, value);

    object = Allocate(0x18, deps);
    if (object) {
        Set<u32>(object, 0, deps.vtable00EB801C);
        Set<u32>(object, 0x10, 0);
        Set<u8>(object, 0x14, 1);
    }
    Set<void*>(self, 0x88, object);
    {
        void* name = Ptr(Ptr(Ptr(self, 0x0C), 4), 0xC8);
        *static_cast<u8*>(Ptr(name, 0x10)) = 0;
        if (Get<u32>(name, 0x14) != U(name) + 0x10) name = Ptr(name, 0);
        void* const device = *deps.global018A8630;
        target = Ptr(self, 0x88);
        const u32 texture = reinterpret_cast<u32(__fastcall*)(void*, void*, void*, u32)>(
            Virtual(device, 0x0C))(device, nullptr, name, 0);
        Set<u32>(target, 0x10, texture);
    }
    deps.register0054AF90(Ptr(self, 0x88), *deps.global019AC988);
    value = Get<u32>(Ptr(self, 0x1C), 4);
    deps.call00548C70(*deps.global019AC988, value);

    object = Allocate(0x24, deps);
    if (object) {
        Set<u32>(object, 0x10, 0);
        Set<u32>(object, 0, deps.vtable00EB803C);
        Set<u32>(object, 0x14, *deps.global00E91DB4);
        Set<u32>(object, 0x18, 0);
        Set<u32>(object, 0x1C, 0);
        Set<u8>(object, 0x20, 1);
    }
    void* const table = Ptr(self, 0x14);
    const u32 global = *deps.global019AC988;
    Set<void*>(self, 0x8C, object);
    Set<u32>(object, 0x18, Get<u32>(table, 4));
    const u32 entry = Entry14(self, Index(self), 0);
    Set<u32>(Ptr(self, 0x8C), 0x1C, entry);
    deps.register0054B040(Ptr(self, 0x8C), global);
}

bool ProceduralTextureVerletWater::Slot2(void* self, const Deps& deps) {
    // +4 no lo calcula el original (pila sin inicializar).
    const u32 candidate[4] = { deps.function00549100, 0, 0, deps.function0054B230 };
    void* const delegate = At(self, 0x90);
    if (!deps.compare005AFA50(delegate, candidate))
        reinterpret_cast<void(__cdecl*)(void*, void*)>(Ptr(delegate, 0x0C))(delegate, self);
    ParentLoad(self, deps);
    return true;
}

void ProceduralTextureVerletWater::Slot3(void* self) {
    void* const object = Ptr(self, 0x8C);
    const float value = core::x87::Load(*reinterpret_cast<const float*>(At(self, 0x28)));
    Set<float>(object, 0x10, value);
    const u32 entry = Entry14(self, Index(self), 0);
    Set<u32>(Ptr(self, 0x8C), 0x1C, entry);
    UpdateRing(self);
}

void ProceduralTextureVerletWater::Slot4(void* self, const Deps& deps) { deps.render00549B60(self); }

std::uint32_t ProceduralTextureVerletWater::Slot5(const Deps& deps) { return *deps.global018A8454; }

void ProceduralTextureVerletWater::ParentDestruct(void* self, const Deps& deps) {
    Set<u32>(self, 0, deps.vtable00EB7FE0);
    DeleteAll(self, 0x04, 0x08);
    for (std::int32_t i = 0; i < Get<u16>(self, 0x18); ++i) {  // sin comprobación de nulo
        void* const item = Ptr(Ptr(self, 0x14), i * 4);
        const u16 references = Get<u16>(item, 0x0A);
        if (!references) continue;
        const u8 type = Get<u8>(item, 8);
        const u16 remaining = static_cast<u16>(references - 1);
        Set<u16>(item, 0x0A, remaining);
        if (!remaining && (type == 2 || type == 4)) DeletingDestroy(item);
    }
    Set<u16>(self, 0x18, 0);
    DeleteAll(self, 0x0C, 0x10);
    DeleteAll(self, 0x1C, 0x20);
    FreeArray(self, 0x1C, 0x22, deps);
    FreeArray(self, 0x14, 0x1A, deps);
    FreeArray(self, 0x0C, 0x12, deps);
    FreeArray(self, 0x04, 0x0A, deps);
    Set<u32>(self, 0, deps.vtable00D52950);
}

void ProceduralTextureVerletWater::ParentLoad(void* self, const Deps& deps) {
    for (std::int32_t i = 0; i < Get<u16>(self, 0x08); ++i)
        deps.load00575E60(Ptr(Ptr(self, 0x04), i * 4), nullptr, self);
    for (std::int32_t i = 0; i < Get<u16>(self, 0x10); ++i)
        deps.load00575FD0(Ptr(Ptr(self, 0x0C), i * 4), self);
    reinterpret_cast<void(__fastcall*)(void*)>(Virtual(self, 4))(self);
    Set<u8>(self, 0x24, 1);
}
} }
