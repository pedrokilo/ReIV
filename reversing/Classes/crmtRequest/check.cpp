// Banco aislado de rage::crmtRequest, crmtRequestSource<1>, crmtRequestFrame y crmtRequestExtrapolate:
// cuerpos originales completos contra la C++ sobre la misma memoria sintética. Las llamadas entre
// cuerpos copiados van a las copias; lo externo se sustituye por stubs. Los stubs y la entrada con
// registros son pequeños adaptadores de código máquina (sin ensamblador en línea). Compara EAX (salvo
// en la única función void), bytes desapilados, traza y 64 KB. Con --mutate se altera un byte de cada
// original. No ejecuta el juego ni llama a sus funciones.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/suite/src/crmotiontree/crmtRequestExtrapolate.h"
#include "rage/suite/src/crmotiontree/crmtRequestFrame.h"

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

// R(10..15): nodos; R(16..17): sujetos observados.
static u32 AnyNode() { return U(R(10 + Pick(6))); }

static void __fastcall Deleting(void* object, void*, u32 flags) { Log(0x01, { U(object), flags }); ++counts[1]; }
static void __fastcall Construction(void* observer) {
    Log(0x02, { U(observer), G32(observer), G32(observer, 4), G32(observer, 8), G32(observer, 0x0C) });
    ++counts[2];
}
static u32 __fastcall Release(void* node, void*) { Log(0x03, { U(node), G32(node, 8), G32(node, 0x0C) }); ++counts[3]; return Random(); }
static void __fastcall Notify(void* observer, void*, const u32* message) {
    Log(0x04, { U(observer), message[0], message[1] });
    ++counts[4];
    if (!Pick(3)) W(observer, 8, U(R(16 + Pick(2))));
}
static void* __fastcall Generate(void* request, void*, void* tree, void* oldNode) {
    Log(0x05, { U(request), U(tree), U(oldNode) });
    ++counts[5];
    if (!Pick(4)) W(R(9), 0x1C, Pick(2) ? 0 : AnyNode());
    if (mayReturnNull && !Pick(3)) return nullptr;
    return P(AnyNode());
}
static u32 __fastcall FreeMemory(void* allocator, void*, void* memory) {
    Log(0x06, { U(allocator), U(memory), G32(memory), G32(memory, 4) });
    ++counts[6];
    return Random();
}
static void __cdecl Replace(void* oldNode, void* newNode, u32 flag) {
    Log(0x07, { U(oldNode), U(newNode), flag, G32(newNode, 0x1C), G32(newNode, 0x20) });
    ++counts[7];
    if (!Pick(4)) W(R(9), 0x1C, Pick(2) ? 0 : AnyNode());
}
static void __cdecl Detach(void* node) {
    Log(0x08, { U(node), G32(node, 4) });
    ++counts[8];
    if (!Pick(4)) W(R(9), 0x1C, Pick(2) ? 0 : AnyNode());
}
static void __cdecl Refresh(void* node) { Log(0x09, { U(node), G32(node, 0x0C), G32(R(9), 0x1C) }); ++counts[9]; }
static void __cdecl Attach(void* observer, void* subject) { Log(0x0A, { U(observer), U(subject) }); ++counts[10]; }
static void* __cdecl CreateFrameNode(void* tree) { Log(0x0B, { U(tree) }); ++counts[11]; return R(8); }
static void* __cdecl CreateExtrapolateNode(void* tree) {
    Log(0x0C, { U(tree) });
    ++counts[12];
    if (!Pick(4)) W(self, 0x14, Pick(2) ? 0 : U(R(5)));
    return R(9);
}
static void __cdecl InitNode(void* node, u32 a, u32 b, u32 c, u32 d, u32 e) {
    Log(0x0D, { U(node), a, b, c, d, e });
    ++counts[13];
}

