// Banco aislado de rage::phRopeContact: cuerpos originales contra la clase C++ sobre la misma memoria
// sintética. Colisionadores, objetos, asignador y TLS son sustitutos. Compara el retorno (EAX, AL, ST0 o
// XMM0 según la función), bytes desapilados, traza de llamadas y 64 KB. No ejecuta el juego.
// Con --mutate se altera un byte de cada original.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/physics/phRopeContact.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::phRopeContact;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* const contact = self + 0x10;
static unsigned char* Data(unsigned i) { return arena + 0x3000 + i * 0x100; }
static unsigned char* Collider(unsigned i) { return arena + 0x4000 + i * 0x20; }
static unsigned char* Obj(unsigned i) { return arena + 0x4200 + i * 0x20; }
static float* Result(unsigned i) { return reinterpret_cast<float*>(arena + 0x4400 + i * 0x20); }
static unsigned char* const fake = arena + 0x9000;
static unsigned char* const outputs = arena + 0xA000;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }
// Números pequeños, ceros, valores cerca del umbral, NaN (con carga y señalizadores), infinitos,
// desnormales y bits al azar.
static u32 RandomFloat() {
    switch (Pick(16)) {
    case 0: return 0;
    case 1: return 0x80000000u;
    case 2: return 0x7fc00000u | Pick(0x1000);
    case 3: return 0xff800001u + Pick(0x1000);
    case 4: return Pick(2) ? 0x7f800000u : 0xff800000u;
    case 5: return 1 + Pick(0x1000);
    case 6: return Random();
    case 7: return 0x3a000000u + Pick(0x00800000u);
    default: {
        const float value = (static_cast<int>(Pick(20001)) - 10000) / 997.0f;
        u32 bits; std::memcpy(&bits, &value, 4); return bits;
    }
    }
}

static std::vector<u32> trace;
static unsigned calls[7];  // cobertura: liberar y ranuras 7, 22, 23, 35/37, 38/39

static void** AllocatorTable() { return reinterpret_cast<void**>(fake); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x80); }
static unsigned char* Tls() { return fake + 0x100; }
static float* Threshold() { return reinterpret_cast<float*>(fake + 0x200); }
static void** ColliderTable() { return reinterpret_cast<void**>(fake + 0x300); }
static void** ObjectTable() { return reinterpret_cast<void**>(fake + 0x500); }
static void* const* BankSlots(void*) { return Slots(); }

