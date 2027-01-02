// Banco aislado de rage::parStreamInXml: cuerpos originales contra la clase C++ sobre la misma
// memoria sintética. Son sustitutos fiStream::Read (0x005B5080), la lectura de etiquetas
// (0x005B6B20), la de datos (0x005B6990) y las ranuras de la vtable que llama Slot6.
// Los sustitutos alteran el estado para comprobar qué se relee después de cada llamada.
// Compara traza, 64 KB, bytes desapilados y EAX/AL donde hay retorno. Con --mutate se altera un
// byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>
#include "fixture.h"
#include "rage/base/src/parser/parStreamInXml.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::parStreamInXml;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;     // 0x468 bytes
static unsigned char* const streams = arena + 0x2000;  // dos objetos de 0x40
static unsigned char* const buffers = arena + 0x2200;  // dos de 0x100
static unsigned char* const node = arena + 0x2800;
static unsigned char* const texts = arena + 0x3000;    // 8 cadenas de 0x20
static unsigned char* const output = arena + 0x4000;   // 0x800

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 x) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static unsigned steps, reads, parses, datas, calls;  // cobertura
static unsigned feed;

static void Log(u32 id, std::initializer_list<u32> values) {
    if (++steps > 4000) RaiseException(0xE0000001, 0, 0, nullptr);  // bucle desbocado
    trace.push_back(id);
    trace.insert(trace.end(), values);
    trace.push_back(G32(self, 4));
    trace.push_back(G32(self, 0x448));
    for (unsigned o = 0x44C; o < 0x468; o += 4) trace.push_back(G32(self, o));
    for (unsigned s = 0; s < 2; ++s) trace.push_back(G32(streams + 0x40 * s, 0x10));
}
static void Perturb() {
    if (Pick(5)) return;
    switch (Pick(7)) {
    case 0: W(self, 4, U(streams + 0x40 * Pick(2))); break;
    case 1: W(self, 0x448, Pick(3)); break;
    case 2: self[0x44C] = static_cast<u8>(Pick(2)); break;
    case 3: self[0x44D] = static_cast<u8>(Pick(2)); break;
    case 4: self[0x44F] = static_cast<u8>(Pick(2)); break;
    case 5: W(self, 0x454, Pick(12)); break;
    case 6: self[0x48 + Pick(8)] = static_cast<u8>(Random()); break;
    }
}

// Fragmentos con los que se forma la entrada.
static const char* const fragments[] = {
    "<", ">", "/", "!", "?", "-", "<!--", "-->", "<?", "?>", "<!", "</", "/>", "</sws>", "sws", "&", "lt;",
    "gt;", "amp;", "apos;", "quot;", "&lt;", "abcdefghij;", "a", "Z", "x0", ":_.", " ", "\t", "\r\n", "\f",
    "=", "'", "\"", ";", "\xEF\xBB\xBF", "\xEF", "\xBB", "\xFF", "content",
};
// Cola que garantiza que todos los bucles terminan.
static const char closing[] = "-->?>>>>></a></a></a></a> ";

static std::string Script(unsigned pieces) {
    std::string s;
    for (unsigned i = 0; i < pieces; ++i) s += fragments[Pick(sizeof fragments / sizeof *fragments)];
    return s;
}
static std::string pending;

static int __fastcall Read(void* stream, void*, void* buffer, int size) {
    Log(0x5080, { U(stream), static_cast<u32>(size) });
    ++reads;
    if (!Pick(12)) {
        Perturb();
        return Pick(2) ? -1 : 0;
    }
    char value;
    if (!pending.empty()) { value = pending.front(); pending.erase(0, 1); }
    else value = closing[feed++ % (sizeof closing - 1)];
    *static_cast<char*>(buffer) = value;
    Perturb();
    return 1;
}
static bool __stdcall Parse(void* object, void* element) {
    Log(0x6b20, { U(object), U(element) });
    ++parses;
    if (element) W(element, Pick(4) * 4, Random());
    Perturb();
    return Pick(2) != 0;
}
static std::int32_t __cdecl Data(std::int32_t type, std::int32_t size, void* object, void* data) {
    Log(0x6990, { static_cast<u32>(type), static_cast<u32>(size), U(object), U(data) });
    ++datas;
    Perturb();
    return static_cast<std::int32_t>(Random());
}
__declspec(naked) static void DataThunk() {  // EAX = tipo, ECX = tamaño, pila (this, datos), ret 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call Data
        add esp, 16
        ret 8
    }
}
static void __fastcall Slot8(void* object, void*, char* name) {
    Log(0x20, { U(object) });
    std::strcpy(name, "x");
}
static void __fastcall Slot9Stub(void* object, void*, char* name) {
    Log(0x24, { U(object) });
    ++calls;
    std::memset(name, 0x5A, 0x40);
    Perturb();
}
static void* vtable[10];

