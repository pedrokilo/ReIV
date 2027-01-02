// Banco aislado de rage::crmtRequestBlend (y lo que usa de crmtRequestSource<2>): cuerpos originales
// completos contra la C++ sobre la misma memoria sintética. Las llamadas entre cuerpos copiados van a
// las copias; lo externo se sustituye por stubs. Los stubs y la entrada con registros son adaptadores
// de código máquina (sin ensamblador en línea). Compara EAX (salvo en las funciones void), bytes
// desapilados, traza y 64 KB. Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/suite/src/crmotiontree/crmtRequestBlend.h"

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
static unsigned counts[16];  // cobertura por stub
static unsigned generated;

// R(0): petición; R(5), R(7): peticiones de origen; R(6): nodo anterior; R(9): nodo nuevo;
// R(10..15): hijos previos; R(16..18): sujetos; R(30..33): objetos con referencias; R(40..41): nodos pedidos.
static u32 AnyObject() { return Pick(3) ? U(R(30 + Pick(4))) : 0; }
static void Shake() {  // obliga a releer los campos después de cada llamada
    if (!Pick(4)) W(self, 0x2C, AnyObject());
    if (!Pick(6)) W(self, 0x28, AnyObject());
}

static void __fastcall Construction(void* observer) {
    Log(0x01, { U(observer), G32(observer), G32(observer, 4), G32(observer, 8), G32(observer, 0x0C) });
    ++counts[1];
}
static u32 __fastcall Relink(void* node, void*) { Log(0x0D, { U(node), G32(node, 8), G32(node, 0x0C) }); ++counts[13]; return Random(); }
static void __fastcall Notify(void* observer, void*, const u32* message) {
    Log(0x02, { U(observer), message[0], message[1] });
    ++counts[2];
    if (!Pick(3)) W(observer, 8, U(R(16 + Pick(3))));
}
static void __fastcall AddRef(void* object) {
    Log(0x03, { U(object), G32(self, 0x28), G32(self, 0x2C) });
    ++counts[3];
    Shake();
}
static void __fastcall Drop(void* object) {
    Log(0x04, { U(object), G32(self, 0x14), G32(self, 0x18), G32(self, 0x28), G32(self, 0x2C) });
    ++counts[4];
    Shake();
}
static void* __fastcall Generate(void* request, void*, void* tree, void* oldNode) {
    Log(0x05, { U(request), U(tree), U(oldNode) });
    ++counts[5];
    // Cambia la segunda petición por otra válida: debe releerse.
    if (G32(self, 0x18) && !Pick(3)) W(self, 0x18, U(R(Pick(2) ? 5 : 7)));
    return R(40 + generated++ % 2);
}
static u32 __fastcall FreeMemory(void* allocator, void*, void* memory) {
    Log(0x06, { U(allocator), U(memory), G32(memory), G32(memory, 4) });
    ++counts[6];
    return Random();
}
static void __cdecl Replace(void* oldNode, void* newNode, u32 flag) {
    Log(0x07, { U(oldNode), U(newNode), flag, G32(oldNode, 4), G32(newNode, 0x1C) });
    ++counts[7];
    if (!Pick(4)) W(R(9), 0x1C, Pick(2) ? 0 : U(R(10)));
}
static void __cdecl Detach(void* node) {
    Log(0x08, { U(node), G32(node, 4), G32(node, 0x0C), G32(R(9), 0x1C) });
    ++counts[8];
    if (!Pick(5)) W(R(9), 0x1C, Pick(2) ? 0 : U(R(10)));
}
static void __cdecl Refresh(void* node) { Log(0x09, { U(node), G32(node, 0x0C), G32(R(9), 0x1C) }); ++counts[9]; }
static void __cdecl Attach(void* observer, void* subject) { Log(0x0A, { U(observer), U(subject) }); ++counts[10]; }
static void* __cdecl CreateNode(void* tree) {
    Log(0x0B, { U(tree) });
    ++counts[11];
    Shake();
    if (!Pick(4)) W(self, 0x1C, Random() | (Pick(2) ? 0x7F800000u : 0));
    return R(9);
}
static void __cdecl InitNode(void* node, u32 object, u32 a, u32 b, u32 c, u32 d) {
    Log(0x0C, { U(node), object, a, b, c, d });
    ++counts[12];
    if (!Pick(5)) W(self, 0x14, Pick(2) ? 0 : U(R(5)));
    if (!Pick(5)) W(self, 0x18, Pick(2) ? 0 : U(R(7)));
}