static void** ParentTable() { return reinterpret_cast<void**>(fake); }  // sustituye a 0x00EB6B98
static void** RequestTable() { return reinterpret_cast<void**>(fake + 0x40); }
static void** NodeTable() { return reinterpret_cast<void**>(fake + 0x80); }
static void** FrameTable() { return reinterpret_cast<void**>(fake + 0xC0); }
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
    for (const auto& b : request_fixture::Bodies) {
        if (b.va == va) return code + at;
        at += (b.size + 31) & ~15u;
    }
    return nullptr;
}
using Thunk = u32(__cdecl*)(void* entry, u32 ecx, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 eax, u32 edx, u32* popped);
static Thunk invoke;
static void* registerThunk510D50;
static void* registerThunk510CC0;
static void* registerThunk50CB00;
static void* registerThunk510DF0;
static void* registerThunk50BC30;
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x2000);
    for (const auto& b : request_fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    cursor = 0x1000;
    // Llamada con ECX/EAX/EDX y cinco argumentos en la pila; devuelve EAX y los bytes desapilados.
    invoke = reinterpret_cast<Thunk>(Emit({ 0x55, 0x8B, 0xEC, 0x53, 0x56, 0x57, 0xFF, 0x75, 0x20, 0xFF, 0x75, 0x1C,
        0xFF, 0x75, 0x18, 0xFF, 0x75, 0x14, 0xFF, 0x75, 0x10, 0x8B, 0x4D, 0x0C, 0x8B, 0x45, 0x24, 0x8B, 0x55, 0x28,
        0xFF, 0x55, 0x08, 0x8B, 0xD4, 0x2B, 0xD5, 0x83, 0xC2, 0x20, 0x8B, 0x4D, 0x2C, 0x89, 0x11,
        0x8D, 0x65, 0xF4, 0x5F, 0x5E, 0x5B, 0x5D, 0xC3 }));
    unsigned char* const replace = Emit({ 0xFF, 0x74, 0x24, 0x04, 0x57, 0x50 });  // EAX, EDI, [esp+4]
    registerThunk510D50 = replace;
    EmitCall(reinterpret_cast<void*>(&Replace)); Emit({ 0x83, 0xC4, 0x0C, 0xC2, 0x04, 0x00 });
    unsigned char* const detach = Emit({ 0x50 });  // EAX
    registerThunk510CC0 = detach;
    EmitCall(reinterpret_cast<void*>(&Detach)); Emit({ 0x59, 0xC3 });
    unsigned char* const refresh = Emit({ 0x50 });  // EAX
    registerThunk50CB00 = refresh;
    EmitCall(reinterpret_cast<void*>(&Refresh)); Emit({ 0x59, 0xC3 });
    unsigned char* const attach = Emit({ 0x57, 0x56 });  // ESI, EDI
    registerThunk510DF0 = attach;
    EmitCall(reinterpret_cast<void*>(&Attach)); Emit({ 0x83, 0xC4, 0x08, 0xC3 });
    unsigned char* const init = Emit({ 0xFF, 0x74, 0x24, 0x10, 0xFF, 0x74, 0x24, 0x10, 0xFF, 0x74, 0x24, 0x10,
                                       0xFF, 0x74, 0x24, 0x10, 0x51, 0x56 });  // ESI, ECX, cuatro en la pila
    registerThunk50BC30 = init;
    EmitCall(reinterpret_cast<void*>(&InitNode)); Emit({ 0x83, 0xC4, 0x18, 0xC2, 0x10, 0x00 });

    for (const auto& c : request_fixture::Calls) {
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(Entry(c.target)) - U(at) - 5);
    }
    for (const auto& c : request_fixture::Externals) {
        const void* target = nullptr;
        switch (c.target) {
        case 0x510d50: target = replace; break;
        case 0x510cc0: target = detach; break;
        case 0x50cb00: target = refresh; break;
        case 0x510df0: target = attach; break;
        case 0x50bc30: target = init; break;
        case 0x50bb60: target = reinterpret_cast<void*>(&CreateExtrapolateNode); break;
        case 0x5159f0: target = reinterpret_cast<void*>(&CreateFrameNode); break;
        default: return false;
        }
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(target) - U(at) - 5);
    }
    for (const auto& i : request_fixture::ParentVtable) Put32(Entry(i.body) + i.offset, U(ParentTable()));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    for (const auto& t : request_fixture::ThreadSlotReads) {
        unsigned char* const at = Entry(t.body) + t.offset;
        const u8 mov = t.size == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, t.size);
        at[0] = mov;
        Put32(at + 1, U(Slots()));
    }
    return true;
}

