// Banco aislado de rage::crCreatureComponentExtraDofs: 12 cuerpos originales contra la clase C++
// sobre la misma memoria sintética. Compara EAX, bytes desapilados, traza de llamadas y 64 KB.
// Los locales del llamante que reciben las externas se comparan por contenido. En 0x0059B870, sin
// hijos, EAX es el de entrada (la original no lo calcula) y no se compara. Con --mutate altera un
// byte de cada original y exige ver la diferencia. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "extradofs-fixture.h"
#include "rage/base/src/creature/crCreatureComponentExtraDofs.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
namespace types = reiv::rage::crCreatureComponentExtraDofsTypes;
using Class = types::crCreatureComponentExtraDofs;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x100; }   // objetos miembro
static unsigned char* Block(unsigned i) { return arena + 0x4000 + i * 0x100; } // reservas
static unsigned char* const fake = arena + 0x9000;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 x) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }
static std::vector<u32> trace;
static unsigned blocks;
static bool allocationsMayFail;

static void Record(u32 tag, std::initializer_list<u32> values) {
    trace.push_back(tag);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x14; o += 4) trace.push_back(G32(self, o));
}
// Una llamada puede cambiar el objeto: se ve qué se relee y qué no. Los miembros siguen válidos.
static void Disturb(bool mayClear) {
    if (Pick(3)) return;
    for (unsigned o = 0x0C; o <= 0x10; o += 4)
        if (Pick(2)) W(self, o, mayClear && !Pick(4) ? 0 : U(R(Pick(8))));
}

static u32 __fastcall DeleteStub(void* member, void*, u32 flags) {
    Record(0x100, { U(member), flags });
    Disturb(true);
    return Random();
}
static void __fastcall Slot1Stub(void* object, void*, u32 argument) {
    Record(0x101, { U(object), argument });
    W(object, 8, argument);
}
static void* __fastcall AllocateStub(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Record(0x102, { U(allocator), size, alignment, extra });
    if (allocationsMayFail && !Pick(5)) return nullptr;
    return Block(blocks++);
}
static void __fastcall FreeStub(void* allocator, void*, void* memory) {
    Record(0x103, { U(allocator), U(memory) });
}

// Externas: las mismas funciones C++ sirven de dependencia y de destino de los originales.
static u32 __cdecl Ext524C80(void* reference) {
    Record(0x524C80, { U(reference) });
    W(reference, 0, Random());
    return Random();
}
static void Signature(void* object, u32 other) {
    const u32 choice = Pick(3);
    W(object, 8, choice == 0 ? 0 : choice == 1 ? other : Random());
}
static u32 __cdecl Ext58E1F0(void* const* holder, void* argument, void* filter) {
    Record(0x58E1F0, { U(*holder), U(argument), U(filter) });
    return Random();
}
static u32 __cdecl Ext58CAB0(void* destination, void* source, u32 flag, u32 argument) {
    Record(0x58CAB0, { U(destination), U(source), flag, argument });
    // Solo Initialize (flag 1) sigue leyendo el objeto después.
    if (flag == 1) { Signature(destination, G32(source, 8)); Disturb(false); }
    return Random();
}
static u32 __cdecl Ext592200(void* const* holder, void* source) {
    Record(0x592200, { U(*holder), U(source) });
    Disturb(false);
    return Random();
}
static u32 __cdecl Ext5922D0(void* source, void* const* holder) {
    Record(0x5922D0, { U(source), U(*holder) });
    Disturb(false);
    return Random();
}

// Adaptadores de los registros de las originales (solo en el banco).
static __declspec(naked) void Thunk524C80() {
    __asm {
        push eax
        call Ext524C80
        add esp, 4
        ret
    }
}
static __declspec(naked) void Thunk58E1F0() {
    __asm {
        push edi
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call Ext58E1F0
        add esp, 12
        ret 8
    }
}
static __declspec(naked) void Thunk58CAB0() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push edi
        call Ext58CAB0
        add esp, 16
        ret 12
    }
}
static __declspec(naked) void Thunk592200() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        call Ext592200
        add esp, 8
        ret 4
    }
}
static __declspec(naked) void Thunk5922D0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        call Ext5922D0
        add esp, 8
        ret 4
    }
}

static void* slots[4];
static void* const* BankSlots(void*) { return slots; }

