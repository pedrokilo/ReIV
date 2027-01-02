// Banco aislado de rage::parStreamOutRbf: cuerpos originales contra la clase C++ sobre la misma
// memoria sintética. Son sustitutos la escritura y el vaciado del flujo (0x005B5180, 0x005B52F0),
// el movimiento del dispositivo, el mapa de nombres (0x005CF940, 0x005CF9C0, 0x0051F8B0),
// 0x005B35B0, 0x005B95E0, 0x005A8CB0, las virtuales, el asignador y el TLS.
// Los sustitutos alteran el estado para comprobar qué se relee después de cada llamada.
// Compara traza (datos escritos por contenido), 64 KB, bytes desapilados y EAX donde se devuelve
// un puntero. Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/parser/parStreamOutRbf.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::parStreamOutRbf;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* const streams = arena + 0x1100;   // dos objetos de flujo de 0x40
static unsigned char* const node = arena + 0x1200;
static unsigned char* const attributes = arena + 0x1300;  // 8 de 12 bytes
static unsigned char* const device = arena + 0x1400;
static unsigned char* const fake = arena + 0x1500;      // TLS y asignador
static unsigned char* const cells = arena + 0x1600;     // 4 valores del mapa
static unsigned char* const created = arena + 0x1800;
static unsigned char* const data = arena + 0x3000;      // 0x400
static unsigned char* const texts = arena + 0x4000;     // 16 cadenas de 0x20

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 x) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 2); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }
static u32 Index() { return Pick(2) ? Pick(40) : Pick(2) ? 0x1FFE + Pick(20) : Random() & 0xFFFF; }
static unsigned char* Text() { return texts + 0x20 * Pick(16); }

static std::vector<u32> trace;
static unsigned steps;
enum { Writes, Seeks, Finds, Inserts, Virtuals, Encodings, Reports, Allocations, Frees, Counters };
static unsigned coverage[Counters];

static void LogBytes(const void* p, u32 n) {
    for (u32 i = 0; i < n && i < 64; ++i) trace.push_back(static_cast<const u8*>(p)[i]);
}
static void Log(u32 id, std::initializer_list<u32> values) {
    if (++steps > 2000) RaiseException(0xE0000001, 0, 0, nullptr);  // bucle desbocado
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x28; o += 4) trace.push_back(G32(self, o));
}
static void Perturb() {
    if (Pick(3)) return;
    switch (Pick(11)) {
    case 0: W(self, 4, U(streams + 0x40 * Pick(2))); break;
    case 1: W(self, 0x0C, Pick(13)); break;
    case 2: W(streams + 0x40 * Pick(2), 0x10, Pick(100)); break;
    case 3: W16(node, 0x0C, Pick(6)); break;
    case 4: W(node, 0, U(Text())); break;
    case 5: W(attributes + 12 * Pick(8), 0, U(Text())); break;
    case 6: W(self, 0x18, Random()); break;
    case 7: W(attributes + 12 * Pick(8), 4, U(Text())); break;
    case 8: W16(self, 0x22, Index()); break;
    case 9: attributes[12 * Pick(8) + 8] = static_cast<u8>(Pick(5)); break;
    case 10: self[0x14] = static_cast<u8>(Pick(2)); break;
    }
}

// Cadenas que el original pasa por dirección fija.
struct Constant { u32 va; const char* text; };
static const Constant constants[] = {
    { 0xe17fcc, "RBF0" }, { 0xe17fd4, "STBF10" }, { 0xe17fe4, "value" }, { 0xe17fec, "x" },
    { 0xe17ff0, "y" }, { 0xe17ff4, "z" },
};
static const char* Map(const void* p) {
    for (const auto& c : constants) if (c.va == U(p)) return c.text;
    return static_cast<const char*>(p);
}
static void LogText(const char* text) { LogBytes(text, static_cast<u32>(strnlen(text, 0x20)) + 1); }

