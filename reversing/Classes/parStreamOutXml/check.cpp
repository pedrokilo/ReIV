// Banco aislado de rage::parStreamOutXml: cuerpos originales contra la clase C++ sobre la misma
// memoria sintética. Son sustitutos la escritura y el formato del flujo (0x005B5180, 0x005B5360),
// 0x005B8C50, 0x005B95E0, el asignador, el TLS, los ajustes globales y el alfabeto base64.
// Los sustitutos alteran el estado para comprobar qué se relee después de cada llamada.
// Compara traza, 64 KB, bytes desapilados y EAX donde se devuelve un puntero. Con --mutate se
// altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/parser/parStreamOutXml.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::parStreamOutXml;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* const streams = arena + 0x1100;   // dos objetos de flujo de 0x40
static unsigned char* const node = arena + 0x1200;
static unsigned char* const attributes = arena + 0x1300;
static unsigned char* const settings = arena + 0x1400;
static unsigned char* const fake = arena + 0x1500;      // TLS y asignador
static unsigned char* const created = arena + 0x1800;
static unsigned char* const buffers = arena + 0x2000;   // dos de 0x100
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

static std::vector<u32> trace;
static unsigned steps, writes, prints, formats, allocations;  // cobertura

static void LogBytes(const void* p, unsigned n) {
    for (unsigned i = 0; i < n; ++i) trace.push_back(static_cast<const u8*>(p)[i]);
}
static void Log(u32 id, std::initializer_list<u32> values) {
    if (++steps > 20000) RaiseException(0xE0000001, 0, 0, nullptr);  // bucle desbocado
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x30; o += 4) trace.push_back(G32(self, o));
}
static unsigned char* Text() { return texts + 0x20 * Pick(16); }
static void Perturb() {
    if (Pick(3)) return;
    switch (Pick(9)) {
    case 0: W(self, 4, U(streams + 0x40 * Pick(2))); break;
    case 1: W(self, 0x0C, Pick(5) - 1); break;
    case 2: W(streams + 0x40 * Pick(2), 0x10, Pick(100)); break;
    case 3: W16(node, 0x0C, Pick(6)); break;
    case 4: W(node, 0, U(Text())); break;
    case 5: W(attributes + 12 * Pick(6), 0, U(Text())); break;
    case 6: W(self, 0x14, Random()); break;
    case 7: W(self, 0x28, Pick(6)); break;
    case 8: W(self, 0x20, Pick(4)); break;
    }
}

