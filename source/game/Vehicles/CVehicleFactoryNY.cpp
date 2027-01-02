#include "CVehicleFactoryNY.h"
#include "core/GameAbi.h"

namespace reiv { namespace game {
using namespace abi;

void* CVehicleFactoryNY::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                                  const CVehicleFactoryNYDependencies& deps) {
    Write32(self, 0, deps.vtable00E9ED50);
    deps.destruct00973BE0(self);
    if (flags & 1) rage::engineMemory::Delete(self, deps.memory);
    return self;
}

void* CVehicleFactoryNY::CreateVehicle(void* self, std::uint32_t model, std::uint32_t createdBy, void* matrix,
                                       std::uint32_t bNetwork, const CVehicleFactoryNYDependencies& deps) {
    const void* const modelInfo = deps.modelInfos015F73B0[model];
    if (!modelInfo) return nullptr;
    void* vehicle = deps.create00973AF0(self, nullptr, Read32(modelInfo, 0x6C), createdBy);
    if (!vehicle) return nullptr;
    Write8(vehicle, 0xF6B, Read8(vehicle, 0xF6B) | 0x20);

    if (matrix) {
        reinterpret_cast<void(__fastcall*)(void*, void*, void*, std::uint32_t, std::uint32_t)>(
            Slot(vehicle, 1))(vehicle, nullptr, matrix, 0, 0);
    } else {
        // Identidad 3x3 y posición cero; las cuartas columnas no se tocan.
        void* const own = Pointer(Read32(vehicle, 0x20));
        const std::uint32_t one = *deps.constant00E93650;
        Write32(own, 0x00, one);
        Write32(own, 0x04, 0);
        Write32(own, 0x08, 0);
        Write32(own, 0x10, 0);
        Write32(own, 0x14, one);
        Write32(own, 0x18, 0);
        Write32(own, 0x20, 0);
        Write32(own, 0x24, 0);
        Write32(own, 0x28, one);
        Write32(own, 0x38, 0);
        Write32(own, 0x34, 0);
        Write32(own, 0x30, 0);
    }
    reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(vehicle, 0x38 / 4))(vehicle, nullptr, model);
    reinterpret_cast<void(__fastcall*)(void*)>(Slot(vehicle, 0xD8 / 4))(vehicle);

    if (static_cast<std::uint8_t>(bNetwork) && deps.query00462F90()) {
        // El original reutiliza el hueco de bNetwork: solo escribe el byte bajo.
        std::uint32_t flags = bNetwork & 0xFFFFFF00u;
        if (createdBy == 2) flags |= *deps.global018A82FD ? 0x0A : 0x08;
        // Los seis casos del switch sobre el tipo (+0x1354) son idénticos.
        const bool placed = Read32(vehicle, 0x1354) <= 5 &&
                            deps.call00443FB0(deps.object018EDB70, nullptr, vehicle, 0, flags, 0);
        if (!placed && createdBy != 2) {
            // Ranura 2 de la fábrica: DestroyVehicle.
            reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(Slot(self, 2))(self, nullptr, vehicle);
            vehicle = nullptr;
        }
    }

    if (deps.value00833900(deps.object011DC4B0) == 0.0f && vehicle &&
        deps.call009E6BD0(vehicle, nullptr, 0))
        Write8(vehicle, 0x63, 0);
    return vehicle;
}

std::uint32_t CVehicleFactoryNY::Slot3(std::uint32_t, const CVehicleFactoryNYDependencies& deps) {
    return deps.global0108E010[0];
}

std::uint32_t CVehicleFactoryNY::Slot4(std::uint32_t index, const CVehicleFactoryNYDependencies& deps) {
    return deps.global0108E010[index];
}

std::uint32_t CVehicleFactoryNY::Slot5(void* self, const char* name, std::uint32_t* a, std::uint32_t* b,
                                       const CVehicleFactoryNYDependencies& deps) {
    // Cuatro bytes (incluido el nulo), parando en la primera diferencia.
    unsigned i = 0;
    while (i < 4 && name[i] == deps.constant00E93F30[i]) ++i;
    if (i == 4) {
        *a = 6;
        *b = 1;
    }
    return deps.parse00973990(self, nullptr, name, a, b);
}
} }
