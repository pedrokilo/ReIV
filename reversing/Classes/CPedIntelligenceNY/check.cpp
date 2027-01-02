// Banco aislado de CPedIntelligenceNY (y las dos funciones del padre que necesita): cuerpos originales
// leídos del EXE contra source/. Las llamadas externas son stubs que anotan argumentos y un resumen de
// la memoria, y la modifican para ver orden y relecturas. Las que reciben argumentos en ESI o EAX se
// adaptan con bytes de código máquina. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "game/Peds/PedIntelligence/CPedIntelligenceNY.h"

using u32 = std::uint32_t;
using reiv::game::CPedIntelligence;
using reiv::game::CPedIntelligenceNY;
static unsigned char arena[0x3000];
static unsigned char* const self = arena + 0x100;    // 0x460 bytes
static unsigned char* const owner = arena + 0x600;   // CPed (hasta +0x270)
static unsigned char* const event_ = arena + 0x900;
static u32* const ownerType = reinterpret_cast<u32*>(arena + 0xA00);   // objeto de owner+0x21C
static unsigned char* const intelligence = arena + 0xC00;
static u32* const globals = reinterpret_cast<u32*>(arena + 0xE00);
static u32* const pool = reinterpret_cast<u32*>(arena + 0xE80);        // 6 palabras
static unsigned char* const poolFlags = arena + 0xF00;                 // índices -64..63
static u32* const objects = reinterpret_cast<u32*>(arena + 0x1000);    // 16 objetos de 16 bytes
static u32* const eventVtable = reinterpret_cast<u32*>(arena + 0x1200);
static void* objectTable[1];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 v) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(v)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static u32 RandomObject() { return (Random() & 3) ? U(objects + 4 * (Random() % 16)) : 0; }
static u32 EventType() { return (Random() & 7) ? 0x6F + Random() % 5 : Random(); }

static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, d, e, hash });
}
static void Disturb() {
    if (!(Random() % 2)) Put32(self + 0x25C, RandomObject());
    if (!(Random() % 2)) Put32(self + 0x2CC, Random());
    if (!(Random() % 3)) {
        const u32 word = Random() % 0x118;
        if (word != 0x25C / 4) Put32(self + 4 * word, Random());   // +0x25C es un puntero que se invoca
    }
    if (!(Random() % 3)) globals[Random() % 16] = Random() & 0xFF7FFFFF;   // nunca un NaN señalizador
    if (!(Random() % 3)) Put32(event_ + 0x14 + 4 * (Random() % 4), Random());
    if (!(Random() % 3)) ownerType[0x12C / 4] = Random() % 20;
    if (!(Random() % 4)) pool[4] = static_cast<u32>(static_cast<int>(Random() % 64) - 32);
}
static u32 Result_() { return (Random() & 3) ? Random() : 0; }
#define ECX0(name, id) static void __fastcall name(void* o) { Log(id, U(o)); Disturb(); }
#define ECX1(name, id) static void __fastcall name(void* o, void*, u32 a) { Log(id, U(o), a); Disturb(); }
#define ECXP(name, id) static void __fastcall name(void* o, void*, void* a) { Log(id, U(o), U(a)); Disturb(); }
#define CDECL1(name, id) static void __cdecl name(void* o) { Log(id, U(o)); Disturb(); }
ECX0(S9C2DD0, 1) ECXP(S9E55A0, 2) ECXP(SAA7A90, 3) ECX0(SA52920, 4) ECX0(SA52960, 5) ECX1(SA50CA0, 6)
ECX0(SA50C80, 7) ECX1(S89DEB0, 8) CDECL1(S89DED0, 9) ECX0(S9A44A0, 10) ECX0(S9A69C0, 11) CDECL1(S89DF30, 12)
ECX0(S8A5690, 13) ECX0(SA52900, 14) ECX0(SA52980, 15) ECX0(SA52940, 16) ECX0(SAA80C0, 17) ECX0(S9E55E0, 18)
ECX0(S9C3660, 19) ECXP(SA6DD10, 20) ECX0(SA6DD90, 21) ECX0(SA53980, 22) ECX0(SA53AD0, 23)
static void __fastcall DeleteStub(void* o, void*, u32 flags) { Log(24, U(o), flags); Disturb(); }
static void* __fastcall S439CB0(void* o) { Log(25, U(o)); Disturb(); return P(RandomObject()); }
static u32 __fastcall S9A02C0(void* o) { Log(26, U(o)); Disturb(); return Result_(); }
static u32 __fastcall S9A0BF0(void* o, void*, u32 a, u32 b, u32 c, u32 d) { Log(27, U(o), a, b, c, d); Disturb(); return Result_(); }
static u32 __cdecl S449B60(void* o, u32 a, u32 b) { Log(28, U(o), a, b); Disturb(); return Result_(); }
static u32 __cdecl S44A4D0(void* o, u32 a, u32 b) { Log(29, U(o), a, b); Disturb(); return Result_(); }
static u32 __cdecl S44B2A0(void* o) { Log(30, U(o)); Disturb(); return Result_(); }
static u32 __cdecl S449A50(void* position, float radius, void* a, void* b, u32 c) {
    u32 bits; std::memcpy(&bits, &radius, 4);
    Log(31, U(position), bits, U(a), U(b), c); Disturb(); return Result_();
}
static u32 __fastcall S426850(void* o, void*, u32 id) { Log(32, U(o), id); Disturb(); return (Random() & 1) ? Random() : 0; }
static u32 __fastcall S9EBF50(void* o, void*, u32 id) { Log(33, U(o), id); Disturb(); return (Random() & 1) ? Random() : 0; }
static u32 __fastcall EventTypeStub(void* o) { Log(34, U(o)); Disturb(); return EventType(); }