// Cadenas que el original pasa por dirección fija.
struct Constant { u32 va; const char* text; };
static const Constant constants[] = {
    { 0xe289a4, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n" }, { 0xe6b088, "\r\n<!-- %s -->\r\n" },
    { 0xe6b098, "%s=\"" }, { 0xe6b0a0, " %s=\"" }, { 0xe6b0b0, "</%s>" }, { 0xe28bdc, "<%s" },
    { 0xe28c34, " v=\"%d.%d\"" }, { 0xe28c94, "\"" }, { 0xe28cec, "/>" }, { 0xeb9e98, "%d\r\n" },
    { 0xe6b068, "%f\r\n" }, { 0xe6b070, "%f\t%f\r\n" }, { 0xe288ac, "%f\t%f\t%f\r\n" },
    { 0xe6b078, "%f\t%f\t%f\t%f\r\n" }, { 0xe6b040, "&lt;" }, { 0xe6b048, "&gt;" }, { 0xe6b050, "&amp;" },
    { 0xe6b058, "&apos;" }, { 0xe6b060, "&quot;" },
};
static const char* Map(const void* p) {
    for (const auto& c : constants) if (c.va == U(p)) return c.text;
    return static_cast<const char*>(p);
}

static int __fastcall Write(void* stream, void*, const void* bytes, int size) {
    Log(0x5180, { U(stream), static_cast<u32>(size) });
    LogBytes(Map(bytes), static_cast<unsigned>(size));
    ++writes;
    Perturb();
    return 1;
}
static void __cdecl Print(void* stream, const char* format, ...) {
    const char* const text = Map(format);
    Log(0x5360, { U(stream) });
    LogBytes(text, static_cast<unsigned>(std::strlen(text)) + 1);
    va_list list;
    va_start(list, format);
    for (const char* at = std::strchr(text, '%'); at; at = std::strchr(at + 2, '%')) {
        if (at[1] == 's') {
            const char* const value = va_arg(list, const char*);
            trace.push_back(U(value));
            LogBytes(value, static_cast<unsigned>(strnlen(value, 0x40)));
        } else if (at[1] == 'd') {
            trace.push_back(va_arg(list, u32));
        } else {
            const double value = va_arg(list, double);
            LogBytes(&value, sizeof value);
        }
    }
    va_end(list);
    ++prints;
    Perturb();
}
static const char* __cdecl FormatValue(const void* attribute, char* buffer) {
    Log(0x8c50, { U(attribute) });
    ++formats;
    const u32 kind = Pick(4);
    const char* result = buffer;
    if (kind == 0) result = nullptr;
    else if (kind == 1) result = static_cast<const char*>(P(G32(attribute, 4)));
    else {
        const unsigned n = Pick(12);
        for (unsigned i = 0; i < n; ++i) buffer[i] = "ab<>&'\"\xC3 "[Pick(9)];
        buffer[n] = 0;
    }
    Perturb();
    return result;
}
static u32 __cdecl EncodingFromName(const char* name) {
    Log(0x95e0, {});
    LogBytes(name, static_cast<unsigned>(strnlen(name, 0x20)));
    const u32 result = Pick(12);
    Perturb();
    return result;
}
__declspec(naked) static void FormatThunk() {  // EAX = atributo, ESI = buffer
    __asm {
        push esi
        push eax
        call FormatValue
        add esp, 8
        ret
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

static void* __fastcall Allocate(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Log(0xA2, { U(allocator), size, alignment, extra });
    ++allocations;
    return created;
}
static void __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory) });
}

static void** Slots() { return reinterpret_cast<void**>(fake); }
static void* const* BankSlots(void*) { return Slots(); }
static const void* settingsPointer = settings;
static char alphabet[64];

static unsigned char* block;    // imagen 0x005B5000..0x005BA000
static unsigned char* factory;  // 0x005ACDD0
static unsigned char* Entry(u32 va) { return va == 0x5acdd0 ? factory : block + (va - 0x5b5000); }
static void Jump(u32 va, const void* target) {
    unsigned char* const at = Entry(va);
    at[0] = 0xE9;
    W(at, 1, U(target) - U(at) - 5);
}
static bool ThreadSlotsAt(u32 va) {  // mov eax, fs:[0x2C]  ->  mov eax, &tabla sintética
    unsigned char* const at = va < 0x5b5000 ? factory + (va - 0x5acdd0) : Entry(va);
    if (at[0] != 0x64 || at[1] != 0xA1) return false;
    at[0] = 0xB8;
    W(at, 1, U(Slots()));
    at[5] = 0x90;
    return true;
}
static bool Load() {
    using namespace parstreamoutxml_fixture;
    block = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x5000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    factory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!block || !factory) return false;
    std::memset(block, 0xCC, 0x5000);
    std::memset(factory, 0xCC, 0x1000);
    for (const auto& body : Bodies) std::memcpy(Entry(body.va), body.bytes, body.size);
    Jump(0x5b5180, reinterpret_cast<void*>(&Write));
    Jump(0x5b5360, reinterpret_cast<void*>(&Print));
    Jump(0x5b8c50, reinterpret_cast<void*>(&FormatThunk));
    Jump(0x5b95e0, reinterpret_cast<void*>(&EncodingThunk));
    // Operandos absolutos dentro de los cuerpos.
    const u32 delta = U(block) - 0x5b5000;
    static const u32 alphabetSites[] = { 0x5b7be9, 0x5b7c23, 0x5b7c5d, 0x5b7c94, 0x5b7d6d, 0x5b7d84, 0x5b7d98, 0x5b7db0, 0x5b7dc7 };
    for (u32 at : alphabetSites) { if (G32(Entry(at)) != 0xfe7738) return false; W(Entry(at), 0, U(alphabet)); }
    for (u32 at : { 0x5ace1eu, 0x5ace2du, 0x5ace39u }) {
        unsigned char* const site = factory + (at - 0x5acdd0);
        if (G32(site) != 0x19ab8dc) return false;
        W(site, 0, U(&settingsPointer));
    }
    if (G32(Entry(0x5b80b0)) != 0xe6b0a8) return false;
    W(Entry(0x5b80b0), 0, U("content"));
    for (u32 at : { 0x5b7503u, 0x5b750au, 0x5b82dbu }) W(Entry(at), 0, G32(Entry(at)) + delta);
    for (unsigned i = 0; i < 6; ++i) W(Entry(0x5b75b4), i * 4, G32(Entry(0x5b75b4), i * 4) + delta);
    for (unsigned i = 0; i < 12; ++i) W(Entry(0x5b840c), i * 4, G32(Entry(0x5b840c), i * 4) + delta);
    return ThreadSlotsAt(0x5acdd0) && ThreadSlotsAt(0x5b5640);
}