static void** ParentTable() { return reinterpret_cast<void**>(fake); }  // sustituye a 0x00EB6B98
static void** RequestTable() { return reinterpret_cast<void**>(fake + 0x40); }
static void** ObjectTable() { return reinterpret_cast<void**>(fake + 0x80); }
static void** AllocatorTable() { return reinterpret_cast<void**>(fake + 0x100); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x140); }
static unsigned char* Tls() { return fake + 0x200; }
static void* const* BankSlots(void*) { return Slots(); }
static const float one = 1.0f;  // sustituye a la constante de 0x00E93650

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
    for (const auto& b : blend_fixture::Bodies) {
        if (b.va == va) return code + at;
        at += (b.size + 31) & ~15u;
    }
    return nullptr;
}
// regs: ECX, EAX, EDX, ESI, EDI y cinco argumentos de pila; devuelve EAX y los bytes desapilados.
using Thunk = u32(__cdecl*)(void* entry, const u32* regs, u32* popped);
static Thunk invoke;
static void* registerThunk510D50;
static void* registerThunk510CC0;
static void* registerThunk50CB00;
static void* registerThunk510DF0;
static void* registerThunk5160F0;
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x2000);
    for (const auto& b : blend_fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    cursor = 0x1000;
    invoke = reinterpret_cast<Thunk>(Emit({ 0x55, 0x8B, 0xEC, 0x53, 0x56, 0x57, 0x8B, 0x45, 0x0C,
        0xFF, 0x70, 0x24, 0xFF, 0x70, 0x20, 0xFF, 0x70, 0x1C, 0xFF, 0x70, 0x18, 0xFF, 0x70, 0x14,
        0x8B, 0x08, 0x8B, 0x50, 0x08, 0x8B, 0x70, 0x0C, 0x8B, 0x78, 0x10, 0x8B, 0x40, 0x04,
        0xFF, 0x55, 0x08, 0x8B, 0xD4, 0x2B, 0xD5, 0x83, 0xC2, 0x20, 0x8B, 0x4D, 0x10, 0x89, 0x11,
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
                                       0xFF, 0x74, 0x24, 0x10, 0x57, 0x56 });  // ESI, EDI, cuatro en la pila
    registerThunk5160F0 = init;
    EmitCall(reinterpret_cast<void*>(&InitNode)); Emit({ 0x83, 0xC4, 0x18, 0xC2, 0x10, 0x00 });

    for (const auto& c : blend_fixture::Calls) {
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(Entry(c.target)) - U(at) - 5);
    }
    for (const auto& c : blend_fixture::Externals) {
        const void* target = nullptr;
        switch (c.target) {
        case 0x510d50: target = replace; break;
        case 0x510cc0: target = detach; break;
        case 0x50cb00: target = refresh; break;
        case 0x510df0: target = attach; break;
        case 0x5160f0: target = init; break;
        case 0x515ff0: target = reinterpret_cast<void*>(&CreateNode); break;
        default: return false;
        }
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(target) - U(at) - 5);
    }
    for (const auto& i : blend_fixture::ParentVtable) Put32(Entry(i.body) + i.offset, U(ParentTable()));
    for (const auto& i : blend_fixture::One) Put32(Entry(i.body) + i.offset, U(&one));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    for (const auto& t : blend_fixture::ThreadSlotReads) {
        unsigned char* const at = Entry(t.body) + t.offset;
        const u8 mov = t.size == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, t.size);
        at[0] = mov;
        Put32(at + 1, U(Slots()));
    }
    return true;
}

static crmtRequestBlendDependencies Deps() {
    crmtRequestBlendDependencies d = {};
    d.source.request = { nullptr, BankSlots, 0xEB6D64, U(ParentTable()), 0xD52950, Attach };
    d.source.call00510D50 = Replace;
    d.source.call00510CC0 = Detach;
    d.source.call0050CB00 = Refresh;
    d.vtable00EB6EA4 = 0xEB6EA4;
    d.call00515FF0 = CreateNode;
    d.call005160F0 = InitNode;
    return d;
}