static reiv::game::CPedIntelligenceDependencies parent;
static reiv::game::CPedIntelligenceNYDependencies deps;
static void* poolPointer;
static void* global1618014;
static void* global164B01C;
static float radiusConstant;
static void __fastcall OwnParentConstruct(void* o, void*, void* ownerPed) { CPedIntelligence::Construct(o, ownerPed, parent); }
static void __fastcall OwnParentDestruct(void* o) { CPedIntelligence::Destruct(o, parent); }

struct Body { u32 va, size, popped; };
static const Body bodies[] = {
    { 0x451A00, 7, 0 }, { 0x451A10, 7, 0 }, { 0x451A20, 66, 4 }, { 0x451A70, 98, 4 }, { 0x451AE0, 112, 4 },
    { 0x451B50, 128, 4 }, { 0x451BD0, 35, 4 }, { 0x451C00, 67, 8 }, { 0x9C3F40, 535, 4 }, { 0x9C4160, 139, 0 },
};
static constexpr u32 Stride = 0x400, CodeSize = 0x10000;
static unsigned char* code;
static std::vector<unsigned char> image;
static int IndexOf(u32 va) { for (int i = 0; i < 10; ++i) if (bodies[i].va == va) return i; return -1; }
static unsigned char* Entry(u32 va) { return code + Stride * IndexOf(va); }

