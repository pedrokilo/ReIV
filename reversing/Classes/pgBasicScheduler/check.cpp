// Banco aislado de rage::pgBasicScheduler: cuerpos originales contra la clase C++ sobre la misma memoria
// sintética. Las retrollamadas, la ranura 4 que llama la 5, 0x005C9930, el asignador, TLS, el global y la
// constante son sustitutos. Compara EAX completo, bytes desapilados, traza y 64 KB (en la ranura 8 no se
// compara EAX: es void). Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/paging/pgBasicScheduler.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::pgBasicScheduler;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* const fake = arena + 0x9000;
static unsigned char* Request(unsigned i) { return arena + 0x3000 + i * 0x20; }
static unsigned char* Handle(unsigned i) { return arena + 0x4000 + i * 0x700; }

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static unsigned freed, callbacks, virtuals, issued;  // cobertura

static void** AllocatorTable() { return reinterpret_cast<void**>(fake); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x80); }
static unsigned char* Tls() { return fake + 0x100; }
static u32* Global() { return reinterpret_cast<u32*>(fake + 0x200); }
static float* Constant() { return reinterpret_cast<float*>(fake + 0x204); }
static void** OwnTable() { return reinterpret_cast<void**>(fake + 0x300); }
static unsigned char* Allocator() { return fake + 0x400; }
static void* const* BankSlots(void*) { return Slots(); }

static u32 AnyRequest() { return U(Request(Pick(4))); }
static u32 Priority() {
    static const u32 values[] = { 0, 0x80000000, 0x3f800000, 0xbf800000, 0x40a00000, 0x7f800000, 0x7fc00000, 0x7f7fffff };
    return values[Pick(8)];
}
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x2C; o += 4) trace.push_back(G32(self, o));
    trace.push_back(G32(self, 0xC30));
    trace.push_back(G32(self, 0xC34));
    for (unsigned i = 0; i < 4; ++i) trace.push_back(G32(Request(i), 8));
}
static u32 __cdecl CallbackA(u32 request, u32 buffer, u32 argument);
static u32 __cdecl CallbackB(u32 request, u32 buffer, u32 argument);
static u32 AnyCallback() { return Pick(2) ? U(reinterpret_cast<void*>(&CallbackA)) : U(reinterpret_cast<void*>(&CallbackB)); }
// Cambia campos durante una llamada para obligar a leerlos cuando los lee el original.
static void Disturb() {
    if (Pick(2)) return;
    switch (Pick(5)) {
    case 0: W(self, 4, Pick(3) ? AnyRequest() : 0); break;
    case 1: W(self, 0x0C, Pick(3) ? AnyRequest() : 0); break;
    case 2: W(self, 0x14, AnyCallback()); break;
    case 3: W(self, 0xC30, Pick(2)); break;
    case 4: W(AllocatorTable(), 0x80, Random()); break;
    }
}
static u32 __cdecl CallbackA(u32 request, u32 buffer, u32 argument) {
    Log(0xCA, { request, buffer, argument });
    ++callbacks;
    Disturb();
    return Random();
}
static u32 __cdecl CallbackB(u32 request, u32 buffer, u32 argument) {
    Log(0xCB, { request, buffer, argument });
    ++callbacks;
    Disturb();
    return Random();
}
static u32 __fastcall Issue4(void* object, void*, u32 request) {
    Log(0x44, { U(object), request });
    ++virtuals;
    Disturb();
    return Pick(2) ? Random() : Random() & 0xFFFFFF00u;
}
static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory) });
    ++freed;
    return Random();
}
static u32 Issue(void* request, void* buffer) {
    Log(0x5c9930, { U(request), U(buffer) });
    ++issued;
    Disturb();
    return Pick(3) ? Random() : 0;
}
static u32 __cdecl IssueFromOriginal(u32 request, u32 buffer) { return Issue(reinterpret_cast<void*>(request), reinterpret_cast<void*>(buffer)); }
// El original pasa la petición en EAX y el búfer en EDI.
static __declspec(naked) void IssueThunk() {
    __asm {
        push edi
        push eax
        call IssueFromOriginal
        add esp, 8
        ret
    }
}

static unsigned char* code;
static unsigned char* Entry(u32 va) { return code + (va - 0x5c95c0); }
static bool Load() {
    using namespace basic_scheduler_fixture;
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
#define COPY(va) std::memcpy(Entry(0x##va), B##va, sizeof B##va)
    COPY(5C95C0); COPY(5C9600); COPY(5C9680); COPY(5C96A0); COPY(5C96D0); COPY(5C9700); COPY(5C9720); COPY(5C97C0); COPY(5C9830);
    // Direcciones absolutas: global, constante y la llamada a 0x005C9930.
    static const u32 globals[] = { 0x5c95c5, 0x5c95d3 }, constants[] = { 0x5c96ad, 0x5c97a2 };
    for (u32 at : globals) { if (G32(Entry(at)) != 0x18A860C) return false; W(Entry(at), 0, U(Global())); }
    for (u32 at : constants) { if (G32(Entry(at)) != 0xEBDECC) return false; W(Entry(at), 0, U(Constant())); }
    if (*Entry(0x5c980a) != 0xE8) return false;
    W(Entry(0x5c980a), 1, U(reinterpret_cast<void*>(&IssueThunk)) - U(Entry(0x5c980a)) - 5);
    // mov eax, fs:[0x2C]  ->  mov eax, &tabla sintética
    static const u8 tls[] = { 0x64, 0xa1, 0x2c, 0, 0, 0 };
    unsigned char* const at = Entry(0x5c95e2);
    if (std::memcmp(at, tls, 6)) return false;
    at[0] = 0x90; at[1] = 0xB8; W(at, 2, U(Slots()));
    return true;
}

