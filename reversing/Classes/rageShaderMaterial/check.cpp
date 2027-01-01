// Banco aislado de rage::rageShaderMaterial: cuerpos originales contra la clase C++ sobre la misma
// memoria sintética. El copiador de cadenas, los destructores virtuales, el asignador, TLS y el global de
// la ranura 1 son sustitutos; 0x00650EE0 se ejecuta desde su propia copia. Compara EAX completo, bytes desapilados, traza y 64 KB.
// Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/base/src/shaderMaterial/rageShaderMaterial.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::rageShaderMaterial;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x100; }
static unsigned char* const fake = arena + 0x9000;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W2(void* p, unsigned o, std::uint16_t x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 2); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static unsigned freed, children, copies;  // cobertura

static void** AllocatorTable() { return reinterpret_cast<void**>(fake); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x80); }
static unsigned char* Tls() { return fake + 0x100; }
static u32* Global() { return reinterpret_cast<u32*>(fake + 0x200); }
static void** ChildTable() { return reinterpret_cast<void**>(fake + 0x300); }
static void* const* BankSlots(void*) { return Slots(); }

static u32 Memory() { return Pick(3) ? U(R(10 + Pick(30))) : 0; }
static u32 Child() { return Pick(3) ? U(R(60 + Pick(8))) : 0; }
static u32 Array() { return U(R(70 + Pick(4))); }
// Registra la llamada con el objeto y los arrays tal como están en ese momento.
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x48; o += 4) trace.push_back(G32(self, o));
    for (unsigned i = 70; i < 74; ++i)
        for (unsigned o = 0; o < 16; o += 4) trace.push_back(G32(R(i), o));
}
// Cambia campos tras una llamada para obligar a leerlos cuando los lee el original. Los arrays no nulos
// solo se sustituyen por otros válidos y las cuentas solo cambian si su array existe.
static void Disturb() {
    if (Pick(3)) return;
    static const unsigned memory[] = { 0x10, 0x14, 0x20, 0x24, 0x2C, 0x34 };
    switch (Pick(6)) {
    case 0: case 1: W(self, memory[Pick(6)], Memory()); break;
    case 2: W(self, 0x1C, Child()); break;
    case 3: {
        const unsigned array = Pick(2) ? 0x38 : 0x40;
        if (G32(self, array)) { W(self, array, Array()); W2(self, array + 4, static_cast<std::uint16_t>(Pick(5))); }
        break;
    }
    case 4: W2(self, Pick(2) ? 0x32 : Pick(2) ? 0x3E : 0x46, static_cast<std::uint16_t>(Pick(2))); break;
    case 5: W(Tls(), 8, U(R(50 + Pick(2)))); break;
    }
}
static u32 __fastcall Free(void* allocator, void*, void* memory) {
    Log(0xA3, { U(allocator), U(memory) });
    ++freed;
    Disturb();
    return Random();
}
static u32 __fastcall DeleteChild(void* child, void*, u32 flags) {
    Log(0xD0, { U(child), flags });
    ++children;
    Disturb();
    return Random();
}
static u32 __cdecl Duplicate(const char* text) {
    Log(0x51F940, { U(text) });
    ++copies;
    Disturb();
    return Memory();
}

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    switch (va) {
    case 0x650490: return code;
    case 0x6504a0: return code + 0x40;
    case 0x6508f0: return code + 0x100;
    case 0x650ee0: return code + 0x300;
    case 0x6509b7: return code + 0x600;  // copia de 0x006508F0 sin la llamada a 0x00650EE0
    }
    return nullptr;
}
static void Relative(unsigned char* at, const void* target) { W(at, 1, U(target) - U(at) - 5); }
// mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética. Devuelve cuántas sustituye.
static unsigned PatchTls(unsigned char* body, unsigned size) {
    static const u8 viaEcx[] = { 0x64, 0x8b, 0x0d, 0x2c, 0, 0, 0 };
    static const u8 viaEax[] = { 0x64, 0xa1, 0x2c, 0, 0, 0 };
    unsigned count = 0;
    for (unsigned i = 0; i + 6 <= size; ++i) {
        unsigned char* const at = body + i;
        unsigned length = 0;
        u8 mov = 0;
        if (i + 7 <= size && !std::memcmp(at, viaEcx, 7)) { length = 7; mov = 0xB9; }
        else if (!std::memcmp(at, viaEax, 6)) { length = 6; mov = 0xB8; }
        if (!length) continue;
        std::memset(at, 0x90, length);
        at[0] = mov;
        W(at, 1, U(Slots()));
        ++count;
    }
    return count;
}
static bool Load() {
    using namespace shader_material_fixture;
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
    std::memcpy(Entry(0x650490), B650490, sizeof B650490);
    std::memcpy(Entry(0x6504a0), B6504A0, sizeof B6504A0);
    std::memcpy(Entry(0x6508f0), B6508F0, sizeof B6508F0);
    std::memcpy(Entry(0x650ee0), B650EE0, sizeof B650EE0);
    std::memcpy(Entry(0x6509b7), B6508F0, sizeof B6508F0);
    W(Entry(0x650490), 1, U(Global()));  // mov eax, [0x018A8744]
    Relative(Entry(0x6504a0) + 0x03, Entry(0x6508f0));
    Relative(Entry(0x6508f0) + 0x09, Entry(0x650ee0));
    std::memset(Entry(0x6509b7) + 0x09, 0x90, 5);
    Relative(Entry(0x650ee0) + 0x5D, reinterpret_cast<void*>(&Duplicate));
    Relative(Entry(0x650ee0) + 0x8A, reinterpret_cast<void*>(&Duplicate));
    return PatchTls(Entry(0x6504a0), sizeof B6504A0) == 1 && PatchTls(Entry(0x6508f0), sizeof B6508F0) == 6
        && PatchTls(Entry(0x6509b7), sizeof B6508F0) == 6 && PatchTls(Entry(0x650ee0), sizeof B650EE0) == 7;
}