struct Case { u32 va; const char* name; unsigned stackBytes; bool isVoid; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x5115c0, "ScalarDeletingDestructor", 4, false, 0x0C, 0x03 },
    { 0x5115f0, "Construct", 16, false, 0x4B, 0x01 },
    { 0x511690, "Destruct", 0, false, 0x2D, 0x04 },
    { 0x511700, "Slot1", 0, true, 0x2A, 0x04 },
    { 0x511740, "SetField1C", 4, true, 0x22, 0x04 },
    { 0x511770, "SetField28", 4, true, 0x25, 0x04 },
    { 0x5117a0, "Slot2", 8, false, 0x25, 0x04 },
    { 0x511810, "crmtRequestSource<2>::GenerateSources", 8, true, 0x53, 0x01 },
    { 0x511280, "crmtRequestSource<2>::AddChild", 4, true, 0x04, 0x03 },
};
constexpr unsigned Seeds = 20000;

struct Input { u32 r[10]; };  // ECX, EAX, EDX, ESI, EDI, a0..a4

// Observador en `object+4`, normalmente enlazado en la lista de un sujeto.
static void Observe(unsigned char* object, unsigned char* subject, unsigned spare) {
    unsigned char* const observer = object + 4;
    W(observer, 0, U(ParentTable()));
    W(observer, 8, Pick(4) ? U(subject) : 0);
    u32 list[4]; unsigned length = 0;
    const unsigned others = Pick(3), at = Pick(3);
    const bool present = Pick(5) != 0;
    for (unsigned i = 0; i <= others; ++i) {
        if (present && i == (at <= others ? at : others)) list[length++] = U(observer);
        if (i < others) list[length++] = U(R(spare + i));
    }
    for (unsigned i = 0; i < length; ++i) W(P(list[i]), 0x0C, i + 1 < length ? list[i + 1] : 0);
    W(subject, 0x14, length ? list[0] : 0);
}

static u32 Float() {
    static const u32 special[] = { 0, 0x80000000u, 0x3F800000u, 0x3F800001u, 0x3F7FFFFFu, 0xBF800000u,
                                   0x00000001u, 0x7F800000u, 0xFF800000u, 0x7F800001u, 0x7FC00000u, 0xFFBFFFFFu };
    return Pick(2) ? special[Pick(12)] : Pick(2) ? 0x3F000000u + Pick(0x01000000u) : Random();
}