struct Case { u32 va; const char* name; const u8* bytes; unsigned size, arguments; bool callerCleans; unsigned mutationAt; u8 mutationXor; };
#define BODY(va) extradofs_fixture::B##va, sizeof extradofs_fixture::B##va
static const Case cases[] = {
    { 0x59B620, "ScalarDeletingDestructor", BODY(59B620), 1, false, 0x18, 0x02 },
    { 0x59B680, "Create", BODY(59B680), 0, true, 0x2C, 0x01 },
    { 0x59B6D0, "PlacementConstruct", BODY(59B6D0), 2, true, 0x0D, 0x04 },
    { 0x59B700, "Clone", BODY(59B700), 0, false, 0x2A, 0x10 },
    { 0x59B750, "Slot10", BODY(59B750), 0, false, 0x01, 0x01 },
    { 0x59B760, "Initialize", BODY(59B760), 2, false, 0x96, 0x02 },
    { 0x59B870, "Release", BODY(59B870), 0, false, 0x2C, 0x10 },
    { 0x59B8B0, "Slot4", BODY(59B8B0), 2, false, 0x03, 0x1C },
    { 0x59B8E0, "Slot5", BODY(59B8E0), 2, false, 0x02, 0x1C },
    { 0x59B900, "Slot6", BODY(59B900), 2, false, 0x0E, 0x01 },
    { 0x59B920, "Slot7", BODY(59B920), 2, false, 0x02, 0x1C },
    { 0x59B940, "Slot8", BODY(59B940), 0, false, 0x03, 0x1C },
};
static const unsigned count = sizeof cases / sizeof *cases;

static unsigned char* code;
static unsigned char* Entry(unsigned index) { return code + 0x200 * index; }
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x2000);
    const struct { u32 va; void (*thunk)(); } externals[] = {
        { 0x524C80, Thunk524C80 }, { 0x58E1F0, Thunk58E1F0 }, { 0x58CAB0, Thunk58CAB0 },
        { 0x592200, Thunk592200 }, { 0x5922D0, Thunk5922D0 } };
    unsigned calls = 0, tls = 0;
    for (unsigned n = 0; n < count; ++n) {
        const Case& c = cases[n];
        unsigned char* const body = Entry(n);
        std::memcpy(body, c.bytes, c.size);
        for (unsigned i = 0; i + 5 <= c.size; ++i) {
            if (c.bytes[i] == 0xE8 || c.bytes[i] == 0xE9) {
                const u32 target = c.va + i + 5 + G32(c.bytes, i + 1);
                for (const auto& e : externals)
                    if (e.va == target) { W(body, i + 1, U(reinterpret_cast<void*>(e.thunk)) - U(body + i) - 5); ++calls; }
            }
            // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
            if (c.bytes[i] == 0x64 && c.bytes[i + 1] == 0xA1 && G32(c.bytes, i + 2) == 0x2C) {
                body[i] = 0xB8; W(body, i + 1, U(slots)); body[i + 5] = 0x90; ++tls;
            } else if (i + 7 <= c.size && c.bytes[i] == 0x64 && c.bytes[i + 1] == 0x8B && (c.bytes[i + 2] & 0xC7) == 0x05
                       && G32(c.bytes, i + 3) == 0x2C) {
                body[i] = static_cast<u8>(0xB8 + ((c.bytes[i + 2] >> 3) & 7)); W(body, i + 1, U(slots));
                body[i + 5] = body[i + 6] = 0x90; ++tls;
            }
        }
    }
    // Llamadas: Create 2, PlacementConstruct 2, Initialize 6, Slot4..8 1+1+1+1+2. TLS: 1+1+1+2.
    if (calls != 16 || tls != 5) { std::printf("parches calls=%u tls=%u\n", calls, tls); return false; }
    return true;
}

static void Setup(const Case& c, u32 seed, u32* a) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    void** const memberTable = reinterpret_cast<void**>(fake);
    void** const allocatorTable = reinterpret_cast<void**>(fake + 0x40);
    void** const selfTable = reinterpret_cast<void**>(fake + 0x60);
    memberTable[0] = reinterpret_cast<void*>(&DeleteStub);
    selfTable[1] = reinterpret_cast<void*>(&Slot1Stub);
    allocatorTable[2] = reinterpret_cast<void*>(&AllocateStub);
    allocatorTable[3] = reinterpret_cast<void*>(&FreeStub);
    slots[0] = fake + 0x100;
    W(fake + 0x100, 8, U(fake + 0x200));
    W(fake + 0x200, 0, U(allocatorTable));
    for (unsigned i = 0; i < 8; ++i) {
        W(R(i), 0, U(memberTable));
        W(R(i), 8, Pick(3));
    }
    W(self, 0, U(selfTable));
    const bool mayBeNull = c.va == 0x59B620 || c.va == 0x59B870;
    for (unsigned o = 0x0C; o <= 0x10; o += 4) W(self, o, mayBeNull && !Pick(3) ? 0 : U(R(Pick(8))));
    for (unsigned i = 0; i < 3; ++i) a[i] = Random();
    if (c.va == 0x59B6D0) a[1] = Pick(5) ? U(self) : 0;
    if (c.va == 0x59B760) a[1] = Pick(3) ? U(R(Pick(8))) : 0;
    blocks = 0;
    // Con origen, Initialize lee el objeto recién creado: la original no admite que falte.
    allocationsMayFail = c.va == 0x59B680 || c.va == 0x59B700 || (c.va == 0x59B760 && a[1] == 0);
}