static reiv::rage::parStreamOutXmlDependencies Deps() {
    return { nullptr, BankSlots, 0xEB9ED8, 0xEB9EA4, &settingsPointer, alphabet, Write, Print,
             FormatValue, EncodingFromName };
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
    { 0x5b5630, "ParentScalarDeletingDestructor", 0x5b5634, 0x03, true },
    { 0x5acdd0, "Create", 0x5acde7, 0x10, true },
    { 0x5b7e60, "WriteHeader", 0x5b7e62, 0x01, false },
    { 0x5b7e80, "WriteComment", 0x5b7e89, 0x10, false },
    { 0x5b81d0, "Slot3", 0x5b81d5, 0x01, false },
    { 0x5b8290, "Slot4", 0x5b82a3, 0x01, false },
    { 0x5b82b0, "WriteData", 0x5b8329, 0x01, false },
    { 0x5b81e0, "EndElement", 0x5b81f2, 0x01, false },
    { 0x5b74f0, "EscapeChar", 0x5b74f5, 0x01, false },
    { 0x5b75f0, "WriteString", 0x5b7627, 0x02, false },
    { 0x5b7640, "WriteWideString", 0x5b767b, 0x01, false },
    { 0x5b7760, "WriteFloats", 0x5b77cc, 0x02, false },
    { 0x5b7840, "WriteVector2s", 0x5b78ad, 0x02, false },
    { 0x5b7930, "WriteVector3s", 0x5b799c, 0x02, false },
    { 0x5b7a30, "WriteVector4s", 0x5b7a9c, 0x02, false },
    { 0x5b7b40, "WriteBase64", 0x5b7bcf, 0x01, false },
    { 0x5b7d40, "FlushBase64", 0x5b7dd1, 0x01, false },
    { 0x5b7ea0, "Indent", 0x5b7ebc, 0x01, false },
    { 0x5b7ee0, "BeginElement", 0x5b8088, 0x01, false },
    { 0x5b87c0, "WriteInts", 0x5b882c, 0x02, false },
    { 0x5b88a0, "WriteChars", 0x5b890c, 0x02, false },
    { 0x5b8980, "WriteShorts", 0x5b89ec, 0x02, false },
};

struct Input { u32 a, b, c, d; };