static crmtRequestExtrapolateDependencies Deps() {
    crmtRequestExtrapolateDependencies d = {};
    d.source.request = { nullptr, BankSlots, 0xEB6D64, U(ParentTable()), 0xD52950, Attach };
    d.source.call00510D50 = Replace;
    d.source.call00510CC0 = Detach;
    d.source.call0050CB00 = Refresh;
    d.vtable00EB6EC4 = 0xEB6EC4;
    d.call0050BB60 = CreateExtrapolateNode;
    d.call0050BC30 = InitNode;
    return d;
}
static crmtRequestFrameDependencies FrameDeps() {
    return { Deps().source.request, 0xEB6ED4, CreateFrameNode, Replace };
}

struct Case { u32 va; const char* name; unsigned stackBytes; bool isVoid; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x50fe40, "crmtRequest::ScalarDeletingDestructor", 4, false, 0x33, 0x03 },
    { 0x50fea0, "crmtRequest::Slot1", 0, false, 2, 0x04 },
    { 0x50feb0, "crmtRequest::GenerateNode", 4, false, 0x19, 0x04 },
    { 0x5103f0, "crmtRequestSource<1>::GenerateSource", 8, true, 0x20, 0x03 },
    { 0x511a70, "Extrapolate::ScalarDeletingDestructor", 4, false, 0x0C, 0x03 },
    { 0x511aa0, "Extrapolate::Construct", 20, false, 0x43, 0x01 },
    { 0x511b00, "Extrapolate::Destruct", 0, false, 2, 0x04 },
    { 0x511b50, "Extrapolate::Slot1", 0, false, 4, 0x04 },
    { 0x511b60, "Extrapolate::Slot2", 8, false, 0x18, 0x04 },
    { 0x511bb0, "Frame::ScalarDeletingDestructor", 4, false, 0x0C, 0x03 },
    { 0x511be0, "Frame::Construct", 8, false, 0x2E, 0x04 },
    { 0x511c20, "Frame::Destruct", 0, false, 0x0F, 0x04 },
    { 0x511c80, "Frame::Slot1", 0, false, 2, 0x04 },
    { 0x511ca0, "Frame::Slot2", 8, false, 0x30, 0x01 },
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
    ParentTable()[1] = reinterpret_cast<void*>(&Construction);
    ParentTable()[2] = reinterpret_cast<void*>(&Release);
    ParentTable()[3] = reinterpret_cast<void*>(&Notify);
    RequestTable()[2] = reinterpret_cast<void*>(&Generate);
    FrameTable()[0] = reinterpret_cast<void*>(&Deleting);
    AllocatorTable()[3] = reinterpret_cast<void*>(&FreeMemory);
    Slots()[0] = Tls();
    std::memset(Tls(), 0, 0x40);
    W(Tls(), 8, U(R(50)));
    W(R(50), 0, U(AllocatorTable()));
    for (unsigned i = 20; i < 25; ++i) W(R(i), 0, U(ParentTable()));

    Input in = { U(self), Random(), Random(), { Random(), Random(), Random(), Random(), Random() } };
    W(self, 0, U(RequestTable()));
    Observe(self, R(16));
    // Petición de origen R(5).
    W(R(5), 0, U(RequestTable()));
    Observe(R(5), R(17));
    W(self, 0x14, Pick(4) ? U(R(5)) : 0);
    // Nodos con lista de hijos acíclica: R(9) -> R(10..15).
    const unsigned children = Pick(4);
    for (unsigned i = 10; i < 16; ++i) W(R(i), 0x10, 0);
    for (unsigned i = 0; i + 1 < children; ++i) W(R(10 + i), 0x10, U(R(11 + i)));
    W(R(9), 0x1C, children ? U(R(10)) : 0);
    mayReturnNull = c.va == 0x50feb0;

    switch (c.va) {
    case 0x50fe40: case 0x511a70: case 0x511bb0: in.a[0] = (Random() & ~1u) | Pick(2); break;
    case 0x50feb0: in.ecx = Random(); in.edx = Random(); in.a[0] = U(R(5)); break;
    case 0x5103f0:
        // La rama con origen admite nodo anterior nulo; la otra no.
        in.eax = U(self);
        in.a[0] = G32(self, 0x14) && !Pick(3) ? 0 : U(R(6));
        in.a[1] = U(R(9));
        break;
    case 0x511b60:
        // El nodo anterior solo puede ser nulo si el origen no se borra al crear el nodo.
        in.a[1] = Pick(3) ? U(R(6)) : 0;
        if (!Pick(4)) W(self, 0x18, 0x7F800000u | (Pick(2) ? 0 : (Random() & 0x803FFFFFu) | 1u));
        break;
    case 0x511ca0:
        in.a[1] = Pick(3) ? U(R(6)) : 0;
        W(R(30), 0, U(FrameTable()));
        W(self, 0x14, Pick(3) ? U(R(31)) : U(R(30)));
        R(8)[0x20] = static_cast<u8>(Pick(3) ? 1 + Pick(255) : 0);
        W(R(8), 0x1C, Pick(4) ? U(R(30)) : 0);
        break;
    }
    return in;
}