static int __fastcall Write(void* stream, void*, const void* bytes, int size) {
    Log(0x5180, { U(stream), static_cast<u32>(size) });
    LogBytes(Map(bytes), static_cast<u32>(size));
    ++coverage[Writes];
    Perturb();
    return size;
}
static int __fastcall Flush(void* stream, void*) {
    Log(0x52f0, { U(stream) });
    const int result = Pick(4) ? 0 : -1;
    Perturb();
    return result;
}
static int __fastcall Seek(void* object, void*, u32 handle, u32 position, int whence) {
    Log(0x24, { U(object), handle, position, static_cast<u32>(whence) });
    ++coverage[Seeks];
    Perturb();
    return 0;
}
static void __stdcall DestroyMap(void* map) { Log(0xf8b0, { U(map) }); Perturb(); }
static const u32* __cdecl MapFind(void* map, const char* const* name) {
    Log(0xf940, { U(map), U(*name) });
    ++coverage[Finds];
    const u32* const result = Pick(2) ? reinterpret_cast<const u32*>(cells + 4 * Pick(4)) : nullptr;
    Perturb();
    return result;
}
static u32* __cdecl MapInsert(void* map, const char* const* name) {
    Log(0xf9c0, { U(map), U(*name) });
    ++coverage[Inserts];
    u32* const result = reinterpret_cast<u32*>(cells + 4 * Pick(4));
    Perturb();
    return result;
}
static const void* __fastcall FindAttribute(const void* object, void*, const char* name) {
    Log(0x35b0, { U(object) });
    LogText(Map(name));
    const void* result = nullptr;
    if (Pick(8)) result = attributes + 12 * Pick(8);
    Perturb();
    return result;
}
static void __cdecl Report(const char* message, int a, int b) {
    Log(0x8cb0, { static_cast<u32>(a), static_cast<u32>(b) });
    LogText(Map(message));
    ++coverage[Reports];
    Perturb();
}
static u32 __cdecl EncodingFromName(const char* name) {
    Log(0x95e0, { U(name) });
    ++coverage[Encodings];
    const u32 result = Pick(13);
    Perturb();
    return result;
}
static void __fastcall Virtual3(void* object, void*, const void* argument) {
    Log(0x0c, { U(object), U(argument) });
    ++coverage[Virtuals];
    Perturb();
}
static void __fastcall Virtual6(void* object, void*, const void* argument) {
    Log(0x18, { U(object), U(argument) });
    Perturb();
}
__declspec(naked) static void FindThunk() {  // EDI = mapa, [esp+4] = &nombre
    __asm {
        push dword ptr [esp + 4]
        push edi
        call MapFind
        add esp, 8
        ret 4
    }
}
__declspec(naked) static void InsertThunk() {  // EAX = mapa, [esp+4] = &nombre
    __asm {
        push dword ptr [esp + 4]
        push eax
        call MapInsert
        add esp, 8
        ret 4
    }
}
__declspec(naked) static void EncodingThunk() {  // EAX = nombre
    __asm {
        push eax
        call EncodingFromName
        add esp, 4
        ret
    }
}

static bool failAllocation;
static void* __fastcall Allocate(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Log(0xA2, { U(allocator), size, alignment, extra });
    ++coverage[Allocations];
    return failAllocation ? nullptr : created;
}
static void __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory) });
    ++coverage[Frees];
}

static void** Slots() { return reinterpret_cast<void**>(fake); }
static void* const* BankSlots(void*) { return Slots(); }