static bool InArena(const void* p) { return p >= arena && p < arena + sizeof arena; }
// Un puntero a la memoria sintética se registra como dirección; un local del llamador, como 0.
static void Pointer(const void* p) { trace.push_back(InArena(p) ? U(p) : 0); }
static void Content(const void* p) {
    Pointer(p);
    for (unsigned o = 0; o < 12; o += 4) trace.push_back(G32(p, o));
}
static void Log(u32 id, const void* object) {
    trace.push_back(id);
    trace.push_back(U(object));
    for (unsigned o = 0; o < 0x200; o += 4) trace.push_back(G32(self, o));
    trace.push_back(G32(self, 0x940));
}
static void Fill(void* out) { for (unsigned o = 0; o < 12; o += 4) W(out, o, RandomFloat()); }
static u32 ColliderOrNull() { return Pick(4) ? U(Collider(Pick(6))) : 0; }
static u32 ObjectOrNull() { return Pick(4) ? U(Obj(Pick(6))) : 0; }
static unsigned char* EntryAt(unsigned i) { return self + 0xC0 + i * 0x40; }
// Cambia campos durante una llamada para obligar a leerlos cuando los lee el original.
static void Disturb() {
    if (Pick(3)) return;
    switch (Pick(9)) {
    case 0: W(self, 0x940, Pick(5)); break;
    case 1: contact[0xA4] = static_cast<u8>(Pick(6)); break;
    case 2: W(self, 0xB0, U(Data(Pick(3)))); break;
    case 3: {
        unsigned char* const data = Data(Pick(3));
        const unsigned end = Pick(2) * 4;
        W(data, 0x34 + end, ObjectOrNull());
        W(data, 0x3C + end, ColliderOrNull());
        W(data, Pick(2) ? 0x68 : 0x70, Random());
        break;
    }
    case 4: W(EntryAt(Pick(4)), 0, ColliderOrNull()); break;
    case 5: W(EntryAt(Pick(4)), 4, ObjectOrNull()); break;
    case 6: W(EntryAt(Pick(4)), 0x10 + 4 * Pick(9), RandomFloat()); break;
    case 7: W(self, 0x30 + 4 * Pick(28), RandomFloat()); break;
    case 8: W(EntryAt(Pick(4)), 0x38, Random()); break;
    }
}
static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, allocator);
    trace.push_back(U(memory));
    ++calls[0];
    return Random();
}
static void __fastcall Slot7(void* object, void*, const float* point, float* out, u32 index) {
    Log(7, object); Content(point); Pointer(out); trace.push_back(index);
    Fill(out); ++calls[1]; Disturb();
}
static void __fastcall Slot22(void* collider, void*, const float* point, float* out, u32 index) {
    Log(22, collider); Content(point); Pointer(out); trace.push_back(index);
    Fill(out); ++calls[2]; Disturb();
}
static const float* __fastcall Slot23(void* collider, void*, float* temporary, const float* point, u32 time, u32 index) {
    Log(23, collider); Content(point); trace.push_back(time); trace.push_back(index);
    float* const out = Pick(2) ? temporary : Result(Pick(6));
    Fill(out); ++calls[3]; Disturb();
    return out;
}
static void __fastcall Slot35(void* collider, void*, const float* force, const float* point, u32 index, u32 one) {
    Log(35, collider); Content(force); Content(point); trace.push_back(index); trace.push_back(one);
    ++calls[4]; Disturb();
}
static void __fastcall Slot37(void* collider, void*, u32 argument, const float* force, const float* point, u32 index) {
    Log(37, collider); trace.push_back(argument); Content(force); Content(point); trace.push_back(index);
    ++calls[4]; Disturb();
}
static void __fastcall Slot38(void* collider, void*, u32 argument, const float* force, u32 zero) {
    Log(38, collider); trace.push_back(argument); Content(force); trace.push_back(zero);
    ++calls[5]; Disturb();
}
static void __fastcall Slot39(void* collider, void*, const float* force, u32 zero) {
    Log(39, collider); Content(force); trace.push_back(zero);
    ++calls[5]; Disturb();
}

static unsigned char* code;
static constexpr u32 kFirst = 0x694780, kLast = 0x70de10;
static unsigned char* Entry(u32 va) {
    if (va == 0x5fdcd0) return code + (kLast - kFirst);
    return code + (va - kFirst);
}
// mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
static unsigned PatchTls(unsigned char* body, unsigned size) {
    static const u8 viaEax[] = { 0x64, 0xa1, 0x2c, 0, 0, 0 };
    unsigned count = 0;
    for (unsigned i = 0; i + 6 <= size; ++i)
        if (!std::memcmp(body + i, viaEax, 6)) {
            body[i] = 0x90; body[i + 1] = 0xB8; W(body + i, 2, U(Slots())); ++count;
        }
    return count;
}
static bool PatchGlobal(unsigned char* at) {
    if (G32(at) != 0xDCC5D0) return false;
    W(at, 0, U(Threshold()));
    return true;
}
#define COPY(va) std::memcpy(Entry(0x##va), rope_contact_fixture::B##va, sizeof rope_contact_fixture::B##va)
static bool Load() {
    const unsigned size = kLast - kFirst + 0x10;
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, size);
    // Se conservan las distancias entre cuerpos: las llamadas relativas entre ellos no se tocan.
    COPY(694780); COPY(695080); COPY(6950D0); COPY(6954C0); COPY(695570); COPY(6955F0); COPY(6956B0); COPY(695770);
    COPY(70BB60); COPY(70D5A0); COPY(70D5C0); COPY(70D5F0); COPY(70D620); COPY(70D650); COPY(70D6F0); COPY(70D8A0);
    COPY(70DB60); COPY(70DC20); COPY(5FDCD0); COPY(70DD40); COPY(70DD50); COPY(70DD80); COPY(70DDF0);
    return PatchTls(Entry(0x70bb60), sizeof rope_contact_fixture::B70BB60) == 1
        && PatchGlobal(Entry(0x70d736) + 3) && PatchGlobal(Entry(0x70d8d6) + 3);
}

