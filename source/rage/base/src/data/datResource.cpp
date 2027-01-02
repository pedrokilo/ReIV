#include "rage/base/src/data/datResource.h"

namespace reiv { namespace rage {
namespace {
// `base` es el desplazamiento de la dirección buscada en la región 0; el tamaño está en +0x0C.
std::int32_t Find(const void* map, std::uint32_t pointer, std::size_t base) {
    const std::int32_t count = abi::Read16(map, 0) + abi::Read16(map, 2);
    for (std::int32_t i = 0; i < count; ++i) {
        const std::size_t region = static_cast<std::size_t>(i) * 12u;
        const std::uint32_t start = abi::Read32(map, base + region);
        if (pointer >= start && pointer < start + abi::Read32(map, 0x0Cu + region)) return i;
    }
    return -1;
}
}  // namespace

std::int32_t datResourceMap::FindOld(const void* self, std::uint32_t pointer) { return Find(self, pointer, 4u); }
std::int32_t datResourceMap::FindNew(const void* self, std::uint32_t pointer) { return Find(self, pointer, 8u); }

void datResourceMap::FillPageMap(const void* self, void* object) {
    void* destination = abi::Pointer(abi::Read32(object, 4));
    const std::uint32_t count = abi::Read16(self, 0);  // solo la primera cuenta
    abi::Write32(destination, 0, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint32_t size = abi::Read32(self, 0x0Cu + i * 12u);
        std::uint32_t shifts = 0;
        if (static_cast<std::int32_t>(size) >= 0) {
            do {
                size = (size + size) | 1u;
                ++shifts;
            } while (static_cast<std::int32_t>(size) >= 0);
        }
        const std::uint32_t entry = (0x1Fu - shifts) | abi::Read32(self, 8u + i * 12u);
        destination = abi::Pointer(abi::Read32(object, 4));
        abi::Write32(destination, 4u + i * 4u, entry);
    }
}

std::uint32_t datResource::GetFixup(const void* self, std::uint32_t pointer, const datResourceDependencies& deps) {
    const void* const map = abi::Pointer(abi::Read32(self, 0));
    const std::int32_t index = datResourceMap::FindOld(map, pointer);
    if (index != -1) {
        const std::size_t region = static_cast<std::size_t>(index) * 12u;
        return abi::Read32(map, 8u + region) - abi::Read32(map, 4u + region);
    }
    // El original vuelve a leer el recurso activo del TLS; no usa `self`.
    void* const* const slots = deps.threadSlots(deps.context);
    const void* const active = abi::Pointer(abi::Read32(slots[0], 4));
    if (!abi::Read8(active, 0x0C)) deps.report005A8CB0(deps.data00E9EC6C, 0, 0);
    return 0;
}
} }
