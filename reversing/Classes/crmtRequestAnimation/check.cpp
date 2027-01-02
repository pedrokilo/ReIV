// Banco aislado de rage::crmtRequestAnimation: cuerpos originales completos contra la C++ sobre la misma
// memoria sintética. Lo externo se sustituye por stubs; stubs y entrada con registros son adaptadores de
// código máquina (sin ensamblador en línea). Compara EAX (salvo en la función void), bytes desapilados,
// traza y 64 KB. Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/suite/src/crmotiontree/crmtRequestAnimation.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using namespace reiv::rage;

static unsigned char arena[0x10000];
static unsigned char* const fake = arena + 0x9000;
static unsigned char* R(unsigned i) { return arena + 0x1000 + i * 0x200; }
static unsigned char* const self = arena + 0x1000;  // R(0)

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 v) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(v)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
static bool mayReturnNull;
static unsigned counts[16];  // cobertura por stub

// R(2..5): objetos con referencias (field_14); R(9): nodo creado; R(16..17): sujetos.
static u32 one;  // sustituye a 0x00E93650
static u32 Half() { return Pick(0xFFFF); }
static u32 FloatBits() {
    return Pick(3) ? Random() : 0x7F800000u | (Pick(2) ? 0 : (Random() & 0x803FFFFFu) | 1u);
}
static void __fastcall Deleting(void* object, void*, u32 flags) {
    Log(0x01, { U(object), flags, G32(object, 4), G32(self), G32(self, 0x14) });
    ++counts[1];
    if (!Pick(3)) W(self, 0x0C, Pick(2) ? 0 : U(R(16)));
}
static void __fastcall Construction(void* observer) {
    Log(0x02, { U(observer), G32(observer), G32(observer, 4), G32(observer, 8), G32(observer, 0x0C) });
    ++counts[2];
    W(self, 0x14, Random());
}
static u32 __fastcall FreeMemory(void* allocator, void*, void* memory) {
    Log(0x03, { U(allocator), U(memory), G32(memory), G32(memory, 4) });
    ++counts[3];
    return Random();
}
static void* __cdecl CreateNode(void* tree) {
    Log(0x04, { U(tree) });
    ++counts[4];
    if (!Pick(3)) W(self, 0x14, Pick(2) ? 0 : U(R(3)));
    if (!Pick(3)) W(self, 0x18, FloatBits());
    if (!Pick(3)) W(self, 0x1C, FloatBits());
    return R(9);
}
static void __cdecl InitNode(void* node, void* value14, u32 a, u32 b) {
    Log(0x05, { U(node), U(value14), a, b, G32(node, 0x1C) });
    ++counts[5];
    if (!Pick(3)) W(self, 0x20, Random());
    if (!Pick(3)) W(node, 0x1C, Random());
}
static void __cdecl Replace(void* oldNode, void* newNode, u32 flag) {
    Log(0x06, { U(oldNode), U(newNode), flag, G32(newNode, 0x1C), G32(newNode, 0x38) });
    ++counts[6];
}
static void __fastcall Release(void* node, void*) { Log(0x07, { U(node), G32(node, 8), G32(node, 0x0C) }); ++counts[7]; }
static void __fastcall Notify(void* observer, void*, const u32* message) {
    Log(0x08, { U(observer), message[0], message[1] });
    ++counts[8];
    if (!Pick(3)) W(observer, 8, U(R(16 + Pick(2))));
}

static void** ParentTable() { return reinterpret_cast<void**>(fake); }  // sustituye a 0x00EB6B98
static void** RequestTable() { return reinterpret_cast<void**>(fake + 0x40); }
static void** ObjectTable() { return reinterpret_cast<void**>(fake + 0xC0); }
static void** AllocatorTable() { return reinterpret_cast<void**>(fake + 0x100); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x140); }
static unsigned char* Tls() { return fake + 0x200; }
static void* const* BankSlots(void*) { return Slots(); }

