#include "game/Peds/CPed.h"
#include "core/X87.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// ======================================================================
// VirtualSlots (inherited by CPlayerPed)
// ======================================================================
namespace reiv { namespace game {
namespace {
std::uint32_t Field(const void* object, std::uint32_t offset) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4);
    return value;
}
void SetField(void* object, std::uint32_t offset, std::uint32_t value) {
    std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4);
}
std::uint8_t ByteAt(const void* object, std::uint32_t offset) {
    return static_cast<const std::uint8_t*>(object)[offset];
}
std::uint8_t* PointerAt(const void* object, std::uint32_t offset) {
    return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(Field(object, offset)));
}
const float& FloatAt(const void* object, std::uint32_t offset) {
    return *reinterpret_cast<const float*>(static_cast<const std::uint8_t*>(object) + offset);
}
// Entry of the object's own vtable, read at each call as the original does.
template <class Function>
Function VirtualEntry(const void* object, std::uint32_t offset) {
    return reinterpret_cast<Function>(static_cast<std::uintptr_t>(Field(PointerAt(object, 0), offset)));
}
std::uint32_t Address(const void* pointer) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}
std::uint8_t* Pointer(std::uint32_t value) {
    return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(value));
}
std::uint16_t WordAt(const void* object, std::uint32_t offset) {
    std::uint16_t value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 2);
    return value;
}
__m128 Scalar(const void* object, std::uint32_t offset) {
    return _mm_load_ss(&FloatAt(object, offset));
}
void StoreScalar(void* object, std::uint32_t offset, __m128 value) {
    _mm_store_ss(reinterpret_cast<float*>(static_cast<std::uint8_t*>(object) + offset), value);
}
// Three or four component copy of the original: the first and fourth go through
// x87 (signaling NaNs are quieted), the others are raw bits, and the fourth is
// read after the first three stores.
void CopyBlock(void* object, const void* input, std::uint32_t offset) {
    auto* out = static_cast<std::uint8_t*>(object) + offset;
    const auto* in = static_cast<const std::uint8_t*>(input);
    const float first = core::x87::Load(*reinterpret_cast<const float*>(in));
    std::uint32_t second, third;
    std::memcpy(&second, in + 4, 4);
    std::memcpy(&third, in + 8, 4);
    std::memcpy(out, &first, 4);
    std::memcpy(out + 4, &second, 4);
    std::memcpy(out + 8, &third, 4);
    const float fourth = core::x87::Load(*reinterpret_cast<const float*>(in + 12));
    std::memcpy(out + 12, &fourth, 4);
}
// Shared head of slots 22, 24 and 25: the object returned by virtual +0xA0,
// or the one at +0x38. Null when neither exists.
const std::uint8_t* MatrixSource(void* object) {
    using Query = const std::uint8_t*(__thiscall*)(void*);
    const std::uint8_t* source = VirtualEntry<Query>(object, 0xA0)(object);
    return source ? source : PointerAt(object, 0x38);
}
}

std::uint8_t CPed::ReturnFalseSlot9() { return 0; }
std::uint8_t CPed::ReturnTrueSlot28() { return 1; }
std::uint8_t CPed::ReturnFalseSlot30() { return 0; }
void CPed::EmptySlot37() {}
void CPed::EmptySlot49() {}
std::uint32_t CPed::ReturnOneSlot66() { return 1; }
std::uint32_t CPed::GetField7C4(const void* object) { return Field(object, 0x7C4); }
std::uint32_t CPed::GetField7BC(const void* object) { return Field(object, 0x7BC); }
std::uint32_t CPed::GetField21C(const void* object) { return Field(object, 0x21C); }
std::uint32_t CPed::GetInvertedBit3Field118(const void* object) { return ~(Field(object, 0x118) >> 3) & 1u; }
void CPed::CopyBlock200(void* object, const void* input) { CopyBlock(object, input, 0x200); }

void CPed::SetFlag24Bit5AndForward(void* object, std::uint32_t argument) {
    const std::uint32_t flags = Field(object, 0x24);
    SetField(object, 0x24, flags ^ ((((argument & 0xFFu) << 5) ^ flags) & 0x20u));
    using Forward = void(__thiscall*)(void*, std::uint32_t);
    // Each pointer is read after the previous callback; the whole DWORD is forwarded.
    for (std::uint32_t offset = 0xD68; offset != 0xD78; offset += 4)
        if (std::uint8_t* child = PointerAt(object, offset))
            VirtualEntry<Forward>(child, 0x30)(child, argument);
}

void CPed::ForwardToObjects7C0(void* object, std::uint32_t argument) {
    using Forward = void(__thiscall*)(void*, std::uint32_t);
    for (std::uint32_t offset : {0x7C0u, 0x7C4u})
        if (std::uint8_t* child = PointerAt(object, offset))
            VirtualEntry<Forward>(child, 8)(child, argument);
}

float CPed::GetHeightWithOffsetFC(void* object, const PedSlotDependencies& deps) {
    if (const std::uint8_t* source = MatrixSource(object))
        return core::x87::AddUnrounded(FloatAt(PointerAt(PointerAt(source, 4), 0xC), 8), FloatAt(object, 0xFC));
    std::int16_t index;
    std::memcpy(&index, static_cast<const std::uint8_t*>(object) + 0x2E, 2);
    return core::x87::AddUnrounded(FloatAt(deps.table015F73B0[index], 0x1C), FloatAt(object, 0xFC));
}

const void* CPed::GetMatrixRow20(void* object, const PedSlotDependencies& deps) {
    if (const std::uint8_t* source = MatrixSource(object))
        return PointerAt(PointerAt(source, 4), 0xC) + 0x20;
    return deps.call009E6AF0(deps.context, object);
}

const void* CPed::GetMatrixRow10(void* object, const PedSlotDependencies& deps) {
    if (const std::uint8_t* source = MatrixSource(object))
        return PointerAt(PointerAt(source, 4), 0xC) + 0x10;
    return deps.call009E6B00(deps.context, object);
}

std::uint32_t CPed::DispatchByByte6C(void* object, const PedSlotDependencies& deps) {
    const std::uint8_t* related = PointerAt(object, 0x6C);
    if (related && ByteAt(related, 0xE))
        return deps.call008AAC50(deps.context, object);
    return deps.call00A476B0(deps.context, object);
}

void CPed::SetVectorSlot2(void* object, const void* input, std::uint8_t skipNotify, std::uint32_t argument) {
    if (std::uint8_t* matrix = PointerAt(object, 0x20)) {
        CopyBlock(matrix, input, 0x30);
    } else {
        const auto* in = static_cast<const std::uint8_t*>(input);
        const float first = core::x87::Load(FloatAt(in, 0));
        const std::uint32_t second = Field(in, 4), third = Field(in, 8);
        std::memcpy(static_cast<std::uint8_t*>(object) + 0x10, &first, 4);
        SetField(object, 0x14, second);
        SetField(object, 0x18, third);
    }
    // +0x20 is read again: the copy above may have overwritten it.
    if (Field(object, 0x20) && !skipNotify) {
        using Notify = void(__thiscall*)(void*, std::uint32_t);
        VirtualEntry<Notify>(object, 0xB4)(object, argument);
    }
}

void* CPed::GetVectorSlot59(void* object, void* output, const PedSlotDependencies& deps) {
    const void* source = deps.call009E7080(deps.context, object);
    for (std::uint32_t offset = 0; offset != 12; offset += 4) {
        if (source) {
            // Load and store one component at a time; output may overlap the source.
            const float value = core::x87::Load(FloatAt(source, 0x110 + offset));
            std::memcpy(static_cast<std::uint8_t*>(output) + offset, &value, 4);
        } else {
            SetField(output, offset, 0);
        }
    }
    return output;
}

void CPed::SyncFlagsFromObjectB40(void* object, const PedSlotDependencies& deps) {
    if (ByteAt(object, 0x26C) & 4) {
        if (const std::uint8_t* source = PointerAt(object, 0xB40)) {
            SetField(object, 0x24, Field(object, 0x24) ^ ((Field(source, 0x24) ^ Field(object, 0x24)) & 0x20000000u));
            SetField(object, 0x118, Field(object, 0x118) ^ ((Field(source, 0x118) ^ Field(object, 0x118)) & 0x80000u));
            return;
        }
    }
    deps.call00A4AF20(deps.context, object);
}

std::uint32_t CPed::ForwardSlot13(void* object, const PedSlotDependencies& deps) {
    return deps.call008A33F0(deps.context, object, 0, 1);
}

std::uint8_t CPed::RunDrawableCallsSlot16(void* object, const PedSlotDependencies& deps) {
    if (!deps.call009E7CF0(deps.context, object)) return 0;
    std::uint8_t* drawable = PointerAt(object, 0x21C);
    deps.call009E3110(deps.context, object, drawable + 0x80, drawable);
    drawable = PointerAt(object, 0x21C);
    deps.call008DB8B0(deps.context, object, drawable + 0x80, drawable);
    return 1;
}

std::uint32_t CPed::ForwardSlot17(void* object, const PedSlotDependencies& deps) {
    return deps.call009E6A80(deps.context, object);
}

std::uint32_t CPed::RefreshObject224Slot32(void* object, const PedSlotDependencies& deps) {
    deps.call00AA7D70(deps.context, PointerAt(object, 0x224) + 0x84);
    deps.call00AA7E00(deps.context, PointerAt(object, 0x224) + 0x84, 1);
    return deps.call00AA7DA0(deps.context, PointerAt(object, 0x224) + 0x84);
}

std::uint32_t CPed::ForwardSlot38(void* object, const PedSlotDependencies& deps) {
    return deps.call0089D8F0(deps.context, object, 1);
}

void CPed::ResetAndForwardSlot69(void* object, std::uint32_t argument, const PedSlotDependencies& deps) {
    const std::uint32_t kind = WordAt(object, 0x1E2) & 0xFu;
    SetField(object, 0xD58, 0);
    SetField(object, 0xD5C, 0);
    if ((kind == 8 || kind == 9 || kind == 10 || kind == 6) && !(argument & 0x10u))
        deps.call008A4730(deps.context, object, argument);
    SetField(object, 0xD60, 0xFFFFFFFFu);
    SetField(object, 0xD64, 0xFFFFFFFFu);
    deps.call00A4A320(deps.context, object, argument);
    deps.call00686AD0(deps.context, PointerAt(object, 0x7C0), 8, 0);
}

std::uint32_t CPed::DispatchRelatedSlot44(void* object, const PedSlotDependencies& deps) {
    const std::uint32_t related = Field(object, 0x38);
    if (related && related == Field(object, 0x7C4))
        return deps.call008A6910(deps.context, object, 0, 1, 0);
    return deps.call00A486E0(deps.context, object);
}

std::uint32_t CPed::ForwardSlot72(void* object, const PedSlotDependencies& deps) {
    return deps.call008A08A0(deps.context, object);
}

std::uint32_t CPed::LookupIndex48Slot7(void* object, const PedSlotDependencies& deps) {
    const std::uint32_t handle = Field(object, 0x48);
    if (static_cast<std::int32_t>(handle) <= -1) return handle;
    void* found = deps.call00A4C560(deps.context, Pointer(*deps.g0165D2E4), handle);
    *deps.g01639450 = Address(found);
    if (!found) return 0;
    return deps.call00A40220(deps.context, found, object, static_cast<std::int16_t>(WordAt(object, 0x44)));
}

std::uint32_t CPed::ReleaseIndex48Slot8(void* object, const PedSlotDependencies& deps) {
    std::uint32_t result = Field(object, 0x48);
    if (static_cast<std::int32_t>(result) > -1) {
        void* found = deps.call00A4C560(deps.context, Pointer(*deps.g0165D2E4), result);
        result = found ? deps.call00A41600(deps.context, found, object) : 0;
    }
    SetField(object, 0xB0, 0);
    SetField(object, 0xB8, 0);
    static_cast<std::uint8_t*>(object)[0x40] = 0;
    SetField(object, 0x48, 0xFFFFFFFFu);
    return result;
}

std::uint32_t CPed::TransformSlot20(void* object, void* output, const PedSlotDependencies& deps) {
    if (const std::uint8_t* source = MatrixSource(object))
        return deps.call007D6880(deps.context, object, output, PointerAt(PointerAt(source, 4), 0xC) + 0x30);
    return deps.call009E8390(deps.context, object, output);
}

float CPed::TransformAndHeightSlot23(void* object, void* output, const PedSlotDependencies& deps) {
    if (const std::uint8_t* source = MatrixSource(object)) {
        const std::uint8_t* matrix = PointerAt(PointerAt(source, 4), 0xC);
        deps.call007D6880(deps.context, object, output, matrix + 0x30);
        return core::x87::Load(FloatAt(matrix, 8));
    }
    return deps.call009E8490(deps.context, object, output);
}

std::uint32_t CPed::FilterArgumentSlot15(void* object, std::uint32_t argument, const PedSlotDependencies& deps) {
    std::uint32_t slot = argument;
    deps.call0098AA80(deps.context, argument, &slot);
    using Apply = std::uint32_t(__thiscall*)(void*, std::uint32_t);
    return VirtualEntry<Apply>(object, 0x38)(object, slot);
}

void CPed::DetachObject1BCSlot68(void* object, const PedSlotDependencies& deps) {
    auto* field = static_cast<std::uint8_t*>(object) + 0x1BC;
    if (std::uint8_t* target = PointerAt(object, 0x1BC))
        if ((Field(target, 0x28) & 0x3C0u) == 0xC0u)
            deps.call0089E0E0(deps.context, target, object);
    if (std::uint8_t* target = PointerAt(object, 0x1BC))
        deps.call009E6580(deps.context, target, field);
    const std::uint16_t none = 0xFFFF, zero = 0;
    std::memcpy(static_cast<std::uint8_t*>(object) + 0x1E0, &none, 2);
    std::memcpy(static_cast<std::uint8_t*>(object) + 0x1E2, &zero, 2);
    SetField(object, 0x1BC, 0);
}

void CPed::NotifyObject38Slot43(void* object, const PedSlotDependencies& deps) {
    using Kind = std::int32_t(__thiscall*)(void*);
    using Call = void(__thiscall*)(void*);
    using Test = std::uint32_t(__thiscall*)(void*);
    std::uint8_t* related = PointerAt(object, 0x38);
    if (!related) return;
    if (VirtualEntry<Kind>(related, 4)(related) == 3) return;
    related = PointerAt(object, 0x38);
    if (VirtualEntry<Kind>(related, 4)(related) >= 0xD) return;
    deps.call005171A0(deps.context, PointerAt(object, 0x38), PointerAt(object, 0x20));
    const auto entry = [&] { return static_cast<std::uint8_t*>(deps.call009E7080(deps.context, object)); };
    if (entry()) {
        const std::uint32_t argument = Field(object, 0x38);
        std::uint8_t* found = entry();
        deps.call0069C760(deps.context, found, argument);
        found = entry();
        VirtualEntry<Call>(found, 0xC)(found);
        found = entry();
        VirtualEntry<Call>(found, 0x28)(found);
        const std::uint8_t* matrix = entry() + 0xD0;
        found = entry();
        deps.call005D35A0(deps.context, found, matrix);
        if (Field(entry(), 0x18))
            deps.call0069AE50(deps.context, PointerAt(entry(), 0x18), 0);
    }
    const std::uint32_t flags = Field(object, 0x24);
    if (((flags >> 1) & 1u) && !(flags & 0x1Cu) && (flags & 1u)) {
        if (!VirtualEntry<Test>(object, 0xA4)(object)) return;
        deps.call00699F90(deps.context, Pointer(*deps.g01666884), Field(object, 0x38), 0, 0);
        return;
    }
    const std::uint32_t target = Field(object, 0x38);
    deps.call0069A240(deps.context, Pointer(*deps.g01666884), target, 0);
}

void CPed::CollectRelatedSlot46(void* object, std::uint32_t* array, std::int32_t* count, std::int32_t limit,
                                std::uint32_t extra, const PedSlotDependencies& deps) {
    deps.call009E7140(deps.context, object, array, count, limit, extra);
    // The output array and count may alias the object, so every access goes
    // through memory in the original order.
    const auto read = [](const void* at) { std::uint32_t x; std::memcpy(&x, at, 4); return x; };
    const auto write = [](void* at, std::uint32_t x) { std::memcpy(at, &x, 4); };
    const auto slot = [array](std::int32_t index) {
        return Pointer(Address(array) + static_cast<std::uint32_t>(index) * 4u);
    };
    if ((ByteAt(object, 0x26C) & 4) && Field(object, 0xB40)) {
        const std::int32_t size = static_cast<std::int32_t>(read(count));
        bool found = false;
        for (std::int32_t i = 0; i < size && !found; ++i)
            found = read(slot(i)) == Field(object, 0xB40);
        if (!found && size < limit) {
            write(slot(size), Field(object, 0xB40));
            write(count, read(count) + 1);
            std::uint8_t* vehicle = PointerAt(object, 0xB40);
            using Collect = void(__thiscall*)(void*, std::uint32_t*, std::int32_t*, std::int32_t, std::uint32_t);
            VirtualEntry<Collect>(vehicle, 0xB8)(vehicle, array, count, limit, 0);
            return;
        }
    }
    for (std::uint32_t i = 0; i < 4; ++i) {
        const std::int32_t size = static_cast<std::int32_t>(read(count));
        if (size >= limit) break;
        if (const std::uint32_t child = Field(object, 0xD68 + i * 4)) {
            write(slot(size), child);
            write(count, read(count) + 1);
        }
    }
}

void CPed::CheckObject7C4Slot57(void* object, std::uint32_t first, std::uint32_t second, const PedSlotDependencies& deps) {
    deps.call00A48A40(deps.context, object, first, second);
    if (second != *deps.g00F36DFC - 1u || first != Field(object, 0x7C0)) return;
    const std::uint8_t* related = PointerAt(object, 0x7C4);
    if (!related) return;
    const std::uint16_t index = WordAt(related, 8);
    if (index == 0xFFFF) return;
    const std::uint8_t* pool = Pointer(*deps.g01666880);
    if (index < WordAt(pool, 0x26) && !(PointerAt(pool, 0x70)[index * 8u + 4] & 3)) return;
    deps.call0089C2C0(deps.context, object, 0);
}

