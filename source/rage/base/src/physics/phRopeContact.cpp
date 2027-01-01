#include "phRopeContact.h"
#include <xmmintrin.h>
#include "core/X87.h"

namespace reiv { namespace rage {
using namespace abi;
namespace x87 = reiv::core::x87;

namespace {
constexpr std::size_t kContact = 0x10;   // subobjeto phContact
constexpr std::size_t kCount = 0x940;

unsigned char* At(const void* base, std::size_t offset) {
    return const_cast<unsigned char*>(static_cast<const unsigned char*>(base)) + offset;
}
float* Floats(const void* base, std::size_t offset) { return reinterpret_cast<float*>(At(base, offset)); }
void* Object(const void* base, std::size_t offset) { return Pointer(Read32(base, offset)); }
unsigned char* Entry(const void* self, std::int32_t i) {
    return At(self, 0xC0 + static_cast<std::uint32_t>(i) * 0x40u);
}
std::int32_t Count(const void* self) { return static_cast<std::int32_t>(Read32(self, kCount)); }

// Escalares SSE con el operando destino del original (decide qué NaN se propaga).
__m128 Ss(const void* base, std::size_t offset) { return _mm_load_ss(Floats(base, offset)); }
__m128 Mul(__m128 destination, __m128 source) { return _mm_mul_ss(destination, source); }
__m128 Add(__m128 destination, __m128 source) { return _mm_add_ss(destination, source); }

// FLD + FSTP: silencia un NaN señalizador.
void CopyX87(const float* source, float* destination) { *destination = x87::Load(*source); }

template <class... Args>
void Virtual(void* object, unsigned slot, Args... args) {
    reinterpret_cast<void(__fastcall*)(void*, void*, Args...)>(Slot(object, slot))(object, nullptr, args...);
}
// Ranura 23 del colisionador: devuelve un puntero al vector (puede ser `temporary`).
const float* Velocity(void* collider, float* temporary, const float* point, float time, std::uint32_t index) {
    return reinterpret_cast<const float*(__fastcall*)(void*, void*, float*, const float*, float, std::uint32_t)>(
        Slot(collider, 23))(collider, nullptr, temporary, point, time, index);
}
// |v|² con el orden del original.
__m128 SquaredLength(const float* v) {
    const __m128 x = _mm_load_ss(v), y = _mm_load_ss(v + 1), z = _mm_load_ss(v + 2);
    return Add(Add(Mul(x, x), Mul(y, y)), Mul(z, z));
}
void ScaleField(const void* self, std::size_t offset, const float& scale, float* out) {
    for (unsigned i = 0; i < 3; ++i)
        _mm_store_ss(out + i, Mul(Ss(self, offset + i * 4), _mm_load_ss(&scale)));
}
// Fuerza de una entrada: +0x10 por (+0x30 * scale). En z el destino es el producto escalar.
void EntryForce(const unsigned char* entry, const float& scale, float* out) {
    const __m128 factor = Mul(Ss(entry, 0x30), _mm_load_ss(&scale));
    _mm_store_ss(out, Mul(Ss(entry, 0x10), factor));
    _mm_store_ss(out + 1, Mul(Ss(entry, 0x14), factor));
    _mm_store_ss(out + 2, Mul(factor, Ss(entry, 0x18)));
}
bool Deferred(std::uint8_t type) { return type == 3 || type == 4; }

// Parte común de 0x006955F0 y 0x006956B0: proyección de las dos velocidades sobre las normales.
template <class Helper>
float NormalVelocity(const void* contact, float time, Helper helper) {
    alignas(16) float buffer[4];
    const void* data = Object(contact, 0xA0);
    const float* v = helper(Object(data, 0x3C), Object(data, 0x34), buffer, x87::Load(time),
                            Floats(contact, 0x30), Read32(data, 0x68));
    __m128 z = _mm_load_ss(v + 2);
    const __m128 y = Mul(_mm_load_ss(v + 1), Ss(contact, 0x54));
    z = Add(Mul(z, Ss(contact, 0x58)), y);
    const __m128 first = Add(z, Mul(_mm_load_ss(v), Ss(contact, 0x50)));

    data = Object(contact, 0xA0);
    v = helper(Object(data, 0x40), Object(data, 0x38), buffer, x87::Load(time),
               Floats(contact, 0x40), Read32(data, 0x70));
    __m128 sum = Mul(Ss(contact, 0x68), _mm_load_ss(v + 2));
    sum = Add(sum, Mul(Ss(contact, 0x64), _mm_load_ss(v + 1)));
    sum = Add(sum, Mul(Ss(contact, 0x60), _mm_load_ss(v)));
    return _mm_cvtss_f32(Add(sum, first));
}
}  // namespace

void phRopeContact::ParentReset(void* contact) {
    Write8(contact, 0xA5, Read8(contact, 0xA5) | 3);
    // Cuatro vectores no tocan su cuarta componente; solo el primero la pone a cero.
    static const std::uint8_t offsets[] = {
        0x18, 0x14, 0x10, 0x28, 0x24, 0x20, 0x38, 0x34, 0x30, 0x48, 0x44, 0x40, 0x58, 0x54, 0x50,
        0x68, 0x64, 0x60, 0x78, 0x74, 0x70, 0x88, 0x84, 0x80, 0x08, 0x04, 0x00, 0x0C, 0x98, 0x94, 0x90 };
    for (const std::uint8_t offset : offsets) Write32(contact, offset, 0);
    Write16(contact, 0xA8, 0);
    Write16(contact, 0xAA, 0);
    Write16(contact, 0xAC, 0);
    Write8(contact, 0xA4, 0);
    Write16(contact, 0xAE, 0);
}

void phRopeContact::ParentGetEnd(void* contact, std::int32_t end, std::uint32_t* object,
                                 std::uint32_t* collider, std::uint32_t* index, float* point) {
    const std::size_t next = end ? 4 : 0;
    // field_A0 se relee después de cada escritura.
    *object = Read32(Object(contact, 0xA0), 0x34 + next);
    *collider = Read32(Object(contact, 0xA0), 0x3C + next);
    *index = Read32(Object(contact, 0xA0), end ? 0x70 : 0x68);
    const float* const source = Floats(contact, end ? 0x40 : 0x30);
    for (unsigned i = 0; i < 3; ++i) CopyX87(source + i, point + i);
}

void phRopeContact::ParentApply(const void* contact, void* collider, const float* force,
                                const float* point, std::uint32_t index) {
    if (Deferred(Read8(contact, 0xA4))) Virtual(collider, 39, force, std::uint32_t{0});
    else Virtual(collider, 35, force, point, index, 1.0f);
}

void phRopeContact::ParentApplyWith(const void* contact, void* collider, std::uint32_t argument,
                                    const float* force, const float* point, std::uint32_t index) {
    if (!collider) return;
    if (Deferred(Read8(contact, 0xA4))) Virtual(collider, 38, argument, force, std::uint32_t{0});
    else Virtual(collider, 37, argument, force, point, index);
}

float* phRopeContact::ParentVelocity6954C0(void* collider, void* object, float* out, float time,
                                           const float* point, std::uint32_t index) {
    if (collider) {
        Virtual(collider, 22, point, out, index);
        alignas(16) float temporary[4];
        const float* const added = Velocity(collider, temporary, point, x87::Load(time), index);
        _mm_store_ss(out, Add(_mm_load_ss(out), _mm_load_ss(added)));
        _mm_store_ss(out + 1, Add(_mm_load_ss(added + 1), _mm_load_ss(out + 1)));
        _mm_store_ss(out + 2, Add(_mm_load_ss(added + 2), _mm_load_ss(out + 2)));
    } else if (object) {
        Virtual(object, 7, point, out, index);
    } else {
        Write32(out, 4, 0);
        Write32(out, 0, 0);
        Write32(out, 8, 0);
    }
    return out;
}

float* phRopeContact::ParentVelocity695570(void* collider, void* object, float* out, float time,
                                           const float* point, std::uint32_t index) {
    if (collider) {
        alignas(16) float temporary[4];
        const float* const source = Velocity(collider, temporary, point, x87::Load(time), index);
        for (unsigned i = 0; i < 3; ++i) CopyX87(source + i, out + i);
    } else if (object) {
        Virtual(object, 7, point, out, index);
    } else {
        Write32(out, 8, 0);
        Write32(out, 4, 0);
        Write32(out, 0, 0);
    }
    return out;
}

float phRopeContact::ParentNormalVelocity6955F0(const void* contact, float time) {
    return NormalVelocity(contact, time, ParentVelocity6954C0);
}

float phRopeContact::ParentNormalVelocity6956B0(const void* contact, float time) {
    return NormalVelocity(contact, time, ParentVelocity695570);
}

void* phRopeContact::DeletingDestructor(void* self, std::uint32_t flags, const Deps& deps) {
    Write32(self, 0, deps.vtable00EBCA64);
    // El original no comprueba this nulo antes de escribir la vtable.
    if (flags & 1) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t phRopeContact::Reset(void* self) {
    Write32(self, kCount, 0);
    ParentReset(At(self, kContact));
    return Address(At(self, kContact));
}

std::uint32_t phRopeContact::GetIndex(const void* self, std::int32_t end) {
    if (end >= 2) return Read32(Entry(self, end - 2), 0x38);
    return Read32(Object(self, 0xB0), end == 0 ? 0x68 : 0x70);
}

std::uint32_t phRopeContact::GetVector60(const void* self, std::int32_t end) {
    if (end == 0) return Address(At(self, 0x60));
    if (end == 1) return Address(At(self, 0x70));
    return Address(self) + static_cast<std::uint32_t>(end) * 0x40u + 0x50u;
}

std::uint32_t phRopeContact::GetVector40(const void* self, std::int32_t end) {
    if (end == 0) return Address(At(self, 0x40));
    if (end == 1) return Address(At(self, 0x50));
    return Address(self) + static_cast<std::uint32_t>(end) * 0x40u + 0x60u;
}

std::int32_t phRopeContact::FindObject(const void* self, std::uint32_t object, std::int32_t from) {
    if (from == -1) {
        const void* const data = Object(self, 0xB0);
        if (object == Read32(data, 0x34)) return 0;
        if (object == Read32(data, 0x38)) return 1;
    } else if (from == 0) {
        // Con 0 solo se comprueba el segundo extremo.
        if (object == Read32(Object(self, 0xB0), 0x38)) return 1;
    }
    std::int32_t i = static_cast<std::int32_t>(static_cast<std::uint32_t>(from) - 1u);
    if (i < 0) i = 0;
    const std::int32_t count = Count(self);
    for (; i < count; ++i)
        if (object == Read32(Entry(self, i), 4)) return i + 2;
    return -1;
}

void phRopeContact::ApplyForce(void* self, const Deps& deps) {
    const float* const force = Floats(self, 0x80);
    const __m128 squared = SquaredLength(force);
    if (!_mm_comigt_ss(squared, _mm_load_ss(deps.threshold00DCC5D0))) return;

    const void* data = Object(self, 0xB0);
    void* collider = Object(data, 0x3C);
    const std::uint32_t index = Read32(data, 0x68);
    float length;
    _mm_store_ss(&length, _mm_sqrt_ss(squared));
    const unsigned char* const contact = At(self, kContact);
    if (collider) ParentApply(contact, collider, force, Floats(self, 0x40), index);

    data = Object(self, 0xB0);
    if (Read32(data, 0x38)) {
        alignas(16) float scaled[4];
        ScaleField(self, 0x70, length, scaled);
        collider = Object(data, 0x40);
        if (collider) ParentApply(contact, collider, scaled, Floats(self, 0x50), Read32(data, 0x70));
    }
    for (std::int32_t i = 0; i < Count(self); ++i) {
        const unsigned char* const entry = Entry(self, i);
        collider = Object(entry, 0);
        const std::uint32_t entryIndex = Read32(entry, 0x38);
        alignas(16) float scaled[4];
        EntryForce(entry, length, scaled);
        if (collider) ParentApply(contact, collider, scaled, Floats(entry, 0x20), entryIndex);
    }
}

void phRopeContact::ApplyForceWith(void* self, std::uint32_t argument, const float* force, const Deps& deps) {
    const __m128 squared = SquaredLength(force);
    if (!_mm_comigt_ss(squared, _mm_load_ss(deps.threshold00DCC5D0))) return;

    const void* data = Object(self, 0xB0);
    const std::uint32_t index = Read32(data, 0x68);
    void* collider = Object(data, 0x3C);
    float length;
    _mm_store_ss(&length, _mm_sqrt_ss(squared));
    const unsigned char* const contact = At(self, kContact);
    ParentApplyWith(contact, collider, argument, force, Floats(self, 0x40), index);

    data = Object(self, 0xB0);
    if (Read32(data, 0x38)) {
        alignas(16) float scaled[4];
        ScaleField(self, 0x70, length, scaled);
        ParentApplyWith(contact, Object(data, 0x40), argument, scaled, Floats(self, 0x50), Read32(data, 0x70));
    }
    for (std::int32_t i = 0; i < Count(self); ++i) {
        const unsigned char* const entry = Entry(self, i);
        collider = Object(entry, 0);
        const std::uint32_t entryIndex = Read32(entry, 0x38);
        alignas(16) float scaled[4];
        EntryForce(entry, length, scaled);
        ParentApplyWith(contact, collider, argument, scaled, Floats(entry, 0x20), entryIndex);
    }
}

float phRopeContact::SumVelocity6955F0(void* self, float time) {
    float sum = ParentNormalVelocity6955F0(At(self, kContact), x87::Load(time));
    for (std::int32_t i = 0; i < Count(self); ++i) {
        const unsigned char* const entry = Entry(self, i);
        alignas(16) float buffer[4];
        const float* const v = ParentVelocity6954C0(Object(entry, 0), Object(entry, 4), buffer,
                                                    x87::Load(time), Floats(entry, 0x20), Read32(entry, 0x38));
        __m128 dot = Mul(Ss(entry, 0x18), _mm_load_ss(v + 2));
        dot = Add(dot, Mul(Ss(entry, 0x10), _mm_load_ss(v)));
        dot = Add(dot, Mul(_mm_load_ss(v + 1), Ss(entry, 0x14)));
        dot = Mul(dot, Ss(entry, 0x30));
        _mm_store_ss(&sum, Add(dot, _mm_load_ss(&sum)));
    }
    return sum;
}

float phRopeContact::SumVelocity6956B0(void* self, float time) {
    float sum = ParentNormalVelocity6956B0(At(self, kContact), x87::Load(time));
    alignas(16) float v[4];  // se conserva entre vueltas, como el local del original
    for (std::int32_t i = 0; i < Count(self); ++i) {
        const unsigned char* const entry = Entry(self, i);
        void* const collider = Object(entry, 0);
        const std::uint32_t index = Read32(entry, 0x38);
        void* const object = Object(entry, 4);
        if (collider) {
            alignas(16) float temporary[4];
            const float* const source = Velocity(collider, temporary, Floats(entry, 0x20), x87::Load(time), index);
            for (unsigned k = 0; k < 3; ++k) _mm_store_ss(v + k, _mm_load_ss(source + k));
        } else if (object) {
            Virtual(object, 7, static_cast<const float*>(Floats(entry, 0x20)), static_cast<float*>(v), index);
        } else {
            v[0] = v[1] = v[2] = 0.0f;
        }
        __m128 dot = Mul(Ss(entry, 0x18), _mm_load_ss(v + 2));
        dot = Add(dot, Mul(Ss(entry, 0x10), _mm_load_ss(v)));
        dot = Add(dot, Mul(Ss(entry, 0x14), _mm_load_ss(v + 1)));
        dot = Mul(dot, Ss(entry, 0x30));
        _mm_store_ss(&sum, Add(dot, _mm_load_ss(&sum)));
    }
    return sum;
}

bool phRopeContact::Slot10() { return false; }

std::int32_t phRopeContact::GetCount(const void* self) {
    return static_cast<std::int32_t>(Read32(self, kCount) + 2u);
}

std::uint32_t phRopeContact::GetEndObject(const void* self, std::int32_t end) {
    if (end == 0) return Read32(Object(self, 0xB0), 0x34);
    if (end == 1) return Read32(Object(self, 0xB0), 0x38);
    return Read32(self, static_cast<std::size_t>(static_cast<std::uint32_t>(end) * 0x40u + 0x44u));
}

void phRopeContact::GetEnd(void* self, std::int32_t end, std::uint32_t* object, std::uint32_t* collider,
                           std::uint32_t* index, float* point) {
    if (end < 2) {
        ParentGetEnd(At(self, kContact), end, object, collider, index, point);
        return;
    }
    const unsigned char* const entry = Entry(self, end - 2);
    *object = Read32(entry, 4);
    *collider = Read32(entry, 0);
    *index = Read32(entry, 0x38);
    for (unsigned i = 0; i < 3; ++i) CopyX87(Floats(entry, 0x20) + i, point + i);
}

float phRopeContact::GetScale(const void* self, std::int32_t end) {
    if (end < 2) return 1.0f;
    return x87::Load(*Floats(Entry(self, end - 2), 0x30));
}
} }