static Input Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    ParentTable()[1] = reinterpret_cast<void*>(&Construction);
    ParentTable()[2] = reinterpret_cast<void*>(&Relink);
    ParentTable()[3] = reinterpret_cast<void*>(&Notify);
    RequestTable()[2] = reinterpret_cast<void*>(&Generate);
    ObjectTable()[1] = reinterpret_cast<void*>(&AddRef);
    ObjectTable()[2] = reinterpret_cast<void*>(&Drop);
    AllocatorTable()[3] = reinterpret_cast<void*>(&FreeMemory);
    Slots()[0] = Tls();
    std::memset(Tls(), 0, 0x40);
    W(Tls(), 8, U(R(50)));
    W(R(50), 0, U(AllocatorTable()));
    for (unsigned i = 20; i < 29; ++i) W(R(i), 0, U(ParentTable()));
    for (unsigned i = 30; i < 34; ++i) W(R(i), 0, U(ObjectTable()));
    generated = 0;

    Input in = { { U(self), Random(), Random(), Random(), Random(), Random(), Random(), Random(), Random(), Random() } };
    W(self, 0, U(RequestTable()));
    Observe(self, R(16), 20);
    W(R(5), 0, U(RequestTable()));
    Observe(R(5), R(17), 23);
    W(R(7), 0, U(RequestTable()));
    Observe(R(7), R(18), 26);
    W(self, 0x14, Pick(3) ? U(R(5)) : 0);
    W(self, 0x18, Pick(3) ? U(R(7)) : 0);
    W(self, 0x1C, Float());
    W(self, 0x20, Float());
    W(self, 0x28, AnyObject());
    W(self, 0x2C, AnyObject());
    // Lista de hijos acíclica: R(9) -> R(10..15).
    const unsigned children = Pick(4);
    for (unsigned i = 10; i < 16; ++i) W(R(i), 0x10, 0);
    for (unsigned i = 0; i + 1 < children; ++i) W(R(10 + i), 0x10, U(R(11 + i)));
    W(R(9), 0x1C, children ? U(R(10)) : 0);
    for (unsigned i = 40; i < 42; ++i) W(R(i), 0x10, 0);
    W(R(6), 0x10, 0);

    // El nodo anterior solo puede ser nulo si no hay origen o están los dos.
    const u32 first = G32(self, 0x14), second = G32(self, 0x18);
    const bool nullable = (first != 0) == (second != 0) && c.va == 0x511810;
    const u32 oldNode = nullable && !Pick(3) ? 0 : U(R(6));
    switch (c.va) {
    case 0x5115c0: in.r[5] = (Random() & ~1u) | Pick(2); break;
    case 0x5115f0: in.r[7] = Float(); in.r[8] = Float(); break;
    case 0x511740: in.r[5] = Float(); break;
    case 0x511770: in.r[5] = AnyObject(); break;
    case 0x5117a0:
        in.r[5] = Random();
        // Con los stubs las peticiones pueden cambiar: el nodo anterior nunca es nulo si alguna existe.
        in.r[6] = !first && !second && !Pick(2) ? 0 : U(R(6));
        break;
    case 0x511810: in.r[1] = U(R(9)); in.r[5] = Random(); in.r[6] = oldNode; break;
    case 0x511280:
        in.r[3] = U(R(6));
        in.r[4] = U(R(9));
        in.r[5] = (Random() & ~0xFFu) | (Pick(2) ? 0 : 1 + Pick(255));
        break;
    }
    return in;
}

static u32 Ours(u32 va, const Input& in) {
    const auto d = Deps();
    const u32* const a = in.r + 5;
    switch (va) {
    case 0x5115c0: return U(crmtRequestBlend::ScalarDeletingDestructor(self, a[0], d));
    case 0x5115f0: return U(crmtRequestBlend::Construct(self, a[0], a[1], a[2], a[3], d));
    case 0x511690: return crmtRequestBlend::Destruct(self, d);
    case 0x511700: crmtRequestBlend::Slot1(self); return 0;
    case 0x511740: crmtRequestBlend::SetField1C(self, a[0]); return 0;
    case 0x511770: crmtRequestBlend::SetField28(self, P(a[0])); return 0;
    case 0x5117a0: return U(crmtRequestBlend::Slot2(self, P(a[0]), P(a[1]), d));
    case 0x511810: crmtRequestSource2::GenerateSources(self, P(a[0]), P(a[1]), P(in.r[1]), d.source); return 0;
    case 0x511280: crmtRequestSource2::AddChild(P(in.r[3]), P(in.r[4]), a[0], d.source); return 0;
    }
    return 0;
}

#ifdef BLEND_HOOKED
#include "../../../source/hooks/ReplacementsBatch4.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x510D50) return registerThunk510D50;
    if (va == 0x510CC0) return registerThunk510CC0;
    if (va == 0x50CB00) return registerThunk50CB00;
    if (va == 0x510DF0) return registerThunk510DF0;
    if (va == 0x5160F0) return registerThunk5160F0;
    if (va == 0xEB6B98) return ParentTable();
    if (va == 0x515FF0) return reinterpret_cast<void*>(&CreateNode);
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
    // Con hook, la entrada se llama igual que la original.
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef BLEND_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? invoke(entry, in.r, &popped) : Ours(c.va, in);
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
            while (seed <= Seeds && Guarded(c, seed, false)) ++seed;
            *at ^= c.mutationXor;
            if (seed > Seeds) { std::printf("FAIL mutación sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= Seeds; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else {
        std::printf("cobertura de stubs:");
        for (unsigned i = 1; i <= 13; ++i) std::printf(" %u", counts[i] / 2);
        std::printf("\n%u/%u funciones iguales, %u semillas cada una\n", total - failures, total, Seeds);
    }
    return failures ? 1 : 0;
}