void CPed::CheckDistance7C4Slot45(void* object, std::uint32_t reset, const PedSlotDependencies& deps) {
    deps.call00A48770(deps.context, object, reset);
    const bool forced = (reset & 0xFFu) != 0;
    const std::uint32_t current = Field(object, 0x38);
    if (!(current && current == Field(object, 0x7C4))) {
        if (const std::uint8_t* related = PointerAt(object, 0x7C4)) {
            const std::uint8_t* matrix = PointerAt(object, 0x20);
            // The three subtractions run on both paths and set MXCSR flags, so
            // their results are kept even when they are not compared.
            volatile float delta[3];
            const __m128 x = _mm_sub_ss(Scalar(matrix, 0x30), Scalar(related, 0x40));
            const __m128 y = _mm_sub_ss(Scalar(matrix, 0x34), Scalar(related, 0x44));
            const __m128 z = _mm_sub_ss(Scalar(matrix, 0x38), Scalar(related, 0x48));
            delta[0] = _mm_cvtss_f32(x);
            delta[1] = _mm_cvtss_f32(y);
            delta[2] = _mm_cvtss_f32(z);
            if (!forced) {
                const float dx = delta[0], dy = delta[1], dz = delta[2];
                __m128 sum = _mm_mul_ss(_mm_load_ss(&dz), _mm_load_ss(&dz));
                sum = _mm_add_ss(sum, _mm_mul_ss(_mm_load_ss(&dx), _mm_load_ss(&dx)));
                sum = _mm_add_ss(sum, _mm_mul_ss(_mm_load_ss(&dy), _mm_load_ss(&dy)));
                if (!_mm_comigt_ss(sum, _mm_load_ss(deps.g00D5A154))) return;
            }
            deps.call0089C2C0(deps.context, object, 1);
        }
    }
    if (!forced) return;
    for (std::uint32_t offset : {0xAE8u, 0xAE4u, 0xAE0u, 0xAF8u, 0xAF4u, 0xAF0u, 0xB08u, 0xB04u, 0xB00u})
        SetField(object, offset, 0);
    if (ByteAt(object, 0x219))
        SetField(object, 0xBF0, Field(object, 0xBF0) | 0xCu);
}

std::uint32_t CPed::UpdateMember80Slot54(void* object, const PedSlotDependencies& deps) {
    using Query = std::uint8_t*(__thiscall*)(void*);
    using Set = std::uint32_t(__thiscall*)(void*, const void*, std::uint32_t);
    auto* member = static_cast<std::uint8_t*>(object) + 0x80;
    if (!deps.call0089C890(deps.context, object)) {
        const std::uint8_t* matrix = PointerAt(object, 0x20);
        const Set set = VirtualEntry<Set>(member, 4);
        return set(member, matrix + 0x30, 0);
    }
    const std::uint8_t* source;
    if (VirtualEntry<Query>(object, 0xA0)(object)) {
        std::uint8_t* found = VirtualEntry<Query>(object, 0xA0)(object);
        source = VirtualEntry<Query>(found, 0xE0)(found);
    } else {
        source = PointerAt(object, 0x100);
    }
    const std::uint32_t handle = deps.call00A4B8D0(deps.context, Field(source, 4), 0);
    const auto* point = static_cast<const std::uint8_t*>(deps.call004D9100(deps.context, object, handle));
    const __m128 y = Scalar(point, 0x34);
    const __m128 z = Scalar(point, 0x38);
    const std::uint8_t* m = PointerAt(object, 0x20);
    volatile float none = 0.0f;
    const __m128 zero = _mm_set_ss(none);
    const Set set = VirtualEntry<Set>(member, 4);
    __m128 outX = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x20), z), _mm_mul_ss(Scalar(m, 0x10), y));
    outX = _mm_add_ss(outX, _mm_mul_ss(Scalar(m, 0x00), zero));
    outX = _mm_add_ss(outX, Scalar(m, 0x30));
    __m128 outY = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x24), z), _mm_mul_ss(Scalar(m, 0x14), y));
    outY = _mm_add_ss(outY, _mm_mul_ss(Scalar(m, 0x04), zero));
    outY = _mm_add_ss(outY, Scalar(m, 0x34));
    __m128 outZ = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x28), z), _mm_mul_ss(Scalar(m, 0x18), y));
    outZ = _mm_add_ss(outZ, _mm_mul_ss(Scalar(m, 0x08), zero));
    outZ = _mm_add_ss(outZ, Scalar(m, 0x38));
    alignas(16) float out[4] = {};
    _mm_store_ss(&out[0], outX);
    _mm_store_ss(&out[1], outY);
    _mm_store_ss(&out[2], outZ);
    return set(member, out, 0);
}

std::uint32_t CPed::PreUpdateSlot33(void* object, const PedSlotDependencies& deps) {
    if (deps.call00444370(deps.context) && !*deps.g010C7CD0) return 0;
    using Get = void*(__thiscall*)(void*);
    void* target = VirtualEntry<Get>(object, 0xD0)(object);
    deps.call00A66860(deps.context, target, object);
    const auto* info = static_cast<const std::uint8_t*>(
        deps.table015F73B0[static_cast<std::int16_t>(WordAt(object, 0x2E))]);
    if (info && ByteAt(info, 0x8C) && ByteAt(object, 0x219)) {
        std::uint8_t* models = PointerAt(object, 0xEA8);
        std::uint8_t* model = PointerAt(models, 0x58);
        using Apply = void(__thiscall*)(void*, void*);
        VirtualEntry<Apply>(model, 0xC)(model, object);
    }
    if (*deps.g010D0170 == 1) return 0;
    if (*deps.g010E1984 != *deps.g00E3447C) return 0;
    if (*deps.g00F0E4A0 == 0x12) return 0;
    if (deps.call009C3090(deps.context, PointerAt(object, 0x224)))
        SetField(object, 0xBF0, Field(object, 0xBF0) & 0xFFFFFFFDu);
    if (deps.call009C2680(deps.context, PointerAt(object, 0x224))) {
        SetField(object, 0xBF0, Field(object, 0xBF0) & 0xFFFFFFFDu);
    } else {
        bool active = ((Field(object, 0xBF0) >> 1) & 1u) != 0;
        if (!active && !ByteAt(object, 0x219))
            active = !(FloatAt(object, 0xC08) == *deps.g00DECD60);
        if (active && !deps.call00444370(deps.context) && !(Field(object, 0x28) & 0x800000u))
            deps.call00952250(deps.context, static_cast<std::uint8_t*>(object) + 0xBC0);
    }
    if (ByteAt(object, 0xF4) & 2) {
        auto* member = static_cast<std::uint8_t*>(object) + 0xBC0;
        using Call = void(__thiscall*)(void*);
        VirtualEntry<Call>(member, 4)(member);
    }
    SetField(object, 0x29C, Field(object, 0x29C) | 0x1000000u);
    const std::uint32_t result = deps.call009DFF40(deps.context, object);
    if (!result) {
        using Call = void(__thiscall*)(void*);
        VirtualEntry<Call>(object, 0xCC)(object);
    }
    return result;
}

void* CPed::TransformPointSlot21(void* object, void* output, const PedSlotDependencies& deps) {
    const std::uint8_t* m = MatrixSource(object);
    if (!m) {
        deps.call009E8280(deps.context, object, output);
        return output;
    }
    const std::uint8_t* point = PointerAt(PointerAt(m, 4), 0xC);
    const __m128 px = Scalar(point, 0x30), py = Scalar(point, 0x34), pz = Scalar(point, 0x38);
    __m128 x = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x30), pz), _mm_mul_ss(Scalar(m, 0x20), py));
    x = _mm_add_ss(x, _mm_mul_ss(Scalar(m, 0x10), px));
    x = _mm_add_ss(x, Scalar(m, 0x40));
    __m128 y = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x34), pz), _mm_mul_ss(Scalar(m, 0x24), py));
    y = _mm_add_ss(y, _mm_mul_ss(Scalar(m, 0x14), px));
    y = _mm_add_ss(y, Scalar(m, 0x44));
    __m128 z = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x38), pz), _mm_mul_ss(Scalar(m, 0x28), py));
    z = _mm_add_ss(z, _mm_mul_ss(Scalar(m, 0x18), px));
    z = _mm_add_ss(z, Scalar(m, 0x48));
    StoreScalar(output, 0, x);
    StoreScalar(output, 4, y);
    StoreScalar(output, 8, z);
    return output;
}

void CPed::CollectFromMembersSlot18(void* object, void* argument, const PedSlotDependencies& deps) {
    deps.call009E6A10(deps.context, object, argument);
    if (std::uint8_t* member = PointerAt(object, 0x100))
        deps.call0053BDA0(deps.context, argument, member + 4);
    if (std::uint8_t* member = PointerAt(object, 0x78))
        deps.call009EBE30(deps.context, member, argument);
    if (Field(object, 0xD4))
        if (std::uint8_t* member = PointerAt(object, 0xD0))
            if (auto* found = static_cast<std::uint8_t*>(deps.call0059A640(deps.context, member, 3)))
                deps.call00CBA1F0(deps.context, argument, found + 0x18);
}

void CPed::ReleaseList70Slot6(void* object, const PedSlotDependencies& deps) {
    if ((Field(object, 0x28) & 0x3C0u) == 0x40u) {
        deps.call009EA680(deps.context, object);
        return;
    }
    std::uint8_t* node = PointerAt(object, 0x70);
    while (node) {
        std::uint8_t* head = PointerAt(node, 0);
        std::uint8_t* item = PointerAt(node, 4);
        if (PointerAt(head, 0) == item) SetField(head, 0, Field(item, 4));
        if (std::uint8_t* previous = PointerAt(item, 8)) SetField(previous, 4, Field(item, 4));
        if (std::uint8_t* next = PointerAt(item, 4)) SetField(next, 8, Field(item, 8));
        deps.call00C79660(deps.context, Pointer(*deps.g016B775C), item);
        std::uint8_t* current = node;
        node = PointerAt(current, 0x10);
        if (PointerAt(object, 0x70) == current) SetField(object, 0x70, Address(node));
        if (std::uint8_t* previous = PointerAt(current, 0xC)) SetField(previous, 0x10, Field(current, 0x10));
        if (std::uint8_t* next = PointerAt(current, 0x10)) SetField(next, 0xC, Field(current, 0xC));
        deps.call00C79660(deps.context, Pointer(*deps.g01706E98), current);
    }
}

std::uint32_t CPed::SetMatrixSlot1(void* object, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument,
                                   const PedSlotDependencies& deps) {
    alignas(16) std::uint32_t local[16] = {};
    for (std::uint32_t row = 0; row < 4; ++row)
        for (std::uint32_t column = 0; column < 3; ++column)
            local[row * 4 + column] = Field(matrix, row * 16 + column * 4);
    if (!deps.call0089BA00(deps.context, local, core::x87::Load(*deps.g00D529C4)))
        deps.call0089E6B0(deps.context, local);
    std::uint32_t result = deps.call009EAF60(deps.context, object, local, 0, 0);
    if (Field(object, 0x20) && !skipNotify) {
        using Notify = std::uint32_t(__thiscall*)(void*, std::uint32_t);
        result = VirtualEntry<Notify>(object, 0xB4)(object, argument);
    }
    return result;
}

std::uint32_t CPed::UpdateFlags118Slot64(void* object, const PedSlotDependencies& deps) {
    // The original reuses the stack slot that holds ECX for the flag, so the
    // upper 24 bits of the argument are those of the object address.
    std::uint32_t argument = Address(object) & 0xFFFFFF00u;
    const auto entry = [&] { return static_cast<std::uint8_t*>(deps.call009E7080(deps.context, object)); };
    if (entry() && Field(entry(), 0x18)) {
        const std::uint32_t state = Field(PointerAt(entry(), 0x18), 0x18);
        if (state == 0 || state == 2) argument |= 1;
    }
    std::uint32_t flags = Field(object, 0x118);
    flags ^= ((flags + flags) ^ flags) & 2u;
    const std::uint8_t* related = PointerAt(object, 0x6C);
    SetField(object, 0x118, flags);
    if (!related || !ByteAt(related, 0xE)) SetField(object, 0x118, flags & 0xFFFFFFFEu);
    deps.call00A47AE0(deps.context, object, argument);
    using Finish = std::uint32_t(__thiscall*)(void*);
    return VirtualEntry<Finish>(object, 0x11C)(object);
}

void* CPed::DeletingSlot0(void* object, std::uint32_t flags, const PedSlotDependencies& deps) {
    deps.call008AC1E0(deps.context, object);
    if (flags & 1u) deps.call00448300(deps.context, *deps.g018A82AC, object);
    return object;
}

std::uint32_t CPed::ForwardSlot14(void* object, std::uint32_t argument, const PedSlotDependencies& deps) {
    return deps.call008AAA80(deps.context, object, argument, 0xFFFFFFFFu, 1);
}

void CPed::ResetBlockE0Slot34(void* object, const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    std::uint8_t flags = bytes[0xF4];
    bytes[0xF4] = static_cast<std::uint8_t>((flags & 0x9Fu) | ((flags & 0x20u) << 1));
    const std::uint32_t y = deps.g018A8C60[1], z = deps.g018A8C60[2], x = deps.g018A8C60[0];
    SetField(object, 0xE4, y);
    SetField(object, 0xE0, x);
    SetField(object, 0xE8, z);
    SetField(object, 0xEC, deps.g018A8C60[3]);
    bytes[0xF4] &= 0xEFu;
    flags = bytes[0xF4];
    SetField(object, 0xF0, 0);
    const bool forced = (flags & 0x84u) != 0;
    bytes[0xF4] = static_cast<std::uint8_t>(flags & 0x7Fu);

    using Test = std::uint8_t(__thiscall*)(void*);
    if (!forced) {
        const std::uint32_t kind = (Field(object, 0x28) >> 6) & 0xFu;
        if (kind != 3 && kind != 6 && !VirtualEntry<Test>(object, 0x24)(object) &&
            !VirtualEntry<Test>(object, 0x28)(object) && !VirtualEntry<Test>(object, 0x2C)(object))
            return;
    }
    if (deps.call007955D0(deps.context)) return;
    using Query = std::uint8_t*(__thiscall*)(void*);
    const std::uint8_t* source;
    if (VirtualEntry<Query>(object, 0xA0)(object)) {
        std::uint8_t* found = VirtualEntry<Query>(object, 0xA0)(object);
        source = VirtualEntry<Query>(found, 0xE0)(found);
    } else {
        source = PointerAt(object, 0x100);
    }
    if (!source || !Field(object, 0x78) || !(bytes[0xF4] & 1u)) return;
    std::uint32_t value = 0;
    if (!VirtualEntry<Test>(object, 0x24)(object) && !VirtualEntry<Test>(object, 0x2C)(object) &&
        !VirtualEntry<Test>(object, 0x28)(object))
        std::memcpy(&value, deps.g011DDE7C, 4);
    if (*deps.g010C7CD0) std::memcpy(&value, deps.g011DDE8C, 4);
    const float amount = core::x87::Load(*reinterpret_cast<const float*>(&value));
    deps.call009EFB80(deps.context, PointerAt(object, 0x78), object, amount);
}

std::uint32_t CPed::CreateObject6CSlot47(void* object, std::uint32_t first, std::uint32_t second, std::uint32_t third,
                                         std::uint32_t fourth, std::uint32_t fifth, const PedSlotDependencies& deps) {
    void* const factory = deps.call00439CB0(deps.context, *deps.g018A839C);
    const std::uint32_t created =
        factory ? deps.call00496EB0(deps.context, factory, object, 1, first, second, third, fourth) : 0;
    SetField(object, 0x6C, created);
    deps.call0049F330(deps.context, Pointer(created), fifth);
    return Field(object, 0x6C);
}

std::uint32_t CPed::ReturnOneSlot48() { return 1; }

std::uint32_t CPed::ForwardFloatSlot60(void* object, const float& value, const PedSlotDependencies& deps) {
    deps.call00A47930(deps.context, object, core::x87::Load(value));
    return deps.call0089E5A0(deps.context, object, core::x87::Load(value));
}

std::uint32_t CPed::ForwardFloatSlot61(void* object, const float& value, std::uint32_t argument,
                                       const PedSlotDependencies& deps) {
    deps.call00A47950(deps.context, object, core::x87::Load(value), argument);
    return deps.call0089E5A0(deps.context, object, core::x87::Load(value));
}

std::uint32_t CPed::ForwardFloatSlot62(void* object, const float& value, const PedSlotDependencies& deps) {
    deps.call00A47970(deps.context, object, core::x87::Load(value));
    // The second call receives the result of virtual +0xFC rounded to single.
    using Get = float(__thiscall*)(void*);
    const float result = VirtualEntry<Get>(object, 0xFC)(object);
    return deps.call0089E5A0(deps.context, object, result);
}

float CPed::GetField1F0(const void* object) { return core::x87::Load(FloatAt(object, 0x1F0)); }

void CPed::UpdateMembersSlot73(void* object, const PedSlotDependencies& deps) {
    if (deps.call00444370(deps.context)) return;
    if (*deps.g010D0170 == 1) return;
    if (*deps.g010E1984 != *deps.g00E3447C) return;
    if (*deps.g00F0E4A0 == 0x12) return;
    deps.call009C31D0(deps.context, PointerAt(object, 0x224));
    std::uint8_t* const member = PointerAt(object, 0x228);
    if (member && Address(member) + 0x60u) SetField(member, 0x6C, 0);
}

std::uint32_t CPed::GetGlobalSlot75(const PedSlotDependencies& deps) { return *deps.g012308B0; }
const void* CPed::GetAddressSlot76(const PedSlotDependencies& deps) { return deps.address00F21F10; }
const void* CPed::GetAddressSlot77(const PedSlotDependencies& deps) { return deps.address00F21F20; }

