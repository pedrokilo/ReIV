// Banco aislado de rage::crmtObserverFunctor: cuerpos originales completos contra la clase C++
// sobre la misma memoria sintética. Las llamadas entre los 9 cuerpos van a las copias originales;
// solo se sustituyen vtables, asignador, tabla TLS y el functor. Se compara EAX completo, la traza
// (los locales del llamante por contenido) y 64 KB de memoria. Con --mutate se altera un byte de
// cada original y el banco debe ver la diferencia. No ejecuta el juego ni llama a sus funciones.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/suite/src/crmotiontree/crmtObserverFunctor.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::crmtObserverFunctor;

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
static bool nullAllocation;
static unsigned invoked, detached, grown;  // cobertura

// Los cambios tras una llamada obligan a releer lo que el original relee.
static u32 __fastcall Release(void* node, void*) { Log(0xF2, { U(node), G32(node, 8), G32(node, 0x0C) }); return Random(); }
static void __fastcall Notify(void* observer, void*, const u32* message) {
    Log(0xF3, { U(observer), message[0], message[1] });
    ++detached;
    if (!Pick(3)) W(observer, 0x0C, U(R(30 + Pick(3))));
}
static void* __fastcall Alloc(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Log(0xA2, { U(allocator), size, alignment, extra });
    ++grown;
    if (!Pick(4)) W(self, 0x10, U(R(11)));
    if (!Pick(4) && G32(self, 0x10)) W16(self, 0x14, Pick(5));
    return nullAllocation ? nullptr : R(40);
}
static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory) });
    if (!Pick(3)) W(self, 8, Pick(2) ? U(R(5)) : 0);
    if (!Pick(4)) W(self, 0x10, U(R(12)));
    return Random();
}
static u32 __cdecl Invoker(void* functor, const void* event, void* observer) {
    Log(0xC0, { U(functor), U(event), U(observer) });
    ++invoked;
    return Random();
}

static void** TableA() { return reinterpret_cast<void**>(fake); }
static void** ParentTable() { return reinterpret_cast<void**>(fake + 0x40); }  // sustituye a 0x00EB6B98
static void** AllocatorTable() { return reinterpret_cast<void**>(fake + 0x80); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x100); }
static unsigned char* Tls() { return fake + 0x200; }
static void* const* BankSlots(void*) { return Slots(); }

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    unsigned at = 0;
    for (const auto& b : functor_fixture::Bodies) {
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
    for (const auto& b : functor_fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    for (const auto& c : functor_fixture::Calls) {
        unsigned char* const at = Entry(c.body) + c.offset;
        Put32(at + 1, U(Entry(c.target)) - U(at) - 5);
    }
    for (const auto& i : functor_fixture::ParentVtable) Put32(Entry(i.body) + i.offset, U(ParentTable()));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    for (const auto& t : functor_fixture::ThreadSlotReads) {
        unsigned char* const at = Entry(t.body) + t.offset;
        const u8 mov = t.size == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, t.size);
        at[0] = mov;
        Put32(at + 1, U(Slots()));
    }
    return true;
}

static reiv::rage::crmtObserverFunctorDependencies Deps() {
    return { nullptr, BankSlots, 0xEB6BAC, U(ParentTable()), 0xD52950 };
}

enum Kind { EcxThis, EsiArray, EaxArgument };
struct Case { u32 va; const char* name; unsigned arguments; Kind kind; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x50b7f0, "Construct", 0, EcxThis, 6, 0x1C },
    { 0x50b810, "ScalarDeletingDestructor", 1, EcxThis, 12, 0x03 },
    { 0x50b840, "Destruct", 0, EcxThis, 38, 0x08 },
    { 0x50b8c0, "Slot3", 1, EcxThis, 31, 0x04 },
    { 0x50b900, "Add", 2, EcxThis, 27, 0x08 },
    { 0x50b930, "Reset", 0, EcxThis, 40, 0x04 },
    { 0x50b970, "GrowEntries", 0, EsiArray, 12, 0x30 },
    { 0x50ba00, "AllocateEntries", 0, EaxArgument, 27, 0x08 },
    { 0x510e40, "ParentDetach", 0, EaxArgument, 55, 0x01 },
};

struct Input { u32 a[2]; u32 eax; };