static reiv::rage::phRopeContactDependencies Deps() { return { nullptr, BankSlots, 0xEBCA64, Threshold() }; }

enum class Return { None, Eax, Al, St0, Xmm0, Out };
struct Case { u32 va; const char* name; Return kind; unsigned stack; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x70bb60, "DeletingDestructor", Return::Eax, 1, 0x04, 0x03 },
    { 0x70d5a0, "Reset", Return::Eax, 0, 0x02, 0x04 },
    { 0x70d5c0, "GetIndex", Return::Eax, 1, 0x15, 0x04 },
    { 0x70d5f0, "GetVector60", Return::Eax, 1, 0x0A, 0x10 },
    { 0x70d620, "GetVector40", Return::Eax, 1, 0x0A, 0x10 },
    { 0x70d650, "FindObject", Return::Eax, 2, 0x8D, 0x01 },
    { 0x70d6f0, "ApplyForce", Return::None, 0, 0xBD, 0x04 },
    { 0x70d8a0, "ApplyForceWith", Return::None, 2, 0x87, 0x04 },
    { 0x70db60, "SumVelocity6955F0", Return::St0, 1, 0x62, 0x04 },
    { 0x70dc20, "SumVelocity6956B0", Return::St0, 1, 0xC1, 0x04 },
    { 0x5fdcd0, "Slot10", Return::Al, 0, 0x01, 0x08 },  // xor al, al -> xor cl, al
    { 0x70dd40, "GetCount", Return::Eax, 0, 0x08, 0x01 },
    { 0x70dd50, "GetEndObject", Return::Eax, 1, 0x10, 0x04 },
    { 0x70dd80, "GetEnd", Return::None, 5, 0x36, 0x04 },
    { 0x70ddf0, "GetScale", Return::St0, 1, 0x0F, 0x04 },
    { 0x694780, "ParentReset", Return::None, 0, 0x0E, 0x04 },
    { 0x695770, "ParentGetEnd", Return::None, 4, 0x1E, 0x04 },
    { 0x695080, "ParentApply", Return::None, 3, 0x0B, 0x07 },
    { 0x6950d0, "ParentApplyWith", Return::None, 3, 0x13, 0x07 },
    { 0x6954c0, "ParentVelocity6954C0", Return::Eax, 3, 0x57, 0x0C },
    { 0x695570, "ParentVelocity695570", Return::Eax, 2, 0x39, 0x0C },
    { 0x6955f0, "ParentNormalVelocity6955F0", Return::Xmm0, 2, 0x34, 0x04 },
    { 0x6956b0, "ParentNormalVelocity6956B0", Return::Xmm0, 2, 0x31, 0x04 },
};

// Argumentos y registros de una llamada.
struct Call { u32 ecx, edx, eax, esi, edi; u32 stack[5]; };