static types::ExtraDofsDependencies Deps() {
    return { nullptr, BankSlots, 0xEB9550, 0xEB94EC, 0xEB94D4, 0x1089FBC,
             Ext524C80, Ext58E1F0, Ext58CAB0, Ext592200, Ext5922D0 };
}
static u32 Ours(u32 va, const u32* a) {
    const auto deps = Deps();
    switch (va) {
    case 0x59B620: return U(Class::ScalarDeletingDestructor(self, a[0], deps));
    case 0x59B680: return U(Class::Create(deps));
    case 0x59B6D0: return Class::PlacementConstruct(P(a[1]), deps);
    case 0x59B700: return U(Class::Clone(self, deps));
    case 0x59B750: return Class::Slot10(deps);
    case 0x59B760: return Class::Initialize(self, a[0], P(a[1]), deps);
    case 0x59B870: return Class::Release(self);
    case 0x59B8B0: return Class::Slot4(self, P(a[0]), P(a[1]), deps);
    case 0x59B8E0: return Class::Slot5(self, P(a[0]), P(a[1]), deps);
    case 0x59B900: return Class::Slot6(self, P(a[0]), a[1], deps);
    case 0x59B920: return Class::Slot7(self, P(a[0]), P(a[1]), deps);
    default: return Class::Slot8(self, deps);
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

#ifdef EXTRADOFS_HOOKED
#include "../../../source/hooks/ReplacementsBatch3.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x524C80) return Thunk524C80;
    if (va == 0x58E1F0) return Thunk58E1F0;
    if (va == 0x58CAB0) return Thunk58CAB0;
    if (va == 0x592200) return Thunk592200;
    if (va == 0x5922D0) return Thunk5922D0;
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Outcome {
    u32 result;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
};
static unsigned badStack;
static Outcome Run(unsigned index, u32 seed, bool original) {
    const Case& c = cases[index];
    u32 a[3];
    Setup(c, seed, a);
    const bool noResult = c.va == 0x59B870 && G32(self, 0x0C) == 0 && G32(self, 0x10) == 0;
    trace.clear();
    Outcome out;
    void* entry = original ? Entry(index) : nullptr;
#ifdef EXTRADOFS_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        void* const hook = reiv::hooks::HookedByVa(c.va);
        entry = hook;
    }
#endif
    if (entry) {
        u32 stack = 0;
        out.result = Invoke(entry, c.arguments, a, &stack);
        // ret N devuelve ESP al valor previo; en cdecl quedan los argumentos apilados.
        if (stack != (c.callerCleans ? 0u - 4u * c.arguments : 0u)) ++badStack;
    } else {
        out.result = Ours(c.va, a);
    }
    if (noResult) out.result = 0;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static unsigned crashes;
static bool Compare(unsigned index, u32 seed) {
    const Outcome x = Run(index, seed, true), y = Run(index, seed, false);
    return x.result == y.result && x.trace == y.trace && x.memory == y.memory;
}
static bool Matches(unsigned index, u32 seed) {
    __try {
        return Compare(index, seed);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        return false;
    }
}

int main(int argc, char** argv) {
    if (!Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    const unsigned seeds = 4000;
    if (argc > 1 && std::strcmp(argv[1], "--mutate") == 0) {
        unsigned detected = 0;
        for (unsigned n = 0; n < count; ++n) {
            unsigned char* const at = Entry(n) + cases[n].mutationAt;
            *at ^= cases[n].mutationXor;
            bool seen = false;
            for (u32 seed = 1; seed <= 200 && !seen; ++seed) seen = !Matches(n, seed);
            *at ^= cases[n].mutationXor;
            detected += seen;
            if (!seen) std::printf("no detectada %s\n", cases[n].name);
        }
        std::printf("%s mutations detected=%u/%u (por excepcion: %u)\n", detected == count ? "PASS" : "FAIL", detected, count, crashes);
        return detected == count ? 0 : 1;
    }
    unsigned failures = 0;
    for (unsigned n = 0; n < count; ++n)
        for (u32 seed = 1; seed <= seeds; ++seed)
            if (!Matches(n, seed)) {
                if (!failures++) std::printf("FAIL %s seed=%u\n", cases[n].name, seed);
            }
    std::printf("%s functions=%u pairs=%u failures=%u bad_stack=%u\n", failures || badStack ? "FAIL" : "PASS", count, count * seeds, failures, badStack);
    return failures || badStack ? 1 : 0;
}