static Input Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    for (void** table : { TableA(), ParentTable() }) {
        table[2] = reinterpret_cast<void*>(&Release);
        table[3] = reinterpret_cast<void*>(&Notify);
    }
    AllocatorTable()[2] = reinterpret_cast<void*>(&Alloc);
    AllocatorTable()[3] = reinterpret_cast<void*>(&Free);
    Slots()[0] = Tls();
    std::memset(Tls(), 0, 0x40);
    W(Tls(), 8, U(R(50)));
    W(R(50), 0, U(AllocatorTable()));
    nullAllocation = false;

    Input in = { { Random(), Random() }, Random() };
    W(self, 0, U(TableA()));

    // Array de entradas en +0x10.
    const u32 count = Pick(6);
    const u32 capacity = Pick(2) ? count : count + 1 + Pick(3);
    W(self, 0x10, count || capacity || Pick(2) ? U(R(10)) : 0);
    if (!Pick(6)) W(self, 0x10, 0), W16(self, 0x14, 0), W16(self, 0x16, 0);
    else W16(self, 0x14, count), W16(self, 0x16, capacity);
    for (unsigned j = 10; j <= 12; ++j)
        for (unsigned i = 0; i < 16; ++i) {
            W(R(j), i * 0x14, Pick(5));
            W(R(j), i * 0x14 + 0x10, U(reinterpret_cast<void*>(&Invoker)));
        }

    // Objeto observado (R5/R6) con su lista de observadores, enlazada en +0x0C.
    for (unsigned i = 20; i < 35; ++i) W(R(i), 0, U(TableA()));
    u32 list[4]; unsigned length = 0;
    const unsigned others = Pick(3), at = Pick(3);
    const bool present = Pick(5) != 0;
    for (unsigned i = 0; i <= others; ++i) {
        if (present && i == (at <= others ? at : others)) list[length++] = U(self);
        if (i < others) list[length++] = U(R(20 + i));
    }
    for (unsigned i = 0; i < length; ++i) W(P(list[i]), 0x0C, i + 1 < length ? list[i + 1] : 0);
    W(R(5), 0x14, length ? list[0] : 0);
    W(self, 8, Pick(4) ? U(R(5)) : 0);

    switch (c.va) {
    case 0x50b810: in.a[0] = (Random() & ~1u) | Pick(2); break;
    case 0x50b8c0: {
        W(R(3), 0, Pick(6));
        in.a[0] = U(R(3));
        break;
    }
    case 0x50b900:
        // A veces el functor vive dentro del propio array.
        in.a[1] = Pick(4) ? U(R(4)) : U(R(10) + 4 * Pick(12));
        break;
    case 0x50ba00: {
        in.eax = Pick(8) ? Pick(20) : 0xFFFFFFFFu - Pick(2);
        nullAllocation = in.eax <= 1 && Pick(2);
        break;
    }
    case 0x510e40:
        W(self, 8, Pick(5) ? U(R(5)) : U(R(6)));
        in.eax = U(R(5));
        break;
    }
    return in;
}

static u32 Ours(u32 va, const Input& in) {
    switch (va) {
    case 0x50b7f0: return U(Class::Construct(self, Deps()));
    case 0x50b810: return U(Class::ScalarDeletingDestructor(self, in.a[0], Deps()));
    case 0x50b840: return Class::Destruct(self, Deps());
    case 0x50b8c0: return Class::Slot3(self, P(in.a[0]));
    case 0x50b900: return U(Class::Add(self, in.a[0], P(in.a[1]), Deps()));
    case 0x50b930: return Class::Reset(self, Deps());
    case 0x50b970: return U(Class::GrowEntries(self + 0x10, Deps()));
    case 0x50ba00: return U(Class::AllocateEntries(in.eax, Deps()));
    case 0x510e40: return Class::ParentDetach(self, P(in.eax));
    }
    return 0;
}

// Llama al original con su ABI (registros incluidos); devuelve EAX y los bytes desapilados.
static u32 Invoke(void* entry, const Case& c, const Input& in, u32* popped) {
    const u32 object = U(c.kind == EsiArray ? self + 0x10 : self);
    const u32 total = c.arguments, first = in.a[0], second = in.a[1], eaxValue = in.eax;
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        cmp total, 2
        jb one
        push second
    one:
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

#ifdef FUNCTOR_HOOKED
#include "../../../source/hooks/ReplacementsBatch2.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#endif
#ifdef FUNCTOR_HOOKED
static void* BankMap(std::uint32_t va) {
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
    u32 popped = c.arguments * 4;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef FUNCTOR_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(entry, c, in, &popped) : Ours(c.va, in);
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
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; functor llamado %u, notificaciones %u, reservas %u\n",
                    total - failures, total, invoked / 2, detached / 2, grown / 2);
    return failures ? 1 : 0;
}
