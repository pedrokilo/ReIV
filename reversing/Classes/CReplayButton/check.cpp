// Banco aislado de CReplayButton: cuerpos originales contra la clase C++ sobre la misma memoria
// sintética. Asignador, texturas, dibujo, colores y controlador son sustitutos que registran la
// llamada y alteran estado. Compara EAX completo (solo donde hay retorno), bytes desapilados, traza
// (locales del llamador por contenido), 64 KB y los globales. Con --mutate se altera un byte de cada
// original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "game/control/replay/CReplayButton.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::game::CReplayButton;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x100; }

struct Globals {
    u32 sprite;                 // 0x016D8260
    std::int32_t size[4];       // 0x00FDCEA4, 0x00FDCEAC, 0x00FDCEA8, 0x00FDCEB0
    u32 constant[2];            // 0x00EBE02C, 0x00EBE030 (cargadas y nunca usadas)
};
static Globals globals;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 a) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(a)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }
// Incluye ceros con signo, infinitos, denormales y NaN silenciosos y señalizadores.
static u32 Float() {
    static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0x7F800000, 0xFF800000, 1, 0x807FFFFF,
                                   0x7FC00000, 0xFFC00001, 0x7F800001, 0xFF812345, 0x7FBFFFFF };
    const u32 kind = Pick(4);
    if (!kind) return special[Pick(12)];
    if (kind == 1) return Random();
    const float f = static_cast<float>(static_cast<int>(Pick(2001)) - 1000) / 997.0f;
    u32 bits;
    std::memcpy(&bits, &f, 4);
    return bits;
}
static u32 Extent() { return Pick(4) ? Pick(4000) : Random(); }

static std::vector<u32> trace;
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x50; o += 4) trace.push_back(G32(self, o));  // estado al llamar
    trace.push_back(globals.sprite);
}
static unsigned allocations, freed, draws, alternates;  // cobertura

static u32 Sprite() { return Pick(4) ? U(R(20 + Pick(8))) : 0; }
static void Mutate() {
    if (!Pick(5)) W(self, 8 + 4 * Pick(4), Float());
    if (!Pick(6)) globals.size[Pick(4)] = static_cast<std::int32_t>(Extent());
    if (!Pick(8)) self[0x20] = static_cast<u8>(Pick(2) ? 0 : Random());
    if (!Pick(8)) self[0x21] = static_cast<u8>(Pick(2) ? 0 : Random());
    if (!Pick(8)) globals.sprite = Sprite();
    if (!Pick(8)) W(self, 0x1C, Sprite());
    if (!Pick(8)) W(self, 4, U(R(40 + Pick(4))));
}

static unsigned nextBlock;
static void* __cdecl Allocate(u32 size) {
    Log(0xA1, { size });
    ++allocations;
    if (!Pick(5)) return nullptr;
    return R(100 + nextBlock++ % 8);
}
static void __cdecl FreeMemory(void* memory) { Log(0xA2, { U(memory) }); ++freed; Mutate(); }
static void __fastcall LoadSprite(void* sprite, void*, u32 name) { Log(0xB0, { U(sprite), name, G32(sprite) }); W(sprite, 0, Random()); Mutate(); }
static void __fastcall Release(void* sprite) { Log(0xB1, { U(sprite) }); Mutate(); }
static void __fastcall Assign(void* sprite, void*, void* texture) { Log(0xB2, { U(sprite), U(texture) }); }
static void __fastcall Bind(void* sprite) { Log(0xB3, { U(sprite) }); Mutate(); }
static void __cdecl End() { Log(0xB4, {}); Mutate(); }
static void __cdecl Draw(const u32* rect, const u32* color) {
    Log(0xB5, { rect[0], rect[1], rect[2], rect[3], *color });
    ++draws;
    Mutate();
}
static u32* __cdecl Color(u32* out, std::int32_t index) {
    Log(0xB6, { static_cast<u32>(index) });
    *out = Random();
    const bool other = !Pick(4);
    u32* const result = other ? reinterpret_cast<u32*>(R(60)) : out;
    if (other) { *result = Random(); ++alternates; }
    Mutate();
    return result;
}
static u8 __cdecl Select() { Log(0xB7, {}); Mutate(); return static_cast<u8>(Pick(2) ? 0 : 1 + Pick(255)); }
static void __fastcall CallBde0(void* controller, void*, u32 value, u32 flag) { Log(0xB8, { U(controller), value, flag }); Mutate(); }
static void __fastcall CallBea0(void* controller, void*, u32 flag) { Log(0xB9, { U(controller), flag }); Mutate(); }