static Input Setup(u32 va, u32 seed) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    for (unsigned i = 0; i < 64; ++i) alphabet[i] = static_cast<char>(Random());
    static void* allocatorTable[4];
    allocatorTable[2] = reinterpret_cast<void*>(&Allocate);
    allocatorTable[3] = reinterpret_cast<void*>(&Free);
    Slots()[0] = fake + 0x40;
    W(fake + 0x40, 8, U(fake + 0x80));
    W(fake + 0x80, 0, U(allocatorTable));
    for (unsigned t = 0; t < 16; ++t) {
        unsigned char* const text = texts + 0x20 * t;
        const unsigned n = Pick(10);
        for (unsigned i = 0; i < n; ++i) text[i] = "abc<>&'\""[Pick(8)];
        text[n] = 0;
        if (t < 3) std::strcpy(reinterpret_cast<char*>(text), t == 0 ? "content" : t == 1 ? "conten" : "contents");
    }
    for (unsigned s = 0; s < 2; ++s) {
        unsigned char* const stream = streams + 0x40 * s;
        W(stream, 8, U(buffers + 0x100 * s));
        W(stream, 0x10, Pick(100));
        W(stream, 0x14, Pick(4) ? 0 : 1);
        W(stream, 0x18, Pick(3) ? 200 : Pick(100));
    }
    W(self, 4, U(streams));
    W(self, 0x0C, Pick(5) - 1);
    self[0x10] = static_cast<u8>(Pick(2));
    W(self, 0x18, Pick(4));
    W(self, 0x1C, 4 * (12 + Pick(5)));
    W(self, 0x20, Pick(2) ? 3 : Pick(12));
    self[0x24] = static_cast<u8>(Pick(2));
    W(self, 0x28, Pick(6));
    W(node, 0, U(Text()));
    W(node, 8, U(attributes));
    W16(node, 0x0C, Pick(6));
    if (!Pick(2)) W(node, 0x10, Pick(2) ? 0 : Random() & 0xFFFF);
    for (unsigned i = 0; i < 6; ++i) {
        W(attributes + 12 * i, 0, U(texts + 0x20 * (Pick(2) ? Pick(3) : Pick(16))));
        W(attributes + 12 * i, 4, U(Text()));
    }
    // Datos: texto con caracteres especiales o binario, siempre con terminador.
    const bool textual = Pick(3) != 0;
    const bool wide = Pick(2) != 0;
    for (unsigned i = 0; i < 0x200 && textual; ++i) {
        static const u32 wides[] = { 'a', '<', '>', '&', '\'', '"', 0x7F, 0x80, 0x7FF, 0x800, 0xFFFF, 0x20AC };
        if (wide) W16(data, i * 2, wides[Pick(12)]);
        else data[i] = static_cast<u8>("ab<>&'\"\xC3"[Pick(8)]);
    }
    const unsigned end = Pick(20);
    if (wide) W16(data, end * 2, 0); else data[end] = 0;
    W16(data, 0x3FE, 0);

    const u32 count = Pick(8) - 1;
    const u32 length = Pick(6) ? Pick(30) : 0xFFFFFFFF - Pick(3);
    switch (va) {
    case 0x5b5630: return { Pick(4), 0, 0, 0 };
    case 0x5acdd0: return { U(streams), 0, 0, 0 };
    case 0x5b7e80: return { U(Text()), 0, 0, 0 };
    case 0x5b82b0: {
        const u32 encoding = Pick(3) ? Pick(13) : 0;
        const u32 effective = encoding ? encoding : G32(self, 0x20);
        const u32 size = effective <= 2 ? length : Pick(100);
        return { Pick(8) ? U(data) : 0, size, Random(), encoding };
    }
    case 0x5b74f0: return { static_cast<u32>("a<>&'\"\xC3 "[Pick(8)]), U(self), Pick(2), 0 };
    case 0x5b75f0: return { length, U(self), Pick(8) ? U(data) : 0, Pick(2) };
    case 0x5b7640: return { length, U(data), 0, 0 };
    case 0x5b7b40: return { U(data), Pick(120) - 2, 0, 0 };
    case 0x5b7760: case 0x5b7840: case 0x5b7930: case 0x5b7a30:
    case 0x5b87c0: case 0x5b88a0: case 0x5b8980:
        return { Pick(5), U(data), count, 0 };
    case 0x5b7ea0: return { Pick(12) - 3, 0, 0, 0 };
    case 0x5b7ee0: return { U(self), U(node), Pick(2), 0 };
    default: return { U(node), 0, 0, 0 };
    }
}

static Call Convention(u32 va, const Input& in) {
    Call call{ 0x11111111, U(self), 0x33333333, 0x44444444, 0, { in.a, in.b, in.c, in.d }, false };
    switch (va) {
    case 0x5b5630: case 0x5b7e60: case 0x5b7e80: case 0x5b81d0: case 0x5b8290: case 0x5b81e0: call.count = 1; break;
    case 0x5acdd0: call.count = 1; call.callerCleans = true; break;
    case 0x5b82b0: call.count = 4; break;
    case 0x5b74f0: call.eax = in.a; call.edx = in.b; call.count = 1; call.args[0] = in.c; break;
    case 0x5b75f0: call.eax = in.a; call.count = 3; call.args[0] = in.b; call.args[1] = in.c; call.args[2] = in.d; break;
    case 0x5b7640: call.eax = in.a; call.esi = U(self); call.count = 1; call.args[0] = in.b; break;
    case 0x5b7760: case 0x5b7840: case 0x5b7930: case 0x5b7a30:
    case 0x5b87c0: case 0x5b88a0: case 0x5b8980:
        call.eax = U(streams); call.count = 3; call.callerCleans = true; break;
    case 0x5b7b40: call.esi = U(self); call.count = 2; break;
    case 0x5b7d40: call.esi = U(self); break;
    case 0x5b7ea0: call.eax = in.a; call.esi = U(streams); break;
    case 0x5b7ee0: call.count = 3; break;
    }
    return call;
}

