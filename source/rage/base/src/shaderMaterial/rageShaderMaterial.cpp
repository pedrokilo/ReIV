#include "rageShaderMaterial.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
// Igual que abi::Free, pero conserva EAX.
std::uint32_t Release(const rageShaderMaterialDependencies& deps, std::uint32_t memory) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(Slot(allocator, 3))(allocator, nullptr, memory);
}
// Destructor virtual (ranura 0) con el bit de liberación.
void Delete(std::uint32_t object) {
    void* const pointer = Pointer(object);
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(pointer, 0))(pointer, nullptr, 1);
}
// Destruye cada elemento y anula su entrada. El array y la cuenta se releen tras cada llamada.
void DeleteElements(void* self, std::size_t array, std::size_t count) {
    if (!Read16(self, count)) return;
    std::uint32_t i = 0;
    do {
        const std::uint32_t element = Read32(Pointer(Read32(self, array)), i * 4);
        if (element) Delete(element);
        Write32(Pointer(Read32(self, array)), i * 4, 0);
        ++i;
    } while (i < Read16(self, count));
}
}  // namespace

std::uint32_t rageShaderMaterial::Reset(void* self, const rageShaderMaterialDependencies& deps) {
    const std::uint32_t field_10 = Read32(self, 0x10);
    Write8(self, 4, 0);
    if (field_10) { Release(deps, field_10); Write32(self, 0x10, 0); }

    const std::uint32_t field_14 = Read32(self, 0x14);
    if (field_14) { Release(deps, field_14); Write32(self, 0x14, 0); }

    const std::uint32_t field_1C = Read32(self, 0x1C);
    if (field_1C) {
        Delete(field_1C);
        Write32(self, 0x1C, 0);
        Write32(self, 0x18, 0);
    }

    // Cada copia se hace antes de liberar la cadena anterior.
    const std::uint32_t first = deps.duplicate0051F940(deps.string00E051E8);
    const std::uint32_t field_20 = Read32(self, 0x20);
    if (field_20) Release(deps, field_20);
    Write32(self, 0x20, first);

    const std::uint32_t second = deps.duplicate0051F940(deps.string00E051F8);
    const std::uint32_t field_24 = Read32(self, 0x24);
    if (field_24) Release(deps, field_24);
    Write32(self, 0x24, second);
    Write32(self, 0x28, 0);

    const std::uint32_t field_2C = Read32(self, 0x2C);
    if (field_2C) Release(deps, field_2C);
    Write32(self, 0x2C, 0);
    Write16(self, 0x30, 0);
    Write16(self, 0x32, 0);

    DeleteElements(self, 0x38, 0x3C);
    const std::uint32_t field_38 = Read32(self, 0x38);
    if (field_38) Release(deps, field_38);
    Write32(self, 0x38, 0);
    Write16(self, 0x3C, 0);
    Write16(self, 0x3E, 0);

    DeleteElements(self, 0x40, 0x44);
    std::uint32_t result = Read32(self, 0x40);
    if (result) result = Release(deps, result);
    Write32(self, 0x40, 0);
    Write16(self, 0x44, 0);
    Write16(self, 0x46, 0);
    return result;
}

std::uint32_t rageShaderMaterial::ReleaseBuffers(void* self, const rageShaderMaterialDependencies& deps) {
    // Ningún campo se anula.
    if (Read16(self, 0x46)) {
        const std::uint32_t field_40 = Read32(self, 0x40);
        if (field_40) Release(deps, field_40);
    }
    if (Read16(self, 0x3E)) {
        const std::uint32_t field_38 = Read32(self, 0x38);
        if (field_38) Release(deps, field_38);
    }
    const std::uint32_t field_34 = Read32(self, 0x34);
    if (field_34) Release(deps, field_34);
    if (Read16(self, 0x32)) {
        const std::uint32_t field_2C = Read32(self, 0x2C);
        if (field_2C) Release(deps, field_2C);
    }

    std::uint32_t result = Read32(self, 0x24);
    if (result) result = Release(deps, result);
    const std::uint32_t field_20 = Read32(self, 0x20);
    if (field_20) result = Release(deps, field_20);
    return result;
}

std::uint32_t rageShaderMaterial::Destruct(void* self, const rageShaderMaterialDependencies& deps) {
    Write32(self, 0, deps.vtable00EBB514);
    Reset(self, deps);
    return ReleaseBuffers(self, deps);
}

void* rageShaderMaterial::DeletingDestructor(void* self, std::uint32_t flags,
                                             const rageShaderMaterialDependencies& deps) {
    Destruct(self, deps);
    if ((flags & 1) && self) Release(deps, Address(self));
    return self;
}

std::uint32_t rageShaderMaterial::Slot1(const rageShaderMaterialDependencies& deps) {
    return *deps.global018A8744;
}
} }
