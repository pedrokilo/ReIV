// Banco aislado de rage::crmtComposerOptimized::CombiningFilter: cuerpos originales contra
// la clase C++ sobre la misma memoria sintética. Compara EAX, la traza de llamadas y 64 KB
// de memoria. Única relajación, solo en el retorno bool (Slot3, 0x00512A00): se compara AL;
// Slot3 se prueba además con hijos que solo escriben AL, como los reales. Con --mutate
// altera un byte de cada original y exige ver la diferencia. Con --al-only cuenta cuántas
// veces difieren los 24 bits altos con esos hijos.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "combining-fixture.h"
#include "rage/suite/src/crmotiontree/crmtComposerOptimized/CombiningFilter.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Filter = reiv::rage::crmtComposerOptimizedTypes::CombiningFilter;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x100; }
static unsigned char* const fake = arena + 0x9000;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }
static std::vector<u32> trace;

// Un hijo puede cambiar el objeto: se ve qué se relee y qué no.
static void Disturb() {
    if (Pick(4)) return;
    if (Pick(2)) W(self, 0x30, Random());
    if (Pick(2)) W(self, 0x0C + Pick(8) * 4, U(R(Pick(8))));
    if (!Pick(3)) W(self, 0x2C, Pick(9));
}
static u32 __fastcall Accept(void* child, void*, u32 a, u32 b, u32 c) {
    trace.insert(trace.end(), { 0x30u, U(child), a, b, c });
    const u32 value = (Random() & 0xFFFFFF00u) | (Pick(3) ? Pick(2) : Pick(256));
    Disturb();
    return value;
}
static u32 __fastcall Signature(void* child, void*) {
    trace.insert(trace.end(), { 0x40u, U(child) });
    const u32 value = Pick(6) ? Random() : 0;
    Disturb();
    return value;
}
// Como los hijos reales: misma conducta que Accept, pero solo escribe AL; el resto de EAX
// queda como estaba al entrar.
static __declspec(naked) void AcceptAlOnly() {
    __asm {
        push ebx
        mov ebx, eax
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call Accept
        mov bl, al
        mov eax, ebx
        pop ebx
        ret 12
    }
}
static void* __fastcall Element(void* element, void*) {
    trace.insert(trace.end(), { 0x5133F0u, U(element), G32(self), G32(self, 4), G32(self, 0x2C), G32(self, 0x30) });
    W(element, 0, Random());
    return element;
}
static void __fastcall FreeStub(void* allocator, void*, void* memory) {
    trace.insert(trace.end(), { 0xA3u, U(allocator), U(memory), G32(self), G32(self, 0x2C) });
}
static void* slots[4];
static void* const* BankSlots(void*) { return slots; }

struct Case { u32 va; const char* name; const u8* bytes; unsigned size, arguments, mutationAt; u8 mutationXor; };
#define BODY(va) combining_fixture::B##va, sizeof combining_fixture::B##va
static const Case cases[] = {
    { 0x512990, "Construct", BODY(512990), 0, 0x0B, 0x01 },
    { 0x5129d0, "ScalarDeletingDestructor", BODY(5129D0), 1, 0x0A, 0x04 },
    { 0x512a00, "Slot3", BODY(512A00), 3, 0x13, 0x02 },
    { 0x512a90, "Slot4", BODY(512A90), 0, 0x0F, 0x01 },
    { 0x5133b0, "CrFrameFilters80Slot4", BODY(5133B0), 0, 0x21, 0x01 },
};

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    if (va == 0x401020) return code;
    for (unsigned i = 0; i < 5; ++i)
        if (cases[i].va == va) return code + 0x100 * (i + 1);
    return nullptr;
}
static void Relative(u32 body, unsigned at, u32 target) {
    unsigned char* const site = Entry(body) + at;
    W(site, 1, U(Entry(target)) - U(site) - 5);
}
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
    std::memcpy(code, combining_fixture::B401020, sizeof combining_fixture::B401020);
    for (const auto& c : cases) std::memcpy(Entry(c.va), c.bytes, c.size);
    W(Entry(0x512990), 4, U(reinterpret_cast<void*>(&Element)));  // push 0x005133F0
    Relative(0x512990, 0x20, 0x401020);
    Relative(0x512a90, 0x03, 0x5133b0);
    // mov eax, fs:[0x2C]  ->  mov eax, &tabla de ranuras sintética.
    unsigned char* const tls = Entry(0x5129d0) + 0x17;
    if (tls[0] != 0x64 || tls[1] != 0xA1) return false;
    tls[0] = 0xB8;
    W(tls, 1, U(slots));
    tls[5] = 0x90;
    return true;
}

static void Setup(const Case& c, u32 seed, u32* a, bool alOnly) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    void** const childTable = reinterpret_cast<void**>(fake);
    void** const allocatorTable = reinterpret_cast<void**>(fake + 0x40);
    childTable[3] = alOnly ? reinterpret_cast<void*>(&AcceptAlOnly) : reinterpret_cast<void*>(&Accept);
    childTable[4] = reinterpret_cast<void*>(&Signature);
    allocatorTable[3] = reinterpret_cast<void*>(&FreeStub);
    slots[0] = fake + 0x100;
    W(fake + 0x100, 8, U(fake + 0x200));
    W(fake + 0x200, 0, U(allocatorTable));
    for (unsigned i = 0; i < 8; ++i) {
        W(R(i), 0, U(childTable));
        W(self, 0x0C + i * 4, U(R(Pick(8))));
    }
    // Slot3 compara el número con signo; los demás recorridos no.
    W(self, 0x2C, c.va == 0x512a00 && !Pick(8) ? 0x80000000u | Random() : Pick(9));
    for (unsigned i = 0; i < 3; ++i) a[i] = Random();
}