static constexpr u32 Base = 0x510000, Size = 0xC0000;
static unsigned char* block;
static unsigned char* Entry(u32 va) { return block + (va - Base); }
static void Jump(u32 va, const void* target) {
    unsigned char* const at = Entry(va);
    at[0] = 0xE9;
    W(at, 1, U(target) - U(at) - 5);
}
static bool Load() {
    using namespace parstreamoutrbf_fixture;
    block = static_cast<unsigned char*>(VirtualAlloc(nullptr, Size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!block) return false;
    std::memset(block, 0xCC, Size);
    for (const auto& body : Bodies) std::memcpy(Entry(body.va), body.bytes, body.size);
    Jump(0x51f8b0, reinterpret_cast<void*>(&DestroyMap));
    Jump(0x5a8cb0, reinterpret_cast<void*>(&Report));
    Jump(0x5b35b0, reinterpret_cast<void*>(&FindAttribute));
    Jump(0x5b5180, reinterpret_cast<void*>(&Write));
    Jump(0x5b52f0, reinterpret_cast<void*>(&Flush));
    Jump(0x5b95e0, reinterpret_cast<void*>(&EncodingThunk));
    Jump(0x5cf940, reinterpret_cast<void*>(&FindThunk));
    Jump(0x5cf9c0, reinterpret_cast<void*>(&InsertThunk));
    // Operandos absolutos: "content" y las dos tablas de salto.
    const u32 delta = U(block) - Base;
    if (G32(Entry(0x5cf6ae)) != 0xe17fdc) return false;
    W(Entry(0x5cf6ae), 0, U("content"));
    if (G32(Entry(0x5cf300)) != 0x5cf364 || G32(Entry(0x5cf649)) != 0x5cf768) return false;
    for (u32 at : { 0x5cf300u, 0x5cf649u }) W(Entry(at), 0, G32(Entry(at)) + delta);
    for (unsigned i = 0; i < 12; ++i) W(Entry(0x5cf364), i * 4, G32(Entry(0x5cf364), i * 4) + delta);
    for (unsigned i = 0; i < 4; ++i) W(Entry(0x5cf768), i * 4, G32(Entry(0x5cf768), i * 4) + delta);
    // mov eax/ecx, fs:[0x2C]  ->  mov eax/ecx, &tabla sintética
    unsigned char* const a = Entry(0x5addb0);
    if (a[0] != 0x64 || a[1] != 0xA1) return false;
    a[0] = 0xB8; W(a, 1, U(Slots())); a[5] = 0x90;
    unsigned char* const c = Entry(0x5cf1bf);
    if (c[0] != 0x64 || c[1] != 0x8B || c[2] != 0x0D) return false;
    c[0] = 0xB9; W(c, 1, U(Slots())); c[5] = c[6] = 0x90;
    return true;
}

static reiv::rage::parStreamOutRbfDependencies Deps() {
    return { nullptr, BankSlots, 0xEBA3D8, 0xEB9EA4, DestroyMap, Write, Flush, FindAttribute, Report,
             MapFind, MapInsert, EncodingFromName };
}

// Registros y pila de una llamada al original.
struct Call {
    u32 eax, ecx, edx, esi, count, args[4];
    bool callerCleans;
};
static u32 Invoke(void* entry, const Call& call, u32* popped) {
    const u32 count = call.count, a0 = call.args[0], a1 = call.args[1], a2 = call.args[2], a3 = call.args[3];
    const u32 eaxValue = call.eax, ecxValue = call.ecx, edxValue = call.edx, esiValue = call.esi;
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        cmp count, 4
        jb n3
        push a3
    n3:
        cmp count, 3
        jb n2
        push a2
    n2:
        cmp count, 2
        jb n1
        push a1
    n1:
        cmp count, 1
        jb ready
        push a0
    ready:
        mov eax, eaxValue
        mov ecx, ecxValue
        mov edx, edxValue
        mov esi, esiValue
        call entry
        mov result, eax
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    *popped = after - (before - count * 4);
    return result;
}

struct Case { u32 va; const char* name; u32 mutationAt; u8 mutationXor; bool eax; };
static const Case cases[] = {
    { 0x5addb0, "Create", 0x5addc7, 0x01, true },
    { 0x5cf1a0, "ScalarDeletingDestructor", 0x5cf1b6, 0x03, true },
    { 0x5cf1e0, "WriteHeader", 0x5cf1e4, 0x01, false },
    { 0x5cf200, "WriteComment", 0x5cf233, 0x01, false },
    { 0x5cf270, "FlushData", 0x5cf2a9, 0x01, false },
    { 0x5cf2f0, "WriteEncoded", 0x5cf2fa, 0x01, false },
    { 0x5cf3a0, "WriteData", 0x5cf443, 0x01, false },
    { 0x5cf4d0, "WriteTag", 0x5cf529, 0x10, false },
    { 0x5cf5b0, "BeginElement", 0x5cf5dc, 0x01, false },
    { 0x5cf780, "EndElement", 0x5cf798, 0x01, false },
    { 0x5cf7b0, "LeafElement", 0x5cf8f8, 0x01, false },
};

#ifdef STREAMOUTRBF_HOOKED
#include "../../../source/hooks/ReplacementsBatch7.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x5CF940) return reinterpret_cast<void*>(&FindThunk);
    if (va == 0x5CF9C0) return reinterpret_cast<void*>(&InsertThunk);
    if (va == 0x5B95E0) return reinterpret_cast<void*>(&EncodingThunk);
    if (va == 0x51F8B0) return reinterpret_cast<void*>(&DestroyMap);
    if (va == 0x5B5180) return reinterpret_cast<void*>(&Write);
    if (va == 0x5B52F0) return reinterpret_cast<void*>(&Flush);
    if (va == 0x5B35B0) return reinterpret_cast<void*>(&FindAttribute);
    if (va == 0x5A8CB0) return reinterpret_cast<void*>(&Report);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Input { u32 a, b, c, d; };

static Input Setup(u32 va, u32 seed) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    static void* allocatorTable[4];
    allocatorTable[2] = reinterpret_cast<void*>(&Allocate);
    allocatorTable[3] = reinterpret_cast<void*>(&Free);
    Slots()[0] = fake + 0x40;
    W(fake + 0x40, 8, U(fake + 0x80));
    W(fake + 0x80, 0, U(allocatorTable));
    static void* objectTable[7];
    objectTable[3] = reinterpret_cast<void*>(&Virtual3);
    objectTable[6] = reinterpret_cast<void*>(&Virtual6);
    static void* deviceTable[10];
    deviceTable[9] = reinterpret_cast<void*>(&Seek);
    W(device, 0, U(deviceTable));
    for (unsigned t = 0; t < 16; ++t) {
        unsigned char* const text = texts + 0x20 * t;
        const unsigned n = Pick(10);
        for (unsigned i = 0; i < n; ++i) text[i] = "abcxyz\xC3 "[Pick(8)];
        text[n] = 0;
        if (t < 3) std::strcpy(reinterpret_cast<char*>(text), t == 0 ? "content" : t == 1 ? "conten" : "contents");
    }
    for (unsigned s = 0; s < 2; ++s) W(streams + 0x40 * s, 0, U(device));
    W(self, 0, U(objectTable));
    W(self, 4, U(streams));
    W(self, 0x0C, Pick(13));
    self[0x14] = static_cast<u8>(Pick(2));
    W16(self, 0x22, Index());
    for (unsigned i = 0; i < 4; ++i) W(cells, i * 4, Index());
    W(node, 0, U(Text()));
    W(node, 8, U(attributes));
    const u32 counts[] = { 0, 1, 3, 1, 3, 2, 4, 5 };
    W16(node, 0x0C, counts[Pick(8)]);
    const bool floats = Pick(2) != 0;
    for (unsigned i = 0; i < 8; ++i) {
        unsigned char* const attribute = attributes + 12 * i;
        W(attribute, 0, U(texts + 0x20 * (Pick(2) ? Pick(3) : Pick(16))));
        W(attribute, 4, Pick(6) ? U(Text()) : Pick(2) ? 0 : Random() & 0xFFFFFF00);
        attribute[8] = static_cast<u8>(floats && Pick(8) ? 2 : Pick(5));
    }
    // Las cadenas de tipo 0 necesitan un puntero legible o nulo.
    for (unsigned i = 0; i < 8; ++i) {
        const u32 value = G32(attributes + 12 * i, 4);
        if (value && value < U(texts)) W(attributes + 12 * i, 4, 0);
        else if (value >= U(texts + 0x200)) W(attributes + 12 * i, 4, U(Text()));
    }
    // Datos con terminadores de byte y de palabra.
    for (unsigned i = 0; i < 0x400; ++i) data[i] = static_cast<u8>(1 + Pick(255));
    const unsigned end = Pick(20);
    if (Pick(2)) W16(data, end * 2, 0); else { data[end] = 0; W16(data, 40, 0); }

    const u32 pointer = Pick(8) ? U(data) : 0;
    failAllocation = Pick(4) == 0;
    switch (va) {
    case 0x5addb0: return { U(streams), 0, 0, 0 };
    case 0x5cf1a0: return { Pick(4), 0, 0, 0 };
    case 0x5cf200: return { U(Text()), 0, 0, 0 };
    case 0x5cf270: return { U(self), 0, 0, 0 };
    case 0x5cf2f0: return { Pick(64), pointer, Pick(15), U(self) };
    case 0x5cf3a0: {
        const u32 size = Pick(3) ? Pick(40) : 0xFFFFFFFF - Pick(3);
        const u32 flag = Pick(2) ? Random() & 0xFFFFFF00 : Random() | 1;
        return { pointer, size, flag, Pick(3) ? Pick(14) : 0 };
    }
    case 0x5cf4d0: return { Pick(2) ? Pick(7) : Random(), U(Text()), 0, 0 };
    default: return { U(node), 0, 0, 0 };
    }
}

