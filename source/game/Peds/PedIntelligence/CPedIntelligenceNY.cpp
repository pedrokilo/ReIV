#include "CPedIntelligenceNY.h"
#include "core/GameAbi.h"

namespace reiv { namespace game {
using namespace abi;

static void* At(void* self, std::uint32_t offset) { return static_cast<char*>(self) + offset; }

// Padre. +0x40 es el CPed dueño y +0x44 su gestor de tareas (layouts.csv).
void* CPedIntelligence::Construct(void* self, void* owner, const CPedIntelligenceDependencies& deps) {
    Write32(self, 0, deps.vtable00D81CE8);
    deps.construct009C2DD0(At(self, 0x10));
    Write32(self, 0x40, Address(owner));
    deps.construct009E55A0(At(self, 0x44), nullptr, owner);
    deps.construct00AA7A90(At(self, 0x84), nullptr, owner);
    const std::uint32_t valueE0 = *deps.global00D50960;
    Write32(self, 0xE0, valueE0);
    Write32(self, 0xE4, valueE0);
    const std::uint32_t valueEC = *deps.global00D7817C;
    Write32(self, 0xD0, 0xFFFFFFFFu);
    Write32(self, 0xD4, 0);
    Write32(self, 0xD8, 0x0C);
    Write32(self, 0xDC, 7);
    Write32(self, 0xE8, 3);
    Write32(self, 0xEC, valueEC);
    Write8(self, 0xF0, 0);
    Write8(self, 0xF1, 0);
    deps.construct00A52920(At(self, 0xF4));
    deps.construct00A52960(At(self, 0x150));
    deps.construct00A50CA0(At(self, 0x1AC), nullptr, 5);
    Write32(self, 0x1AC, deps.vtable00D81CD8);
    Write8(self, 0x208, 0);
    Write8(self, 0x215, 0);
    Write8(self, 0x21E, 0);
    Write32(self, 0x20C, *deps.global011DDE74);
    Write32(self, 0x210, 0);
    Write8(self, 0x214, 1);
    Write8(self, 0x220, 0);
    deps.construct00A50C80(At(self, 0x230));
    deps.construct0089DEB0(At(self, 0x250), nullptr, 0x0B);
    deps.register0089DED0(At(self, 0x250));
    const std::uint32_t value = *deps.global00D81CE0;
    Write32(self, 0x288, value);
    Write32(self, 0x25C, 0);
    Write32(self, 0x260, deps.callback00C88280);
    Write32(self, 0x264, 0);
    Write32(self, 0x268, 0);
    Write32(self, 0x280, 0);
    Write32(self, 0x284, 0);
    Write32(self, 0x28C, *deps.global011DDE74);
    Write32(self, 0x290, value);
    Write32(self, 0x294, value);
    Write32(self, 0x298, value);
    Write32(self, 0x2A0, 0);
    Write32(self, 0x2B0, value);
    Write32(self, 0x2B4, value);
    Write32(self, 0x2B8, value);
    Write32(self, 0x2CC, Read32(self, 0x2CC) & ~1u);
    Write32(self, 0x2C0, 0);
    Write32(self, 0x2C4, 0);
    Write8(self, 0x2C8, 0);
    deps.construct009A44A0(At(self, 0x2E0));
    const std::uint32_t type = Read32(Pointer(Read32(owner, 0x21C)), 0x12C);
    if (type - 3u <= 0x0Bu) {
        Write32(self, 0xE4, *deps.global00D81C60);
        Write32(self, 0xE0, *deps.global00D81C60);
    }
    Write32(self, 0x2D0, 0);
    Write32(self, 0x2D4, 0);
    Write32(self, 0x2D8, 0);
    return self;
}

void CPedIntelligence::Destruct(void* self, const CPedIntelligenceDependencies& deps) {
    void* const object = Pointer(Read32(self, 0x25C));
    Write32(self, 0, deps.vtable00D81CE8);
    if (object) {
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(Slot(object, 0))(object, nullptr, 1);
        Write32(self, 0x25C, 0);
    }
    deps.destruct009A69C0(At(self, 0x2E0));
    deps.unregister0089DF30(At(self, 0x250));
    deps.destruct008A5690(At(self, 0x250));
    Write32(self, 0x1AC, deps.vtable00D81CD8);
    deps.destruct00A52900(At(self, 0x1AC));
    deps.destruct00A52980(At(self, 0x150));
    deps.destruct00A52940(At(self, 0xF4));
    deps.destruct00AA80C0(At(self, 0x84));
    deps.destruct009E55E0(At(self, 0x44));
    deps.destruct009C3660(At(self, 0x10));
}

void* CPedIntelligenceNY::Construct(void* self, void* owner, const CPedIntelligenceNYDependencies& deps) {
    deps.parentConstruct009C3F40(self, nullptr, owner);
    Write32(self, 0, deps.vtable00E9F3DC);
    deps.construct00A6DD10(At(self, 0x2F0), nullptr, owner);
    Write32(self, 0x2F0, deps.vtable00E9F274);
    deps.construct00A53980(At(self, 0x330));
    Write32(self, 0x330, deps.vtable00E9F3C8);
    return self;
}

// Devuelve el elemento al pool: marca su byte como libre (bit 7), baja el primer libre y el contador.
static void PoolRelease(void* pool, const void* element) {
    const std::int32_t index = static_cast<std::int32_t>(Address(element) - Read32(pool, 0))
                             / static_cast<std::int32_t>(Read32(pool, 0x0C));
    void* const flag = Pointer(Read32(pool, 4) + static_cast<std::uint32_t>(index));
    Write8(flag, 0, static_cast<std::uint8_t>(Read8(flag, 0) | 0x80));
    if (index < static_cast<std::int32_t>(Read32(pool, 0x10))) Write32(pool, 0x10, static_cast<std::uint32_t>(index));
    Write32(pool, 0x14, Read32(pool, 0x14) - 1u);
}

void* CPedIntelligenceNY::ScalarDeletingDestructor(void* self, std::uint32_t flags, const CPedIntelligenceNYDependencies& deps) {
    Write32(self, 0, deps.vtable00E9F3DC);
    Write32(self, 0x330, deps.vtable00E9F3C8);
    deps.destruct00A53AD0(At(self, 0x330));
    Write32(self, 0x2F0, deps.vtable00E9F274);
    deps.destruct00A6DD90(At(self, 0x2F0));
    deps.parentDestruct009C4160(self);
    if (flags & 1) PoolRelease(*deps.pool018A82B0, self);
    return self;
}

void* CPedIntelligenceNY::GetField330(void* self) { return At(self, 0x330); }
void* CPedIntelligenceNY::GetField2F0(void* self) { return At(self, 0x2F0); }

// El tipo del evento sale de su ranura virtual 3.
std::uint32_t CPedIntelligenceNY::Slot3(void*, void* event, const CPedIntelligenceNYDependencies& deps) {
    const std::uint32_t type = reinterpret_cast<std::uint32_t(__fastcall*)(void*)>(Slot(event, 3))(event);
    void* const pool = *deps.global01618014;
    void* const object = deps.allocate00439CB0(pool);
    if (!object) return 0;
    if (type < 0x70 || type > 0x72) return deps.construct009A02C0(object);
    const std::uint32_t flag = type == 0x70 ? 1 : 0;
    const std::uint32_t c = Read32(event, 0x18), b = Read32(event, 0x14), a = Read32(event, 0x1C);
    return deps.construct009A0BF0(object, nullptr, a, b, c, flag);
}

// El tipo del evento se lee de +4.
std::uint32_t CPedIntelligenceNY::Slot4(void*, void* event, const CPedIntelligenceNYDependencies& deps) {
    const std::uint32_t type = Read32(event, 4);
    if (type < 0x70 || type > 0x72) return 0;
    void* const object = deps.allocate00439CB0(*deps.global0164B01C);
    if (!object) return 0;
    if (type == 0x72) return deps.construct0044B2A0(object);
    const std::uint32_t b = Read32(event, 0x20), a = Read32(event, 0x1C);
    return type == 0x71 ? deps.construct0044A4D0(object, a, b) : deps.construct00449B60(object, a, b);
}

std::uint32_t CPedIntelligenceNY::Slot5(void*, void* argument, const CPedIntelligenceNYDependencies& deps) {
    const float radius = *deps.constant00E86A64;
    void* const position = Pointer(Read32(argument, 0x20) + 0x30);
    return deps.query00449A50(position, radius, argument, argument, 0);
}

// El original deja 0 o 1 en todo EAX por los dos caminos.
std::uint32_t CPedIntelligenceNY::Slot6(void*, void* argument, void* ped, const CPedIntelligenceNYDependencies& deps) {
    if (Read8(ped, 0x26C) & 1) {
        void* const intelligence = Pointer(Read32(ped, 0x224));
        if (!deps.find00426850(At(intelligence, 0x44), nullptr, 0x116)) return 1;
    }
    return deps.test009EBF50(Pointer(Read32(argument, 0x78)), nullptr, 0x12B) != 0;
}
} }