static reiv::game::CReplayButtonDependencies Deps() {
    return { 0xDBBDEC, 0xDBAE0C, &globals.sprite, 0xDBBB4C, &globals.size[0], &globals.size[1], &globals.size[2],
             &globals.size[3], Allocate, FreeMemory, LoadSprite, Release, Assign, Bind, End, Draw, Color, Select,
             CallBde0, CallBea0 };
}

struct Body { u32 va; const u8* bytes; unsigned size; };
#define BODY(va, name) { va, replaybutton_fixture::name, sizeof replaybutton_fixture::name }
static const Body bodies[] = {
    BODY(0xC3A560, BC3A560), BODY(0xC3A5C0, BC3A5C0), BODY(0xC3A5E0, BC3A5E0), BODY(0xC3A6E0, BC3A6E0),
    BODY(0xC3A7F0, BC3A7F0), BODY(0xC3A850, BC3A850), BODY(0xC3AA10, BC3AA10), BODY(0xCD77E0, BCD77E0),
};
static unsigned char* code;
static unsigned char* Entry(u32 va) {
    for (unsigned i = 0; i < 8; ++i)
        if (bodies[i].va == va) return code + i * 0x200;
    return nullptr;
}
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) std::memcpy(Entry(b.va), b.bytes, b.size);

    // Llamadas relativas: {función, instrucción, destino}.
    struct Call { u32 function, at; const void* target; };
    const void* const alloc = &Allocate;
    const Call calls[] = {
        { 0xC3A6E0, 0xC3A712, Entry(0xCD77E0) }, { 0xC3A6E0, 0xC3A774, alloc }, { 0xC3A6E0, 0xC3A78B, &LoadSprite },
        { 0xC3A6E0, 0xC3A7A0, alloc }, { 0xC3A6E0, 0xC3A7B7, &LoadSprite }, { 0xC3A6E0, 0xC3A7C1, Entry(0xC3A560) },
        { 0xC3A6E0, 0xC3A7D5, Entry(0xC3A560) }, { 0xC3A5C0, 0xC3A5CF, &Assign },
        { 0xC3A5E0, 0xC3A5F3, &CallBde0 }, { 0xC3A5E0, 0xC3A5FD, &CallBea0 },
        { 0xC3A7F0, 0xC3A803, &Release }, { 0xC3A7F0, 0xC3A809, &FreeMemory },
        { 0xC3A7F0, 0xC3A824, &Release }, { 0xC3A7F0, 0xC3A82A, &FreeMemory },
        { 0xC3A850, 0xC3A889, &Select }, { 0xC3A850, 0xC3A8AB, &Select }, { 0xC3A850, 0xC3A8D6, &Select },
        { 0xC3A850, 0xC3A8F8, &Select }, { 0xC3A850, 0xC3A930, &Color }, { 0xC3A850, 0xC3A944, &Color },
        { 0xC3A850, 0xC3A969, &Color }, { 0xC3A850, 0xC3A981, &Bind }, { 0xC3A850, 0xC3A990, &Draw },
        { 0xC3A850, 0xC3A998, &End }, { 0xC3A850, 0xC3A9A5, &Bind }, { 0xC3A850, 0xC3A9B4, &Draw },
        { 0xC3A850, 0xC3A9BC, &End }, { 0xC3AA10, 0xC3AA13, Entry(0xC3A7F0) }, { 0xC3AA10, 0xC3AA20, &FreeMemory },
    };
    for (const auto& c : calls) {
        unsigned char* const at = Entry(c.function) + (c.at - c.function);
        if (at[0] != 0xE8 && at[0] != 0xE9) return false;
        W(at, 1, U(c.target) - U(at) - 5);
    }
    // Direcciones absolutas de datos -> globales del banco.
    const struct { u32 va; void* target; } data[] = {
        { 0x016D8260, &globals.sprite }, { 0x00FDCEA4, &globals.size[0] }, { 0x00FDCEAC, &globals.size[1] },
        { 0x00FDCEA8, &globals.size[2] }, { 0x00FDCEB0, &globals.size[3] },
        { 0x00EBE02C, &globals.constant[0] }, { 0x00EBE030, &globals.constant[1] },
    };
    unsigned patched = 0;
    for (unsigned at = 0; at + 4 <= 0x1000; ++at)
        for (const auto& d : data)
            if (G32(code + at) == d.va) { W(code, at, U(d.target)); ++patched; }
    // Tabla de saltos de 0x00C3A560.
    unsigned char* const update = Entry(0xC3A560);
    if (G32(update, 0x14) != 0xC3A5A8) return false;
    W(update, 0x14, U(update + 0x48));
    for (unsigned i = 0; i < 5; ++i) W(update, 0x48 + 4 * i, U(update) + G32(update, 0x48 + 4 * i) - 0xC3A560);
    return patched == 16;
}