// Slots 3, 5, 26 and 29. SSE operand order follows the original, because it
// selects the NaN that propagates.
namespace {
__m128 Constant(float value) { return _mm_set_ss(value); }
// cos then sin of a heading, each through the CRT in double precision.
void Trigonometry(const float& heading, float& cosine, float& sine, const PedSlotDependencies& deps) {
    const __m128 raw = _mm_load_ss(&heading);
    const double c = deps.cos00D112E3(deps.context, _mm_cvtsd_f64(_mm_cvtps_pd(raw)));
    _mm_store_ss(&cosine, _mm_cvtsd_ss(_mm_setzero_ps(), _mm_set_sd(c)));
    const double s = deps.sin00D1112B(deps.context, _mm_cvtsd_f64(_mm_cvtss_sd(_mm_setzero_pd(), raw)));
    _mm_store_ss(&sine, _mm_cvtsd_ss(_mm_setzero_ps(), _mm_set_sd(s)));
}
// Rows 0..2 of a rotation around Z; the fourth column is never written.
void WriteRotation(void* matrix, const float& cosine, const float& sine) {
    const __m128 c = _mm_load_ss(&cosine), s = _mm_load_ss(&sine);
    StoreScalar(matrix, 0x0, c);
    StoreScalar(matrix, 0x8, _mm_setzero_ps());
    StoreScalar(matrix, 0x4, s);
    StoreScalar(matrix, 0x10, _mm_sub_ss(Constant(-0.0f), s));
    StoreScalar(matrix, 0x14, c);
    StoreScalar(matrix, 0x18, _mm_setzero_ps());
    StoreScalar(matrix, 0x20, _mm_setzero_ps());
    StoreScalar(matrix, 0x24, _mm_setzero_ps());
    StoreScalar(matrix, 0x28, Constant(1.0f));
}
// 0x00441ED0, 0x005171A0 and 0x00535080: three components of four rows, each
// through x87.
void CopyRows(void* output, const void* input) {
    for (std::uint32_t row = 0; row < 0x40; row += 0x10)
        for (std::uint32_t at = row; at < row + 12; at += 4) {
            const float value = core::x87::Load(FloatAt(input, at));
            std::memcpy(static_cast<std::uint8_t*>(output) + at, &value, 4);
        }
}
// 0x009E77F0: rotates the XY of `local` by position[3] and adds the position.
void RotateByHeading(float* output, const void* position, const float* local, const PedSlotDependencies& deps) {
    float c, s;
    Trigonometry(FloatAt(position, 0xC), c, s, deps);
    const __m128 x = _mm_sub_ss(_mm_mul_ss(Scalar(local, 0), _mm_load_ss(&c)),
                                _mm_mul_ss(Scalar(local, 4), _mm_load_ss(&s)));
    _mm_store_ss(output, _mm_add_ss(x, Scalar(position, 0)));
    const __m128 y = _mm_add_ss(_mm_mul_ss(Scalar(local, 4), _mm_load_ss(&c)),
                                _mm_mul_ss(Scalar(local, 0), _mm_load_ss(&s)));
    _mm_store_ss(output + 1, _mm_add_ss(y, Scalar(position, 4)));
    _mm_store_ss(output + 2, _mm_add_ss(Scalar(position, 8), Scalar(local, 8)));
}
// 0x009E9440: a matrix from a position and a heading.
void PositionMatrix(const std::uint8_t* position, float* output, const PedSlotDependencies& deps) {
    StoreScalar(output, 0x34, Scalar(position, 4));
    const float x = core::x87::Load(FloatAt(position, 0));
    std::memcpy(output + 12, &x, 4);
    StoreScalar(output, 0x38, Scalar(position, 8));
    const float w = core::x87::Load(FloatAt(position, 0xC));
    std::memcpy(output + 15, &w, 4);
    float c, s;
    Trigonometry(FloatAt(position, 0xC), c, s, deps);
    WriteRotation(output, c, s);
}
// 0x005090F0: the object's matrix, or one built from position and heading
// (0x009E9440).
void CopyWorldMatrix(void* object, float* output, const PedSlotDependencies& deps) {
    if (const std::uint8_t* const matrix = PointerAt(object, 0x20)) {
        CopyRows(output, matrix);
        return;
    }
    PositionMatrix(static_cast<const std::uint8_t*>(object) + 0x10, output, deps);
}
// Part of slot 3 shared by the object's matrix and the one of 0x009E7080:
// replace the rotation of a copy and apply the optional adjustment of +0xA90.
void BuildHeadingMatrix(void* object, float* matrix, const PedSlotDependencies& deps) {
    float c, s;
    Trigonometry(FloatAt(object, 0xAB0), c, s, deps);
    using Query = const void*(__thiscall*)(void*);
    void* source = PointerAt(object, 0xA90);
    const Query query = VirtualEntry<Query>(source, 0x40);
    WriteRotation(matrix, c, s);
    if (!query(source)) return;
    const float up[3] = { 0.0f, 0.0f, 1.0f };
    source = PointerAt(object, 0xA90);
    const void* const other = VirtualEntry<Query>(source, 0x40)(source);
    deps.call00506C80(deps.context, matrix, up, other);
}
// Floor through the 2^23 rounding sequence of the original, then truncation.
std::int32_t FloorToInt(__m128 value) {
    const __m128 sign = _mm_and_ps(Constant(-0.0f), value);
    const __m128 magic = _mm_or_ps(Constant(8388608.0f), sign);
    __m128 rounded = _mm_sub_ss(_mm_add_ss(value, magic), magic);
    const __m128 above = _mm_cmpnle_ss(_mm_sub_ss(rounded, value), sign);
    rounded = _mm_sub_ss(rounded, _mm_and_ps(above, Constant(1.0f)));
    return _mm_cvttss_si32(rounded);
}
std::int32_t ClampCell(std::int32_t value) {
    const std::int32_t positive = value > 0 ? value : 0;
    return positive < 0x77 ? positive : 0x77;
}
// Priority of slot 5 for objects of kind 1: highest world Z of two corners.
std::int32_t SectorPriority(void* object, const PedSlotDependencies& deps) {
    const std::int32_t index = static_cast<std::int16_t>(WordAt(object, 0x2E));
    const auto* const info = static_cast<const std::uint8_t*>(deps.table015F73B0[index]);
    float bounds[8];
    std::memcpy(bounds, info + 0x20, sizeof bounds);
    float matrix[16] = {};
    CopyWorldMatrix(object, matrix, deps);
    const __m128 m8 = _mm_load_ss(&matrix[2]), m18 = _mm_load_ss(&matrix[6]);
    const __m128 m28 = _mm_load_ss(&matrix[10]), m38 = _mm_load_ss(&matrix[14]);
    const __m128 xFirst = _mm_mul_ss(m8, Scalar(bounds, 0));
    const __m128 xSecond = _mm_mul_ss(m8, Scalar(bounds, 0x10));
    __m128 first = _mm_add_ss(_mm_mul_ss(m18, Scalar(bounds, 4)), xFirst);
    first = _mm_add_ss(first, _mm_mul_ss(m28, Scalar(bounds, 8)));
    __m128 second = _mm_add_ss(_mm_mul_ss(Scalar(bounds, 0x14), m18), xSecond);
    second = _mm_add_ss(second, _mm_mul_ss(m28, Scalar(bounds, 0x18)));
    first = _mm_add_ss(first, m38);
    second = _mm_add_ss(second, m38);
    if (!_mm_comigt_ss(first, second)) first = second;
    const std::int32_t priority = _mm_cvttss_si32(first);
    return priority < 0 ? 0 : priority;
}
void* AllocateNode(const std::uint8_t* pool, const PedSlotDependencies& deps) {
    return deps.call0096D520(deps.context, Pointer(Field(pool, 0)));
}
// Node { object, next } pushed at the head of a list.
void PushSector(void* object, std::uint8_t* head, const PedSlotDependencies& deps) {
    void* const node = AllocateNode(deps.g016B7758, deps);
    if (node) SetField(node, 0, Address(object));
    SetField(node, 4, Field(head, 0));
    SetField(head, 0, Address(node));
}
// Node { object, next, previous } pushed at the head of a list.
void* LinkSector(void* object, std::uint8_t* head, const PedSlotDependencies& deps) {
    void* const node = AllocateNode(reinterpret_cast<const std::uint8_t*>(deps.g016B775C), deps);
    if (node) SetField(node, 0, Address(object));
    SetField(node, 8, 0);
    SetField(node, 4, Field(head, 0));
    if (const std::uint32_t next = Field(head, 0)) SetField(Pointer(next), 8, Address(node));
    SetField(head, 0, Address(node));
    return node;
}
// Coarse grid of slot 5 (objects with bit 6 of +0x24).
void AddToCoarseSectors(void* object, std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom,
                        const PedSlotDependencies& deps) {
    if (top > bottom) return;
    std::uint8_t* row = deps.address011D2870 + static_cast<std::ptrdiff_t>(static_cast<std::int32_t>(
        (static_cast<std::uint32_t>(top) * 30u + static_cast<std::uint32_t>(left)) * 4u));
    std::int32_t rows = bottom - top + 1;
    do {
        if (left <= right) {
            std::uint8_t* head = row;
            std::int32_t columns = right - left + 1;
            do {
                PushSector(object, head, deps);
                head += 4;
            } while (--columns);
        }
        row += 0x78;
    } while (--rows);
}
void AddToSector(void* object, std::int32_t x, std::int32_t y, std::int32_t priority,
                 const PedSlotDependencies& deps) {
    const std::uint32_t kind = ((Field(object, 0x28) >> 6) & 0xFu) - 1u;
    const std::uint32_t small = ((static_cast<std::uint32_t>(y) & 15u) << 4) + (static_cast<std::uint32_t>(x) & 15u);
    const std::uint32_t large = static_cast<std::uint32_t>(ClampCell(x) + 120 * ClampCell(y));
    std::uint8_t* const fine = deps.address011A7160 + small * 20u;
    std::uint8_t* const wide = deps.address011A8568 + large * 12u;
    switch (kind) {
    case 0:
        if (!(ByteAt(object, 0x24) & 0x40u)) deps.call00818110(deps.context, x, y, priority, object);
        PushSector(object, wide, deps);
        break;
    case 1: LinkSector(object, fine, deps); break;
    case 2: LinkSector(object, fine + 4, deps); break;
    case 3: LinkSector(object, fine + 8, deps); break;
    case 4:
    case 5: LinkSector(object, wide + 4, deps); break;
    case 6: LinkSector(object, fine + 12, deps); break;
    case 7: LinkSector(object, fine + 16, deps); break;
    default: LinkSector(object, nullptr, deps); break; // the original faults here too
    }
}
std::uint32_t PackSectors(std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom) {
    const auto u = [](std::int32_t v) { return static_cast<std::uint32_t>(v); };
    return (((u(top) << 11) - 0x1FF801u) & 0x3FF800u) | (((u(right) - u(left)) << 22) & 0x7C00000u) |
           (((u(bottom) - u(top)) << 27) & 0xF8000000u) | ((u(left) - 0x400u) & 0x7FFu);
}
}

void CPed::SetHeadingSlot3(void* object, const float& heading, const PedSlotDependencies& deps) {
    const std::uint32_t current = Field(object, 0x38);
    if (current && current == Field(object, 0x7C4)) return;
    if (std::uint8_t* const own = PointerAt(object, 0x20)) {
        float c, s;
        Trigonometry(heading, c, s, deps);
        WriteRotation(own, c, s);
    } else {
        StoreScalar(object, 0x1C, _mm_load_ss(&heading));
    }
    const std::uint8_t* const target = PointerAt(object, 0x38);
    if (!target) return;
    float matrix[16] = {};
    CopyRows(matrix, target + 0x10);
    const bool tilted = _mm_comigt_ss(Constant(1.0f), _mm_load_ss(&matrix[10])) != 0;
    BuildHeadingMatrix(object, matrix, deps);
    CopyRows(PointerAt(object, 0x38) + 0x10, matrix);
    if (deps.call009E7080(deps.context, object)) {
        const auto* const extra = static_cast<const std::uint8_t*>(deps.call009E7080(deps.context, object));
        CopyRows(matrix, extra + 0xD0);
        BuildHeadingMatrix(object, matrix, deps);
        CopyRows(static_cast<std::uint8_t*>(deps.call009E7080(deps.context, object)) + 0xD0, matrix);
    }
    if (!tilted) return;
    const std::uint16_t index = WordAt(PointerAt(object, 0x38), 8);
    if (index != 0xFFFF) deps.call006A3960(deps.context, Pointer(*deps.g01666880), index, 0);
}

float* CPed::ComputeRectSlot26(void* object, float* rect, const PedSlotDependencies& deps) {
    const std::int32_t index = static_cast<std::int16_t>(WordAt(object, 0x2E));
    const auto* const info = static_cast<const std::uint8_t*>(deps.table015F73B0[index]);
    using Query = const std::uint8_t*(__thiscall*)(void*);
    const Query query = VirtualEntry<Query>(object, 0xA0);
    // rect: minimum X, maximum Y, maximum X, minimum Y.
    _mm_store_ss(rect + 0, Constant(1000000.0f));
    _mm_store_ss(rect + 3, Constant(1000000.0f));
    _mm_store_ss(rect + 2, Constant(-1000000.0f));
    _mm_store_ss(rect + 1, Constant(-1000000.0f));
    const std::uint8_t* source = query(object);
    if (!source) source = PointerAt(object, 0x38);
    float high[3], low[3];
    if (source) {
        std::memcpy(high, PointerAt(PointerAt(source, 4), 0xC) + 0x20, sizeof high);
        std::memcpy(low, PointerAt(PointerAt(source, 4), 0xC) + 0x10, sizeof low);
    } else {
        std::memcpy(high, info + 0x20, sizeof high);
        std::memcpy(low, info + 0x30, sizeof low);
    }
    const float corners[4][3] = {
        { high[0], high[1], high[2] }, { low[0], low[1], low[2] },
        { low[0], high[1], high[2] }, { high[0], low[1], low[2] }
    };
    for (unsigned i = 0; i < 4; ++i) {
        const float* const c = corners[i];
        float world[3];
        if (const std::uint8_t* const m = PointerAt(object, 0x20)) {
            __m128 x = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x20), Scalar(c, 8)), _mm_mul_ss(Scalar(m, 0x10), Scalar(c, 4)));
            x = _mm_add_ss(x, _mm_mul_ss(Scalar(m, 0x0), Scalar(c, 0)));
            x = _mm_add_ss(x, Scalar(m, 0x30));
            __m128 y = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x24), Scalar(c, 8)), _mm_mul_ss(Scalar(m, 0x14), Scalar(c, 4)));
            y = _mm_add_ss(y, _mm_mul_ss(Scalar(m, 0x4), Scalar(c, 0)));
            y = _mm_add_ss(y, Scalar(m, 0x34));
            _mm_store_ss(&world[0], x);
            _mm_store_ss(&world[1], y);
            // The first three corners also compute an unused Z, which can raise
            // MXCSR flags.
            if (i < 3) {
                __m128 z = _mm_add_ss(_mm_mul_ss(Scalar(m, 0x28), Scalar(c, 8)), _mm_mul_ss(Scalar(m, 0x18), Scalar(c, 4)));
                z = _mm_add_ss(z, _mm_mul_ss(Scalar(m, 0x8), Scalar(c, 0)));
                volatile float unused;
                unused = _mm_cvtss_f32(_mm_add_ss(z, Scalar(m, 0x38)));
                (void)unused;
            }
        } else {
            RotateByHeading(world, static_cast<const std::uint8_t*>(object) + 0x10, c, deps);
        }
        const __m128 x = _mm_load_ss(&world[0]), y = _mm_load_ss(&world[1]);
        if (_mm_comigt_ss(_mm_load_ss(rect + 0), x)) _mm_store_ss(rect + 0, x);
        if (_mm_comigt_ss(x, _mm_load_ss(rect + 2))) _mm_store_ss(rect + 2, x);
        if (_mm_comigt_ss(_mm_load_ss(rect + 3), y)) _mm_store_ss(rect + 3, y);
        if (_mm_comigt_ss(y, _mm_load_ss(rect + 1))) _mm_store_ss(rect + 1, y);
    }
    return rect;
}

void CPed::AddToSectorsSlot5(void* object, const float* rect, const PedSlotDependencies& deps) {
    float input[4];
    std::memcpy(input, rect, sizeof input);
    __m128 minX = _mm_load_ss(&input[0]), maxY = _mm_load_ss(&input[1]);
    __m128 maxX = _mm_load_ss(&input[2]), minY = _mm_load_ss(&input[3]);
    const __m128 lowest = Constant(-3000.0f), highest = Constant(3000.0f);
    if (_mm_comigt_ss(lowest, minX)) minX = lowest;
    // COMISS followed by JB: an unordered value is left unchanged.
    if (_mm_comige_ss(maxX, highest)) maxX = Constant(2999.0f);
    if (_mm_comigt_ss(lowest, minY)) minY = lowest;
    if (_mm_comige_ss(maxY, highest)) maxY = Constant(2999.0f);
    if (ByteAt(object, 0x24) & 0x40u) {
        const auto cell = [](__m128 v) {
            return _mm_cvttss_si32(_mm_add_ss(_mm_mul_ss(v, Constant(0.005f)), Constant(15.0f)));
        };
        // In this grid rect[3] gives the first row and rect[1] the last one.
        const std::int32_t top = cell(minY), right = cell(maxX), left = cell(minX), bottom = cell(maxY);
        SetField(object, 4, PackSectors(left, top, right, bottom));
        AddToCoarseSectors(object, left, top, right, bottom, deps);
        return;
    }
    const auto scaled = [](__m128 v) { return _mm_add_ss(_mm_mul_ss(v, Constant(0.02f)), Constant(60.0f)); };
    const __m128 x0 = scaled(minX), y0 = scaled(minY), y1 = scaled(maxY);
    const std::int32_t left = FloorToInt(x0), top = FloorToInt(y0);
    const std::int32_t right = FloorToInt(scaled(maxX)), bottom = FloorToInt(y1);
    SetField(object, 4, PackSectors(left, top, right, bottom));
    std::int32_t priority = 0;
    if ((Field(object, 0x28) & 0x3C0u) == 0x40u) priority = SectorPriority(object, deps);
    if (top > bottom) return;
    for (std::int32_t y = top;; ++y) {
        if (left <= right)
            for (std::int32_t x = left;; ++x) {
                AddToSector(object, x, y, priority, deps);
                if (x >= right) break;
            }
        if (y >= bottom) break;
    }
}