static unsigned char* block;  // imagen 0x00450000..0x005B8000
static unsigned char* Entry(u32 va) { return block + (va - 0x450000); }
static void Jump(u32 va, const void* target) {
    unsigned char* const at = Entry(va);
    at[0] = 0xE9;
    W(at, 1, U(target) - U(at) - 5);
}

// Cadenas que el original usa por dirección fija.
struct Constant { u32 va; const char* text; };
static const Constant constants[] = {
    { 0xe23c9c, "lt" }, { 0xe23d44, "gt" }, { 0xe6afe8, "apos" }, { 0xe6aff0, "quot" }, { 0xe23dec, "amp" },
    { 0xe6aff8, "&lt;" }, { 0xe6b000, "&gt;" }, { 0xe6b008, "&apos;" }, { 0xe6b010, "&quot;" },
    { 0xe6b018, "&amp;" }, { 0xe24e14, "!--" }, { 0xe25064, "-->" }, { 0xe25154, "?>" },
    { 0xe6b028, "S</sws>" }, { 0xe6b030, "S</sws>" }, { 0xe26a6c, "<" }, { 0xe26b54, ">" },
    { 0xe26bdc, "\xbb\xbf" },
};
static bool Relocate(u32 site, u32 expected) {
    if (G32(Entry(site)) != expected) return false;
    for (const auto& c : constants) {
        const u32 length = static_cast<u32>(std::strlen(c.text));
        if (expected >= c.va && expected <= c.va + length) { W(Entry(site), 0, U(c.text) + expected - c.va); return true; }
    }
    W(Entry(site), 0, U(Entry(expected)));
    return expected >= 0x450000 && expected < 0x5b8000;
}
static bool Load() {
    block = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x170000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!block) return false;
    std::memset(block, 0xCC, 0x170000);
    for (const auto& body : parstreaminxml_fixture::Bodies) std::memcpy(Entry(body.va), body.bytes, body.size);
    Jump(0x5b5080, reinterpret_cast<void*>(&Read));
    Jump(0x5b6b20, reinterpret_cast<void*>(&Parse));
    Jump(0x5b6990, reinterpret_cast<void*>(&DataThunk));
    static const struct { u32 site, value; } sites[] = {
        { 0x5b5867, 0xe23c9c }, { 0x5b5886, 0xe23d44 }, { 0x5b58a5, 0xe6afe8 }, { 0x5b58c4, 0xe6aff0 },
        { 0x5b58e5, 0xe23dec }, { 0x5b5924, 0x5b5a50 }, { 0x5b592b, 0x5b5a38 }, { 0x5b594b, 0xe6aff9 },
        { 0x5b597b, 0xe6b001 }, { 0x5b59ab, 0xe6b009 }, { 0x5b59db, 0xe6b011 }, { 0x5b5a0b, 0xe6b019 },
        { 0x5b5e63, 0xe24e14 }, { 0x5b5e73, 0xe25064 }, { 0x5b5eb1, 0xe25154 }, { 0x5b6f4b, 0xe6b028 },
        { 0x5b6fa4, 0xe6b030 }, { 0x5b70c1, 0xe26a6c }, { 0x5b715f, 0xe26b54 }, { 0x5b71d6, 0xe26bdc },
    };
    for (const auto& s : sites) if (!Relocate(s.site, s.value)) return false;
    for (unsigned i = 0; i < 6; ++i) {
        u32 const target = G32(Entry(0x5b5a38), i * 4);
        if (target < 0x5b5910 || target >= 0x5b5a38) return false;
        W(Entry(0x5b5a38), i * 4, U(Entry(target)));
    }
    vtable[8] = reinterpret_cast<void*>(&Slot8);
    vtable[9] = reinterpret_cast<void*>(&Slot9Stub);
    return true;
}