static Call Convention(u32 va, const Input& in) {
    Call call{ 0x11111111, U(self), 0x33333333, 0x44444444, 0, { in.a, in.b, in.c, in.d }, false };
    switch (va) {
    case 0x5addb0: call.count = 1; call.callerCleans = true; break;
    case 0x5cf270: call.count = 1; break;
    case 0x5cf2f0: call.eax = in.a; call.edx = in.b; call.esi = in.c; call.count = 1; call.args[0] = in.d; break;
    case 0x5cf3a0: call.count = 4; break;
    case 0x5cf4d0: call.esi = U(self); call.count = 2; break;
    default: call.count = 1; break;
    }
    return call;
}

static u32 Ours(u32 va, const Input& in) {
    const auto deps = Deps();
    switch (va) {
    case 0x5addb0: return U(Class::Create(P(in.a), deps));
    case 0x5cf1a0: return U(Class::ScalarDeletingDestructor(self, in.a, deps));
    case 0x5cf1e0: Class::WriteHeader(self, deps); break;
    case 0x5cf200: Class::WriteComment(self, static_cast<const char*>(P(in.a)), deps); break;
    case 0x5cf270: Class::FlushData(P(in.a), deps); break;
    case 0x5cf2f0: Class::WriteEncoded(P(in.d), P(in.b), in.a, in.c, deps); break;
    case 0x5cf3a0: Class::WriteData(self, P(in.a), static_cast<std::int32_t>(in.b), (in.c & 0xFF) != 0, in.d, deps); break;
    case 0x5cf4d0: Class::WriteTag(self, in.a, static_cast<const char*>(P(in.b)), deps); break;
    case 0x5cf5b0: Class::BeginElement(self, P(in.a), deps); break;
    case 0x5cf780: Class::EndElement(self, deps); break;
    case 0x5cf7b0: Class::LeafElement(self, P(in.a), deps); break;
    }
    return 0;
}