static reiv::rage::pgBasicSchedulerDependencies Deps() {
    return { nullptr, BankSlots, 0xEBA17C, Global(), Constant(), Issue };
}

struct Case { u32 va; const char* name; unsigned arguments; unsigned mutationAt; u8 mutationXor; bool result; };
static const Case cases[] = {
    { 0x5c95c0, "DeletingDestructor", 1, 0x1F, 0x03, true },  // bit de liberación
    { 0x5c9600, "Slot1", 6, 0x0A, 0x10, true },               // máscara de estado
    { 0x5c96a0, "Slot2", 4, 0x1D, 0x04, true },               // campo puesto a cero
    { 0x5c9680, "Slot3", 1, 0x12, 0x04, true },               // campo destino
    { 0x5c97c0, "Slot4", 1, 0x55, 0x03, true },               // alternancia de búfer
    { 0x5c9720, "Slot5", 0, 0x7A, 0x30, true },               // bit de estado puesto
    { 0x5c96d0, "Slot6", 0, 0x22, 0x10, true },               // bits borrados
    { 0x5c9700, "Slot7", 0, 0x19, 0x03, true },               // valor devuelto
    { 0x5c9830, "Slot8", 1, 0x15, 0x04, false },              // campo comparado/borrado
};

static void Setup(const Case& c, u32 seed, u32* args) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    AllocatorTable()[3] = reinterpret_cast<void*>(&Free);
    OwnTable()[4] = reinterpret_cast<void*>(&Issue4);
    W(Allocator(), 0, U(AllocatorTable()));
    Slots()[0] = Tls();
    W(Tls(), 8, U(Allocator()));
    *Global() = Pick(2) ? U(self) : Random();
    W(Constant(), 0, Priority());
    for (unsigned i = 0; i < 4; ++i) {
        W(Request(i), 4, Pick(4) ? Random() : 0xFFFFFFFF);
        W(Request(i), 8, (Random() & 0xCFFFFFFF) | (Pick(4) << 28));
    }
    W(self, 0, U(OwnTable()));
    const u32 handle = Pick(2) ? U(Handle(Pick(2))) : 0;
    W(self, 4, handle && c.va == 0x5c96d0 ? AnyRequest() : Pick(2) ? AnyRequest() : 0);
    W(self, 8, Priority());
    for (unsigned field : { 0x0Cu, 0x10u }) W(self, field, Pick(2) ? AnyRequest() : 0);
    W(self, 0x14, c.va == 0x5c9680 && Pick(2) ? 0 : AnyCallback());
    W(self, 0x18, AnyCallback());
    W(self, 0xC30, Pick(2));
    W(self, 0xC34, handle);
    for (unsigned i = 0; i < 6; ++i) args[i] = Random();
    if (c.va == 0x5c9600) {
        args[0] = AnyRequest();
        args[1] = Priority();
        args[2] = Pick(4) ? AnyCallback() : 0;
    } else if (c.va == 0x5c97c0) {
        args[0] = AnyRequest();
    } else if (c.va != 0x5c95c0 && Pick(4)) {
        args[0] = Pick(4) ? G32(self, Pick(3) == 0 ? 4 : Pick(2) ? 0x0C : 0x10) : AnyRequest();
    }
}

static u32 Ours(u32 va, const u32* a) {
    const auto deps = Deps();
    float priority;
    std::memcpy(&priority, &a[1], 4);
    switch (va) {
    case 0x5c95c0: return U(Class::DeletingDestructor(self, a[0], deps));
    case 0x5c9600: return Class::Slot1(self, reinterpret_cast<void*>(a[0]), priority, a[2], a[3], a[4], a[5]);
    case 0x5c96a0: return Class::Slot2(self, a[0], deps);
    case 0x5c9680: return Class::Slot3(self);
    case 0x5c97c0: return Class::Slot4(self, reinterpret_cast<void*>(a[0]), deps);
    case 0x5c9720: return Class::Slot5(self, deps);
    case 0x5c96d0: return Class::Slot6(self);
    case 0x5c9700: return Class::Slot7(self);
    case 0x5c9830: Class::Slot8(self, a[0]); return 0;
    }
    return 0;
}

// thiscall con `total` argumentos de pila; devuelve EAX y los bytes desapilados.
static u32 Invoke(void* entry, unsigned total, const u32* args, u32 eaxValue, u32* popped) {
    const u32 object = U(self);
    u32 result, before, after;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, total
        mov edx, args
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

#ifdef SCHEDULER_HOOKED
#include "../../../source/hooks/ReplacementsBatch8.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x18A860C) return Global();
    if (va == 0xEBDECC) return Constant();
    if (va == 0x5C9930) return reinterpret_cast<void*>(&IssueThunk);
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
    u32 args[6];
    Setup(c, seed, args);
    trace.clear();
    Outcome out;
    u32 popped = c.arguments * 4;
    void* entry = original ? static_cast<void*>(Entry(c.va)) : nullptr;
#ifdef SCHEDULER_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(static_cast<unsigned char*>(entry), c.arguments, args, seed * 7919u, &popped) : Ours(c.va, args);
    if (!c.result) out.result = 0;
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
        std::printf("%u/%u casos iguales, 4000 semillas cada uno; liberaciones %u, retrollamadas %u, ranura 4 %u, emisiones %u\n",
                    total - failures, total, freed / 2, callbacks / 2, virtuals / 2, issued / 2);
    return failures ? 1 : 0;
}