static unsigned char* code;
static unsigned cursor;
static void Put32(unsigned char* at, u32 v) { std::memcpy(at, &v, 4); }
static unsigned char* Emit(std::initializer_list<int> bytes) {
    unsigned char* const at = code + cursor;
    for (int b : bytes) code[cursor++] = static_cast<u8>(b);
    return at;
}
static void EmitCall(const void* target) {
    unsigned char* const at = Emit({ 0xE8, 0, 0, 0, 0 });
    Put32(at + 1, U(target) - U(at) - 5);
}
static unsigned char* Entry(u32 va) {
    unsigned at = 0;
    for (const auto& b : animation_fixture::Bodies) {
        if (b.va == va) return code + at;
        at += (b.size + 31) & ~15u;
    }
    return nullptr;
}
using Thunk = u32(__cdecl*)(void* entry, u32 ecx, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 eax, u32 edx, u32* popped);
static Thunk invoke;
static void* registerThunk510D50;
static void* registerThunk50F020;
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x2000);
    for (const auto& b : animation_fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    cursor = 0x1000;
    // Llamada con ECX/EAX/EDX y cinco argumentos en la pila; devuelve EAX y los bytes desapilados.
    invoke = reinterpret_cast<Thunk>(Emit({ 0x55, 0x8B, 0xEC, 0x53, 0x56, 0x57, 0xFF, 0x75, 0x20, 0xFF, 0x75, 0x1C,
        0xFF, 0x75, 0x18, 0xFF, 0x75, 0x14, 0xFF, 0x75, 0x10, 0x8B, 0x4D, 0x0C, 0x8B, 0x45, 0x24, 0x8B, 0x55, 0x28,
        0xFF, 0x55, 0x08, 0x8B, 0xD4, 0x2B, 0xD5, 0x83, 0xC2, 0x20, 0x8B, 0x4D, 0x2C, 0x89, 0x11,
        0x8D, 0x65, 0xF4, 0x5F, 0x5E, 0x5B, 0x5D, 0xC3 }));
    unsigned char* const replace = Emit({ 0xFF, 0x74, 0x24, 0x04, 0x57, 0x50 });  // EAX, EDI, [esp+4]
    registerThunk510D50 = replace;
    EmitCall(reinterpret_cast<void*>(&Replace)); Emit({ 0x83, 0xC4, 0x0C, 0xC2, 0x04, 0x00 });
    // ESI, EDI y los dos de la pila.
    unsigned char* const init = Emit({ 0xFF, 0x74, 0x24, 0x08, 0xFF, 0x74, 0x24, 0x08, 0x57, 0x56 });
    registerThunk50F020 = init;
    EmitCall(reinterpret_cast<void*>(&InitNode)); Emit({ 0x83, 0xC4, 0x10, 0xC2, 0x08, 0x00 });

    for (const auto& c : animation_fixture::Calls) {
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(Entry(c.target)) - U(at) - 5);
    }
    for (const auto& c : animation_fixture::Externals) {
        const void* target = nullptr;
        switch (c.target) {
        case 0x510d50: target = replace; break;
        case 0x50f020: target = init; break;
        case 0x50eed0: target = reinterpret_cast<void*>(&CreateNode); break;
        default: return false;
        }
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(target) - U(at) - 5);
    }
    for (const auto& i : animation_fixture::ParentVtable) Put32(Entry(i.body) + i.offset, U(ParentTable()));
    for (const auto& i : animation_fixture::ConstantReads) Put32(Entry(i.body) + i.offset, U(&one));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    for (const auto& t : animation_fixture::ThreadSlotReads) {
        unsigned char* const at = Entry(t.body) + t.offset;
        const u8 mov = t.size == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, t.size);
        at[0] = mov;
        Put32(at + 1, U(Slots()));
    }
    return true;
}

static crmtRequestAnimationDependencies Deps() {
    crmtRequestAnimationDependencies d = {};
    d.request = { nullptr, BankSlots, 0xEB6D64, U(ParentTable()), 0xD52950, nullptr };
    d.vtable00EB6D84 = 0xEB6D84;
    d.value00E93650 = &one;
    d.call0050EED0 = CreateNode;
    d.call0050F020 = InitNode;
    d.call00510D50 = Replace;
    return d;
}

struct Case { u32 va; const char* name; unsigned stackBytes; bool isVoid; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x50fff0, "ScalarDeletingDestructor", 4, false, 0x0C, 0x03 },
    { 0x510020, "Construct", 12, false, 0x80, 0x04 },
    { 0x5100c0, "Destruct", 0, false, 0x2D, 0x04 },
    { 0x510140, "Slot1", 0, false, 0x26, 0x04 },
    { 0x510180, "Set20_21", 8, false, 0x0A, 0x03 },
    { 0x5101b0, "Slot2", 8, false, 0x2F, 0x01 },
};

struct Input { u32 ecx, eax, edx, a[5]; };

// Observador en `object+4`, normalmente enlazado en la lista de un sujeto.
static void Observe(unsigned char* object, unsigned char* subject) {
    unsigned char* const observer = object + 4;
    W(observer, 0, U(ParentTable()));
    W(observer, 8, Pick(4) ? U(subject) : 0);
    u32 list[4]; unsigned length = 0;
    const unsigned others = Pick(3), at = Pick(3);
    const bool present = Pick(5) != 0;
    for (unsigned i = 0; i <= others; ++i) {
        if (present && i == (at <= others ? at : others)) list[length++] = U(observer);
        if (i < others) list[length++] = U(R((subject == R(16) ? 20 : 22) + i));
    }
    for (unsigned i = 0; i < length; ++i) W(P(list[i]), 0x0C, i + 1 < length ? list[i + 1] : 0);
    W(subject, 0x14, length ? list[0] : 0);
}