struct Case { u32 va; const char* name; unsigned arguments; bool eax; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0xCD77E0, "ConstructWidget", 5, true, 0x3E, 0x01 },       // valor de field_18
    { 0xC3A6E0, "Construct", 8, true, 0x4B, 0x01 },             // desplazamiento de field_22
    { 0xC3A7F0, "Destruct", 0, false, 0x4F, 0x01 },             // vtable del padre
    { 0xC3AA10, "ScalarDeletingDestructor", 1, true, 0x0C, 0x03 },
    { 0xC3A560, "UpdateField48", 0, false, 0x1C, 0x01 },        // valor del caso 4
    { 0xC3A5C0, "SetTexture", 1, false, 0x0A, 0x04 },           // desplazamiento de field_1C
    { 0xC3A5E0, "Slot1", 0, false, 0x11, 0x01 },                // bandera enviada a 0x00C3BDE0
    { 0xC3A850, "Slot2", 0, false, 0x10C, 0x01 },               // color fijo
};

struct Arguments { u32 value[8]; };
static Arguments Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    nextBlock = 0;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    for (unsigned o = 8; o < 0x18; o += 4) W(self, o, Float());
    W(self, 4, U(R(40)));
    W(self, 0x1C, Sprite());
    self[0x20] = static_cast<u8>(Pick(2) ? 0 : Random());
    self[0x21] = static_cast<u8>(Pick(2) ? 0 : Random());
    self[0x22] = static_cast<u8>(Pick(2) ? 0 : Random());
    W(self, 0x44, Pick(5) ? Pick(11) : Random());
    globals.sprite = Sprite();
    for (auto& s : globals.size) s = static_cast<std::int32_t>(Extent());
    globals.constant[0] = Random();
    globals.constant[1] = Random();

    Arguments a{};
    for (auto& v : a.value) v = Random();
    if (c.va == 0xCD77E0)
        for (unsigned i = 0; i < 4; ++i) a.value[i] = Float();
    if (c.va == 0xC3A6E0) {
        for (unsigned i = 0; i < 4; ++i) {
            for (unsigned o = 0; o < 16; o += 4) W(R(70 + i), o, Float());
            a.value[i] = U(R(70 + i));
        }
        // A veces los rectángulos se solapan con el propio objeto: comprueba el orden de copia.
        if (!Pick(8)) a.value[2] = U(self + 4 * Pick(20));
        if (!Pick(8)) a.value[3] = U(self + 4 * Pick(20));
        a.value[5] = Pick(5) ? Pick(11) : Random();
        if (!Pick(3)) a.value[6] &= 0xFFFFFF00;
    }
    if (c.va == 0xC3A5C0 && !Pick(3)) a.value[0] = 0;
    return a;
}