static u32 Ours(u32 va, const Input& in) {
    const auto d = Deps();
    const auto f = FrameDeps();
    switch (va) {
    case 0x50fe40: return U(crmtRequest::ScalarDeletingDestructor(self, in.a[0], d.source.request));
    case 0x50fea0: return crmtRequest::Slot1(self);
    case 0x50feb0: return U(crmtRequest::GenerateNode(P(in.ecx), P(in.edx), P(in.a[0]), d.source.request));
    case 0x5103f0: crmtRequestSource1::GenerateSource(self, P(in.edx), P(in.a[0]), P(in.a[1]), d.source); return 0;
    case 0x511a70: return U(crmtRequestExtrapolate::ScalarDeletingDestructor(self, in.a[0], d));
    case 0x511aa0: return U(crmtRequestExtrapolate::Construct(self, in.a[0], in.a[1], in.a[2], in.a[3], in.a[4], d));
    case 0x511b00: return crmtRequestExtrapolate::Destruct(self, d);
    case 0x511b50: return crmtRequestExtrapolate::Slot1(self);
    case 0x511b60: return U(crmtRequestExtrapolate::Slot2(self, P(in.a[0]), P(in.a[1]), d));
    case 0x511bb0: return U(crmtRequestFrame::ScalarDeletingDestructor(self, in.a[0], f));
    case 0x511be0: return U(crmtRequestFrame::Construct(self, in.a[0], in.a[1], f));
    case 0x511c20: return crmtRequestFrame::Destruct(self, f);
    case 0x511c80: return crmtRequestFrame::Slot1(self);
    case 0x511ca0: return U(crmtRequestFrame::Slot2(self, P(in.a[0]), P(in.a[1]), f));
    }
    return 0;
}

#ifdef REQUEST_HOOKED
#include "../../../source/hooks/ReplacementsBatch3.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x510D50) return registerThunk510D50;
    if (va == 0x510CC0) return registerThunk510CC0;
    if (va == 0x50CB00) return registerThunk50CB00;
    if (va == 0x510DF0) return registerThunk510DF0;
    if (va == 0x50BC30) return registerThunk50BC30;
    if (va == 0x50BB60) return reinterpret_cast<void*>(&CreateExtrapolateNode);
    if (va == 0x5159F0) return reinterpret_cast<void*>(&CreateFrameNode);
    if (va == 0xEB6B98) return ParentTable();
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
#ifdef REQUEST_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        void* const hook = reiv::hooks::HookedByVa(c.va);
        entry = hook;
    }
#endif
    out.result = entry ? invoke(entry, in.ecx, in.a[0], in.a[1], in.a[2], in.a[3], in.a[4], in.eax, in.edx, &popped)
                       : Ours(c.va, in);
    if (c.isVoid) out.result = 0;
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
        for (unsigned i = 1; i <= 13; ++i) std::printf(" %u", counts[i] / 2);
        std::printf("\n%u/%u funciones iguales, 4000 semillas cada una\n", total - failures, total);
    }
    return failures ? 1 : 0;
}
