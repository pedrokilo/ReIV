// Banco aislado de CHtmlNode: cuerpos originales contra la clase C++ sobre la misma memoria
// sintética. Las funciones de recurso (0x0043B4C0, 0x0043B540, 0x0043FC40, 0x0044D760), el
// asignador, el TLS y el destructor de los hijos son sustitutos. Compara EAX completo (salvo el
// destructor void), bytes desapilados, traza y 64 KB. Con --mutate se altera un byte de cada
// original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "game/frontend/html/CHtmlNode.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::game::CHtmlNode;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x100; }
static unsigned char* const fake = arena + 0x9000;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 2); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x18; o += 4) trace.push_back(G32(self, o));  // estado al llamar
}
static unsigned freed, children, relocated;  // cobertura

static unsigned char* Tls() { return fake + 0x100; }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x80); }
static void* const* BankSlots(void*) { return Slots(); }

static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory) });
    ++freed;
    return Random();
}
static u32 __fastcall DeleteChild(void* child, void*, u32 flags) {
    Log(0xC0, { U(child), flags });
    for (unsigned a = 10; a < 12; ++a)
        for (unsigned i = 0; i < 8; ++i) Log(0xC1, { G32(R(a), i * 4) });
    ++children;
    if (!Pick(4)) W(self, 0x0C, U(R(10 + Pick(2))));
    if (!Pick(4)) W16(self, 0x10, Pick(8));
    if (!Pick(4)) W16(self, 0x12, Pick(3));
    if (!Pick(4)) W(Tls(), 8, U(R(50 + Pick(2))));
    return Random();
}
static std::int32_t __fastcall Lookup(void* table, void*, const void* address) {
    Log(0xB0, { U(table), U(address) });
    if (!Pick(3)) W(self, 8, Pick(3) ? Random() : 0);
    return Pick(3) ? static_cast<std::int32_t>(Pick(5)) : -1;
}
static u32 __fastcall Offset(void* resource, void*, u32 value) {
    Log(0xB1, { U(resource), value });
    ++relocated;
    if (!Pick(3)) W(self, 8, Random());
    return Random();
}
static void* __fastcall PlaceArray(void* resource, void*, void* array) {
    Log(0xB2, { U(resource), U(array) });
    W(array, 0, Random());
    return array;
}
static void* __fastcall PlaceMember(void*, void*, void* member) {
    Log(0xB3, { U(member) });  // ecx no se registra: 0x0044D760 no lo lee
    W(member, 0x24, Random());
    return member;
}

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    switch (va) {
    case 0x43b780: return code;
    case 0x43b7e0: return code + 0x100;
    case 0x43b8b0: return code + 0x200;
    }
    return nullptr;
}
static void Relative(unsigned char* at, const void* target) { W(at, 1, U(target) - U(at) - 5); }
static bool Load() {
    using namespace htmlnode_fixture;
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
    std::memcpy(Entry(0x43b780), B43B780, sizeof B43B780);
    std::memcpy(Entry(0x43b7e0), B43B7E0, sizeof B43B7E0);
    std::memcpy(Entry(0x43b8b0), B43B8B0, sizeof B43B8B0);
    Relative(Entry(0x43b780) + 0x20, reinterpret_cast<void*>(&Lookup));
    Relative(Entry(0x43b780) + 0x33, reinterpret_cast<void*>(&Offset));
    Relative(Entry(0x43b780) + 0x4A, reinterpret_cast<void*>(&PlaceArray));
    Relative(Entry(0x43b780) + 0x53, reinterpret_cast<void*>(&PlaceMember));
    Relative(Entry(0x43b7e0) + 0x03, Entry(0x43b8b0));
    // mov eax, fs:[0x2C]  ->  mov eax, &tabla de ranuras sintética.
    for (unsigned char* at : { Entry(0x43b780) + 0x09, Entry(0x43b7e0) + 0x13, Entry(0x43b8b0) + 0x47 }) {
        if (at[0] != 0x64 || at[1] != 0xA1) return false;
        at[0] = 0xB8;
        W(at, 1, U(Slots()));
        at[5] = 0x90;
    }
    return true;
}