static u32 Ours(u32 va, const u32* a) {
    const auto deps = Deps();
    switch (va) {
    case 0xCD77E0: return U(Class::ConstructWidget(self, a[0], a[1], a[2], a[3], a[4], deps));
    case 0xC3A6E0: return U(Class::Construct(self, P(a[0]), P(a[1]), P(a[2]), P(a[3]), a[4], a[5], a[6], a[7], deps));
    case 0xC3A7F0: Class::Destruct(self, deps); break;
    case 0xC3AA10: return U(Class::ScalarDeletingDestructor(self, a[0], deps));
    case 0xC3A560: Class::UpdateField48(self); break;
    case 0xC3A5C0: Class::SetTexture(self, P(a[0]), deps); break;
    case 0xC3A5E0: Class::Slot1(self, deps); break;
    case 0xC3A850: Class::Slot2(self, deps); break;
    }
    return 0;
}

// Llama al original (thiscall); devuelve EAX y los bytes desapilados.
static u32 Invoke(void* entry, unsigned total, const u32* values, u32 eaxValue, u32* popped) {
    const u32 object = U(self);
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, total
        mov edx, values
    next:
        test ecx, ecx
        jz ready
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp next
    ready:
        mov ecx, object
        mov eax, eaxValue
        call entry
        mov result, eax
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    *popped = after - (before - total * 4);
    return result;
}

#ifdef REPLAYBUTTON_HOOKED
#include "../../../source/hooks/ReplacementsBatch6.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x16D8260) return &globals.sprite;
    if (va == 0xFDCEA4) return &globals.size[0];
    if (va == 0xFDCEAC) return &globals.size[1];
    if (va == 0xFDCEA8) return &globals.size[2];
    if (va == 0xFDCEB0) return &globals.size[3];
    if (va == 0x4011D0) return reinterpret_cast<void*>(&Allocate);
    if (va == 0x5B1C10) return reinterpret_cast<void*>(&FreeMemory);
    if (va == 0x8534A0) return reinterpret_cast<void*>(&LoadSprite);
    if (va == 0x8523E0) return reinterpret_cast<void*>(&Release);
    if (va == 0x852440) return reinterpret_cast<void*>(&Assign);
    if (va == 0x852480) return reinterpret_cast<void*>(&Bind);
    if (va == 0x852500) return reinterpret_cast<void*>(&End);
    if (va == 0x853160) return reinterpret_cast<void*>(&Draw);
    if (va == 0x869CA0) return reinterpret_cast<void*>(&Color);
    if (va == 0x6220F0) return reinterpret_cast<void*>(&Select);
    if (va == 0xC3BDE0) return reinterpret_cast<void*>(&CallBde0);
    if (va == 0xC3BEA0) return reinterpret_cast<void*>(&CallBea0);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Outcome {
    u32 result;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
    Globals data;
    bool stack;
};

static Outcome Run(const Case& c, u32 seed, bool original) {
    const Arguments arguments = Setup(c, seed);
    trace.clear();
    Outcome out;
    u32 popped = c.arguments * 4;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef REPLAYBUTTON_HOOKED
    if (!original) {
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(entry, c.arguments, arguments.value, seed * 7919u, &popped)
                       : Ours(c.va, arguments.value);
    if (!c.eax) out.result = 0;
    out.stack = popped == c.arguments * 4;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    out.data = globals;
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.stack && a.result == b.result && a.trace == b.trace && a.memory == b.memory &&
        std::memcmp(&a.data, &b.data, sizeof(Globals)) == 0)
        return true;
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

static const u32 Seeds = 20000;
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
            while (seed <= Seeds && Guarded(c, seed)) ++seed;
            *at ^= c.mutationXor;
            if (seed > Seeds) { std::printf("FAIL mutación sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= Seeds; ++seed)
                if (!Matches(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u funciones iguales, %u semillas cada una; reservas %u, liberaciones %u, dibujos %u, colores ajenos %u\n",
                    total - failures, total, Seeds, allocations / 2, freed / 2, draws / 2, alternates / 2);
    return failures ? 1 : 0;
}