std::uint8_t CPed::UpdateSlot29(void* object, const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    void* const context = deps.context;
    using Notify = void(__thiscall*)(void*);
    deps.call00446970(context, object);
    if (void* const member = PointerAt(object, 0x22C)) {
        using Attach = void(__thiscall*)(void*, void*);
        VirtualEntry<Attach>(member, 4)(member, object);
    }
    deps.call00AAF6F0(context, bytes + 0x3D0);
    deps.call00A5CF70(context, bytes + 0x580);
    deps.call00C28820(context, bytes + 0xBC0);
    if (Field(object, 0x68) != 0xFFFFFFFFu) return 1;
    if (((ByteAt(object, 0x2C) + *deps.g011DDF38) & 0x1Fu) == 0) deps.call009E6630(context, object);
    deps.call00C28820(context, object);
    if ((ByteAt(object, 0x26C) & 1u) || (Field(object, 0x26C) & 6u)) {
        const float z = core::x87::Load(FloatAt(PointerAt(object, 0x20), 0x38));
        std::memcpy(bytes + 0xB28, &z, 4);
    }
    deps.call0089EAB0(context, bytes + 0x27C, object);
    void* const animation = PointerAt(object, 0xA90);
    VirtualEntry<Notify>(animation, 8)(animation);
    deps.call009C4590(context, PointerAt(object, 0x224));
    const std::uint32_t held = Field(object, 0x38);
    if (held && held == Field(object, 0x7C4) && (ByteAt(object, 0x264) & 0x40u)) deps.call00A49290(context, object);
    const __m128 limit = Constant(10.0f);
    for (std::uint32_t offset = 0x230; offset <= 0x234; offset += 4) {
        const __m128 timer = Scalar(object, offset);
        if (_mm_comigt_ss(limit, timer)) StoreScalar(object, offset, _mm_add_ss(timer, _mm_load_ss(deps.g011DDE7C)));
    }
    deps.call00CFAEE0(context, object);
    deps.call0089CE20(context, object);
    deps.call009C4940(context, PointerAt(object, 0x224));
    deps.call0089FFB0(context, object);
    deps.call009AC500(context, bytes + 0x2B0, object);
    deps.call0089D3A0(context, object, 0);
    VirtualEntry<Notify>(object, 0x120)(object);
    if (!deps.call00426850(context, PointerAt(object, 0x224) + 0x44, 0xFE)) deps.call0089D6C0(context, object);
    deps.call0089FE30(context, object);
    deps.call008A0720(context, object);
    deps.call008A74E0(context, object);
    deps.call008A02D0(context, object);
    deps.call008AACD0(context, object);
    deps.call00972470(context, PointerAt(object, 0x21C) + 0x110, object);

    if (((Field(object, 0x260) & 0x100000u) || bytes[0xD43]) && !(bytes[0x26C] & 4u)) {
        const std::uint8_t timer = bytes[0xD43];
        if (timer) bytes[0xD43] = static_cast<std::uint8_t>(timer - 1);
        if (!(*deps.g011DDF38 & 3u)) {
            const std::uint8_t* const matrix = PointerAt(object, 0x20);
            const __m128 y = _mm_sub_ss(Scalar(matrix, 0x34), _mm_load_ss(deps.g011DC4E0 + 1));
            const __m128 z = _mm_sub_ss(Scalar(matrix, 0x38), _mm_load_ss(deps.g011DC4E0 + 2));
            const __m128 x = _mm_sub_ss(Scalar(matrix, 0x30), _mm_load_ss(deps.g011DC4E0));
            const __m128 squared = _mm_add_ss(_mm_add_ss(_mm_mul_ss(y, y), _mm_mul_ss(z, z)), _mm_mul_ss(x, x));
            if (_mm_comigt_ss(Constant(2500.0f), squared)) {
                deps.call00D0D21A(context);
                deps.call00D0D21A(context);
            }
        }
    }

    // Each call of 0x009F70A0 reads +0x2E and then queries virtual +0xD0.
    using Handle = std::uint32_t(__thiscall*)(void*);
    const auto send = [&](std::uint32_t first, std::uint32_t second) {
        const auto index = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(static_cast<std::int16_t>(WordAt(object, 0x2E))));
        const std::uint32_t handle = VirtualEntry<Handle>(object, 0xD0)(object);
        deps.call009F70A0(context, handle, first, second, index);
    };
    const std::uint32_t flags = Field(object, 0x26C);
    if (flags & 4u) {
        const std::uint32_t attached = Field(object, 0xB40);
        if (!attached) SetField(object, 0x26C, flags & 0xFFFFFFFBu);
        else if (bytes[0x219]) deps.call0083B900(context, attached);
        else {
            send(1, 0);
            send(0, 1);
        }
    } else if (!bytes[0x219]) {
        send(1, 1);
        send(0, 0);
    }

    std::uint32_t state = Field(object, 0x270);
    state = (state & 0xFFFFFCFFu) | ((state & 0x100u) * 2u);
    state = (state & 0xFFFFF3FFu) | ((state & 0x400u) * 2u);
    SetField(object, 0x270, state);
    deps.call008A2F00(context, object);
    if (deps.call008A5700(context, object) && !bytes[0x219] && !(Field(object, 0x264) & 0x20000u) &&
        !((bytes[0x26C] & 4u) && Field(object, 0xB40)) &&
        !deps.call00426850(context, PointerAt(object, 0x224) + 0x44, 0x2E2)) {
        StoreScalar(object, 0xE50, _mm_add_ss(Scalar(object, 0xE50), _mm_load_ss(deps.g011DDE7C)));
        if (!deps.call009E6BD0(context, object, 0) || _mm_comigt_ss(Scalar(object, 0xE50), Constant(5.0f)))
            deps.call008AA480(context, object, 0);
    }
    const std::uint32_t current = Field(object, 0x38);
    if (!(current && current == Field(object, 0x7C4)) && Field(object, 0xE14)) {
        const __m128 remaining = _mm_sub_ss(Scalar(object, 0xE18), _mm_load_ss(deps.g011DDE7C));
        StoreScalar(object, 0xE18, remaining);
        if (_mm_comigt_ss(_mm_setzero_ps(), remaining)) SetField(object, 0xE14, 0);
    }
    if (bytes[0x118] & 1u) {
        SetField(object, 0xE60, 0);
    } else {
        __m128 total = _mm_add_ss(_mm_load_ss(deps.g011DDE7C), Scalar(object, 0xE60));
        const __m128 cap = Constant(60.0f);
        if (!_mm_comigt_ss(cap, total)) total = cap;
        StoreScalar(object, 0xE60, total);
    }
    deps.call008A2CF0(context, object);
    if (!(bytes[0xF4] & 4u)) bytes[0x63] = 0xFF;
    return 1;
}
// Slots 4, 35, 39 and 42.
void CPed::AddToSectorsSlot4(void* object, const PedSlotDependencies& deps) {
    if ((Field(object, 0x28) & 0x3C0u) == 0x40u) {
        deps.call009E6D80(deps.context, object);
        return;
    }
    std::int32_t innerMinimum = 0, outerMinimum = 0, innerMaximum = 0, outerMaximum = 0;
    deps.call009E0090(deps.context, object, &innerMinimum, &outerMinimum, &innerMaximum, &outerMaximum);
    std::int32_t outer = outerMinimum;
    if (outer > outerMaximum) return;
    do {
        if (innerMinimum <= innerMaximum) {
            std::int32_t inner = innerMinimum;
            const std::uint32_t row = (static_cast<std::uint32_t>(outer) & 15u) << 4;
            do {
                std::uint8_t* const record =
                    deps.address011A7160 + ((static_cast<std::uint32_t>(inner) & 15u) + row) * 20u;
                std::uint8_t* head = nullptr; // the original faults when it stays null
                switch ((Field(object, 0x28) >> 6) & 15u) {
                case 2: head = record; break;
                case 3: head = record + 4; break;
                case 4: head = record + 8; break;
                case 6: head = deps.address011A8568 + 4 +
                            static_cast<std::uint32_t>(ClampCell(inner) + 120 * ClampCell(outer)) * 12u; break;
                default: break;
                }
                void* const entry = deps.call0096D520(deps.context, Pointer(*deps.g01706E98));
                void* node = nullptr;
                if (entry) {
                    void* const link = LinkSector(object, head, deps);
                    SetField(entry, 4, Address(link));
                    SetField(entry, 8, Address(record));
                    SetField(entry, 0, Address(head));
                    node = entry;
                }
                SetField(node, 0xC, 0);
                SetField(node, 0x10, Field(object, 0x70));
                if (const std::uint32_t next = Field(object, 0x70)) SetField(Pointer(next), 0xC, Address(node));
                SetField(object, 0x70, Address(node));
                ++inner;
            } while (inner <= innerMaximum);
        }
        ++outer;
    } while (outer <= outerMaximum);
}

std::uint32_t CPed::CreateEffectsSlot35(void* object, std::uint32_t mode, std::uint32_t second, std::uint32_t third,
                                        const PedSlotDependencies& deps) {
    void* const context = deps.context;
    if (mode == 1 && *deps.g01135BCC) return 0;
    const auto* const info = static_cast<const std::uint8_t*>(
        deps.table015F73B0[static_cast<std::int16_t>(WordAt(object, 0x2E))]);
    using Query = const std::uint8_t*(__thiscall*)(void*);
    const auto query = [&] { return VirtualEntry<Query>(object, 0xD0)(object); };
    const std::uint8_t flag = (query()[0x72] & 8u) ? 1 : (PointerAt(info, 0x128)[2] ? 0 : 1);
    const auto* const bytes = static_cast<const std::uint8_t*>(object);
    if (!(bytes[0x24] & 0x20u) || (bytes[0x29C] & 2u)) return 0;
    const bool restricted = info[0x8C] != 0;
    if (restricted && !(Field(Pointer(*deps.g015349DC), 0x8E8) & 0x1000000u)) return 0;
    if (bytes[0x26C] & 4u) {
        const std::uint8_t* const member = PointerAt(object, 0xB40);
        if (member && Field(member, 0x6C) && bytes[0x219]) {
            const std::uint8_t limit =
                static_cast<const std::uint8_t*>(deps.call00426AB0(context, object))[0xFE8];
            if (static_cast<std::uint8_t>(third) >= limit) third = (third & 0xFFFFFF00u) | limit;
        }
    }
    const auto type = [&] {
        return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(WordAt(object, 0x2E))));
    };
    // +E1C unless 444370 returns true; the x87 load happens at the argument.
    const auto intensity = [&](float& value) {
        value = 0.0f;
        if (!deps.call00444370(context)) _mm_store_ss(&value, Scalar(object, 0xE1C));
    };
    const auto bits = [](const float& value) {
        const float loaded = core::x87::Load(value);
        std::uint32_t result;
        std::memcpy(&result, &loaded, 4);
        return result;
    };
    const auto flags28 = [&] { return (Field(object, 0x28) >> 0x1C) & 0xFFFFFF01u; };
    const bool direct = restricted && bytes[0x219];
    std::uint32_t saved = 0;
    if (direct) {
        const void* const found = deps.call00426AB0(context, object);
        const bool inUse = found && Field(deps.call00426AB0(context, object), 0x1354) == 2;
        PointerAt(object, 0xEA8)[0x5C] = inUse ? 1 : 0;
        float value;
        intensity(value);
        if (mode != 3 || static_cast<std::uint8_t>(third) > 0x61) {
            void* const created = deps.call007BDD80(context, 0x3B0, 0);
            void* result = nullptr;
            if (created) {
                const std::uint32_t byte5B = bytes[0x5B], kind = type(), intensityBits = bits(value);
                const std::uint32_t r1 = deps.call004479A0(context, object);
                const std::uint32_t r2 = deps.call00447A20(context, object);
                const std::uint32_t arguments[] = { kind, Field(object, 0xEA8), r2, mode, third, byte5B, r1,
                                                    second, intensityBits, 0 };
                result = deps.call007C2B00(context, created, arguments);
            }
            deps.call00404E90(context, result);
        }
    } else {
        saved = Field(PointerAt(object, 0x34), 4);
        if (query()[0x72] & 0x10u) {
            if (!mode) {
                void* const created = deps.call007BDD80(context, 0x1C, mode);
                void* result = nullptr;
                if (created) {
                    const std::uint32_t byte5B = bytes[0x5B];
                    const std::uint32_t r2 = deps.call00447A20(context, object);
                    const std::uint32_t arguments[] = { r2, mode, third, byte5B, second };
                    result = deps.call007C30E0(context, created, arguments);
                }
                deps.call00404E90(context, result);
            }
        } else {
            float value;
            intensity(value);
            const std::uint32_t member254 =
                deps.call009E2390(context, static_cast<std::uint8_t*>(object) + 0x238) ? Field(object, 0x254) : 0;
            void* const created = deps.call007BDD80(context, 0xA0, 0);
            void* result = nullptr;
            if (created) {
                const std::uint32_t intensityBits = bits(value), byte5B = bytes[0x5B];
                const std::uint32_t field21C = Field(object, 0x21C), kind = type(), packed = flags28();
                const std::uint32_t r1 = deps.call004479A0(context, object);
                const std::uint32_t r2 = deps.call00447A20(context, object);
                const std::uint32_t arguments[] = { kind, field21C, r2, saved, mode, third, byte5B, r1, flag,
                                                    second, 0, packed, intensityBits, member254 };
                result = deps.call007C2BF0(context, created, arguments);
            }
            deps.call00404E90(context, result);
        }
    }
    if ((query()[0x72] & 0x20u) || bytes[0x219]) {
        void* const created = deps.call007BDD80(context, 0xC0, 0);
        void* result = nullptr;
        if (created) {
            const std::uint32_t packed = flags28(), byte5B = bytes[0x5B];
            const std::uint32_t field21C = Field(object, 0x21C), kind = type();
            const std::uint32_t r1 = deps.call004479A0(context, object);
            const std::uint32_t r2 = deps.call00447A20(context, object);
            // Outside the direct case the upper bytes come from [[+34]+4].
            const std::uint32_t mixed = (saved & 0xFFFFFF00u) | byte5B;
            const std::uint32_t arguments[] = { kind, r2, field21C + 0x80u, mode, third, mixed, r1, flag,
                                                second, packed };
            result = deps.call007C2D50(context, created, arguments);
        }
        deps.call00404E90(context, result);
    }
    return 0;
}

float* CPed::GetPositionSlot39(void* object, float* output, const PedSlotDependencies& deps) {
    const std::uint32_t current = Field(object, 0x38);
    if (!(ByteAt(object, 0xF4) & 0x40u) && !(current && current == Field(object, 0x7C4))) {
        const std::uint8_t* const matrix = PointerAt(object, 0x20);
        const float x = core::x87::Load(FloatAt(matrix, 0x30));
        const __m128 y = Scalar(matrix, 0x34), z = Scalar(matrix, 0x38);
        std::memcpy(output, &x, 4);
        _mm_store_ss(output + 1, y);
        _mm_store_ss(output + 2, z);
        const float w = core::x87::Load(FloatAt(matrix, 0x3C));
        std::memcpy(output + 3, &w, 4);
        return output;
    }
    using Index = std::uint32_t(__thiscall*)(const void*, std::uint32_t);
    const auto part = [&](std::uint32_t which) {
        const void* const info = deps.table015F73B0[static_cast<std::int16_t>(WordAt(object, 0x2E))];
        const std::uint32_t index = VirtualEntry<Index>(info, 0x38)(info, which);
        return static_cast<const std::uint8_t*>(deps.call00447A60(deps.context, object, index));
    };
    const std::uint8_t* matrix = part(6);
    const __m128 x1 = Scalar(matrix, 0x30), y1 = Scalar(matrix, 0x34), z1 = Scalar(matrix, 0x38);
    matrix = part(3);
    const __m128 x2 = Scalar(matrix, 0x30), y2 = Scalar(matrix, 0x34), z2 = Scalar(matrix, 0x38);
    const __m128 k3 = _mm_load_ss(deps.g00D79274), k6 = _mm_load_ss(deps.g00DCC5F8);
    _mm_store_ss(output, _mm_add_ss(_mm_mul_ss(x1, k6), _mm_mul_ss(x2, k3)));
    _mm_store_ss(output + 1, _mm_add_ss(_mm_mul_ss(y1, k6), _mm_mul_ss(y2, k3)));
    _mm_store_ss(output + 2, _mm_add_ss(_mm_mul_ss(z1, k6), _mm_mul_ss(z2, k3)));
    output[3] = 0.0f;
    return output;
}