static reiv::rage::parStreamInXmlDependencies Deps() { return { nullptr, 0xEB9EAC, Read, Parse, Data }; }

// Registros y pila de una llamada al original.
struct Call { u32 eax, ecx, edx, esi, edi, count, args[3]; };
static u32 Invoke(void* entry, const Call& call, u32* popped) {
    const u32 count = call.count, a0 = call.args[0], a1 = call.args[1], a2 = call.args[2];
    const u32 eaxValue = call.eax, ecxValue = call.ecx, edxValue = call.edx, esiValue = call.esi, ediValue = call.edi;
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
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
        mov edi, ediValue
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

struct Case { u32 va; const char* name; u32 mutationAt; u8 mutationXor; u32 mask; };
static const Case cases[] = {
    { 0x5b5730, "Construct", 0x5b574a, 0x01, 0xFFFFFFFF },
    { 0x5b57b0, "PushBackWord", 0x5b57b2, 0x01, 0 },
    { 0x5b6ef0, "ReadBeginElement", 0x5b6f18, 0x01, 0xFF },
    { 0x5b6f30, "ReadEndElement", 0x5b6f5a, 0x01, 0xFFFFFFFF },
    { 0x5b7000, "ReadData", 0x5b7051, 0x01, 0xFFFFFFFF },
    { 0x5b6fe0, "Slot6", 0x5b6fe4, 0x04, 0 },
    { 0x5b7070, "SkipElement", 0x5b711c, 0x01, 0 },
    { 0x5b57a0, "Get_field_44F", 0x5b57a2, 0x01, 0xFF },
    { 0x5b6f90, "Slot9", 0x5b6faf, 0x01, 0 },
    { 0x450620, "GetChar", 0x450672, 0x01, 0xFFFFFFFF },
    { 0x4505d0, "PushBack", 0x4505ed, 0x01, 0 },
    { 0x5b5a70, "Match", 0x5b5af6, 0x01, 0xFF },
    { 0x5b5b20, "Expect", 0x5b5b33, 0x01, 0xFF },
    { 0x5b5b80, "ReadName", 0x5b5bb5, 0x01, 0xFFFFFFFF },
    { 0x5b5c50, "SkipUntil", 0x5b5cc0, 0x01, 0 },
    { 0x5b5ce0, "SkipWhitespace", 0x5b5d35, 0x01, 0 },
    { 0x5b5d70, "ReadText", 0x5b5f85, 0x01, 0xFFFFFFFF },
    { 0x5b57e0, "ReadDecodedChar", 0x5b5901, 0x02, 0xFFFFFFFF },
    { 0x5b5910, "PushBackDecoded", 0x5b5930, 0x01, 0 },
    { 0x5b71c0, "SkipProlog", 0x5b71cb, 0x01, 0 },
};

struct Input { u32 a, b, c; };

static void Text(unsigned char* at, const char* value) { std::strcpy(reinterpret_cast<char*>(at), value); }

static Input Setup(u32 va, u32 seed) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (unsigned i = 0; i < 16; ++i) Random();
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    feed = 0;

    std::string input = Script(1 + Pick(14));
    // Prefijos dirigidos a los casos con una entrada concreta.
    if (va == 0x5b57e0 && Pick(4)) {
        static const char* const names[] = { "&lt;", "&gt;", "&apos;", "&quot;", "&amp;", "&ampx;", "&abcdefghij;", "&l;" };
        input = names[Pick(8)] + input;
    }
    if ((va == 0x5b71c0 || va == 0x5b6ef0) && Pick(2)) input = "\xEF\xBB\xBF" + input;
    if (va == 0x5b5d70 && Pick(2)) {
        static const char* const heads[] = { "<!--x-->", "<?x?>", "<!a<b>>", "<a", "  \r\n", "<!-", "<??>" };
        input = heads[Pick(7)] + input;
    }

    static const char* const words[] = { "<", ">", "-->", "?>", "!--", "</", "/>", "a", "lt;", "</sws>", "\xEF\xBB", "" };
    static const char* const formats[] = { "S</sws>", "s=s", "S<", "sws>", "w", "wS", "abc", "\xbb\xbf", "" };
    for (unsigned i = 0; i < 8; ++i) Text(texts + 0x20 * i, words[Pick(12)]);
    if (va == 0x5b5c50) Text(texts, words[Pick(4)]);
    if (va == 0x5b5b20) Text(texts, formats[Pick(9)]);
    // Para acertar a menudo, la entrada puede empezar por el texto buscado.
    if ((va == 0x5b5a70 || va == 0x5b5b20) && Pick(2)) input = std::string(reinterpret_cast<char*>(texts)) + input;

    // Reparto: pila de devolución (al revés), buffer del flujo y lecturas.
    const unsigned stacked = Pick(4) ? Pick(static_cast<u32>(input.size() < 8 ? input.size() : 8) + 1) : 0;
    W(self, 0x448, stacked || Pick(8) ? stacked : 0xFFFFFFFF);
    for (unsigned i = 0; i < stacked; ++i) self[0x48 + i] = static_cast<u8>(input[stacked - 1 - i]);
    std::string rest = input.substr(stacked);
    for (unsigned s = 0; s < 2; ++s) {
        unsigned char* const stream = streams + 0x40 * s;
        const unsigned position = Pick(16);
        const unsigned n = Pick(static_cast<u32>(rest.size()) + 1);
        W(stream, 8, U(buffers + 0x100 * s));
        W(stream, 0x10, position);
        W(stream, 0x14, position + n);
        std::memcpy(buffers + 0x100 * s + position, rest.data(), n);
        if (!s) pending = rest.substr(n);
    }
    W(self, 0, U(vtable));
    W(self, 4, U(streams));
    for (unsigned o = 0x44C; o < 0x451; ++o) self[o] = static_cast<u8>(Pick(2));
    if (va == 0x5b57a0) self[0x44F] = static_cast<u8>(Random());
    if (va == 0x5b7070 && Pick(4)) self[0x44C] = 0;
    W(self, 0x454, Pick(12));
    W(self, 0x460, Pick(2));

    switch (va) {
    case 0x5b5730: return { U(streams + 0x40 * Pick(2)), 0, 0 };
    case 0x5b57b0: return { Random(), 0, 0 };
    case 0x5b6ef0: case 0x5b6f30: return { U(node), 0, 0 };
    case 0x5b7000: return { U(output), Random() & 0xFFF, Pick(2) ? 0 : Pick(12) };
    case 0x5b6f90: return { U(output), 0, 0 };
    case 0x4505d0: return { Pick(2) ? 0xFFFFFFFF : Pick(3), U(texts), 0 };
    case 0x5b5a70: return { U(texts), Pick(2), 0 };
    case 0x5b5b20: return { U(texts), U(output), 0 };
    case 0x5b5b80: return { U(output), 0, 0 };
    case 0x5b5c50: return { U(texts), 0, 0 };
    case 0x5b5d70: return { Pick(3) ? 2 + Pick(63) : 0xFFFFFFFF, Pick(3) ? U(output) : 0, 0 };
    case 0x5b5910: {
        static const u32 codes[] = { 0x122, 0x126, 0x127, 0x13C, 0x13E, 0x13F, 0x123, 'a', 0xFFFFFFFF };
        return { codes[Pick(9)], 0, 0 };
    }
    default: return { 0, 0, 0 };
    }
}