static const unsigned char* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
// E8 o E9 (salto final) en `at`, que en el original apuntaba a `target`.
static bool Call(u32 va, u32 at, u32 target, const void* replacement) {
    unsigned char* const call = Entry(va) + (at - va);
    u32 relative; std::memcpy(&relative, call + 1, 4);
    if ((call[0] != 0xE8 && call[0] != 0xE9) || at + 5 + relative != target) return false;
    Put32(call + 1, U(replacement) - U(call) - 5);
    return true;
}
// Sustituye cada aparición de una dirección absoluta dentro del cuerpo.
static bool Global(u32 va, u32 address, const void* replacement, unsigned expected) {
    unsigned found = 0;
    unsigned char* const at = Entry(va);
    for (u32 i = 0; i + 4 <= bodies[IndexOf(va)].size; ++i) {
        u32 value; std::memcpy(&value, at + i, 4);
        if (value == address) { Put32(at + i, U(replacement)); ++found; }
    }
    return found == expected;
}
static unsigned char* Adapter(u32 at, std::initializer_list<unsigned char> before, const void* stub,
                              std::initializer_list<unsigned char> after) {
    unsigned char* const start = code + at;
    unsigned char* p = start;
    for (unsigned char b : before) *p++ = b;
    *p++ = 0xB9; Put32(p, U(stub)); p += 4;   // mov ecx, stub
    *p++ = 0xFF; *p++ = 0xD1;                 // call ecx
    for (unsigned char b : after) *p++ = b;
    return start;
}
static bool Load() {
    std::memset(code, 0xCC, CodeSize);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(Entry(b.va), from, b.size);
    }
    // push [esp+8]; push [esp+8]; push esi; ...; add esp, 12; ret 8
    void* const esi2a = Adapter(0x8000, { 0xFF, 0x74, 0x24, 0x08, 0xFF, 0x74, 0x24, 0x08, 0x56 },
                                reinterpret_cast<void*>(S449B60), { 0x83, 0xC4, 0x0C, 0xC2, 0x08, 0x00 });
    void* const esi2b = Adapter(0x8040, { 0xFF, 0x74, 0x24, 0x08, 0xFF, 0x74, 0x24, 0x08, 0x56 },
                                reinterpret_cast<void*>(S44A4D0), { 0x83, 0xC4, 0x0C, 0xC2, 0x08, 0x00 });
    void* const esi0 = Adapter(0x8080, { 0x56 }, reinterpret_cast<void*>(S44B2A0), { 0x83, 0xC4, 0x04, 0xC3 });
    // push [esp+0x10] x4; push eax; ...; add esp, 20; ret
    void* const eax4 = Adapter(0x80C0, { 0xFF, 0x74, 0x24, 0x10, 0xFF, 0x74, 0x24, 0x10, 0xFF, 0x74, 0x24, 0x10,
                                         0xFF, 0x74, 0x24, 0x10, 0x50 },
                               reinterpret_cast<void*>(S449A50), { 0x83, 0xC4, 0x14, 0xC3 });
#define F(x) reinterpret_cast<void*>(x)
    return Call(0x451A20, 0x451A29, 0x9C3F40, Entry(0x9C3F40)) && Call(0x451A20, 0x451A3D, 0xA6DD10, F(SA6DD10))
        && Call(0x451A20, 0x451A50, 0xA53980, F(SA53980))
        && Call(0x451A70, 0x451A85, 0xA53AD0, F(SA53AD0)) && Call(0x451A70, 0x451A96, 0xA6DD90, F(SA6DD90))
        && Call(0x451A70, 0x451A9D, 0x9C4160, Entry(0x9C4160)) && Global(0x451A70, 0x18A82B0, &poolPointer, 1)
        && Global(0x451AE0, 0x1618014, &global1618014, 1)
        && Call(0x451AE0, 0x451B04, 0x439CB0, F(S439CB0)) && Call(0x451AE0, 0x451B19, 0x439CB0, F(S439CB0))
        && Call(0x451AE0, 0x451B26, 0x439CB0, F(S439CB0)) && Call(0x451AE0, 0x451B0F, 0x9A02C0, F(S9A02C0))
        && Call(0x451AE0, 0x451B3F, 0x9A0BF0, F(S9A0BF0))
        && Global(0x451B50, 0x164B01C, &global164B01C, 3)
        && Call(0x451B50, 0x451B6E, 0x439CB0, F(S439CB0)) && Call(0x451B50, 0x451B89, 0x439CB0, F(S439CB0))
        && Call(0x451B50, 0x451BAC, 0x439CB0, F(S439CB0)) && Call(0x451B50, 0x451B79, 0x44B2A0, esi0)
        && Call(0x451B50, 0x451B9C, 0x44A4D0, esi2b) && Call(0x451B50, 0x451BBF, 0x449B60, esi2a)
        && Global(0x451BD0, 0xE86A64, &radiusConstant, 1) && Call(0x451BD0, 0x451BE8, 0x449A50, eax4)
        && Call(0x451C00, 0x451C1B, 0x426850, F(S426850)) && Call(0x451C00, 0x451C35, 0x9EBF50, F(S9EBF50))
        && Global(0x9C3F40, 0xD50960, globals, 1) && Global(0x9C3F40, 0xD7817C, globals + 1, 1)
        && Global(0x9C3F40, 0x11DDE74, globals + 2, 2) && Global(0x9C3F40, 0xD81CE0, globals + 3, 1)
        && Global(0x9C3F40, 0xD81C60, globals + 4, 2)
        && Call(0x9C3F40, 0x9C3F4F, 0x9C2DD0, F(S9C2DD0)) && Call(0x9C3F40, 0x9C3F5F, 0x9E55A0, F(S9E55A0))
        && Call(0x9C3F40, 0x9C3F6B, 0xAA7A90, F(SAA7A90)) && Call(0x9C3F40, 0x9C3FDA, 0xA52920, F(SA52920))
        && Call(0x9C3F40, 0x9C3FE5, 0xA52960, F(SA52960)) && Call(0x9C3F40, 0x9C3FF4, 0xA50CA0, F(SA50CA0))
        && Call(0x9C3F40, 0x9C4048, 0xA50C80, F(SA50C80)) && Call(0x9C3F40, 0x9C4057, 0x89DEB0, F(S89DEB0))
        && Call(0x9C3F40, 0x9C405D, 0x89DED0, F(S89DED0)) && Call(0x9C3F40, 0x9C4103, 0x9A44A0, F(S9A44A0))
        && Call(0x9C4160, 0x9C418C, 0x9A69C0, F(S9A69C0)) && Call(0x9C4160, 0x9C4198, 0x89DF30, F(S89DF30))
        && Call(0x9C4160, 0x9C41A2, 0x8A5690, F(S8A5690)) && Call(0x9C4160, 0x9C41B3, 0xA52900, F(SA52900))
        && Call(0x9C4160, 0x9C41BE, 0xA52980, F(SA52980)) && Call(0x9C4160, 0x9C41C9, 0xA52940, F(SA52940))
        && Call(0x9C4160, 0x9C41D4, 0xAA80C0, F(SAA80C0)) && Call(0x9C4160, 0x9C41DC, 0x9E55E0, F(S9E55E0))
        && Call(0x9C4160, 0x9C41E6, 0x9C3660, F(S9C3660));
