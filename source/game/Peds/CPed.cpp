#include "game/Peds/CPed.h"
#include "core/X87.h"
#include <cstdint>
#include <cstring>
#include <initializer_list>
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
} }
