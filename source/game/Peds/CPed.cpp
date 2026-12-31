#include "game/Peds/CPed.h"
#include "core/X87.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <emmintrin.h>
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
// 0x005090F0: the object's matrix, or one built from position and heading
// (0x009E9440).
void CopyWorldMatrix(void* object, float* output, const PedSlotDependencies& deps) {
    if (const std::uint8_t* const matrix = PointerAt(object, 0x20)) {
        CopyRows(output, matrix);
        return;
    }
    const auto* const position = static_cast<const std::uint8_t*>(object) + 0x10;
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
} }