static Input Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    one = Random();
    ParentTable()[1] = reinterpret_cast<void*>(&Construction);
    ParentTable()[2] = reinterpret_cast<void*>(&Release);
    ParentTable()[3] = reinterpret_cast<void*>(&Notify);
    ObjectTable()[0] = reinterpret_cast<void*>(&Deleting);
    AllocatorTable()[3] = reinterpret_cast<void*>(&FreeMemory);
    Slots()[0] = Tls();
    std::memset(Tls(), 0, 0x40);
    W(Tls(), 8, U(R(50)));
    W(R(50), 0, U(AllocatorTable()));
    for (unsigned i = 20; i < 25; ++i) W(R(i), 0, U(ParentTable()));
    for (unsigned i = 2; i < 6; ++i) {
        W(R(i), 0, U(ObjectTable()));
        W(R(i), 4, (Half() << 16) | (Pick(3) ? 1 + Pick(2) : Pick(2) ? 0 : 0xFFFF));
    }

    Input in = { U(self), Random(), Random(), { Random(), Random(), Random(), Random(), Random() } };
    W(self, 0, U(RequestTable()));
    Observe(self, R(16));
    W(self, 0x14, Pick(4) ? U(R(2)) : 0);
    W(self, 0x18, FloatBits());
    W(self, 0x1C, FloatBits());
    for (unsigned i = 0x20; i < 0x23; ++i) self[i] = static_cast<u8>(Pick(3) ? Random() : 0);

    switch (c.va) {
    case 0x50fff0: in.a[0] = (Random() & ~1u) | Pick(2); break;
    case 0x510020: in.a[0] = Pick(4) ? U(R(4)) : 0; in.a[1] = FloatBits(); in.a[2] = FloatBits(); break;
    case 0x5101b0: in.a[1] = Pick(3) ? U(R(6)) : 0; break;
    }
    return in;
}

static u32 Ours(u32 va, const Input& in) {
    const auto d = Deps();
    switch (va) {
    case 0x50fff0: return U(crmtRequestAnimation::ScalarDeletingDestructor(self, in.a[0], d));
    case 0x510020: return U(crmtRequestAnimation::Construct(self, P(in.a[0]), in.a[1], in.a[2], d));
    case 0x5100c0: return crmtRequestAnimation::Destruct(self, d);
    case 0x510140: return crmtRequestAnimation::Slot1(self);
    case 0x510180: return crmtRequestAnimation::Set20_21(self, in.a[0], in.a[1]);
    case 0x5101b0: return U(crmtRequestAnimation::Slot2(self, P(in.a[0]), P(in.a[1]), d));
    }
    return 0;
}

#ifdef ANIMATION_HOOKED
#include "../../../source/hooks/ReplacementsBatch4.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x510D50) return registerThunk510D50;
    if (va == 0x50F020) return registerThunk50F020;
    if (va == 0xEB6B98) return ParentTable();
    if (va == 0xE93650) return &one;
    if (va == 0x50EED0) return reinterpret_cast<void*>(&CreateNode);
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
    const Input in = Setup(c, seed);
    trace.clear();
    Outcome out;
    u32 popped = c.stackBytes;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef ANIMATION_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? invoke(entry, in.ecx, in.a[0], in.a[1], in.a[2], in.a[3], in.a[4], in.eax, in.edx, &popped)
                       : Ours(c.va, in);
    if (c.isVoid) out.result = 0;
    if (c.va == 0x510180) out.result &= 0xFF;  // la original solo calcula AL
    out.stack = popped == c.stackBytes;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.stack && a.result == b.result && a.trace == b.trace && a.memory == b.memory) return true;
    if (report) {
        std::printf("FAIL %s seed=%u eax %08x/%08x traza %u/%u pila %d\n", c.name, seed, a.result, b.result,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.stack);
        for (unsigned i = 0; i < a.memory.size(); ++i)
            if (a.memory[i] != b.memory[i]) { std::printf("  memoria +%x %02x/%02x\n", i, a.memory[i], b.memory[i]); break; }
    }
    return false;
}

static unsigned crashes;
static bool Guarded(const Case& c, u32 seed, bool report) {
    __try {
        return Matches(c, seed, report);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        if (report) std::printf("FAIL %s seed=%u excepcion\n", c.name, seed);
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
    else {
        std::printf("cobertura de stubs:");
        for (unsigned i = 1; i <= 8; ++i) std::printf(" %u", counts[i] / 2);
        std::printf("\n%u/%u funciones iguales, 4000 semillas cada una\n", total - failures, total);
    }
    return failures ? 1 : 0;
}