static Call Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    AllocatorTable()[3] = reinterpret_cast<void*>(&Free);
    Slots()[0] = Tls();
    W(Tls(), 8, U(Data(15)));
    W(Data(15), 0, U(AllocatorTable()));
    ColliderTable()[22] = reinterpret_cast<void*>(&Slot22);
    ColliderTable()[23] = reinterpret_cast<void*>(&Slot23);
    ColliderTable()[35] = reinterpret_cast<void*>(&Slot35);
    ColliderTable()[37] = reinterpret_cast<void*>(&Slot37);
    ColliderTable()[38] = reinterpret_cast<void*>(&Slot38);
    ColliderTable()[39] = reinterpret_cast<void*>(&Slot39);
    ObjectTable()[7] = reinterpret_cast<void*>(&Slot7);
    for (unsigned i = 0; i < 6; ++i) { W(Collider(i), 0, U(ColliderTable())); W(Obj(i), 0, U(ObjectTable())); }
    *Threshold() = Pick(4) ? 1e-6f : Pick(2) ? 0.0f : 1.0f;
    for (unsigned o = 0x10; o < 0x940; o += 4) W(self, o, RandomFloat());
    for (unsigned i = 0; i < 3; ++i) {
        for (unsigned o : { 0x34u, 0x38u }) W(Data(i), o, ObjectOrNull());
        for (unsigned o : { 0x3Cu, 0x40u }) W(Data(i), o, ColliderOrNull());
    }
    W(self, 0xB0, U(Data(Pick(3))));
    contact[0xA4] = static_cast<u8>(Pick(6));
    W(self, 0x940, Pick(8) ? Pick(5) : Pick(8) ? 0 : 0xFFFFFFFFu - Pick(3));
    for (unsigned i = 0; i < 8; ++i) { W(EntryAt(i), 0, ColliderOrNull()); W(EntryAt(i), 4, ObjectOrNull()); W(EntryAt(i), 0x38, Random()); }

    const u32 end = static_cast<u32>(static_cast<int>(Pick(9)) - 3);
    const u32 time = RandomFloat();
    Call call = { U(self), Random(), Random(), Random(), Random(), {} };
    switch (c.va) {
    case 0x70bb60: call.stack[0] = Random(); break;
    case 0x70d5c0: case 0x70d5f0: case 0x70d620: case 0x70dd50: case 0x70ddf0: call.stack[0] = end; break;
    case 0x70d650: {
        const u32 ids[] = { G32(Data(0), 0x34), G32(Data(0), 0x38), G32(EntryAt(Pick(5)), 4), 0x12345678u, 0 };
        W(self, 0xB0, U(Data(0)));
        if (!Pick(6)) W(Data(0), 0x34, G32(Data(0), 0x38));
        call.stack[0] = ids[Pick(5)];
        const int from[] = { -1, -1, 0, 0, 1, 2, 3, 4, 6, -2, static_cast<int>(0x80000000u) };
        call.stack[1] = static_cast<u32>(from[Pick(11)]);
        break;
    }
    case 0x70d8a0: {
        for (unsigned i = 0; i < 3; ++i) W(outputs, i * 4, RandomFloat());
        call.stack[0] = Random();
        call.stack[1] = Pick(4) ? U(outputs) : U(self + 0x80);
        break;
    }
    case 0x70db60: case 0x70dc20: call.stack[0] = time; break;
    case 0x70dd80: case 0x695770: {
        // Salidas a veces solapadas entre sí o con el origen.
        u32 out[4];
        for (unsigned i = 0; i < 4; ++i)
            out[i] = Pick(4) ? U(outputs + i * 0x20) : Pick(2) ? U(outputs) : U(self + (Pick(2) ? 0x30 + 4 * Pick(29) : 0xC0 + 4 * Pick(32)));  // nunca field_A0
        const u32 which = c.va == 0x70dd80 ? end : Pick(3);
        if (c.va == 0x70dd80) {
            call.stack[0] = which;
            for (unsigned i = 0; i < 4; ++i) call.stack[1 + i] = out[i];
        } else {
            call.stack[0] = U(contact); call.stack[1] = which;
            call.stack[2] = out[0]; call.stack[3] = out[1];
            call.edx = out[2]; call.ecx = out[3];
        }
        break;
    }
    case 0x694780: call.eax = U(contact); break;
    case 0x695080:  // ECX = colisionador, EDX = fuerza
        call.ecx = U(Collider(Pick(6))); call.edx = U(outputs);
        call.stack[0] = U(contact); call.stack[1] = U(self + 0x50); call.stack[2] = Random();
        break;
    case 0x6950d0:  // ECX = colisionador, ESI = argumento, EAX = fuerza
        call.ecx = ColliderOrNull(); call.esi = Random(); call.eax = U(outputs);
        call.stack[0] = U(contact); call.stack[1] = U(self + 0x50); call.stack[2] = Random();
        break;
    case 0x6954c0:  // EDI = colisionador, ECX = objeto, ESI = salida
        call.edi = ColliderOrNull(); call.ecx = ObjectOrNull(); call.esi = U(outputs);
        call.stack[0] = time; call.stack[1] = U(self + 0x40); call.stack[2] = Random();
        break;
    case 0x695570:  // pila = tiempo, colisionador; ECX = objeto, EDX = índice, EDI = punto, ESI = salida
        call.ecx = ObjectOrNull(); call.edi = U(self + 0x40); call.esi = U(outputs);
        call.stack[0] = time; call.stack[1] = ColliderOrNull();
        break;
    case 0x6955f0: case 0x6956b0: call.stack[0] = U(contact); call.stack[1] = time; break;
    }
    return call;
}