static Call Convention(u32 va, const Input& in) {
    Call call{ 0x11111111, U(self), 0x33333333, 0x44444444, 0x55555555, 0, { in.a, in.b, in.c } };
    switch (va) {
    case 0x5b5730: call.eax = U(self); call.ecx = in.a; break;
    case 0x5b57b0: case 0x5b6ef0: case 0x5b6f30: case 0x5b6f90: call.count = 1; break;
    case 0x5b7000: call.count = 3; break;
    case 0x450620: case 0x5b57e0: call.eax = U(self); call.ecx = 0x22222222; break;
    case 0x4505d0: call.eax = in.a; call.edi = in.b; call.esi = U(self); break;
    case 0x5b5a70: call.eax = in.a; call.count = 1; call.args[0] = in.b; break;
    case 0x5b5b20: call.eax = in.a; call.count = 1; call.args[0] = in.b; break;
    case 0x5b5b80: call.esi = U(self); call.count = 1; break;
    case 0x5b5c50: call.eax = in.a; call.esi = U(self); break;
    case 0x5b5ce0: case 0x5b71c0: call.esi = U(self); break;
    case 0x5b5d70: call.eax = in.a; call.count = 1; call.args[0] = in.b; break;
    case 0x5b5910: call.eax = U(self); call.edx = in.a; break;
    }
    return call;
}