std::uint32_t CPed::CreateMembers7BCSlot42(void* object, const PedSlotDependencies& deps) {
    void* const context = deps.context;
    const std::int32_t index = static_cast<std::int16_t>(WordAt(object, 0x2E));
    const std::uint32_t matrix = Field(object, 0x20);
    const auto* const info = static_cast<const std::uint8_t*>(deps.table015F73B0[index]);
    const auto allocate = [&](const std::uint8_t* pool) {
        return deps.call0096D520(context, Pointer(Field(pool, 0)));
    };
    void* first = allocate(deps.g01706658);
    if (first) first = deps.call00C70E60(context, first, 8);
    deps.call00686A20(context, first, Field(info, 4), matrix);
    deps.call00686AD0(context, first, 4, 1);
    deps.call0089C350(context, object, first);
    void* memory = deps.call004011D0(context, 0x380);
    SetField(object, 0x7BC, Address(memory ? deps.call006AC130(context, memory) : nullptr));
    memory = deps.call004011D0(context, 0x2C);
    void* const second = memory ? deps.call0069AD80(context, memory, 0) : nullptr;
    std::uint8_t* member = PointerAt(object, 0x7BC);
    using Attach = void(__thiscall*)(void*, void*, void*);
    VirtualEntry<Attach>(member, 4)(member, first, second);
    float vector[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; // the original computes three components
    _mm_store_ss(vector + 1, _mm_load_ss(deps.g00D50398));
    deps.call006AC410(context, PointerAt(object, 0x7BC), 0, vector);
    deps.call0069ADF0(context, second, PointerAt(object, 0x7BC));
    if (Field(info, 8)) {
        void* other = allocate(deps.g01706660);
        if (other) other = deps.call00C72280(context, other, 0xF, Field(info, 8), matrix, 0);
        deps.call00686AD0(context, other, 4, 1);
        SetField(other, 0x60, Field(other, 0x60) | 8u);
        deps.call0089C370(context, object, other);
        using Start = void(__thiscall*)(void*, std::uint32_t);
        VirtualEntry<Start>(other, 0xA0)(other, 0);
        SetField(object, 0x38, Field(object, 0x7C4));
    } else {
        SetField(object, 0x38, Field(object, 0x7C0));
    }
    StoreScalar(object, 0x120, _mm_load_ss(deps.g00D85E58));
    auto* const bytes = static_cast<std::uint8_t*>(object);
    return deps.call00C6E8E0(context, bytes + 0x124, bytes + 0x7D0, 0x15, 2, object, 0);
}

float* CPed::ComputeBoundingBoxSlot27(void* object, float* output, const PedSlotDependencies& deps) {
    using Query = const std::uint8_t*(__thiscall*)(void*);
    const std::uint8_t* source = VirtualEntry<Query>(object, 0xA0)(object);
    if (!source) source = PointerAt(object, 0x38);
    const std::uint8_t* bounds;
    std::uint32_t low;
    if (source) {
        bounds = PointerAt(PointerAt(source, 4), 0xC);
        low = 0x10;
    } else {
        const std::int32_t index = static_cast<std::int16_t>(WordAt(object, 0x2E));
        bounds = static_cast<const std::uint8_t*>(deps.table015F73B0[index]);
        low = 0x30;
    }
    const __m128 lowX = Scalar(bounds, low), lowY = Scalar(bounds, low + 4), lowZ = Scalar(bounds, low + 8);
    const __m128 highX = Scalar(bounds, 0x20), highY = Scalar(bounds, 0x24), highZ = Scalar(bounds, 0x28);
    const auto mul = [](__m128 a, __m128 b) { return _mm_mul_ss(a, b); };
    const auto add = [](__m128 a, __m128 b) { return _mm_add_ss(a, b); };
    const auto magnitude = [&](__m128 value) {
        return _mm_and_ps(value, _mm_load_ss(reinterpret_cast<const float*>(deps.g00EBE060)));
    };
    // World centre and half extents. The operand order of every operation is the
    // original one and differs between the two paths.
    __m128 centre[3], extent[3];
    if (const std::uint8_t* const matrix = PointerAt(object, 0x20)) {
        const auto m = [&](std::uint32_t offset) { return Scalar(matrix, offset); };
        const __m128 cx = mul(add(lowX, highX), Scalar(deps.g0108A350, 0));
        const __m128 cy = mul(add(lowY, highY), Scalar(deps.g0108A354, 0));
        const __m128 hy = mul(_mm_sub_ss(lowY, highY), Scalar(deps.g0108A354, 0));
        const __m128 hz = mul(_mm_sub_ss(lowZ, highZ), Scalar(deps.g0108A358, 0));
        const __m128 cz = mul(add(lowZ, highZ), Scalar(deps.g0108A358, 0));
        const __m128 hx = mul(_mm_sub_ss(lowX, highX), Scalar(deps.g0108A350, 0));
        centre[0] = add(add(add(mul(cz, m(0x20)), mul(m(0x10), cy)), mul(m(0x0), cx)), m(0x30));
        centre[1] = add(add(add(mul(m(0x24), cz), mul(m(0x14), cy)), mul(m(0x4), cx)), m(0x34));
        centre[2] = add(add(add(mul(m(0x28), cz), mul(m(0x18), cy)), mul(m(0x8), cx)), m(0x38));
        extent[0] = add(add(mul(magnitude(m(0x0)), hx), mul(magnitude(m(0x8)), hz)), mul(magnitude(m(0x4)), hy));
        extent[1] = add(add(mul(magnitude(m(0x18)), hz), mul(magnitude(m(0x14)), hy)), mul(magnitude(m(0x10)), hx));
        extent[2] = add(add(mul(magnitude(m(0x28)), hz), mul(magnitude(m(0x24)), hy)), mul(magnitude(m(0x20)), hx));
    } else {
        float local[16] = {};
        PositionMatrix(static_cast<const std::uint8_t*>(object) + 0x10, local, deps);
        const auto m = [&](std::uint32_t offset) { return Scalar(local, offset); };
        const __m128 cz = mul(add(lowZ, highZ), Scalar(deps.g0108A358, 0));
        const __m128 cx = mul(add(lowX, highX), Scalar(deps.g0108A350, 0));
        const __m128 cy = mul(add(lowY, highY), Scalar(deps.g0108A354, 0));
        const __m128 hy = mul(_mm_sub_ss(lowY, highY), Scalar(deps.g0108A354, 0));
        const __m128 hz = mul(_mm_sub_ss(lowZ, highZ), Scalar(deps.g0108A358, 0));
        const __m128 hx = mul(_mm_sub_ss(lowX, highX), Scalar(deps.g0108A350, 0));
        centre[0] = add(add(add(mul(m(0x0), cx), mul(m(0x20), cz)), mul(m(0x10), cy)), m(0x30));
        centre[1] = add(add(add(mul(m(0x24), cz), mul(m(0x14), cy)), mul(m(0x4), cx)), m(0x34));
        centre[2] = add(add(add(mul(m(0x28), cz), mul(m(0x18), cy)), mul(m(0x8), cx)), m(0x38));
        extent[0] = add(add(mul(magnitude(m(0x8)), hz), mul(magnitude(m(0x4)), hy)), mul(magnitude(m(0x0)), hx));
        extent[1] = add(add(mul(hz, magnitude(m(0x18))), mul(hy, magnitude(m(0x14)))), mul(magnitude(m(0x10)), hx));
        extent[2] = add(add(mul(hz, magnitude(m(0x28))), mul(hy, magnitude(m(0x24)))), mul(hx, magnitude(m(0x20))));
    }
    SetField(output, 0xC, 0); // never computed by the original
    for (unsigned i = 0; i < 3; ++i) {
        _mm_store_ss(output + i, _mm_sub_ss(centre[i], extent[i]));
        _mm_store_ss(output + 4 + i, add(centre[i], extent[i]));
    }
    SetField(output, 0x1C, 0); // never computed by the original
    return output;
}

void CPed::ResetAtPositionSlot31(void* object, const float* position, std::uint8_t keepTarget,
                                 const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    void* const context = deps.context;
    float vector[4] = {}; // the original copies three components
    std::memcpy(vector, position, 12);
    const std::uint32_t current = Field(object, 0x38);
    const bool wasHeld = current && current == Field(object, 0x7C4);
    if (!keepTarget && ByteAt(object, 0x219)) {
        if (void* const task = PointerAt(PointerAt(object, 0x224), 0x54)) {
            using Kind = std::uint32_t(__thiscall*)(void*);
            if (VirtualEntry<Kind>(task, 0xC)(task) != 3) {
                const std::uint8_t* const related = PointerAt(object, 0x6C);
                if (!related || !ByteAt(related, 0xE)) deps.call009C4DF0(context, PointerAt(object, 0x224), 1);
            }
        }
    }
    if (ByteAt(object, 0x219)) {
        const std::uint8_t* const matrix = PointerAt(object, 0x20);
        const __m128 z = _mm_sub_ss(Scalar(vector, 8), Scalar(matrix, 0x38));
        const __m128 y = _mm_sub_ss(Scalar(vector, 4), Scalar(matrix, 0x34));
        const __m128 x = _mm_sub_ss(Scalar(vector, 0), Scalar(matrix, 0x30));
        const __m128 distance = _mm_add_ss(_mm_add_ss(_mm_mul_ss(z, z), _mm_mul_ss(y, y)), _mm_mul_ss(x, x));
        if (_mm_comigt_ss(distance, Scalar(deps.g00D5A154, 0))) {
            deps.call00923A20(context);
            deps.call00924D90(context, vector);
        }
        SetField(object, 0xBF0, Field(object, 0xBF0) | 0xCu);
    }
    const std::uint32_t held = Field(object, 0x38);
    if (held && held == Field(object, 0x7C4)) deps.call008A6910(context, object, 1, 1, 1);
    if (wasHeld) {
        *PointerAt(object, 0x78) &= 0xFD;
        deps.call0089C390(context, object, 1, 0);
    }
    if (void* const attached = PointerAt(object, 0x16C)) {
        deps.call009E6580(context, attached, bytes + 0x16C);
        SetField(object, 0x16C, 0);
    }
    SetField(object, 0x26C, Field(object, 0x26C) & ~1u);
    for (std::uint32_t offset : { 0xAE8u, 0xAE4u, 0xAE0u, 0xAF8u, 0xAF4u, 0xAF0u, 0xB08u, 0xB04u, 0xB00u })
        SetField(object, offset, 0);
    using Move = void(__thiscall*)(void*, const float*, std::uint32_t, std::uint32_t);
    VirtualEntry<Move>(object, 8)(object, vector, 1, 0);
    const float heading = core::x87::Load(FloatAt(object, 0xAB0));
    using Turn = void(__thiscall*)(void*, float);
    VirtualEntry<Turn>(object, 0xC)(object, heading);
    deps.call009E1F70(context, object);
    using Notify = void(__thiscall*)(void*, std::uint32_t);
    VirtualEntry<Notify>(object, 0xB4)(object, 1);
    const std::uint8_t* const vehicle = PointerAt(object, 0x38);
    bytes[0xBE] = 1;
    if (vehicle) {
        const std::uint16_t index = WordAt(vehicle, 8);
        if (index != 0xFFFF) {
            const std::uint8_t* const table = PointerAt(Pointer(*deps.g01666880), 0x70);
            if ((Field(table, index * 8u + 4) & 3u) == 1u) deps.call00A47660(context, object);
        }
    }
    const auto entry = [&] { return static_cast<std::uint8_t*>(deps.call009E7080(context, object)); };
    if (entry()) {
        const std::uint8_t* matrix = PointerAt(object, 0x20);
        std::uint8_t* found = entry();
        CopyRows(found + 0xD0, matrix);
        matrix = PointerAt(object, 0x20);
        found = entry();
        deps.call005D35A0(context, found, matrix);
        using Call = void(__thiscall*)(void*);
        found = entry();
        VirtualEntry<Call>(found, 0xC)(found);
        if (Field(entry(), 0x18)) deps.call0069AE50(context, PointerAt(entry(), 0x18), 0);
    }
    if (std::uint8_t* other = PointerAt(object, 0x7C4)) {
        const std::uint32_t state = Field(object, 0x7C8);
        if (WordAt(other, 8) != 0xFFFF && state != 6 && state != 3) {
            using Place = void(__thiscall*)(void*, void*);
            VirtualEntry<Place>(other, 0x10)(other, other + 0x10);
            const std::uint8_t* const matrix = PointerAt(object, 0x20);
            CopyRows(PointerAt(object, 0x7C4) + 0x10, matrix);
            other = PointerAt(object, 0x7C4);
            VirtualEntry<Place>(other, 0x10)(other, other + 0x10);
            deps.call009E1190(context, object);
            using Call = void(__thiscall*)(void*);
            other = PointerAt(object, 0x7C4);
            VirtualEntry<Call>(other, 0xBC)(other);
            other = PointerAt(object, 0x7C4);
            VirtualEntry<Call>(other, 0xBC)(other);
            std::uint8_t* const model = PointerAt(PointerAt(PointerAt(object, 0x7C4), 4), 0xC);
            const __m128 before = Scalar(model, 8);
            float saved;
            _mm_store_ss(&saved, before);
            deps.call00688F70(context, model, 1);
            const bool same = (_mm_movemask_ps(_mm_cmpeq_ss(_mm_load_ss(&saved), Scalar(model, 8))) & 1) != 0;
            const std::uint16_t index = WordAt(PointerAt(object, 0x7C4), 8);
            if (same)
                deps.call006A3960(context, Pointer(*deps.g01666880), index, 0);
            else
                deps.call006A4470(context, Pointer(*deps.g01666880), index, core::x87::Load(saved), 0);
        }
    }
    SetField(object, 0x118, Field(object, 0x118) & 0xFFF7FFFFu);
    deps.call007C8C00(context, deps.address0110A890, object);
}

void CPed::UpdateAttachmentSlot70(void* object, const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    void* const context = deps.context;
    const std::uint16_t state = WordAt(object, 0x1E2);
    const unsigned kind = state & 0xFu;
    if (kind != 5 && kind != 6) {
        if (kind >= 8 && kind <= 10)
            deps.call008AB200(context, object);
        else
            deps.call00A4A890(context, object);
        return;
    }
    using Detach = void(__thiscall*)(void*, std::uint32_t);
    if (!Field(object, 0x1BC)) {
        VirtualEntry<Detach>(object, 0x114)(object, 1);
        return;
    }
    if ((state & 0x800u) && ByteAt(object, 0x211)) {
        VirtualEntry<Detach>(object, 0x114)(object, 3);
        return;
    }
    const std::uint32_t held = Field(object, 0x38);
    if (held && held == Field(object, 0x7C4) && deps.call00462F90(context)) deps.call008AAC50(context, object);
    std::uint8_t* const target = PointerAt(object, 0x1BC);
    if (!Field(target, 0x20)) {
        deps.call009EA460(context, target);
        float* const created = reinterpret_cast<float*>(PointerAt(target, 0x20));
        PositionMatrix(target + 0x10, created, deps);
    }
    float frame[16] = {}; // 0x00441ED0 copies three columns
    CopyRows(frame, PointerAt(target, 0x20));
    std::int16_t bone;
    std::memcpy(&bone, bytes + 0x1E0, 2);
    if (bone > 0) {
        std::uint8_t* const parent = PointerAt(object, 0x1BC);
        const std::uint32_t type = (Field(parent, 0x28) >> 6) & 0xFu;
        if (type > 1 && type < 5 && deps.call00447A20(context, parent)) {
            std::memcpy(&bone, bytes + 0x1E0, 2);
            const void* const matrix = deps.call00447A60(context, PointerAt(object, 0x1BC),
                static_cast<std::uint32_t>(static_cast<std::int32_t>(bone)));
            CopyRows(frame, matrix);
        }
    }
    {
        // Attachment offset (+0x1C0) through the frame; x, y and z in that order.
        const __m128 x = Scalar(object, 0x1C0), z = Scalar(object, 0x1C8), y = Scalar(object, 0x1C4);
        const auto f = [&](unsigned i) { return _mm_load_ss(frame + i); };
        const __m128 px = _mm_add_ss(_mm_add_ss(_mm_mul_ss(f(8), z), _mm_mul_ss(f(0), x)), _mm_mul_ss(y, f(4)));
        const __m128 py = _mm_add_ss(_mm_add_ss(_mm_mul_ss(f(9), z), _mm_mul_ss(f(1), x)), _mm_mul_ss(y, f(5)));
        const __m128 pz = _mm_add_ss(_mm_add_ss(_mm_mul_ss(f(10), z), _mm_mul_ss(f(6), y)), _mm_mul_ss(f(2), x));
        const __m128 wx = _mm_add_ss(f(12), px);
        const __m128 wy = _mm_add_ss(f(13), py);
        const __m128 wz = _mm_add_ss(f(14), pz);
        _mm_store_ss(frame + 13, wy);
        _mm_store_ss(frame + 14, wz);
        _mm_store_ss(frame + 12, wx);
    }
    const __m128 negativeZero = Scalar(deps.g00EBDED0, 0);
    const __m128 side = _mm_sub_ss(negativeZero, _mm_load_ss(frame + 4));
    const double arc = deps.atan200D123AC(context, _mm_cvtsd_f64(_mm_cvtps_pd(side)),
                                          _mm_cvtsd_f64(_mm_cvtps_pd(_mm_load_ss(frame + 5))));
    const __m128 heading = _mm_cvtsd_ss(_mm_setzero_ps(), _mm_set_sd(arc));
    float wanted;
    _mm_store_ss(&wanted, _mm_add_ss(Scalar(object, 0xD58), heading));
    float headingValue;
    _mm_store_ss(&headingValue, heading);
    const float goal = deps.call00A4E400(context, core::x87::Load(wanted));
    const float current = deps.call00A4E400(context, core::x87::Load(FloatAt(object, 0xAB0)));
    std::memcpy(bytes + 0xAB0, &current, 4);
    const __m128 target32 = _mm_load_ss(&goal);
    __m128 difference = _mm_sub_ss(_mm_load_ss(&current), target32);
    if (_mm_comigt_ss(difference, Scalar(deps.g00EBDFF0, 0)))
        difference = _mm_sub_ss(difference, Scalar(deps.g00EBDEE4, 0));
    else if (_mm_comigt_ss(Scalar(deps.g00EBDFFC, 0), difference))
        difference = _mm_add_ss(difference, Scalar(deps.g00EBDEE4, 0));
    const __m128 limit = Scalar(object, 0xD5C);
    if (_mm_comigt_ss(difference, limit))
        StoreScalar(object, 0xAB0, _mm_add_ss(limit, target32));
    else if (_mm_comigt_ss(_mm_sub_ss(Scalar(deps.g00EBDED0, 0), limit), difference))
        StoreScalar(object, 0xAB0, _mm_sub_ss(target32, limit));
    const float turned = deps.call00A4E400(context, core::x87::Load(FloatAt(object, 0xAB0)));
    std::memcpy(bytes + 0xAB0, &turned, 4);
    float delta;
    _mm_store_ss(&delta, _mm_sub_ss(_mm_load_ss(&turned), _mm_load_ss(&headingValue)));
    float c, s;
    Trigonometry(delta, c, s, deps);
    float placement[16] = {}; // the fourth column is never computed
    _mm_store_ss(placement + 0, _mm_load_ss(&c));
    _mm_store_ss(placement + 1, _mm_load_ss(&s));
    _mm_store_ss(placement + 4, _mm_sub_ss(Scalar(deps.g00EBDED0, 0), _mm_load_ss(&s)));
    _mm_store_ss(placement + 5, _mm_load_ss(&c));
    _mm_store_ss(placement + 10, Scalar(deps.g00D50398, 0));
    if ((ByteAt(object, 0x1E2) & 0xFu) == 6) deps.call005BE050(context, placement, bytes + 0x1D0);
    deps.call00513430(context, placement, frame);
    bool far = false;
    if (const std::uint8_t* const other = PointerAt(object, 0x7C4)) {
        const __m128 z = _mm_sub_ss(_mm_load_ss(placement + 14), Scalar(other, 0x48));
        const __m128 y = _mm_sub_ss(_mm_load_ss(placement + 13), Scalar(other, 0x44));
        const __m128 x = _mm_sub_ss(_mm_load_ss(placement + 12), Scalar(other, 0x40));
        const __m128 distance = _mm_add_ss(_mm_add_ss(_mm_mul_ss(z, z), _mm_mul_ss(y, y)), _mm_mul_ss(x, x));
        far = _mm_comigt_ss(distance, Scalar(deps.g00D5A154, 0)) != 0;
    }
    // The argument's upper three bytes are those of the first normalised angle.
    std::uint32_t argument;
    std::memcpy(&argument, &goal, 4);
    argument = (argument & 0xFFFFFF00u) | (far ? 1u : 0u);
    using Place = void(__thiscall*)(void*, const float*, std::uint32_t, std::uint32_t);
    VirtualEntry<Place>(object, 4)(object, placement, 0, argument);
    if (!far) deps.call0089C2C0(context, object, 0);
    deps.call009E1F70(context, object);
    SetField(object, 0x26C, Field(object, 0x26C) | 1u);
    const float still[4] = {}; // the original computes three components
    deps.call00A47750(context, object, still);
}

std::uint32_t CPed::ProcessSlot65(void* object, float step, std::uint8_t skipWhenAttached, std::uint32_t frame,
                                  const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    void* const context = deps.context;
    deps.call0089BF80(context, bytes + 0x27C, object);
    if ((ByteAt(object, 0x26C) & 1u) && Field(object, 0xAC0) && skipWhenAttached) return 0;
    // The dword later given to 0x0089D3A0. On a later frame the original never
    // writes its upper three bytes.
    std::uint32_t answer = 0;
    if (!frame) {
        bool matched = false, sameModel = false;
        std::uint8_t* info = nullptr;
        if (void* const owner = PointerAt(object, 0x224))
            info = static_cast<std::uint8_t*>(deps.call0089EA80(context, owner));
        const std::uint32_t first = deps.call005B1C30(context, deps.address00D694E4, 0);
        const std::uint32_t second = deps.call005B1C30(context, deps.address00D694F0, 0);
        answer = second;
        if (info) {
            using Kind = std::uint32_t(__thiscall*)(void*);
            if (VirtualEntry<Kind>(info, 0xC)(info) == 0x191) {
                const std::uint32_t name = deps.call005B1C30(context, info + 0x80, 0);
                if (name == first) {
                    matched = true;
                } else if (name == second) {
                    std::int16_t index;
                    std::memcpy(&index, bytes + 0x2E, 2);
                    sameModel = static_cast<std::uint32_t>(static_cast<std::int32_t>(index)) == *deps.g012308BC;
                }
            }
        }
        deps.call008A7890(context, object);
        using Query = std::uint8_t*(__thiscall*)(void*);
        const auto source = [&] { return VirtualEntry<Query>(object, 0xA0)(object); };
        const auto member = [](std::uint8_t* from) { return VirtualEntry<Query>(from, 0xE0)(from); };
        if (sameModel && Field(object, 0x20) && source()) {
            if (member(source())) {
                const std::uint32_t current = Field(member(source()), 8);
                if (current != Field(object, 0x20)) {
                    std::uint8_t* const found = source();
                    const std::uint32_t matrix = Field(object, 0x20);
                    SetField(member(found), 8, matrix);
                }
            }
        }
        if (!matched && !sameModel) deps.call008A28B0(context, object);
    }
    answer &= 0xFFFFFF00u;
    if (Field(object, 0x29C) & 0x2000u)
        answer |= deps.call009C2960(context, PointerAt(object, 0x224), core::x87::Load(step));
    if (void* const related = PointerAt(object, 0x6C)) {
        if (deps.call00497360(context, related)) {
            for (std::uint32_t offset : { 0xAA8u, 0xAA4u, 0xAA0u, 0x284u }) SetField(object, offset, 0);
        }
    }
    if (deps.query0089D3A0(context, object, answer)) return 1;
    const std::uint32_t held = Field(object, 0x38);
    if (held && held == Field(object, 0x7C4)) {
        using State = std::int32_t(__thiscall*)(void*);
        std::uint8_t* vehicle = PointerAt(object, 0x7C4);
        if (VirtualEntry<State>(vehicle, 0x50)(vehicle) != -1) {
            std::uint8_t* const record = PointerAt(object, 0x2DC);
            if (record && (ByteAt(record, 0x24) & 1u) && Field(record, 0x38)) {
                alignas(16) std::uint8_t event[0xCC4];
                deps.call005D3060(context, event);
                const void* const text = deps.call00A4B940(context, object, 0x4D0);
                const void* const textName = *deps.g00F4049C;
                std::uint8_t* const current = PointerAt(object, 0x2DC);
                deps.call005D3260(context, event, textName, text);
                const std::uint8_t* const matrix = PointerAt(current, 0x20);
                const std::uint8_t* const position = matrix ? matrix + 0x30 : current + 0x10;
                const void* const positionName = *deps.g00F404A0;
                const float z = core::x87::Load(FloatAt(position, 8));
                const float y = core::x87::Load(FloatAt(position, 4));
                const float x = core::x87::Load(FloatAt(position, 0));
                deps.call005D34D0(context, event, positionName, x, y, z);
                auto* const provider = static_cast<std::uint8_t*>(deps.call009E86F0(context, current));
                using Value = float(__thiscall*)(void*);
                const float value = VirtualEntry<Value>(provider, 0x24)(provider);
                deps.call005D32F0(context, event, *deps.g00F404A4, value);
                const void* const eventName = *deps.g00F40494;
                deps.call005D36C0(context, PointerAt(object, 0x7C4), eventName, event);
                deps.call005D3090(context, event);
            }
        }
        std::uint8_t* const field = PointerAt(object, 0x7C4) + 0x2A0;
        if (Field(field, 0)) deps.call00C72BD0(context, field, core::x87::Load(step));
    }
    deps.call008A23C0(context, object);
    const std::uint32_t lastFrame = frame == *deps.g00F36DFC - 1u ? 1u : 0u;
    deps.call008A2980(context, object, core::x87::Load(step), lastFrame);
    deps.call0089D270(context, object, core::x87::Load(step));
    SetField(object, 0x2A0, Field(object, 0x2A0) & 0xFFFFEFFFu);
    if (Field(object, 0x7C8) == 3) {
        std::uint8_t* vehicle = PointerAt(object, 0x7C4);
        const std::uint16_t index = WordAt(vehicle, 8);
        const auto* const store = Pointer(*deps.g01666880);
        if (index < WordAt(store, 0x26) && !(ByteAt(PointerAt(store, 0x70), index * 8u + 4) & 3u)) {
            using State = std::int32_t(__thiscall*)(void*);
            if (VirtualEntry<State>(vehicle, 0x50)(vehicle) != -1) {
                vehicle = PointerAt(object, 0x7C4);
                deps.call005D3740(context, vehicle, deps.call00447A20(context, object));
                alignas(16) std::uint8_t event[0xCC4];
                deps.call005D3060(context, event);
                deps.call005D3390(context, event, deps.address00D694FC, 1);
                deps.call005D36C0(context, PointerAt(object, 0x7C4), deps.address00D69504, event);
                deps.call005D3090(context, event);
            }
        }
    }
    const std::uint32_t flags = Field(object, 0x26C);
    if ((flags & 1u) && (flags & 2u) && !(flags & 0x2000u) &&
        _mm_comigt_ss(Scalar(object, 0xAD8), Scalar(deps.g00D6982C, 0))) {
        std::uint8_t* const last = bytes + 0xAE0;
        const std::uint8_t* const next = bytes + 0xAD0;
        if (deps.call004967C0(context, last)) {
            CopyBlock(object, next, 0xAE0);
            CopyBlock(object, next, 0xAF0);
        } else {
            const __m128 z = _mm_sub_ss(Scalar(next, 8), Scalar(last, 8));
            const __m128 y = _mm_sub_ss(Scalar(next, 4), Scalar(last, 4));
            const __m128 x = _mm_sub_ss(Scalar(next, 0), Scalar(last, 0));
            const __m128 distance = _mm_add_ss(_mm_add_ss(_mm_mul_ss(z, z), _mm_mul_ss(y, y)), _mm_mul_ss(x, x));
            if (_mm_comigt_ss(distance, Scalar(deps.g00D694DC, 0))) {
                CopyBlock(object, last, 0xAF0);
                CopyBlock(object, next, 0xAE0);
            }
        }
    } else {
        for (std::uint32_t offset : { 0xAE8u, 0xAE4u, 0xAE0u, 0xAF8u, 0xAF4u, 0xAF0u }) SetField(object, offset, 0);
    }
    void* const attached = PointerAt(object, 0xAC0);
    const std::uint32_t reset = *deps.g00EBE02C;
    SetField(object, 0xB20, reset);
    SetField(object, 0xAD8, reset);
    if (attached) {
        deps.call009E6580(context, attached, bytes + 0xAC0);
        SetField(object, 0xAC0, 0);
    }
    SetField(object, 0x26C, Field(object, 0x26C) & ~2u);
    return 1;
}

namespace {
__m128 One(const float* value) { return _mm_load_ss(value); }
float Single(__m128 value) { return _mm_cvtss_f32(value); }
__m128 Mul(__m128 a, __m128 b) { return _mm_mul_ss(a, b); }
__m128 Plus(__m128 a, __m128 b) { return _mm_add_ss(a, b); }
__m128 Minus(__m128 a, __m128 b) { return _mm_sub_ss(a, b); }
// A pool slot is in use unless its index is inside the pool and its flags lack
// both low bits, as the two inline tests of slot 51 do.
bool SlotTested(const void* target, const PedSlotDependencies& deps) {
    const std::uint16_t index = WordAt(target, 8);
    if (index == 0xFFFF) return false;
    const std::uint8_t* const pool = Pointer(*deps.g01666880);
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(WordAt(pool, 0x26))) return true;
    return (PointerAt(pool, 0x70)[index * 8 + 4] & 3) != 0;
}
// matrix * point, with the operand order of the original.
void Transform(const float* m, const float* v, float* out) {
    out[0] = Single(Plus(Plus(Plus(Mul(One(m + 0), One(v)), Mul(One(m + 8), One(v + 2))), Mul(One(m + 4), One(v + 1))),
                         One(m + 12)));
    out[1] = Single(Plus(Plus(Plus(Mul(One(m + 1), One(v)), Mul(One(m + 9), One(v + 2))), Mul(One(m + 5), One(v + 1))),
                         One(m + 13)));
    out[2] = Single(Plus(Plus(Plus(Mul(One(m + 2), One(v)), Mul(One(m + 10), One(v + 2))), Mul(One(m + 6), One(v + 1))),
                         One(m + 14)));
}
void CopyWords(void* to, const void* from, unsigned words) { std::memcpy(to, from, words * 4); }
}