static float AsFloat(u32 bits) { float f; std::memcpy(&f, &bits, 4); return f; }
static u32 Bits(float f) { u32 x; std::memcpy(&x, &f, 4); return x; }
template <class T> static T* As(u32 address) { return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address)); }

// Devuelve el retorno de la clase C++.
static u32 Ours(const Case& c, const Call& a) {
    const auto deps = Deps();
    const u32* s = a.stack;
    const auto end = static_cast<std::int32_t>(s[0]);
    switch (c.va) {
    case 0x70bb60: return U(Class::DeletingDestructor(self, s[0], deps));
    case 0x70d5a0: return Class::Reset(self);
    case 0x70d5c0: return Class::GetIndex(self, end);
    case 0x70d5f0: return Class::GetVector60(self, end);
    case 0x70d620: return Class::GetVector40(self, end);
    case 0x70d650: return static_cast<u32>(Class::FindObject(self, s[0], static_cast<std::int32_t>(s[1])));
    case 0x70d6f0: Class::ApplyForce(self, deps); return 0;
    case 0x70d8a0: Class::ApplyForceWith(self, s[0], As<float>(s[1]), deps); return 0;
    case 0x70db60: return Bits(Class::SumVelocity6955F0(self, AsFloat(s[0])));
    case 0x70dc20: return Bits(Class::SumVelocity6956B0(self, AsFloat(s[0])));
    case 0x5fdcd0: return Class::Slot10();
    case 0x70dd40: return static_cast<u32>(Class::GetCount(self));
    case 0x70dd50: return Class::GetEndObject(self, end);
    case 0x70dd80: Class::GetEnd(self, end, As<u32>(s[1]), As<u32>(s[2]), As<u32>(s[3]), As<float>(s[4])); return 0;
    case 0x70ddf0: return Bits(Class::GetScale(self, end));
    case 0x694780: Class::ParentReset(contact); return 0;
    case 0x695770: Class::ParentGetEnd(contact, static_cast<std::int32_t>(s[1]), As<u32>(s[2]), As<u32>(s[3]),
                                       As<u32>(a.edx), As<float>(a.ecx)); return 0;
    case 0x695080: Class::ParentApply(contact, As<void>(a.ecx), As<float>(a.edx), As<float>(s[1]), s[2]); return 0;
    case 0x6950d0: Class::ParentApplyWith(contact, As<void>(a.ecx), a.esi, As<float>(a.eax), As<float>(s[1]), s[2]); return 0;
    case 0x6954c0: return U(Class::ParentVelocity6954C0(As<void>(a.edi), As<void>(a.ecx), As<float>(a.esi),
                                                        AsFloat(s[0]), As<float>(s[1]), s[2]));
    case 0x695570: return U(Class::ParentVelocity695570(As<void>(s[1]), As<void>(a.ecx), As<float>(a.esi),
                                                        AsFloat(s[0]), As<float>(a.edi), a.edx));
    case 0x6955f0: return Bits(Class::ParentNormalVelocity6955F0(contact, AsFloat(s[1])));
    case 0x6956b0: return Bits(Class::ParentNormalVelocity6956B0(contact, AsFloat(s[1])));
    }
    return 0;
}

