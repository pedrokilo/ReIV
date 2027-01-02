// Banco aislado de rage::rageShaderMaterialUserData: cuerpos originales contra la clase C++ sobre la
// misma memoria sintética. 0x006703C0, los dos destructores de subobjetos, el asignador, TLS y el
// global de la ranura 1 son sustitutos. Compara EAX completo, bytes desapilados, traza y 64 KB.
// Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/shaderMaterial/rageShaderMaterialUserData.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::rageShaderMaterialUserData;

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
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
static unsigned freed, members;  // cobertura

static void** AllocatorTable() { return reinterpret_cast<void**>(fake); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x80); }
static unsigned char* Tls() { return fake + 0x100; }
static u32* Global() { return reinterpret_cast<u32*>(fake + 0x200); }
static void* const* BankSlots(void*) { return Slots(); }

// Campos que lee el destructor; cambiarlos tras una llamada obliga a leerlos cuando los lee el original.
static u32 FieldValue() { return Pick(3) ? U(R(10 + Pick(30))) : 0; }
static void W16(void* p, unsigned o, u32 x) { const std::uint16_t v = static_cast<std::uint16_t>(x); std::memcpy(static_cast<unsigned char*>(p) + o, &v, 2); }
// Incluye valores con solo el byte alto para distinguir una lectura de 16 bits de una de 8.
static u32 WordValue() { switch (Pick(4)) { case 0: return 0; case 1: return 1; case 2: return 0x100; } return Random() & 0xFFFF; }
static void Disturb() {
    if (Pick(3)) return;
    static const unsigned fields[] = { 4, 0x0C, 0x14 };
    W(self, fields[Pick(3)], FieldValue());
    if (!Pick(3)) W16(self, Pick(2) ? 0x12 : 0x1A, WordValue());
    if (!Pick(3)) W(Tls(), 8, U(R(50 + Pick(2))));
}
static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory), G32(self) });
    ++freed;
    Disturb();
    return Random();
}
static void Member(u32 id, void* member) {
    Log(id, { U(member), G32(self), G32(self, 4), G32(self, 0x0C), G32(self, 0x10), G32(self, 0x14), G32(self, 0x18) });
    ++members;
    Disturb();
}
static void __cdecl Record6703C0(void* object) { Member(0x6703C0, object); }
// 0x006703C0 recibe el objeto en ESI.
static __declspec(naked) void Original6703C0() {
    __asm {
        push esi
        call Record6703C0
        add esp, 4
        ret
    }
}
static void Call6703C0(void*, void* object) { Record6703C0(object); }
static void __fastcall Destroy670C10(void* member, void*) { Member(0x670C10, member); }
static u32 __fastcall Destroy66F9E0(void* member, void*) { Member(0x66F9E0, member); return Random(); }

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    switch (va) {
    case 0x670140: return code;
    case 0x670310: return code + 0x40;
    case 0x670340: return code + 0x100;
    }
    return nullptr;
}
static void Relative(unsigned char* at, const void* target) { W(at, 1, U(target) - U(at) - 5); }
static bool Load() {
    using namespace material_userdata_fixture;
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
    std::memcpy(Entry(0x670140), B670140, sizeof B670140);
    std::memcpy(Entry(0x670310), B670310, sizeof B670310);
    std::memcpy(Entry(0x670340), B670340, sizeof B670340);
    W(Entry(0x670140), 1, U(Global()));  // mov eax, [0x018A8794]
    Relative(Entry(0x670310) + 0x03, Entry(0x670340));
    Relative(Entry(0x670340) + 0x09, reinterpret_cast<void*>(&Original6703C0));
    Relative(Entry(0x670340) + 0x11, reinterpret_cast<void*>(&Destroy670C10));
    Relative(Entry(0x670340) + 0x19, reinterpret_cast<void*>(&Destroy66F9E0));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    struct Read { u32 body; unsigned offset, size; };
    for (const Read& r : { Read{0x670310, 0x13, 6}, Read{0x670340, 0x2C, 7}, Read{0x670340, 0x4E, 7},
                           Read{0x670340, 0x69, 7} }) {
        unsigned char* const at = Entry(r.body) + r.offset;
        if (at[0] != 0x64) return false;
        const u8 mov = r.size == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, r.size);
        at[0] = mov;
        W(at, 1, U(Slots()));
    }
    return true;
}

static reiv::rage::rageShaderMaterialUserDataDependencies Deps() {
    return { nullptr, BankSlots, 0xEBB968, Global(), Call6703C0, Destroy670C10, Destroy66F9E0 };
}

#ifdef USERDATA_HOOKED
#include "../../../source/hooks/ReplacementsBatch5.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x6703C0) return reinterpret_cast<void*>(&Original6703C0);
    if (va == 0x18A8794) return Global();
    if (va == 0x670C10) return reinterpret_cast<void*>(&Destroy670C10);
    if (va == 0x66F9E0) return reinterpret_cast<void*>(&Destroy66F9E0);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Case { u32 va; const char* name; unsigned arguments; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x670340, "Destruct", 0, 0x21, 0x02 },             // palabra que guarda field_14
    { 0x670310, "DeletingDestructor", 1, 0x0C, 0x03 },   // bit de liberación
    { 0x670140, "Slot1", 0, 0x01, 0x04 },                // dirección del global
};

static u32 Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    AllocatorTable()[3] = reinterpret_cast<void*>(&Free);
    for (unsigned i = 50; i < 52; ++i) W(R(i), 0, U(AllocatorTable()));
    Slots()[0] = Tls();
    W(Tls(), 8, U(R(50)));
    for (unsigned field : { 4u, 0x0Cu, 0x14u }) W(self, field, FieldValue());
    W16(self, 0x12, WordValue());
    W16(self, 0x1A, WordValue());
    return Random();  // flags
}

static u32 Ours(u32 va, u32 argument) {
    switch (va) {
    case 0x670340: return Class::Destruct(self, Deps());
    case 0x670310: return U(Class::DeletingDestructor(self, argument, Deps()));
    case 0x670140: return Class::Slot1(Deps());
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
#ifdef USERDATA_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(entry, c.arguments, argument, seed * 7919u, &popped) : Ours(c.va, argument);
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
        std::printf("%u/%u funciones iguales, 4000 semillas cada una; liberaciones %u, subobjetos %u\n",
                    total - failures, total, freed / 2, members / 2);
    return failures ? 1 : 0;
}
