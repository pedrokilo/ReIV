// Banco aislado de rage::crFrame: cuerpos originales completos contra la clase C++ sobre la misma
// memoria sintética. Las llamadas entre los 7 cuerpos van a las copias originales; solo se
// sustituyen vtables, asignador y tabla TLS. Se compara EAX completo (salvo donde el original no
// lo calcula), bytes desapilados, traza y 64 KB. Con --mutate se altera un byte de cada original.
// No ejecuta el juego ni llama a sus funciones.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/cranimation/crFrame.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::crFrame;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x200; }
static unsigned char* const fake = arena + 0x9000;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 v) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(v)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { const auto v = static_cast<std::uint16_t>(x); std::memcpy(static_cast<unsigned char*>(p) + o, &v, 2); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
static unsigned released, allocated, freed;  // cobertura

static unsigned char* Vtables(unsigned i) { return fake + 0x40 * i; }  // 0: crFrame; 1: alternativa
static void** AllocatorTable() { return reinterpret_cast<void**>(fake + 0x80); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x100); }
static unsigned char* Tls() { return fake + 0x200; }
static void* const* BankSlots(void*) { return Slots(); }

// Los cambios tras una llamada obligan a releer lo que el original relee.
static void Disturb() {
    if (!Pick(4)) W(self, 0x0C, U(R(11)));
    if (!Pick(6)) W16(self, 0x10, Pick(6));
    if (!Pick(4)) W(self, 0, U(Vtables(Pick(2))));
}
static u32 __fastcall ReleaseA(void* frame, void*, u32 dof) {
    Log(0xF0, { U(frame), dof, G32(frame, 4), G32(frame, 8) });
    ++released;
    Disturb();
    return Random();
}
static u32 __fastcall ReleaseB(void* frame, void*, u32 dof) {
    Log(0xF1, { U(frame), dof });
    ++released;
    Disturb();
    return Random();
}
static u32 __fastcall Delete(void* dof, void*, u32 flags) {
    Log(0xF2, { U(dof), flags });
    return Random();
}
static bool nullAllocation;
static void* __fastcall Alloc(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Log(0xA2, { U(allocator), size, alignment, extra });
    ++allocated;
    return nullAllocation ? nullptr : R(40);
}
static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory), G32(self, 4), G32(self, 8), G32(self, 0x0C) });
    ++freed;
    if (!Pick(3)) W(self, 0x0C, Random());
    return Random();
}

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    unsigned at = 0;
    for (const auto& b : frame_fixture::Bodies) {
        if (b.va == va) return code + at;
        at += (b.size + 31) & ~15u;
    }
    return nullptr;
}
static void Put32(unsigned char* at, u32 v) { std::memcpy(at, &v, 4); }
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : frame_fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    for (const auto& c : frame_fixture::Calls) {
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(Entry(c.target)) - U(at) - 5);
    }
    // Tabla de saltos de 0x0058C660 (en +0xB8) y el desplazamiento del jmp que la usa (+0x0C).
    unsigned char* const factory = Entry(0x58c660);
    Put32(factory + 0x0C + 3, U(factory + 0xB8));
    for (unsigned i = 0; i < 4; ++i) {
        u32 target;
        std::memcpy(&target, factory + 0xB8 + 4 * i, 4);
        Put32(factory + 0xB8 + 4 * i, U(factory) + target - 0x58c660);
    }
    // El destructor escribe su vtable y luego llama por ella: inmediato -> vtable sintética.
    Put32(Entry(0x58c9c0) + 8, U(Vtables(0)));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    for (const auto& t : frame_fixture::ThreadSlotReads) {
        unsigned char* const at = Entry(t.body) + t.offset;
        const u8 mov = t.size == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, t.size);
        at[0] = mov;
        Put32(at + 1, U(Slots()));
    }
#ifdef FRAME_HOOKED
    // Con hooks hay una sola vtable enlazada: la copia de Construct escribe la sintética.
    Put32(Entry(0x58c850) + 6, U(Vtables(0)));
#endif
    return true;
}

static u32 ConstructVtable() {
#ifdef FRAME_HOOKED
    return U(Vtables(0));
#else
    return 0xEB94D4u;
#endif
}
static reiv::rage::crFrameDependencies Deps(bool construct) {
    return { nullptr, BankSlots, construct ? ConstructVtable() : U(Vtables(0)), 0xD61B88, 0xD61BC4, 0xDB8EEC, 0xEB9494 };
}