#undef F
}

// u32 Invoke(entrada, ecx, esi, n, args, &desapilado): llama fijando ECX/ESI y mide lo que desapila.
static const unsigned char invokeBytes[] = {
    0x55, 0x8B, 0xEC, 0x53, 0x56, 0x57, 0x8B, 0x4D, 0x14, 0x8B, 0x55, 0x18,
    0x85, 0xC9, 0x74, 0x06, 0x49, 0xFF, 0x34, 0x8A, 0xEB, 0xF6,
    0x8B, 0xDC, 0x8B, 0x4D, 0x0C, 0x8B, 0x75, 0x10, 0x8B, 0x45, 0x08, 0xFF, 0xD0,
    0x8B, 0xCC, 0x2B, 0xCB, 0x8B, 0x55, 0x1C, 0x89, 0x0A, 0x8D, 0x65, 0xF4, 0x5F, 0x5E, 0x5B, 0x5D, 0xC3 };
using InvokeFn = u32(__cdecl*)(const void*, void*, void*, u32, const u32*, u32*);
static InvokeFn invoke;

#ifdef PEDINTELLIGENCE_HOOKED
#include "../../../source/hooks/ReplacementsBatch5.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x449B60) return code + 0x8000;
    if (va == 0x44A4D0) return code + 0x8040;
    if (va == 0x44B2A0) return code + 0x8080;
    if (va == 0x449A50) return code + 0x80C0;
    if (va == 0x18A82B0) return &poolPointer;
    if (va == 0x1618014) return &global1618014;
    if (va == 0x164B01C) return &global164B01C;
    if (va == 0xE86A64) return &radiusConstant;
    if (va == 0xD50960) return globals;
    if (va == 0xD7817C) return globals + 1;
    if (va == 0x11DDE74) return globals + 2;
    if (va == 0xD81CE0) return globals + 3;
    if (va == 0xD81C60) return globals + 4;
    if (va == 0x9C3F40) return reinterpret_cast<void*>(&OwnParentConstruct);
    if (va == 0x9C4160) return reinterpret_cast<void*>(&OwnParentDestruct);
    if (va == 0x9C2DD0) return reinterpret_cast<void*>(&S9C2DD0);
    if (va == 0x9E55A0) return reinterpret_cast<void*>(&S9E55A0);
    if (va == 0xAA7A90) return reinterpret_cast<void*>(&SAA7A90);
    if (va == 0xA52920) return reinterpret_cast<void*>(&SA52920);
    if (va == 0xA52960) return reinterpret_cast<void*>(&SA52960);
    if (va == 0xA50CA0) return reinterpret_cast<void*>(&SA50CA0);
    if (va == 0xA50C80) return reinterpret_cast<void*>(&SA50C80);
    if (va == 0x89DEB0) return reinterpret_cast<void*>(&S89DEB0);
    if (va == 0x89DED0) return reinterpret_cast<void*>(&S89DED0);
    if (va == 0x9A44A0) return reinterpret_cast<void*>(&S9A44A0);
    if (va == 0x9A69C0) return reinterpret_cast<void*>(&S9A69C0);
    if (va == 0x89DF30) return reinterpret_cast<void*>(&S89DF30);
    if (va == 0x8A5690) return reinterpret_cast<void*>(&S8A5690);
    if (va == 0xA52900) return reinterpret_cast<void*>(&SA52900);
    if (va == 0xA52980) return reinterpret_cast<void*>(&SA52980);
    if (va == 0xA52940) return reinterpret_cast<void*>(&SA52940);
    if (va == 0xAA80C0) return reinterpret_cast<void*>(&SAA80C0);
    if (va == 0x9E55E0) return reinterpret_cast<void*>(&S9E55E0);
    if (va == 0x9C3660) return reinterpret_cast<void*>(&S9C3660);
    if (va == 0xA6DD10) return reinterpret_cast<void*>(&SA6DD10);
    if (va == 0xA6DD90) return reinterpret_cast<void*>(&SA6DD90);
    if (va == 0xA53980) return reinterpret_cast<void*>(&SA53980);
    if (va == 0xA53AD0) return reinterpret_cast<void*>(&SA53AD0);
    if (va == 0x439CB0) return reinterpret_cast<void*>(&S439CB0);
    if (va == 0x9A02C0) return reinterpret_cast<void*>(&S9A02C0);
    if (va == 0x9A0BF0) return reinterpret_cast<void*>(&S9A0BF0);
    if (va == 0x426850) return reinterpret_cast<void*>(&S426850);
    if (va == 0x9EBF50) return reinterpret_cast<void*>(&S9EBF50);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax, popped; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    objectTable[0] = reinterpret_cast<void*>(DeleteStub);
    for (unsigned i = 0; i < 16; ++i) { Put32(objects + 4 * i, U(objectTable)); globals[i] = Random() & 0xFF7FFFFF; }
    Put32(self + 0x25C, RandomObject());
    Put32(owner + 0x21C, U(ownerType));
    ownerType[0x12C / 4] = Random() % 20;
    Put32(owner + 0x224, U(intelligence));
    eventVtable[3] = U(reinterpret_cast<void*>(EventTypeStub));
    Put32(event_, U(eventVtable));
    Put32(event_ + 4, EventType());
    // argumento de las ranuras 5 y 6: mismo bloque que el evento (+0x20 y +0x78)
    const u32 elementSize = (Random() & 1) ? 0x460 : 1 + Random() % 64;
    const int k = static_cast<int>(Random() % 100) - 40;
    pool[0] = U(self) - static_cast<u32>(k) * elementSize - Random() % elementSize;
    pool[1] = U(poolFlags + 64);
    pool[3] = elementSize;
    pool[4] = static_cast<u32>(static_cast<int>(Random() % 64) - 32);
    poolPointer = pool;
    global1618014 = P(Random());
    global164B01C = P(Random());
    const u32 radius = (Random() & 1) ? 0x43C80000u : Random() & 0xFF7FFFFF;
    std::memcpy(&radiusConstant, &radius, 4);
    const u32 flags = Random();
    trace.clear();

    u32 args[2] = { 0, 0 }, count = 0, popped = 0, eax = 0;
    switch (va) {
    case 0x451A20: case 0x9C3F40: args[0] = U(owner); count = 1; break;
    case 0x451A70: args[0] = flags; count = 1; break;
    case 0x451AE0: case 0x451B50: case 0x451BD0: args[0] = U(event_); count = 1; break;
    case 0x451C00: args[0] = U(event_); args[1] = U(owner); count = 2; break;
    }
    const void* entry = original ? Entry(va) : nullptr;
