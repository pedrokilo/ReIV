#include "CBaseDC.h"
#include <cstring>

namespace reiv { namespace game {

namespace {
std::uint32_t Load32(const unsigned char* address) {
    std::uint32_t value;
    std::memcpy(&value, address, sizeof value);
    return value;
}
void Store32(unsigned char* address, std::uint32_t value) { std::memcpy(address, &value, sizeof value); }

std::int32_t CallGetSize(CBaseDC* object) {
    using GetSize = std::int32_t(__thiscall*)(CBaseDC*);
    // The vtable is reloaded on every call, as in the original.
    return reinterpret_cast<const GetSize*>(object->m_vtable)[2](object);
}
}

// 0x00404E90
void CBaseDC::Add() {
    const std::int32_t remainder = CallGetSize(this) % 16;
    const std::int32_t padding = (16 - remainder) % 16;
    const std::uint32_t size = static_cast<std::uint32_t>(CallGetSize(this));
    const std::int32_t units = static_cast<std::int32_t>(size + static_cast<std::uint32_t>(padding)) / 16;
    m_header ^= ((static_cast<std::uint32_t>(units) << 14) ^ m_header) & 0x01FFC000u;
}

// 0x005FDCD0
bool CBaseDC::ReturnFalse() { return false; }

// 0x007BDD80
void* CBaseDC::OperatorNew(std::uint32_t size, std::uint32_t argument, const DrawCommandDependencies& dependencies) {
    unsigned char* const arena = dependencies.arena;
    const std::uint32_t padding = (0u - size) & 0xFu;
    dependencies.reserve(arena, padding + size, argument);

    std::uint32_t index = Load32(arena + 0x14);
    std::uint32_t offset = Load32(arena + 0x1C);
    std::uint32_t result = Load32(arena + index * 4u) + offset;
    offset += padding + size;
    Store32(arena + 0x1C, offset);
    if (offset >= 0x180000u) {
        Store32(arena + 0x1C, 0);
        arena[8u + index] = 1;
        index = Load32(arena + 0x14);
        result = Load32(arena + index * 4u) + Load32(arena + 0x1C);
    }
    return reinterpret_cast<void*>(result);
}

} }