enum Kind { EcxThis, EsiThis, EaxType };
struct Case { u32 va; const char* name; unsigned arguments; Kind kind; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x58c850, "Construct", 0, EcxThis, 15, 0x1C },
    { 0x58c870, "ScalarDeletingDestructor", 1, EcxThis, 12, 0x03 },
    { 0x58c9c0, "Destruct", 0, EcxThis, 14, 0x10 },
    { 0x58ca20, "ReleaseDofs", 0, EsiThis, 0x2c, 0x02 },
    { 0x58da30, "Slot1", 1, EcxThis, 3, 0x04 },
    { 0x58da40, "Slot2", 1, EcxThis, 16, 0x02 },
    { 0x58c660, "CreateDof", 0, EaxType, 0x36, 0x01 },
};

struct Input { u32 a; u32 eax; bool compareEax; };

static Input Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    reinterpret_cast<void**>(Vtables(0))[2] = reinterpret_cast<void*>(&ReleaseA);
    reinterpret_cast<void**>(Vtables(1))[2] = reinterpret_cast<void*>(&ReleaseB);
    AllocatorTable()[2] = reinterpret_cast<void*>(&Alloc);
    AllocatorTable()[3] = reinterpret_cast<void*>(&Free);
    Slots()[0] = Tls();
    std::memset(Tls(), 0, 0x40);
    W(Tls(), 8, U(R(50)));
    W(R(50), 0, U(AllocatorTable()));
    W(R(3), 0, U(fake + 0x300));
    reinterpret_cast<void**>(fake + 0x300)[0] = reinterpret_cast<void*>(&Delete);
    nullAllocation = !Pick(4);

    Input in = { Random(), Random(), true };
    W(self, 0, U(Vtables(Pick(2))));
    W(self, 0x0C, Pick(4) ? U(R(10)) : 0);
    const u32 count = G32(self, 0x0C) ? Pick(6) : 0;
    W16(self, 0x10, count);

    switch (c.va) {
    case 0x58c870: in.a = (Random() & ~1u) | Pick(2); break;
    case 0x58ca20: in.compareEax = count != 0; break;
    case 0x58da30: in.a = (Random() & ~0xFFu) | (Pick(5) ? Pick(5) : Pick(256)); break;
    case 0x58c660: in.eax = (Random() & ~0xFFu) | (Pick(5) ? Pick(5) : Pick(256)); break;
    case 0x58da40:
        in.a = Pick(4) ? U(R(3)) : 0;
        in.compareEax = in.a != 0;
        break;
    }
    return in;
}

static u32 Ours(u32 va, const Input& in) {
    switch (va) {
    case 0x58c850: return U(Class::Construct(self, Deps(true)));
    case 0x58c870: return U(Class::ScalarDeletingDestructor(self, in.a, Deps(false)));
    case 0x58c9c0: return Class::Destruct(self, Deps(false));
    case 0x58ca20: return Class::ReleaseDofs(self);
    case 0x58da30: return U(Class::Slot1(in.a, Deps(false)));
    case 0x58da40: return Class::Slot2(P(in.a));
    case 0x58c660: return U(Class::CreateDof(in.eax, Deps(false)));
    }
    return 0;
}

// Llama al original con su ABI (registros incluidos); devuelve EAX y los bytes desapilados.
static u32 Invoke(void* entry, const Case& c, const Input& in, u32* popped) {
    const u32 object = U(self);
    const u32 total = c.arguments, first = in.a, eaxValue = in.eax;
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        cmp total, 1
        jb ready
        push first
    ready:
        mov ecx, object
        mov esi, object
        mov edi, 0x11223344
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

#ifdef FRAME_HOOKED
#include "../../../source/hooks/ReplacementsBatch3.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0xEB94D4) return Vtables(0);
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
    u32 popped = c.arguments * 4;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef FRAME_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        void* const hook = reiv::hooks::HookedByVa(c.va);
        entry = hook;
    }
#endif
    out.result = entry ? Invoke(entry, c, in, &popped) : Ours(c.va, in);
    if (!in.compareEax) out.result = 0;
    out.stack = popped == c.arguments * 4;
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
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; dofs soltados %u, reservas %u, liberaciones %u\n",
                    total - failures, total, released / 2, allocated / 2, freed / 2);
    return failures ? 1 : 0;
}