void CPed::UpdateEffectsSlot51(void* object, const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    void* const context = deps.context;
    deps.call009E14A0(context, object);
    if (!*deps.g015BFF22) deps.call009DFED0(context, object);
    deps.call00A4BCF0(context, PointerAt(object, 0x34), object);
    if (std::uint8_t* const vehicle = PointerAt(object, 0x7C4)) {
        if (SlotTested(vehicle, deps)) {
            if (!(Field(object, 0x29C) & 0x4000000u)) {
                using Notify = void(__thiscall*)(void*, void*);
                VirtualEntry<Notify>(vehicle, 0x10)(vehicle, vehicle + 0x10);
                SetField(object, 0x29C, Field(object, 0x29C) | 0x4000000u);
            }
            void* const matrix = PointerAt(object, 0x20);
            deps.call005171A0(context, PointerAt(object, 0x7C4), matrix);
        }
    }
    std::uint8_t* const member = bytes + 0xBC0;
    deps.call00959A20(context, member);
    using Method = void(__thiscall*)(void*);
    VirtualEntry<Method>(member, 8)(member);
    if (ByteAt(object, 0xF4) & 0x20) {
        std::uint8_t* const vehicle = PointerAt(object, 0x7C4);
        if (vehicle && SlotTested(vehicle, deps)) {
            VirtualEntry<Method>(vehicle, 0xBC)(vehicle);
            if (Field(object, 0x7C8) == 1) {
                std::uint8_t* const again = PointerAt(object, 0x7C4);
                VirtualEntry<Method>(again, 0xBC)(again);
                deps.call0089C390(context, object, 2, 1);
            }
            std::uint8_t* const part = PointerAt(PointerAt(PointerAt(object, 0x7C4), 4), 0xC);
            float before;
            CopyWords(&before, part + 8, 1);
            deps.call00688F70(context, part, 1);
            const bool unchanged = before == FloatAt(part, 8); // ordered equality
            const std::uint16_t index = WordAt(PointerAt(object, 0x7C4), 8);
            if (unchanged)
                deps.call006A3960(context, Pointer(*deps.g01666880), index, 0);
            else
                deps.call006A4470(context, Pointer(*deps.g01666880), index, core::x87::Load(before), 0);
        }
    }
    std::int16_t model;
    std::memcpy(&model, bytes + 0x2E, 2);
    const auto* const info = static_cast<const std::uint8_t*>(deps.table015F73B0[model]);
    if (!info[0x8C] && *deps.g00F22034 != 1) return;

    const std::uint8_t* const position = PointerAt(object, 0x20) + 0x30;
    const __m128 dy = Minus(Scalar(position, 4), One(deps.g011DC4E0 + 1));
    const __m128 dx = Minus(Scalar(position, 0), One(deps.g011DC4E0));
    const __m128 dz = Minus(Scalar(position, 8), One(deps.g011DC4E0 + 2));
    const __m128 squared = Plus(Plus(Mul(dy, dy), Mul(dx, dx)), Mul(dz, dz));
    const __m128 nearDistance = One(deps.g0122E204);
    const __m128 range = Minus(One(deps.g0122F888), nearDistance);
    __m128 t = _mm_div_ss(Minus(_mm_sqrt_ss(squared), nearDistance), range);
    const __m128 one = One(deps.g00D50398);
    if (_mm_comigt_ss(_mm_setzero_ps(), t)) t = _mm_setzero_ps();
    else if (Single(t) > Single(one)) t = one;
    __m128 strength = Mul(Minus(one, t), One(deps.g0122E200));
    std::uint32_t* const statics = deps.address01230160;
    const __m128 minimum = One(reinterpret_cast<const float*>(statics + 17));
    if (!(Single(strength) > Single(minimum))) strength = minimum;
    const float limit = *deps.g00DAFA18;
    if (!(Single(strength) >= limit)) return;
    const float amount = Single(strength);

    std::uint32_t flags = statics[16];
    const __m128 limitBits = One(deps.g00DAFA18), offsetY = One(deps.g00EBE0D8);
    const auto put = [&](unsigned word, __m128 value) {
        const float single = Single(value);
        std::memcpy(statics + word, &single, 4);
    };
    if (!(flags & 1)) {
        const __m128 z = One(deps.g00EBE344);
        flags |= 1;
        statics[16] = flags;
        put(12, limitBits); put(13, offsetY); put(14, z);
    }
    if (!(flags & 2)) {
        flags |= 2;
        put(8, limitBits);
        const __m128 z = One(deps.g00EBE4C0);
        statics[16] = flags;
        put(9, offsetY); put(10, z);
    }
    const __m128 sideX = One(deps.g00DCE034), sideY = One(deps.g00EBDFA4);
    if (!(flags & 4)) {
        flags |= 4;
        statics[16] = flags;
        put(4, sideX); put(5, sideY); put(6, _mm_setzero_ps());
    }
    if (!(flags & 8)) {
        flags |= 8;
        statics[16] = flags;
        put(0, sideX); put(1, sideY); put(2, _mm_setzero_ps());
    }
    // Local vectors; the fourth components stay zero.
    float inFirst[4] = {}, inSecond[4] = {}, inThird[4] = {}, inFourth[4] = {};
    CopyWords(inFirst, statics + 12, 3);
    CopyWords(inSecond, statics + 8, 3);
    CopyWords(inThird, statics + 4, 3);
    CopyWords(inFourth, statics + 0, 3);

    alignas(16) float matrix[16] = {};
    alignas(16) float first[4] = {}, second[4] = {}, third[4] = {}, fourth[4] = {};
    deps.call008A4D00(context, object, matrix, 0x1A4);
    Transform(matrix, inFirst, first);
    deps.call008A4D00(context, object, matrix, 0x1A9);
    Transform(matrix, inSecond, second);
    deps.call008A4D00(context, object, matrix, 0x1A5);
    Transform(matrix, inThird, third);
    deps.call008A4D00(context, object, matrix, 0x4B0);
    const float* const m = matrix;
    const __m128 px = Plus(Plus(Plus(Mul(One(m + 0), One(inFourth)), Mul(One(m + 8), One(inFourth + 2))),
                                Mul(One(m + 4), One(inFourth + 1))), One(m + 12));
    const __m128 pySum = Plus(Plus(Mul(One(m + 1), One(inFourth)), Mul(One(m + 9), One(inFourth + 2))),
                              Mul(One(m + 5), One(inFourth + 1)));
    const __m128 pzSum = Plus(Mul(One(m + 2), One(inFourth)), Mul(One(m + 10), One(inFourth + 2)));
    const __m128 gapY = Minus(One(third + 1), One(first + 1));
    const __m128 gapZ = Minus(One(third + 2), One(first + 2));
    const __m128 py = Plus(pySum, One(m + 13));
    const __m128 pz = Plus(Plus(pzSum, Mul(One(m + 6), One(inFourth + 1))), One(m + 14));
    const __m128 squareZ = Mul(gapZ, gapZ);
    const __m128 sumZy = Plus(squareZ, Mul(gapY, gapY));
    const __m128 gapX = Minus(One(third), One(first));
    const __m128 keep = One(deps.g00F22030);
    const __m128 rest = Minus(One(deps.g00D50398), keep);
    const __m128 scaledX = Mul(rest, One(third));
    const __m128 gap = Plus(sumZy, Mul(gapX, gapX));
    const __m128 length = Plus(Mul(_mm_sqrt_ss(gap), One(deps.g00F2202C)), One(deps.g00F22028));
    const __m128 scaledY = Mul(One(third + 1), rest);
    const __m128 scaledZ = Mul(One(third + 2), rest);
    alignas(16) float middle[4] = {}, other[4] = {};
    middle[1] = Single(Plus(Mul(One(first + 1), keep), scaledY));
    middle[2] = Single(Plus(Mul(One(first + 2), keep), scaledZ));
    middle[0] = Single(Plus(Mul(One(first), keep), scaledX));
    fourth[0] = Single(px);
    fourth[1] = Single(py);
    fourth[2] = Single(pz);
    other[0] = Single(Plus(Mul(One(second), keep), Mul(rest, px)));
    other[1] = Single(Plus(Mul(One(second + 1), keep), Mul(py, rest)));
    other[2] = Single(Plus(Mul(One(second + 2), keep), Mul(pz, rest)));
    const float size = Single(length);

    alignas(16) float zero[4] = {};
    const auto draw = [&](const float* start, const float* end, const float* point) {
        float product;
        core::x87::MultiplyInto(*deps.g00F22024, *deps.g00F22028, product);
        std::uint32_t height;
        CopyWords(&height, &product, 1); // the original never reloads the product
        const std::uint32_t handle = *deps.g00F22284;
        zero[0] = zero[1] = zero[2] = 0.0f;
        const float scaled = Single(Mul(One(deps.g00F22024), _mm_load_ss(&size)));
        const float loaded = core::x87::Load(amount);
        std::uint32_t value, width;
        CopyWords(&value, &loaded, 1);
        CopyWords(&width, &scaled, 1);
        deps.call008C60E0(context, 0, 3, 0, start, end, point, zero, value, 0xFFFFFFFFu, handle, width,
                          height, height, 0xFFFFFFFFu, 0xFFFFFFFFu, 0);
    };
    draw(first, third, middle);
    draw(second, fourth, other);
}

namespace {
// Collision result entry of 0x006A6FC0/0x006A71C0: 0x60 bytes.
struct Hits { alignas(16) std::uint8_t bytes[16 * 0x60]; };
// Index chosen by the original's loop, or -1. The first zero handle ends it;
// 'closest' minimises +0x40,
// otherwise +0x18 is maximised. Only live, flagged entries count.
std::int32_t Choose(const Hits& hits, std::int32_t count, bool closest, const PedSlotDependencies& deps) {
    std::int32_t best = -1;
    for (std::int32_t i = 0; i < count; ++i) {
        const std::uint8_t* const entry = hits.bytes + i * 0x60;
        const std::uint32_t handle = Field(entry, 0);
        if (!handle) break; // the first empty entry ends the scan
        const auto* const target = static_cast<const std::uint8_t*>(deps.call00A72220(deps.context, handle));
        if (!target || !(target[0x24] & 1)) continue;
        if (best >= 0) {
            const std::uint8_t* const held = hits.bytes + best * 0x60;
            const bool better = closest ? _mm_comigt_ss(Scalar(held, 0x40), Scalar(entry, 0x40)) != 0
                                        : _mm_comigt_ss(Scalar(entry, 0x18), Scalar(held, 0x18)) != 0;
            if (!better) continue;
        }
        best = i;
    }
    return best;
}
}

namespace {
// The x87 comparison "product > *upper" (FLD upper; FCOMI) without touching the
// status condition codes: invalid on a NaN operand, and the effects of loading
// upper.
bool ExceedsX87(double product, const float* upper) {
    std::uint32_t bits;
    std::memcpy(&bits, upper, 4);
    const float loaded = core::x87::Load(*upper);
    std::uint64_t wide;
    std::memcpy(&wide, &product, 8);
    const bool nanProduct = (wide & 0x7FFFFFFFFFFFFFFFull) > 0x7FF0000000000000ull;
    if (nanProduct || (bits & 0x7FFFFFFFu) > 0x7F800000u) {
        static const std::uint32_t signaling = 0x7F800001u;
        float ignored = core::x87::Load(reinterpret_cast<const float&>(signaling)); // raises invalid
        static_cast<void>(ignored);
        return false;
    }
    // Ordered compare on sign-magnitude keys of the double forms (no flags).
    std::uint32_t loadedBits;
    std::memcpy(&loadedBits, &loaded, 4);
    const std::uint64_t exponent = (loadedBits >> 23) & 0xFF, mantissa = loadedBits & 0x7FFFFF;
    std::uint64_t other = static_cast<std::uint64_t>(loadedBits >> 31) << 63;
    if (exponent == 0xFF) other |= 0x7FF0000000000000ull;
    else if (exponent) other |= ((exponent + 896) << 52) | (mantissa << 29);
    else if (mantissa) {
        std::uint64_t m = mantissa, e = 897;
        while (!(m & 0x800000)) { m <<= 1; --e; }
        other |= (e << 52) | ((m & 0x7FFFFF) << 29);
    }
    const auto key = [](std::uint64_t value) {
        const std::int64_t magnitude = static_cast<std::int64_t>(value & 0x7FFFFFFFFFFFFFFFull);
        return value >> 63 ? -magnitude : magnitude;
    };
    return key(wide) > key(other);
}
}