static reiv::game::CHtmlNodeDependencies Deps() {
    return { nullptr, BankSlots, 0xE9EC78, Lookup, Offset, PlaceArray, PlaceMember };
}

struct Case { u32 va; const char* name; unsigned arguments; bool eax; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x43b780, "Construct", 1, true, 0x1A, 0x0C },                  // desplazamiento de field_08
    { 0x43b8b0, "Destruct", 0, false, 0x2A, 0x01 },                  // valor que anula cada hijo
    { 0x43b7e0, "ScalarDeletingDestructor", 1, true, 0x0C, 0x03 },   // bit de liberar
};

static u32 Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    static void* allocatorTable[4];
    static void* childTable[1];
    allocatorTable[3] = reinterpret_cast<void*>(&Free);
    childTable[0] = reinterpret_cast<void*>(&DeleteChild);
    for (unsigned i = 30; i < 38; ++i) W(R(i), 0, U(childTable));
    for (unsigned i = 50; i < 52; ++i) W(R(i), 0, U(allocatorTable));
    for (unsigned a = 10; a < 12; ++a)
        for (unsigned i = 0; i < 8; ++i) W(R(a), i * 4, Pick(4) ? U(R(30 + Pick(8))) : 0);
    Slots()[0] = Tls();
    W(Tls(), 4, Pick(4) ? U(R(40)) : 0);
    W(Tls(), 8, U(R(50)));
    W(self, 8, Pick(4) ? Random() : 0);
    W(self, 0x0C, U(R(10)));
    W16(self, 0x10, Pick(6));
    W16(self, 0x12, Pick(3));
    if (!Pick(6)) { W16(self, 0x10, 0); W(self, 0x0C, 0); }
    return c.va == 0x43b780 ? U(R(41 + Pick(4))) : Random();
}

static u32 Ours(u32 va, u32 argument) {
    switch (va) {
    case 0x43b780: return U(Class::Construct(self, reinterpret_cast<void*>(static_cast<std::uintptr_t>(argument)), Deps()));
    case 0x43b8b0: Class::Destruct(self, Deps()); return 0;
    case 0x43b7e0: return U(Class::ScalarDeletingDestructor(self, argument, Deps()));
    }
    return 0;
}

// Llama al original (thiscall); devuelve EAX y los bytes desapilados.
static u32 Invoke(void* entry, unsigned total, u32 argument, u32 eaxValue, u32* popped) {
    const u32 object = U(self);
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        cmp total, 1
        jb ready
        push argument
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

#ifdef HTMLNODE_HOOKED
#include "../../../source/hooks/ReplacementsBatch4.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x43B4C0) return reinterpret_cast<void*>(&Lookup);
    if (va == 0x43B540) return reinterpret_cast<void*>(&Offset);
    if (va == 0x43FC40) return reinterpret_cast<void*>(&PlaceArray);
    if (va == 0x44D760) return reinterpret_cast<void*>(&PlaceMember);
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
    const u32 argument = Setup(c, seed);
    trace.clear();
    Outcome out;
    u32 popped = c.arguments * 4;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef HTMLNODE_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(entry, c.arguments, argument, seed * 7919u, &popped) : Ours(c.va, argument);
    if (!c.eax) out.result = 0;
    out.stack = popped == c.arguments * 4;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.stack && a.result == b.result && a.trace == b.trace && a.memory == b.memory) return true;
    if (report)
        std::printf("FAIL %s seed=%u eax %08x/%08x traza %u/%u pila %d\n", c.name, seed, a.result, b.result,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.stack);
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
            unsigned char* const at = Entry(c.va) + c.mutationAt;
            *at ^= c.mutationXor;
            u32 seed = 1;
            while (seed <= 4000 && Guarded(c, seed)) ++seed;
            *at ^= c.mutationXor;
            if (seed > 4000) { std::printf("FAIL mutación sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= 4000; ++seed)
                if (!Matches(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; liberaciones %u, hijos %u, relocalizaciones %u\n",
                    total - failures, total, freed / 2, children / 2, relocated / 2);
    return failures ? 1 : 0;
}