// Llama al original con sus registros y su pila; devuelve el retorno y los bytes desapilados.
static u32 Original(const Case& c, const Call& call, u32* popped, void* target) {
    static Call a;
    static void* entry;
    static u32 result, vector, before, after, count;
    static float st0;
    static int wantsSt0;
    a = call;
    entry = target;
    count = c.stack;
    wantsSt0 = c.kind == Return::St0;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, count
    next:
        test ecx, ecx
        jz ready
        push dword ptr [a + ecx * 4 + 16]  // stack[ecx - 1]
        dec ecx
        jmp next
    ready:
        mov ecx, a.ecx
        mov edx, a.edx
        mov esi, a.esi
        mov edi, a.edi
        mov eax, a.eax
        call entry
        mov result, eax
        movd vector, xmm0
        mov after, esp
        mov esp, before
        cmp wantsSt0, 0
        je done
        fstp st0
    done:
        pop edi
        pop esi
        pop ebx
    }
    *popped = after - (before - c.stack * 4);
    if (c.kind == Return::St0) return Bits(st0);
    if (c.kind == Return::Xmm0) return vector;
    return result;
}

// Los que reciben argumentos en la pila sin limpiarlos (ret sin n).
static unsigned Cleaned(const Case& c) {
    switch (c.va) {
    case 0x695570: case 0x6955f0: case 0x6956b0: return 8;
    default: return c.stack * 4;
    }
}

#ifdef ROPECONTACT_HOOKED
#include "../../../source/hooks/ReplacementsBatch7.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0xDCC5D0) return Threshold();
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Outcome {
    u32 result;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
    bool stack;
};

static Outcome Run(const Case& c, u32 seed, bool original) {
    const Call call = Setup(c, seed);
    trace.clear();
    Outcome out;
    u32 popped = Cleaned(c);
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef ROPECONTACT_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Original(c, call, &popped, entry) : Ours(c, call);
    if (c.kind == Return::None) out.result = 0;
    if (c.kind == Return::Al) out.result &= 0xFF;
    out.stack = popped == Cleaned(c);
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.stack && a.result == b.result && a.trace == b.trace && a.memory == b.memory) return true;
    if (report) {
        std::printf("FAIL %s seed=%u retorno %08x/%08x traza %u/%u pila %d\n", c.name, seed, a.result, b.result,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.stack);
        for (unsigned i = 0; i < a.trace.size() && i < b.trace.size(); ++i)
            if (a.trace[i] != b.trace[i]) { std::printf("  traza[%u] %08x/%08x\n", i, a.trace[i], b.trace[i]); break; }
        for (unsigned i = 0; i < a.memory.size(); ++i)
            if (a.memory[i] != b.memory[i]) { std::printf("  memoria[%04x] %02x/%02x\n", i, a.memory[i], b.memory[i]); break; }
    }
    return false;
}

static unsigned crashes;
static bool Guarded(const Case& c, u32 seed, bool report) {
    __try {
        return Matches(c, seed, report);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (report) std::printf("FAIL %s seed=%u excepcion\n", c.name, seed);
        ++crashes;
        return false;
    }
}

int main(int count, char** arguments) {
    const bool mutate = count > 1 && std::strcmp(arguments[1], "--mutate") == 0;
    if (!Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0, total = 0;
    for (const auto& c : cases) {
        ++total;
        if (mutate) {
            unsigned char* const at = Entry(c.va) + c.mutationAt;
            *at ^= c.mutationXor;
            u32 seed = 1;
            while (seed <= 4000 && Guarded(c, seed, false)) ++seed;
            *at ^= c.mutationXor;
            if (seed > 4000) { std::printf("FAIL mutación sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= 4000; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u casos iguales, 4000 semillas cada uno; liberaciones %u, ranura7 %u, 22 %u, 23 %u, 35/37 %u, 38/39 %u\n",
                    total - failures, total, calls[0] / 2, calls[1] / 2, calls[2] / 2, calls[3] / 2, calls[4] / 2, calls[5] / 2);
    return failures ? 1 : 0;
}