static reiv::rage::crmtComposerOptimizedTypes::CombiningFilterDependencies Deps() {
    return { nullptr, BankSlots, 0xEB6F70, 0xEB6F88, 0xD52950, Element };
}
static u32 Ours(u32 va, const u32* a) {
    switch (va) {
    case 0x512990: return U(Filter::Construct(self, Deps()));
    case 0x5129d0: return U(Filter::ScalarDeletingDestructor(self, a[0], Deps()));
    case 0x512a00: return Filter::Slot3(self, a[0], a[1], a[2]);
    case 0x512a90: return Filter::Slot4(self);
    default: return Filter::CrFrameFilters80Slot4(self);
    }
}

// thiscall nativo; devuelve EAX y el desplazamiento de ESP.
static u32 Invoke(void* entry, unsigned count, const u32* a, u32* stack) {
    u32 result, before, after;
    const u32 object = U(self);
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, count
        mov ebx, a
    next:
        test ecx, ecx
        jz ready
        dec ecx
        push dword ptr [ebx + ecx*4]
        jmp next
    ready:
        mov ecx, object
        mov eax, entry
        call eax
        mov result, eax
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    *stack = after - before;
    return result;
}

#ifdef COMBINING_HOOKED
#include "../../../source/hooks/ReplacementsBatch2.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#endif
#ifdef COMBINING_HOOKED
static void* BankMap(std::uint32_t va) {
    if (va == 0x5133F0) return reinterpret_cast<void*>(&Element);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Outcome {
    u32 result;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
};
static unsigned badStack;
static Outcome Run(const Case& c, u32 seed, bool original, bool alOnly) {
    u32 a[3];
    Setup(c, seed, a, alOnly);
    trace.clear();
    Outcome out;
    if (original) {
        u32 stack = 0;
        out.result = Invoke(Entry(c.va), c.arguments, a, &stack);
        // El cuerpo limpia sus argumentos (ret N): ESP vuelve al valor previo a apilarlos.
        if (stack != 0) ++badStack;
    } else {
#ifdef COMBINING_HOOKED
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        if (void* const hooked = reiv::hooks::HookedByVa(c.va)) {
            u32 stack = 0;
            out.result = Invoke(hooked, c.arguments, a, &stack);
            if (stack != 0) ++badStack;
        } else
#endif
        out.result = Ours(c.va, a);
    }
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static unsigned crashes;
static bool Compare(const Case& c, u32 seed) {
    const bool returnsBool = c.va == 0x512a00;
    const u32 mask = returnsBool ? 0xFFu : 0xFFFFFFFFu;
    for (int alOnly = 0; alOnly <= (returnsBool ? 1 : 0); ++alOnly) {
        const Outcome x = Run(c, seed, true, alOnly != 0), y = Run(c, seed, false, alOnly != 0);
        if ((x.result & mask) != (y.result & mask) || x.trace != y.trace || x.memory != y.memory) return false;
    }
    return true;
}
static bool Matches(const Case& c, u32 seed) {
    __try {
        return Compare(c, seed);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        return false;
    }
}

int main(int count, char** arguments) {
    const char* const mode = count > 1 ? arguments[1] : "";
    if (!Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    const unsigned seeds = 4000;
    if (std::strcmp(mode, "--al-only") == 0) {
        unsigned low = 0, high = 0;
        for (u32 seed = 1; seed <= seeds; ++seed) {
            const u32 x = Run(cases[2], seed, true, true).result, y = Run(cases[2], seed, false, true).result;
            low += (x & 0xFF) != (y & 0xFF);
            high += (x >> 8) != (y >> 8);
        }
        std::printf("AL-ONLY Slot3 samples=%u al_differences=%u upper24_differences=%u\n", seeds, low, high);
        return low ? 1 : 0;
    }
    if (std::strcmp(mode, "--mutate") == 0) {
        unsigned detected = 0;
        for (const auto& c : cases) {
            unsigned char* const at = Entry(c.va) + c.mutationAt;
            *at ^= c.mutationXor;
            bool seen = false;
            for (u32 seed = 1; seed <= 200 && !seen; ++seed) seen = !Matches(c, seed);
            *at ^= c.mutationXor;
            detected += seen;
            if (!seen) std::printf("no detectada %s\n", c.name);
        }
        std::printf("%s mutations detected=%u/5 (por excepcion: %u)\n", detected == 5 ? "PASS" : "FAIL", detected, crashes);
        return detected == 5 ? 0 : 1;
    }
    unsigned failures = 0;
    for (const auto& c : cases)
        for (u32 seed = 1; seed <= seeds; ++seed)
            if (!Matches(c, seed)) {
                if (!failures++) std::printf("FAIL %s seed=%u\n", c.name, seed);
            }
    std::printf("%s functions=5 pairs=%u failures=%u bad_stack=%u\n", failures || badStack ? "FAIL" : "PASS", 5 * seeds, failures, badStack);
    return failures || badStack ? 1 : 0;
}