void CPed::UpdateGroundSlot58(void* object, const float* matrix, const PedSlotDependencies& deps) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    void* const context = deps.context;
    if (Field(object, 0x29C) & 0x20000000u) return;
    if (*deps.g00F36DF8) {
        const std::uint32_t held = Field(object, 0x38);
        if (!held || held != Field(object, 0x7C4)) {
            if (ByteAt(object, 0x26C) & 1u) SetField(object, 0x26C, (Field(object, 0x26C) & ~1u) | 2u);
            const __m128 drop = Minus(Scalar(object, 0xB20), _mm_load_ss(matrix + 14));
            const bool moved = _mm_comigt_ss(drop, One(deps.g00EBDED4)) != 0 ||
                               (((Field(object, 0x26C) >> 1) & 1u) && _mm_comigt_ss(drop, One(deps.g00EBE35C)) != 0);
            if (!moved) {
                StoreScalar(object, 0xB24, One(deps.g00EBE00C));
                return;
            }
            SetField(object, 0x26C, Field(object, 0x26C) | 1u);
            const bool locked = ByteAt(object, 0xD00) != 0;
            StoreScalar(object, 0xB24, drop);
            if (locked) return;
            const std::uint8_t alpha = ByteAt(object, 0x298);
            if (!alpha) return;
            const std::uint8_t* const source = PointerAt(object, 0x20);
            const __m128 z = Scalar(source, 0x38);
            float point[4] = {};
            CopyWords(&point[0], source + 0x30, 1);
            CopyWords(&point[1], source + 0x34, 1);
            const __m128 one = One(deps.g00D50398);
            __m128 weight = Mul(_mm_cvtsi32_ss(_mm_setzero_ps(), alpha), One(deps.g00DCE034));
            if (_mm_comigt_ss(weight, one)) weight = one;
            const __m128 raised = Mul(Plus(Scalar(object, 0xAD8), one), weight);
            point[2] = Single(Plus(raised, Mul(Minus(one, weight), z)));
            deps.call0089E930(context, object, point, 0, 0);
            return;
        }
    }
    {
        std::uint8_t* const member = PointerAt(object, 0xA90);
        using Ask = std::uint8_t(__thiscall*)(void*);
        if ((VirtualEntry<Ask>(member, 0x18)(member) && *deps.g00F21EDC) || *deps.g0122F8C4) {
            deps.call008A09E0(context, object);
            return;
        }
    }
    std::uint8_t* const reference = bytes + 0xAC0;
    if (void* const held = PointerAt(object, 0xAC0)) {
        deps.call009E6580(context, held, reference);
        SetField(object, 0xAC0, 0);
    }
    if (ByteAt(object, 0x26C) & 1u) SetField(object, 0x26C, (Field(object, 0x26C) & ~1u) | 2u);
    const std::uint8_t* const related = PointerAt(object, 0x6C);
    const bool flagged = related && related[0xE];
    if (static_cast<std::int32_t>(Field(object, 0x7C8)) > 3) return;
    if (WordAt(PointerAt(object, 0x38), 8) == 0xFFFF) return;
    if (!flagged && (!(ByteAt(object, 0x24) & 1) || (ByteAt(object, 0x26C) & 4))) return;
    if (Field(object, 0x29C) & 0x20000000u) return;
    if ((Field(PointerAt(object, 0xA90), 0x50) >> 6) & 1u) {
        SetField(object, 0x26C, Field(object, 0x26C) | 1u);
        return;
    }
    __m128 reach = Mul(One(deps.g011DDE7C), One(deps.g00DCEA38));
    const __m128 least = One(deps.g00DCB2A4);
    if (_mm_comigt_ss(least, reach)) reach = least;
    const bool airborne = ((Field(object, 0x26C) >> 1) & 1u) != 0;
    const __m128 one = One(deps.g00D50398);
    float length = *deps.g00D50398;
    if (airborne) length = Single(Plus(Mul(Mul(reach, One(deps.g00DCC5FC)), least), one));

    std::uint32_t surface = 0, material = 0;
    void* found = nullptr;
    float height = 0.0f;
    alignas(16) float normal[4] = {};

    if (*deps.g0122F8BD) {
        const float loaded = core::x87::Load(length);
        float highest = 0.0f;
        const float step = core::x87::Load(*deps.g00D57060);
        const float radius = core::x87::Load(*deps.g00F21EE0);
        const std::uint8_t hit = deps.call008A13B0(context, matrix + 12, &height, &highest, radius, step, loaded, normal,
                                                   &surface);
        height = highest;
        if (!hit) return;
        std::uint8_t* const member = PointerAt(object, 0xA90);
        using Ask = std::uint8_t(__thiscall*)(void*);
        if (!VirtualEntry<Ask>(member, 0x20)(member)) return;
    } else {
        Hits near;
        deps.call00401020(context, near.bytes, 0x60, 0x10, deps.address00425360);
        float start[4] = {}, end[4] = {};
        CopyWords(start, matrix + 12, 3);
        CopyWords(end, matrix + 12, 2);
        end[2] = Single(Minus(_mm_load_ss(matrix + 14), _mm_load_ss(&length)));
        alignas(16) float segment[8] = {};
        deps.call00534930(context, segment, start, end);
        const std::uint32_t target = Field(object, 0x38);
        const std::int32_t count = deps.call006A6FC0(context, Pointer(*deps.g01666880), segment, near.bytes, target, 0xAE,
                                                     0xFFFFFFFFu, 7, 0x10, 0);
        const std::int32_t best = Choose(near, count, true, deps);
        Hits far;
        Hits* chosen = &near;
        std::int32_t index = best;
        if (best < 0) {
            if (!((Field(object, 0x26C) >> 1) & 1u)) return;
            deps.call00401020(context, far.bytes, 0x60, 0x10, deps.address00425360);
            const __m128 margin = One(deps.g00F21D2C);
            float low[4] = {}, high[4] = {};
            CopyWords(low, matrix + 12, 2);
            CopyWords(high, matrix + 12, 2);
            low[2] = Single(Minus(_mm_load_ss(matrix + 14), margin));
            const __m128 rest = Minus(_mm_load_ss(&length), margin);
            high[2] = Single(Minus(_mm_load_ss(matrix + 14), rest));
            alignas(16) float unused[8] = {};
            deps.call00534930(context, unused, low, high);
            const float offset = core::x87::Load(*deps.g00F21D2C);
            const std::uint32_t again = Field(object, 0x38);
            const std::int32_t total = deps.call006A71C0(context, Pointer(*deps.g01666880), low, high, offset, far.bytes,
                                                         again, 0xAE, 0xFFFFFFFFu, 7, 1, 0x10, 0);
            index = Choose(far, total, false, deps);
            if (index < 0) return;
            chosen = &far;
        }
        const std::uint8_t* const entry = chosen->bytes + index * 0x60;
        if (const std::uint32_t handle = Field(entry, 0)) {
            if (deps.call00A72220(context, handle)) {
                void* const target = deps.call00A72220(context, Field(entry, 0));
                if (deps.call004E0460(context, target)) {
                    void* const again = deps.call00A72220(context, Field(entry, 0));
                    if (deps.call00426800(context, again) == object) return;
                }
            }
        }
        CopyWords(&height, entry + 0x18, 1);
        surface = Field(entry, 0x48);
        material = WordAt(entry, 0x52);
        CopyWords(normal, entry + 0x20, 4);
        found = deps.call00A72220(context, Field(entry, 0));
        std::uint8_t* const member = PointerAt(object, 0xA90);
        using Ask = std::uint8_t(__thiscall*)(void*);
        if (!VirtualEntry<Ask>(member, 0x20)(member)) return;
    }

    SetField(object, 0x26C, Field(object, 0x26C) | 1u);
    float contact;
    {
        const __m128 below = Minus(_mm_load_ss(matrix + 14), One(deps.g00D50398));
        __m128 lift = One(deps.g00DCC5FC);
        const __m128 gap = Minus(_mm_load_ss(&height), below);
        __m128 rate = One(deps.g00F21ED4);
        lift = _mm_div_ss(lift, rate);
        rate = Mul(rate, One(deps.g00D69824));
        contact = Single(Mul(Plus(gap, lift), rate));
    }
    float velocity[3];
    CopyWords(velocity, deps.call0069A800(context), 3);
    {
        std::uint8_t* const part = PointerAt(PointerAt(object, 0x38), 4);
        using Real = double(__thiscall*)(void*);
        float scale;
        core::x87::NarrowInto(VirtualEntry<Real>(part, 0x38)(part), scale);
        // The first component keeps the scale as destination, the others the value.
        velocity[0] = Single(Mul(_mm_load_ss(&scale), _mm_load_ss(&velocity[0])));
        velocity[1] = Single(Mul(_mm_load_ss(&velocity[1]), _mm_load_ss(&scale)));
        velocity[2] = Single(Mul(_mm_load_ss(&velocity[2]), _mm_load_ss(&scale)));
        void* const provider = deps.call009E86F0(context, object);
        float weight;
        core::x87::NarrowInto(VirtualEntry<Real>(provider, 0x24)(provider), weight);
        const __m128 factor = Mul(_mm_load_ss(&contact), One(deps.g00EBDED4));
        const __m128 mass = _mm_load_ss(&weight);
        alignas(16) float force[4] = {};
        force[0] = Single(Mul(Mul(factor, _mm_load_ss(&velocity[0])), mass));
        force[1] = Single(Mul(Mul(_mm_load_ss(&velocity[1]), factor), mass));
        force[2] = Single(Mul(Mul(_mm_load_ss(&velocity[2]), factor), mass));
        deps.call00A47C30(context, object, force);
        using Speed = const float*(__thiscall*)(void*, const float*);
        const float* const speed = VirtualEntry<Speed>(object, 0xEC)(object, force);
        __m128 dot = Plus(Mul(_mm_load_ss(speed + 2), _mm_load_ss(normal + 2)),
                          Mul(_mm_load_ss(speed + 1), _mm_load_ss(normal + 1)));
        dot = Plus(dot, Mul(_mm_load_ss(speed), _mm_load_ss(normal)));
        dot = Mul(dot, One(_mm_comigt_ss(_mm_setzero_ps(), dot) ? deps.g00F21ECC : deps.g00F21ED0));
        float bounded = Single(dot);
        std::uint8_t* const next = PointerAt(PointerAt(object, 0x38), 4);
        const double answer = VirtualEntry<Real>(next, 0x38)(next);
        // FLD upper and FCOMI against the unrounded product, then FST.
        const double product = core::x87::MultiplyWide(answer, bounded);
        core::x87::NarrowInto(product, bounded);
        if (ExceedsX87(product, deps.g00DCEA38))
            bounded = *deps.g00DCEA38;
        else if (_mm_comigt_ss(One(deps.g00EBE65C), _mm_load_ss(&bounded)))
            bounded = *deps.g00EBE65C;
        void* const other = deps.call009E86F0(context, object);
        const double measured = VirtualEntry<Real>(other, 0x24)(other);
        float single, vertical;
        core::x87::NarrowInto(measured, single);
        core::x87::NarrowInto(core::x87::MultiplyWide(measured, bounded), vertical);
        alignas(16) float push[4] = {};
        push[0] = push[1] = Single(Mul(_mm_load_ss(&single), One(deps.g00DECD60)));
        push[2] = vertical;
        deps.call00A47C30(context, object, push);
    }
    // Position, then the found height, then the normal.
    const float x = core::x87::Load(matrix[12]);
    std::uint32_t y, z;
    CopyWords(&y, matrix + 13, 1);
    CopyWords(&z, matrix + 14, 1);
    std::memcpy(bytes + 0xAD0, &x, 4);
    SetField(object, 0xAD4, y);
    SetField(object, 0xAD8, z);
    const float w = core::x87::Load(matrix[15]);
    std::memcpy(bytes + 0xADC, &w, 4);
    std::memcpy(bytes + 0xAD8, &height, 4);
    alignas(16) float target[4] = {};
    CopyWords(target, matrix + 12, 2);
    std::memcpy(bytes + 0xB10, normal, 16);
    const bool locked = ByteAt(object, 0xD00) != 0;
    target[2] = Single(Plus(Scalar(object, 0xAD8), One(deps.g00D50398)));
    if (!locked) deps.call0089E930(context, object, target, 0, 0);
    SetField(object, 0x14C, surface);
    deps.call00AAE360(context, bytes + 0x3D0, surface, found, material);
    if (!found) return;
    if (!deps.call004E0460(context, found)) return;
    if (void* const previous = PointerAt(object, 0xAC0)) deps.call009E6580(context, previous, reference);
    SetField(object, 0xAC0, Address(found));
    deps.call009E6550(context, found, reference);
}
} }