static u32 Ours(u32 va, const Input& in) {
    const auto deps = Deps();
    const auto i = [](u32 x) { return static_cast<std::int32_t>(x); };
    switch (va) {
    case 0x5b5630: return U(Class::ParentScalarDeletingDestructor(self, in.a, deps));
    case 0x5acdd0: return U(Class::Create(P(in.a), deps));
    case 0x5b7e60: Class::WriteHeader(self, deps); break;
    case 0x5b7e80: Class::WriteComment(self, static_cast<const char*>(P(in.a)), deps); break;
    case 0x5b81d0: Class::Slot3(self, P(in.a), deps); break;
    case 0x5b8290: Class::Slot4(self, P(in.a), deps); break;
    case 0x5b82b0: Class::WriteData(self, P(in.a), in.b, in.d, deps); break;
    case 0x5b81e0: Class::EndElement(self, P(in.a), deps); break;
    case 0x5b74f0: Class::EscapeChar(static_cast<char>(in.a), P(in.b), (in.c & 0xFF) != 0, deps); break;
    case 0x5b75f0: Class::WriteString(i(in.a), P(in.b), static_cast<const char*>(P(in.c)), in.d != 0, deps); break;
    case 0x5b7640: Class::WriteWideString(i(in.a), self, P(in.b), deps); break;
    case 0x5b7760: Class::WriteFloats(streams, i(in.a), P(in.b), i(in.c), deps); break;
    case 0x5b7840: Class::WriteVector2s(streams, i(in.a), P(in.b), i(in.c), deps); break;
    case 0x5b7930: Class::WriteVector3s(streams, i(in.a), P(in.b), i(in.c), deps); break;
    case 0x5b7a30: Class::WriteVector4s(streams, i(in.a), P(in.b), i(in.c), deps); break;
    case 0x5b7b40: Class::WriteBase64(self, P(in.a), i(in.b), deps); break;
    case 0x5b7d40: Class::FlushBase64(self, deps); break;
    case 0x5b7ea0: Class::Indent(streams, i(in.a), deps); break;
    case 0x5b7ee0: Class::BeginElement(P(in.a), P(in.b), (in.c & 0xFF) != 0, deps); break;
    case 0x5b87c0: Class::WriteInts(streams, i(in.a), P(in.b), i(in.c), deps); break;
    case 0x5b88a0: Class::WriteChars(streams, i(in.a), P(in.b), i(in.c), deps); break;
    case 0x5b8980: Class::WriteShorts(streams, i(in.a), P(in.b), i(in.c), deps); break;
    }
    return 0;
}

#ifdef PARSTREAM_HOOKED
#include "../../../source/hooks/ReplacementsBatch6.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x5B8C50) return reinterpret_cast<void*>(&FormatThunk);
    if (va == 0x5B95E0) return reinterpret_cast<void*>(&EncodingThunk);
    if (va == 0x19AB8DC) return &settingsPointer;
    if (va == 0xFE7738) return alphabet;
    if (va == 0x5B5180) return reinterpret_cast<void*>(&Write);
    if (va == 0x5B5360) return reinterpret_cast<void*>(&Print);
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
#ifdef PARSTREAM_HOOKED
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
            unsigned char* const at = c.va == 0x5acdd0 ? factory + (c.mutationAt - c.va) : Entry(c.mutationAt);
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
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; escrituras %u, formatos %u, valores %u, reservas %u\n",
                    total - failures, total, writes / 2, prints / 2, formats / 2, allocations / 2);
    return failures ? 1 : 0;
}