static u32 Ours(u32 va, const Input& in) {
    const auto deps = Deps();
    const auto i = [](u32 x) { return static_cast<std::int32_t>(x); };
    const auto s = [](u32 x) { return static_cast<char*>(P(x)); };
    switch (va) {
    case 0x5b5730: return U(Class::Construct(self, P(in.a), deps));
    case 0x5b57b0: Class::PushBackWord(self, in.a); break;
    case 0x5b6ef0: return Class::ReadBeginElement(self, P(in.a), deps);
    case 0x5b6f30: return Class::ReadEndElement(self, P(in.a), deps);
    case 0x5b7000: return Class::ReadData(self, P(in.a), i(in.b), i(in.c), deps);
    case 0x5b6fe0: Class::Slot6(self); break;
    case 0x5b7070: Class::SkipElement(self, deps); break;
    case 0x5b57a0: return Class::Get_field_44F(self);
    case 0x5b6f90: Class::Slot9(self, s(in.a), deps); break;
    case 0x450620: return Class::GetChar(self, deps);
    case 0x4505d0: Class::PushBack(i(in.a), s(in.b), self); break;
    case 0x5b5a70: return Class::Match(s(in.a), self, in.b != 0, deps);
    case 0x5b5b20: return Class::Expect(s(in.a), self, s(in.b), deps);
    case 0x5b5b80: return Class::ReadName(self, s(in.a), deps);
    case 0x5b5c50: Class::SkipUntil(s(in.a), self, deps); break;
    case 0x5b5ce0: Class::SkipWhitespace(self, deps); break;
    case 0x5b5d70: return Class::ReadText(i(in.a), self, s(in.b), deps);
    case 0x5b57e0: return Class::ReadDecodedChar(self, deps);
    case 0x5b5910: Class::PushBackDecoded(self, i(in.a)); break;
    case 0x5b71c0: Class::SkipProlog(self, deps); break;
    }
    return 0;
}

#ifdef STREAMINXML_HOOKED
// Solo para la mutación de enlaces: entrega otro byte. El límite de pasos de Log corta los bucles.
static int __fastcall ReadShifted(void* stream, void*, void* buffer, int size) {
    const int result = Read(stream, nullptr, buffer, size);
    if (result == 1) ++*static_cast<char*>(buffer);
    return result;
}
#endif
#ifdef STREAMINXML_HOOKED
#include "../../../source/hooks/ReplacementsBatch7.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x5B6990) return reinterpret_cast<void*>(&DataThunk);
    if (va == 0x5B5080) return reinterpret_cast<void*>(&Read);
    if (va == 0x5B5081) return reinterpret_cast<void*>(&ReadShifted);
    if (va == 0x5B6B20) return reinterpret_cast<void*>(&Parse);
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
    const Input in = Setup(c.va, seed);
    trace.clear();
    steps = 0;
    Outcome out;
    out.stack = true;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef STREAMINXML_HOOKED
    if (!original) {
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    if (entry) {
        const Call call = Convention(c.va, in);
        u32 popped = 0;
        out.result = Invoke(entry, call, &popped);
        out.stack = popped == call.count * 4;
    } else {
        out.result = Ours(c.va, in);
    }
    out.result &= c.mask;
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
static bool Guarded(const Case& c, u32 seed, bool report) {
    __try {
        return Matches(c, seed, report);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        if (report) std::printf("EXCEPCION %s seed=%u %08lx\n", c.name, seed, GetExceptionCode());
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
            *Entry(c.mutationAt) ^= c.mutationXor;
            u32 seed = 1;
            while (seed <= 4000 && Guarded(c, seed, false)) ++seed;
            *Entry(c.mutationAt) ^= c.mutationXor;
            if (seed > 4000) { std::printf("FAIL mutacion sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= 4000; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; lecturas %u, etiquetas %u, datos %u, ranura9 %u\n",
                    total - failures, total, reads / 2, parses / 2, datas / 2, calls / 2);
    return failures ? 1 : 0;
}