struct Outcome {
    u32 result;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
    bool stack;
};

static Outcome Run(const Case& c, u32 seed, bool original) {
    const Input in = Setup(c.va, seed);
    trace.clear();
    steps = 0;
    Outcome out;
    out.stack = true;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef STREAMOUTRBF_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    if (entry) {
        const Call call = Convention(c.va, in);
        u32 popped = 0;
        out.result = Invoke(entry, call, &popped);
        out.stack = popped == (call.callerCleans ? 0 : call.count * 4);
    } else {
        out.result = Ours(c.va, in);
    }
    if (!c.eax) out.result = 0;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.stack && a.result == b.result && a.trace == b.trace && a.memory == b.memory) return true;
    if (report)
        std::printf("FAIL %s seed=%u eax %08x/%08x traza %u/%u pila %d memoria %d\n", c.name, seed, a.result, b.result,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.stack,
                    a.memory == b.memory);
    return false;
}

static unsigned crashes;
static bool Guarded(const Case& c, u32 seed) {
    __try {
        return Matches(c, seed, false);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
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
            unsigned char* const at = Entry(c.mutationAt);
            *at ^= c.mutationXor;
            u32 seed = 1;
            while (seed <= 4000 && Guarded(c, seed)) ++seed;
            *at ^= c.mutationXor;
            if (seed > 4000) { std::printf("FAIL mutacion sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= 4000; ++seed)
                if (!Matches(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate) {
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    } else {
        for (unsigned i = 0; i < Counters; ++i)
            if (!coverage[i]) { std::printf("FAIL cobertura %u\n", i); ++failures; }
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; escrituras %u, movimientos %u, inserciones %u, virtuales %u\n",
                    total - failures, total, coverage[Writes] / 2, coverage[Seeks] / 2, coverage[Inserts] / 2,
                    coverage[Virtuals] / 2);
    }
    return failures ? 1 : 0;
}