#ifdef PEDINTELLIGENCE_HOOKED
    if (!original) {
        entry = reiv::hooks::HookedByVa(va);
    }
#endif
    if (entry) {
        const bool esiThis = va == 0x451A20;
        eax = invoke(entry, esiThis ? nullptr : self, esiThis ? self : nullptr, count, args, &popped);
    } else {
        popped = bodies[IndexOf(va)].popped;
        switch (va) {
        case 0x451A00: eax = U(CPedIntelligenceNY::GetField2F0(self)); break;
        case 0x451A10: eax = U(CPedIntelligenceNY::GetField330(self)); break;
        case 0x451A20: eax = U(CPedIntelligenceNY::Construct(self, owner, deps)); break;
        case 0x451A70: eax = U(CPedIntelligenceNY::ScalarDeletingDestructor(self, flags, deps)); break;
        case 0x451AE0: eax = CPedIntelligenceNY::Slot3(self, event_, deps); break;
        case 0x451B50: eax = CPedIntelligenceNY::Slot4(self, event_, deps); break;
        case 0x451BD0: eax = CPedIntelligenceNY::Slot5(self, event_, deps); break;
        case 0x451C00: eax = CPedIntelligenceNY::Slot6(self, event_, owner, deps); break;
        case 0x9C3F40: eax = U(CPedIntelligence::Construct(self, owner, parent)); break;
        case 0x9C4160: CPedIntelligence::Destruct(self, parent); break;
        }
    }
    if (va == 0x9C4160) eax = 0;  // void
    return { eax, popped, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.popped == b.popped && a.trace == b.trace && a.memory == b.memory;
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    FILE* file = nullptr;
    if (fopen_s(&file, argv[1], "rb") || !file) return 2;
    std::fseek(file, 0, SEEK_END);
    image.resize(std::ftell(file));
    std::fseek(file, 0, SEEK_SET);
    const bool read = std::fread(image.data(), 1, image.size(), file) == image.size();
    std::fclose(file);
    parent = { 0xD81CE8, 0xD81CD8, 0xC88280, globals, globals + 1, globals + 2, globals + 3, globals + 4,
               S9C2DD0, S9E55A0, SAA7A90, SA52920, SA52960, SA50CA0, SA50C80, S89DEB0, S89DED0, S9A44A0,
               S9A69C0, S89DF30, S8A5690, SA52900, SA52980, SA52940, SAA80C0, S9E55E0, S9C3660 };
    deps = { 0xE9F3DC, 0xE9F274, 0xE9F3C8, &poolPointer, &global1618014, &global164B01C, &radiusConstant,
             OwnParentConstruct, OwnParentDestruct, SA6DD10, SA6DD90, SA53980, SA53AD0, S439CB0, S9A02C0, S9A0BF0,
             S449B60, S44A4D0, S44B2A0, S449A50, S426850, S9EBF50 };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, CodeSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code) return 2;
    unsigned char* const thunk = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!thunk) return 2;
    std::memcpy(thunk, invokeBytes, sizeof invokeBytes);
    invoke = reinterpret_cast<InvokeFn>(thunk);
    if (!Load()) { std::puts("no se pudo preparar la copia"); return 2; }
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0x451A00, 0x02 },  // desplazamiento +0x2F0
            { 0x451A10, 0x02 },  // desplazamiento +0x330
            { 0x451A20, 0x19 },  // vtable de CPedIntelligenceNY
            { 0x451A70, 0x4D },  // bit de libre del pool
            { 0x451AE0, 0x11 },  // primer tipo de evento
            { 0x451B50, 0x67 },  // campo +0x20 del evento
            { 0x451BD0, 0x14 },  // desplazamiento de la posición
            { 0x451C00, 0x14 },  // identificador 0x116
            { 0x9C3F40, 0x6E },  // valor de +0xD8
            { 0x9C4160, 0x4F },  // vtable de CObjectScanner
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            Entry(m.va)[m.offset] ^= 1;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/10\n", detected);
        return detected == 10 ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s) {
            const Result a = Run(b.va, s, true), c = Run(b.va, s, false);
            if (a.eax != c.eax || a.popped != c.popped || a.trace != c.trace || a.memory != c.memory || a.popped != b.popped) {
                std::printf("diferencia en %06X, semilla %u: eax %08X/%08X desapilado %u/%u traza %d memoria %d\n", b.va, s,
                            a.eax, c.eax, a.popped, c.popped, a.trace == c.trace, a.memory == c.memory);
                return 1;
            }
        }
    std::printf("10 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