static reiv::rage::rageShaderMaterialDependencies Deps() {
    return { nullptr, BankSlots, 0xEBB514, Global(), Duplicate,
             reinterpret_cast<const char*>(0xE051E8), reinterpret_cast<const char*>(0xE051F8) };
}

struct Case { u32 va; const char* name; unsigned arguments; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0x6508f0, "Destruct", 0, 0x05, 0x04 },             // vtable escrita
    { 0x6504a0, "DeletingDestructor", 1, 0x0C, 0x03 },   // bit de liberación
    { 0x650490, "Slot1", 0, 0x01, 0x04 },                // dirección del global
    { 0x650ee0, "Reset", 0, 0x59, 0x04 },                // primera cadena
    { 0x6509b7, "ReleaseBuffers", 0, 0x54, 0x04 },       // campo 0x34
};

static u32 Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    AllocatorTable()[3] = reinterpret_cast<void*>(&Free);
    ChildTable()[0] = reinterpret_cast<void*>(&DeleteChild);
    for (unsigned i = 50; i < 52; ++i) W(R(i), 0, U(AllocatorTable()));
    for (unsigned i = 60; i < 68; ++i) W(R(i), 0, U(ChildTable()));
    for (unsigned i = 70; i < 74; ++i)
        for (unsigned o = 0; o < 16; o += 4) W(R(i), o, Child());
    Slots()[0] = Tls();
    W(Tls(), 8, U(R(50)));
    for (unsigned field : { 0x10u, 0x14u, 0x20u, 0x24u, 0x2Cu, 0x34u }) W(self, field, Memory());
    W(self, 0x1C, Child());
    for (unsigned array : { 0x38u, 0x40u }) {
        const bool present = Pick(4) != 0;
        W(self, array, present ? Array() : 0);
        W2(self, array + 4, static_cast<std::uint16_t>(present ? Pick(5) : 0));
        W2(self, array + 6, static_cast<std::uint16_t>(Pick(2)));
    }
    W2(self, 0x32, static_cast<std::uint16_t>(Pick(2)));
    return Random();  // flags
}

static u32 Ours(u32 va, u32 argument) {
    switch (va) {
    case 0x6508f0: return Class::Destruct(self, Deps());
    case 0x6504a0: return U(Class::DeletingDestructor(self, argument, Deps()));
    case 0x650490: return Class::Slot1(Deps());
    case 0x650ee0: return Class::Reset(self, Deps());
    case 0x6509b7: W(self, 0, 0xEBB514); return Class::ReleaseBuffers(self, Deps());
    }
    return 0;
}

// Llama al original con el objeto en ECX y en ESI (0x00650EE0 lo recibe en ESI); devuelve EAX y los
// bytes desapilados.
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
        mov esi, object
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

#ifdef SHADERMATERIAL_HOOKED
#include "../../../source/hooks/ReplacementsBatch6.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x18A8744) return Global();
    if (va == 0x51F940) return reinterpret_cast<void*>(&Duplicate);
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
#ifdef SHADERMATERIAL_HOOKED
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
        std::printf("%u/%u casos iguales, 4000 semillas cada uno; liberaciones %u, destructores virtuales %u, copias %u\n",
                    total - failures, total, freed / 2, children / 2, copies / 2);
    return failures ? 1 : 0;
}