// ======================================================================
// NonvirtualMethods
// ======================================================================
namespace reiv { namespace game {
namespace {
void SetByte(void* object, std::uint32_t offset, std::uint8_t value) {
    static_cast<std::uint8_t*>(object)[offset] = value;
}
// The object pointed to by object+0xB40 while bit 2 of object+0x26C is set.
std::uint8_t* ObjectB40(const void* object) {
    return (ByteAt(object, 0x26C) & 4) ? PointerAt(object, 0xB40) : nullptr;
}
void AttachMember(void* object, std::uint32_t offset, void* member, const PedMethodDependencies& deps) {
    SetField(object, offset, Address(member));
    SetField(member, 0xC, Address(object));
    deps.call00686AD0(deps.context, PointerAt(object, offset), 0x40, 1);
}
void ApplyHeading(void* object) {
    using Apply = void(__thiscall*)(void*, float);
    const Apply apply = VirtualEntry<Apply>(object, 0xC);
    apply(object, core::x87::Load(FloatAt(object, 0xAB0)));
}
}

std::uint8_t CPed::GetByteA71(const void* object) { return ByteAt(object, 0xA71); }
void CPed::SetByteA71(void* object, std::uint8_t value) { SetByte(object, 0xA71, value); }
void CPed::SetFieldBB0To1B6(void* object) { SetField(object, 0xBB0, 0x1B6); }

std::uint32_t CPed::GetBlock60Of228(const void* object) {
    const std::uint32_t owner = Field(object, 0x228);
    return owner ? owner + 0x60 : 0;
}

void CPed::SetFloatAB0(void* object, const float& value) { StoreScalar(object, 0xAB0, _mm_load_ss(&value)); }
void CPed::SetFloatAB4(void* object, const float& value) { StoreScalar(object, 0xAB4, _mm_load_ss(&value)); }

std::uint32_t CPed::GetFieldB40IfFlag26C(const void* object) { return Address(ObjectB40(object)); }

void CPed::SetState7C8(void* object, std::uint32_t value, const PedMethodDependencies& deps) {
    SetField(object, 0x7C8, value);
    SetField(object, 0x7CC, *deps.g011DDE74);
}

void CPed::AttachMember7C0(void* object, void* member, const PedMethodDependencies& deps) {
    AttachMember(object, 0x7C0, member, deps);
}

void CPed::AttachMember7C4(void* object, void* member, const PedMethodDependencies& deps) {
    AttachMember(object, 0x7C4, member, deps);
}

std::uint8_t CPed::QueryObjectB40(void* object, const PedMethodDependencies& deps) {
    std::uint8_t* vehicle = ObjectB40(object);
    return vehicle ? deps.call009C5D60(deps.context, vehicle, object) : std::uint8_t{0};
}

void CPed::SetTimedFloatA74(void* object, const float& value, const PedMethodDependencies& deps) {
    StoreScalar(object, 0xA74, _mm_load_ss(&value));
    SetField(object, 0xA78, *deps.g011DDE74);
    SetByte(object, 0xA7C, 1);
}

void CPed::ReleaseListD68(void* object, const PedMethodDependencies& deps) {
    auto* slot = static_cast<std::uint8_t*>(object) + 0xD68;
    for (unsigned i = 0; i < 4; ++i, slot += 4)
        if (std::uint8_t* child = PointerAt(slot, 0))
            deps.call009E6580(deps.context, child, slot);
}

void CPed::ExpireState7C8(void* object, const PedMethodDependencies& deps) {
    if (Field(object, 0x7C8) == 6 && *deps.g011DDE74 - Field(object, 0x7CC) > 1000u)
        deps.call008A6910(deps.context, object, 1, 1, 1);
}

std::uint32_t CPed::TestState210(const void* object) {
    if (ByteAt(object, 0x210)) {
        const std::uint32_t state = Field(object, 0xA84);
        if (state == 1 || state == 2) return 1;
    }
    return Field(object, 0x224) == 0 ? 1u : 0u;
}

std::uint8_t CPed::CompareIndex264(void* object, const PedMethodDependencies& deps) {
    if (!(Field(object, 0x264) & 0x8000)) return 0;
    const std::int32_t index = deps.call0089E250(deps.context, object);
    if (index < 0) return 0;
    return deps.call009E3000(deps.context, object, 0) == index ? 1 : 0;
}

std::uint32_t CPed::TestFlags26C(const void* object) {
    if (ByteAt(object, 0x26C) & 4) return 1;
    if ((ByteAt(object, 0x1E2) & 0xF) < 2) return 0;
    const std::uint8_t* target = PointerAt(object, 0x1BC);
    return target && (Field(target, 0x28) & 0x3C0) == 0x80 ? 1u : 0u;
}

void CPed::ReleaseObjectD78(void* object, const PedMethodDependencies& deps) {
    std::uint8_t* child = PointerAt(object, 0xD78);
    if (!child) return;
    deps.call00C68930(deps.context, child, object);
    SetField(object, 0xD78, 0);
    SetField(object, 0xD88, 0);
    SetField(object, 0xD84, 0);
    SetField(object, 0xD80, 0);
}

void CPed::ReleaseSlotD30(void* object, const PedMethodDependencies& deps) {
    if (Field(object, 0xD34)) SetField(object, 0xD34, 0);
    auto* slot = static_cast<std::uint8_t*>(object) + 0xD30;
    std::uint8_t* held = PointerAt(slot, 0);
    if (!held) return;
    const std::uint32_t index = *deps.g017237B0;
    // fs:[0x2C] is the thread's array of TLS blocks.
    const std::uint8_t* const block =
        reinterpret_cast<const std::uint8_t* const*>(static_cast<std::uintptr_t>(__readfsdword(0x2C)))[index];
    if ((Field(block, 0x70) >> 3) & 1)
        deps.call0089BD00(deps.context, held, slot);
    else
        deps.call009E6580(deps.context, held, slot);
}

void CPed::DetachObjectB40(void* object, std::uint32_t argument, const PedMethodDependencies& deps) {
    SetField(object, 0x24, Field(object, 0x24) | 0x400);
    if (!(ByteAt(object, 0x26C) & 4)) return;
    auto* slot = static_cast<std::uint8_t*>(object) + 0xB40;
    std::uint8_t* vehicle = PointerAt(object, 0xB40);
    if (!vehicle) return;
    if (PointerAt(vehicle, 0xFA0) == object)
        deps.call009C5B00(deps.context, vehicle, argument);
    else
        deps.call009C5760(deps.context, vehicle, object);
    vehicle = PointerAt(slot, 0);
    SetField(object, 0x26C, Field(object, 0x26C) & 0xFFFFFFFBu);
    if (vehicle) deps.call009E6580(deps.context, vehicle, slot);
    SetField(slot, 0, 0);
}

void CPed::SetThresholdFlags214(void* object, const float& value, const PedMethodDependencies& deps) {
    const __m128 first = _mm_load_ss(deps.g00DCEA38);
    const __m128 input = _mm_load_ss(&value);
    const std::uint8_t belowFirst = _mm_comigt_ss(first, input) ? 1 : 0;
    const __m128 second = _mm_load_ss(deps.g00D8F340);
    const std::uint8_t aboveSecond = _mm_comigt_ss(second, input) ? 1 : 0;
    SetByte(object, 0x212, belowFirst);
    SetByte(object, 0x211, aboveSecond);
    const std::uint8_t notPositive = _mm_comige_ss(_mm_setzero_ps(), input) ? 1 : 0;
    SetByte(object, 0x210, notPositive);
    StoreScalar(object, 0x214, input);
}

void CPed::ReleaseState264(void* object, std::uint8_t immediate, const PedMethodDependencies& deps) {
    // A false first query skips only the three calls; the state is cleared anyway.
    if (deps.call008A5700(deps.context, object)) {
        if (immediate)
            deps.call009E3980(deps.context, object, 0, 0, 1);
        else
            deps.call009E30A0(deps.context, object, 0, 0);
        const std::uint32_t first = Field(object, 0xE58);
        if (first != 0xFFFFFFFFu) {
            const std::uint32_t second = Field(object, 0xE5C);
            if (second != 0xFFFFFFFFu)
                deps.call009E3540(deps.context, object, 0, first, second, 0xFFFFFFFFu, 0, 0);
        }
    }
    SetField(object, 0x264, Field(object, 0x264) & 0xFFFF7FFFu);
    SetField(object, 0xE50, 0);
    deps.call008A57E0(deps.context, object, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

std::uint32_t CPed::DispatchTask38(void* object, const PedMethodDependencies& deps) {
    const std::uint32_t related = Field(object, 0x38);
    if (related && related == Field(object, 0x7C4)) {
        const std::uint8_t* list = PointerAt(object, 0x224) + 0x44;
        std::uint8_t* node = nullptr;
        for (unsigned i = 0; i < 5; ++i)
            if (Field(list, i * 4)) {
                node = PointerAt(list, i * 4);
                break;
            }
        bool handled = false;
        if (node) {
            while (std::uint8_t* next = PointerAt(node, 8)) node = next;
            using Query = std::uint32_t(__thiscall*)(void*);
            if (VirtualEntry<Query>(node, 0xC)(node) == 0xDA) {
                deps.call00ABCFD0(deps.context, node, object, 1);
                handled = true;
            }
        }
        if (!handled) deps.call008A6910(deps.context, object, 1, 1, 1);
    }
    return deps.call00A476B0(deps.context, object);
}

void CPed::UpdateMember7C4(void* object, std::uint8_t release, const PedMethodDependencies& deps) {
    std::uint8_t* member = PointerAt(object, 0x7C4);
    if (!member) return;
    using Apply = void(__thiscall*)(void*, void*);
    if (release) {
        deps.call005171A0(deps.context, member, Field(object, 0x20));
        member = PointerAt(object, 0x7C4);
        VirtualEntry<Apply>(member, 0x10)(member, member + 0x10);
        SetField(object, 0x29C, Field(object, 0x29C) & 0xFBFFFFFFu);
    } else {
        if (!(Field(object, 0x29C) & 0x04000000u)) {
            VirtualEntry<Apply>(member, 0x10)(member, member + 0x10);
            SetField(object, 0x29C, Field(object, 0x29C) | 0x04000000u);
        }
        const std::uint32_t matrix = Field(object, 0x20);
        deps.call005171A0(deps.context, PointerAt(object, 0x7C4), matrix);
    }
    const std::uint16_t id = WordAt(PointerAt(object, 0x7C4), 8);
    if (id != 0xFFFF)
        deps.call006A3960(deps.context, Pointer(*deps.g01666880), id, 0);
}

std::uint8_t CPed::TestAvailability(void* object, std::uint8_t first, std::uint8_t second,
                                    const PedMethodDependencies& deps) {
    if (second) {
        if (std::uint8_t* related = PointerAt(object, 0x6C)) {
            if (ByteAt(related, 0xE)) return 0;
            using Query = std::uint8_t(__thiscall*)(void*);
            if (!VirtualEntry<Query>(related, 0x60)(related)) return 0;
        }
    }
    if ((ByteAt(object, 0x26C) & 4) && !first) return 0;
    std::uint8_t* const player = static_cast<std::uint8_t*>(deps.call008788D0(deps.context, 0));
    const std::uint32_t owner = Field(player, 0x228);
    const std::int32_t index = static_cast<std::int32_t>(Field(Pointer(owner ? owner + 0x60 : 0), 0x3D4));
    if (index >= 0 &&
        deps.call00A66C40(deps.context, deps.address01662178 + static_cast<std::uint32_t>(index) * 0x5Cu, object))
        return 0;
    const std::uint8_t state = ByteAt(object, 0xA70);
    return state == 2 || state == 3 ? 0 : 1;
}

void CPed::ApplyHeadingAB0(void* object, const PedMethodDependencies& deps) {
    if (static_cast<std::int32_t>(Field(object, 0x7C8)) > 3) return;
    if (!(ByteAt(object, 0x26C) & 1) &&
        _mm_comigt_ss(Scalar(PointerAt(object, 0x20), 0x28), _mm_load_ss(deps.g00EBE034))) {
        std::uint8_t* const data = PointerAt(object, 0x224);
        bool apply = deps.call009C3090(deps.context, data) != 0;
        if (!apply) {
            const std::uint8_t* related = PointerAt(object, 0x6C);
            if (!related || !ByteAt(related, 0xE)) {
                std::uint8_t* member = PointerAt(object, 0xA90);
                using Query = std::uint8_t(__thiscall*)(void*);
                apply = VirtualEntry<Query>(member, 0x18)(member) != 0;
            }
        }
        if (!apply) {
            std::uint8_t* const entries = PointerAt(object, 0x224) + 0x2E0;
            apply = deps.call00426910(deps.context, entries, 0x6C, 0) != 0 ||
                    deps.call00426910(deps.context, entries, 0xFE, 0) != 0;
        }
        if (apply) ApplyHeading(object);
        return;
    }
    if ((ByteAt(object, 0x1E2) & 0xF) >= 2 || (ByteAt(object, 0x26C) & 4)) return;
    ApplyHeading(object);
}
} }

// ======================================================================
// Routines (non-virtual, second group)
// ======================================================================
namespace reiv { namespace game {
namespace {
std::uint16_t HalfAt(const void* object, std::uint32_t offset) {
    std::uint16_t value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 2);
    return value;
}
void* FromDword(std::uint32_t value) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)); }
// Twelve floats of a 4x4 matrix (the fourth column is left alone), each through
// x87, which quiets signaling NaNs; read and stored one by one.
void CopyMatrixX87(void* output, const void* input) {
    for (std::uint32_t row = 0; row < 0x40; row += 0x10)
        for (std::uint32_t at = row; at < row + 0xC; at += 4) {
            const float value = core::x87::Load(FloatAt(input, at));
            std::memcpy(static_cast<std::uint8_t*>(output) + at, &value, 4);
        }
}
} // namespace

void CPed::UpdateFloatD38(void* object, const PedRoutineDependencies& deps) {
    if (ByteAt(object, 0x2A2) & 1) return;
    std::uint8_t* const member = static_cast<std::uint8_t*>(object) + 0x580;
    const std::uint32_t time = deps.call00A58E00(deps.context, member);
    if (!time) {
        SetField(object, 0xD38, 0);
        return;
    }
    float length;
    core::x87::UnsignedMultiplyInto(time + 0x32, *deps.g00DCB2AC, length);
    void* list = nullptr;
    deps.call00A58E60(deps.context, member, &list);
    if (list) {
        const std::int32_t count = HalfAt(list, 0x24);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const entry = PointerAt(PointerAt(list, 0x20), static_cast<std::uint32_t>(i) * 4);
            if (entry && ByteAt(entry, 0) == 0x16)
                deps.call008A0540(deps.context, object, entry, core::x87::Load(length), static_cast<std::uint32_t>(i));
        }
    }
    std::memcpy(static_cast<std::uint8_t*>(object) + 0xD38, &length, 4);
}

void CPed::ApplyScaledVectorA90(void* object, const float& step, const PedRoutineDependencies& deps) {
    if (!(ByteAt(object, 0x26C) & 1) && !((Field(PointerAt(object, 0xA90), 0x50) >> 6) & 1)) return;
    if ((ByteAt(object, 0x1E2) & 0xF) >= 2) return;
    const std::uint32_t related = Field(object, 0x38);
    if (related && related == Field(object, 0x7C4)) return;
    __declspec(align(16)) float vector[4] = {};
    std::uint8_t* const member = PointerAt(object, 0xA90);
    using Read = void(__thiscall*)(void*, float*, float);
    VirtualEntry<Read>(member, 0x10)(member, vector, core::x87::Load(step));
    void* const source = deps.call009E86F0(deps.context, object);
    using Scale = float(__thiscall*)(void*);
    const float scale = VirtualEntry<Scale>(source, 0x24)(source);
    const __m128 factor = _mm_load_ss(&scale);
    __m128 x = _mm_mul_ss(_mm_load_ss(&vector[0]), factor);
    __m128 y = _mm_mul_ss(_mm_load_ss(&vector[1]), factor);
    __m128 z = _mm_mul_ss(_mm_load_ss(&vector[2]), factor);
    const __m128 inverse = _mm_div_ss(_mm_load_ss(deps.g00D50398), _mm_load_ss(&step));
    __declspec(align(16)) float result[4] = {};
    _mm_store_ss(&result[0], _mm_mul_ss(x, inverse));
    _mm_store_ss(&result[1], _mm_mul_ss(inverse, y));
    _mm_store_ss(&result[2], _mm_mul_ss(z, inverse));
    deps.call00A47C30(deps.context, object, result);
}

std::uint8_t CPed::SetState264(void* object, std::uint32_t argument, const PedRoutineDependencies& deps) {
    __declspec(align(16)) float first[4] = {};
    __declspec(align(16)) float second[4] = {};
    if (deps.call0089E1F0(deps.context, object)) {
        const std::int32_t index = deps.call0089E250(deps.context, object);
        if (index >= 0) {
            if (!(Field(object, 0x264) & 0x8000u) &&
                (Field(object, 0xE58) == 0xFFFFFFFFu || Field(object, 0xE5C) == 0xFFFFFFFFu)) {
                const std::int32_t found = deps.call009E3000(deps.context, object, 0);
                if (found != -1) {
                    const std::uint32_t value = deps.call009E3020(deps.context, object, 0);
                    deps.call008A57E0(deps.context, object, static_cast<std::uint32_t>(found), value);
                }
            }
            if (argument != 0xFFFFFFFFu) deps.call008AB9C0(deps.context, object, first, second);
            const std::uint32_t mapped = deps.call008A5780(deps.context, object, static_cast<std::uint32_t>(index));
            if (deps.call009E30F0(deps.context, object) < 2 || deps.call009E3000(deps.context, object, 0) != -1) {
                deps.call009E3540(deps.context, object, 0, static_cast<std::uint32_t>(index), mapped, argument, first, second);
                SetField(object, 0x264, Field(object, 0x264) | 0x8000u);
                SetField(object, 0xE50, 0);
            }
        }
    }
    return deps.call008A5700(deps.context, object);
}

std::uint8_t CPed::CopyMatrix(void* object, void* output, std::uint32_t argument, const PedRoutineDependencies& deps) {
    using Get = void*(__thiscall*)(void*);
    const auto lookup = [object]() -> void* {
        if (VirtualEntry<Get>(object, 0xA0)(object)) {
            void* const owner = VirtualEntry<Get>(object, 0xA0)(object);
            return VirtualEntry<Get>(owner, 0xE0)(owner);
        }
        return PointerAt(object, 0x100);
    };
    if (!lookup()) {
        CopyMatrixX87(output, PointerAt(object, 0x20));
        return 0;
    }
    const void* const data = lookup();
    const std::uint32_t index = deps.call00A4B8D0(deps.context, Field(data, 4), argument);
    CopyMatrixX87(output, deps.call0089E980(deps.context, object, index));
    return ByteAt(object, 0x29F) & 1;
}

void CPed::UpdateStateB90(void* object, const PedRoutineDependencies& deps) {
    if (Field(object, 0xA84) == 2 || (ByteAt(object, 0x26C) & 4)) deps.call0089D1B0(deps.context, object, 1);
    deps.call0089F9C0(deps.context, object);
    std::uint8_t* const member = PointerAt(object, 0xA90);
    using Apply = void(__thiscall*)(void*);
    VirtualEntry<Apply>(member, 4)(member);
    const std::uint8_t* const velocity = PointerAt(object, 0xA90);
    const __m128 x = Scalar(velocity, 4);
    const __m128 y = Scalar(velocity, 8);
    __m128 length = _mm_add_ss(_mm_mul_ss(y, y), _mm_mul_ss(x, x));
    length = _mm_sqrt_ss(length);
    if (_mm_comigt_ss(_mm_setzero_ps(), length)) length = _mm_setzero_ps();
    else if (_mm_comigt_ss(length, _mm_load_ss(deps.g00DCD0EC))) length = _mm_load_ss(deps.g00DCD0EC);
    float speed;
    _mm_store_ss(&speed, length);
    const std::uint32_t state = deps.call00A28660(deps.context, core::x87::Load(speed));
    SetField(object, 0xB90, state);
    if (state != 3 && state != 4) return;
    const std::uint8_t* const related = PointerAt(object, 0x6C);
    if (related && ByteAt(related, 0xE)) return;
    const std::uint8_t* const entries = PointerAt(object, 0x224) + 0x44;
    bool match = false;
    for (std::uint32_t i = 0; i < 5; ++i) {
        if (!Field(entries, i * 4)) continue;
        std::uint8_t* const entry = PointerAt(entries, i * 4);
        if (entry) {
            using Kind = std::uint32_t(__thiscall*)(void*);
            match = VirtualEntry<Kind>(entry, 0xC)(entry) == 0x390 &&
                _mm_comige_ss(_mm_load_ss(deps.g016394E4), _mm_load_ss(deps.g00DCB2A8));
        }
        break;
    }
    const std::uint32_t found = deps.call00426850(deps.context, PointerAt(object, 0x224) + 0x44, 0x3B8);
    if (match || found) return;
    deps.call00987730(deps.context, 2, PointerAt(object, 0x20) + 0x30, object, 0, 0, 0.0f);
}

void CPed::UpdateVectorBE0(void* object, const PedRoutineDependencies& deps) {
    if (deps.call009EBFF0(deps.context, PointerAt(object, 0x78), 0x80000000u, 1) &&
        !deps.call00426910(deps.context, PointerAt(object, 0x224) + 0x2E0, 0x410, 0)) {
        const std::uint32_t* source;
        if (!ByteAt(object, 0x218) && ByteAt(object, 0x219) && Field(object, 0x228) && Field(object, 0xBA8) == 0x47) {
            source = deps.g0108A340;
        } else {
            using Notify = void(__thiscall*)(void*);
            VirtualEntry<Notify>(object, 0xD0)(object);
            source = deps.g00F36DB0;
        }
        const std::uint32_t x = source[0], y = source[1], z = source[2];
        SetField(object, 0xBE0, x);
        SetField(object, 0xBE4, y);
        SetField(object, 0xBE8, z);
        SetField(object, 0xBEC, source[3]);
    }
    if (ByteAt(object, 0x26C) & 4) {
        const std::int32_t model = static_cast<std::int16_t>(HalfAt(object, 0x2E));
        const void* const info = PointerAt(deps.table015F73B0, static_cast<std::uint32_t>(model) * 4);
        SetField(object, 0xBA8, (Field(info, 0x120) & 2) ? 0x45 : 0x46);
    }
    const std::uint32_t related = Field(object, 0x38);
    if (!(related && related == Field(object, 0x7C4)) && !deps.call0089C780(deps.context, object) &&
        static_cast<std::int32_t>(Field(object, 0xB90)) <= 2 && !((Field(object, 0x2A0) >> 15) & 1))
        return;
    void* const animation = deps.call009EBFF0(deps.context, PointerAt(object, 0x78), 0x80000u, 1);
    if (animation) deps.call00A4DBC0(deps.context, animation, core::x87::Load(*deps.g00EBE008));
}

void CPed::UpdateHandle7A8(void* object, const PedRoutineDependencies& deps) {
    if (Field(PointerAt(object, 0x21C), 0x12C) == 2 && !(ByteAt(object, 0x26C) & 4) && !ByteAt(object, 0x211) &&
        !deps.call00444410(deps.context, object) && deps.call00445FD0(deps.context) && *deps.g00F27A40) {
        if (!deps.call0080E600(deps.context, Field(object, 0x7A8))) {
            const std::uint8_t* const pool = *deps.g018A82AC;
            const std::int32_t index = static_cast<std::int32_t>(Address(object) - Field(pool, 0)) /
                static_cast<std::int32_t>(Field(pool, 0xC));
            const std::uint32_t handle = (static_cast<std::uint32_t>(index) << 8) +
                PointerAt(pool, 4)[index];
            const std::uint32_t created = deps.call00812700(deps.context, 1, 2, handle, 2, deps.address00E93B80);
            SetField(object, 0x7A8, created);
            deps.call00810DC0(deps.context, 3, created, 1);
            const float value = core::x87::Load(*deps.g00E998B0);
            deps.call0080E720(deps.context, 0, Field(object, 0x7A8), value);
            deps.call00810DC0(deps.context, 0xD, Field(object, 0x7A8), 1);
            // Buffer at +0x78 of the first TLS block.
            const auto block = [] {
                return static_cast<std::uint8_t*>(*reinterpret_cast<void* const*>(
                    static_cast<std::uintptr_t>(__readfsdword(0x2C)))) + 0x78;
            };
            deps.call007E6DF0(deps.context, deps.address00E93B8C, block());
            deps.call00811200(deps.context, 0x11, Field(object, 0x7A8), block());
            deps.call00810DC0(deps.context, 0xF, Field(object, 0x7A8), 0);
        }
        const std::uint32_t time = HalfAt(object, 0x2C) + *deps.g011DDE84;
        deps.call00810DC0(deps.context, 5, Field(object, 0x7A8), (time / 500) & 1 ? 0x30 : 0x32);
        return;
    }
    if (deps.call0080E600(deps.context, Field(object, 0x7A8))) {
        deps.call0080E620(deps.context, Field(object, 0x7A8), 1);
        SetField(object, 0x7A8, 0xFFFFFFFFu);
    }
}
} }
