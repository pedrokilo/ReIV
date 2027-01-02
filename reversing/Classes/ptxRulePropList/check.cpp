// Banco aislado de rage::ptxRulePropList: cuerpos originales contra source/ sobre memoria sintética.
// Externos: stubs que anotan argumentos (los locales del llamante por contenido) y un resumen de la
// memoria, y la modifican para ver orden y relecturas. Las convenciones por registro se adaptan con
// pasarelas de código máquina. Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "rage/suite/src/rmptfx/ptxRulePropList.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::ptxRulePropList;

static unsigned char arena[0x1000];
static unsigned char* const self = arena + 0x100;  // 0x31C bytes
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }

static std::vector<u32> trace;
static void Log(u32 id, std::initializer_list<u32> values) {
    u32 hash = 2166136261u;
    for (unsigned char b : arena) hash = (hash ^ b) * 16777619u;
    trace.push_back(id);
    trace.insert(trace.end(), values);
    trace.push_back(hash);
}
// Escritura aleatoria en campos que el original podría releer.
static void Touch() {
    if (Random() & 1) Put32(self + 4, Random());
    if (!(Random() % 3)) { const std::uint16_t v = (Random() & 1) ? static_cast<std::uint16_t>(Random()) : 0; std::memcpy(self + 0x0A, &v, 2); }
    Put32(self + 0x10 + (Random() % 15) * 0x34 + 0x20, Random());
}

static void __cdecl MemberConstruct(u8* member) { Log(0x55CCF0, { U(member) }); Put32(member, Random()); Touch(); }
static void __cdecl MemberDestruct(u8* member) { Log(0x5802A0, { U(member) }); Put32(member, Random()); Touch(); }
static void __cdecl ArrayDestruct(u32 capacity, void* elements) { Log(0x566A00, { capacity, U(elements) }); Touch(); }
static void __cdecl ArrayPlace(void* array, void* resource) { Log(0x585000, { U(array), U(resource) }); Touch(); }
static void __cdecl MemberPlace(void* resource, u8* member) { Log(0x584610, { U(resource), U(member) }); Touch(); }
static void __cdecl Find(void* owner, u8* member) {
    Log(0x584880, { U(owner), U(member) });
    const std::uint16_t count = (Random() & 1) ? static_cast<std::uint16_t>(Random() | 1) : 0;
    std::memcpy(member + 0x1C, &count, 2);
    Touch();
}
static void __cdecl AddEntry(void* member, u32 key, const u32* value) {
    Log(0x5803B0, { U(member), key, value[0], value[1], value[2], value[3] });
    Touch();
}
static void __fastcall Release(void* allocator, void*, void* memory) { Log(0xA3, { U(allocator), U(memory) }); Touch(); }

static void* allocatorVtable[4] = { nullptr, nullptr, nullptr, reinterpret_cast<void*>(Release) };
static void* allocator[1] = { allocatorVtable };
static u32 block[3];
static void* slots[1] = { block };
static void* const* slotsPointer = slots;  // sustituye a fs:[0x2C]
static void* const* Slots(void*) { return slots; }
static u32 globals[2];                     // 0x018A8570 y su vecino
static const float one = 1.0f;             // 0x00E93650

static unsigned char* code;
static unsigned char* Entry(u32 va) {
    unsigned at = 0;
    for (const auto& b : fixture::Bodies) {
        if (b.va == va) return code + at;
        at += (b.size + 31) & ~15u;
    }
    return nullptr;
}
static unsigned char* thunk;
static void* Thunk(std::initializer_list<int> before, const void* target, std::initializer_list<int> after) {
    unsigned char* const start = thunk;
    for (int b : before) *thunk++ = static_cast<u8>(b);
    *thunk = 0xE8; Put32(thunk + 1, U(target) - U(thunk) - 5); thunk += 5;
    for (int b : after) *thunk++ = static_cast<u8>(b);
    thunk = start + ((thunk - start + 15) & ~15);
    return start;
}
// (función, ECX, ESI, EDI, EAX, EBX, argumento de pila) -> EAX
using Invoker = u32(__cdecl*)(const void*, u32, u32, u32, u32, u32, u32);
static Invoker invoke;

static const void* externals[3];  // 0x00584880, 0x005803B0, 0x0055CE20
static const void* registerThunks[5];
static void Load() {
    std::memset(code, 0xCC, 0x2000);
    thunk = code + 0x1800;
    const unsigned char caller[] = { 0x55,0x8B,0xEC,0x53,0x56,0x57,0xFF,0x75,0x20,0x8B,0x4D,0x0C,0x8B,0x75,0x10,0x8B,0x7D,0x14,
        0x8B,0x45,0x18,0x8B,0x5D,0x1C,0xFF,0x55,0x08,0x8D,0x65,0xF4,0x5F,0x5E,0x5B,0x5D,0xC3 };
    std::memcpy(thunk, caller, sizeof caller);
    invoke = reinterpret_cast<Invoker>(thunk);
    thunk += 0x40;
    struct Target { u32 va; const void* address; };
    const Target targets[] = {
        { 0x55CCF0, Thunk({ 0x56 }, MemberConstruct, { 0x83,0xC4,0x04,0xC3 }) },
        { 0x5802A0, Thunk({ 0x56 }, MemberDestruct, { 0x83,0xC4,0x04,0xC3 }) },
        { 0x566A00, Thunk({ 0xFF,0x74,0x24,0x04,0x50 }, ArrayDestruct, { 0x83,0xC4,0x08,0xC2,0x04,0x00 }) },
        { 0x585000, Thunk({ 0xFF,0x74,0x24,0x04,0x57 }, ArrayPlace, { 0x83,0xC4,0x08,0xC2,0x04,0x00 }) },
        { 0x584610, Thunk({ 0x57,0x50 }, MemberPlace, { 0x83,0xC4,0x08,0xC3 }) },
        // El 0x00584880 real no toca XMM y 0x0055CF00 cuenta con ello: la pasarela conserva XMM0/XMM1.
        { 0x584880, Thunk({ 0x83,0xEC,0x20,0x0F,0x11,0x04,0x24,0x0F,0x11,0x4C,0x24,0x10,0xFF,0x74,0x24,0x28,0xFF,0x74,0x24,0x28 }, Find,
              { 0x83,0xC4,0x08,0x0F,0x10,0x04,0x24,0x0F,0x10,0x4C,0x24,0x10,0x83,0xC4,0x20,0xC2,0x08,0x00 }) },
        { 0x5803B0, Thunk({ 0xFF,0x74,0x24,0x0C,0xFF,0x74,0x24,0x0C,0xFF,0x74,0x24,0x0C }, AddEntry, { 0x83,0xC4,0x0C,0xC2,0x0C,0x00 }) },
        { 0x55CE20, Entry(0x55CE20) },
        { 0x55CF00, Entry(0x55CF00) },
    };
    externals[0] = targets[5].address; externals[1] = targets[6].address; externals[2] = targets[7].address;
    for (unsigned i = 0; i < 5; ++i) registerThunks[i] = targets[i].address;  // 55CCF0..584610
    for (const auto& b : fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    for (const auto& c : fixture::Calls) {
        unsigned char* const at = Entry(c.va) + c.offset;
        for (const auto& t : targets)
            if (t.va == c.target) Put32(at + 1, U(t.address) - U(at) - 5);
    }
    for (const auto& a : fixture::Absolutes)
        Put32(Entry(a.va) + a.offset, a.target == 0xE93650 ? U(&one) : U(&globals[0]));
    for (const auto& s : fixture::Tls) {  // mov eax, fs:[0x2C] -> mov eax, [slotsPointer]; nop
        unsigned char* const at = Entry(s.va) + s.offset;
        at[0] = 0xA1; Put32(at + 1, U(&slotsPointer)); at[5] = 0x90;
    }
}

static reiv::rage::ptxRulePropListDependencies Deps(const void* destruct) {
    reiv::rage::ptxRulePropListDependencies d{};
    d.context = const_cast<void*>(destruct);
    d.vtable00EB8750 = 0xEB8750;
    d.vtable00D52950 = 0xD52950;
    d.threadSlots = Slots;
    d.global018A8570 = &globals[0];
    d.call0055CCF0 = [](void*, void* m) { MemberConstruct(static_cast<u8*>(m)); };
    d.call005802A0 = [](void*, void* m) { MemberDestruct(static_cast<u8*>(m)); };
    d.call00566A00 = [](void*, u32 n, void* e) { ArrayDestruct(n, e); };
    d.call00585000 = [](void*, void* a, void* r) { ArrayPlace(a, r); };
    d.call00584610 = [](void*, void* m, void* r) { MemberPlace(r, static_cast<u8*>(m)); };
    d.call00584880 = [](void*, void* o, void* m) { Find(o, static_cast<u8*>(m)); };
    d.call005803B0 = [](void*, void* m, float key, const float* value) {
        u32 bits; std::memcpy(&bits, &key, 4);
        AddEntry(m, bits, reinterpret_cast<const u32*>(value));
    };
    d.call0055CE20 = [](void* context, void* object) { reinterpret_cast<void(__thiscall*)(void*)>(context)(object); };
    return d;
}

#ifdef RULEPROPS_HOOKED
#include "../../../source/hooks/ReplacementsBatch3.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* const* BankSlots(void*) { return slots; }
static void* BankMap(std::uint32_t va) {
    if (va == 0x55CCF0) return const_cast<void*>(registerThunks[0]);
    if (va == 0x5802A0) return const_cast<void*>(registerThunks[1]);
    if (va == 0x566A00) return const_cast<void*>(registerThunks[2]);
    if (va == 0x585000) return const_cast<void*>(registerThunks[3]);
    if (va == 0x584610) return const_cast<void*>(registerThunks[4]);
    if (va == 0x18A8570) return &globals[0];
    if (va == 0x584880) return const_cast<void*>(externals[0]);
    if (va == 0x5803B0) return const_cast<void*>(externals[1]);
    if (va == 0x55CE20) return const_cast<void*>(externals[2]);
    if (va == 0x55CF00) return Entry(0x55CF00);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
static unsigned found, freed, destroyedArray;  // cobertura
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    if (!(Random() % 3)) { self[0x0A] = 0; self[0x0B] = 0; }
    block[2] = U(allocator);
    globals[0] = Random(); globals[1] = Random();
    const u32 flags = Random();
    u32 const resource = Random();
    trace.clear();
    u32 eax = 0;  // solo se compara en las funciones que devuelven valor
    const auto d = Deps(Entry(0x55CE20));
    void* const r = reinterpret_cast<void*>(static_cast<std::uintptr_t>(resource));
    const void* e = Entry(va);
    bool native = original;
#ifdef RULEPROPS_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        void* const hook = reiv::hooks::HookedByVa(va);
        if (hook) { e = hook; native = true; }
    }
#endif
    const u32 me = U(self), junk = U(arena + 0x800);
    switch (va) {
    case 0x55CD60: eax = native ? invoke(e, junk, junk, me, junk, 0, 0) : U(Class::Construct(self, d)); break;
    case 0x584660: eax = native ? invoke(e, junk, me, junk, junk, 0, resource) : U(Class::ResourceConstruct(self, r, d)); break;
    case 0x55CE20: if (native) invoke(e, me, junk, junk, junk, 0, 0); else Class::Destruct(self, d); break;
    case 0x55CF00: if (native) invoke(e, junk, me, junk, junk, 0, 0); else Class::SetupProperties(self, d); break;
    case 0x55CEF0: if (native) invoke(e, me, junk, junk, junk, 0, 0); else Class::Slot1(self, d); break;
    case 0x55D650: eax = native ? invoke(e, me, junk, junk, junk, 0, 0) : Class::Slot2(d); break;
    case 0x55D660: eax = native ? invoke(e, me, junk, junk, junk, 0, flags) : U(Class::ScalarDeletingDestructor(self, flags, d)); break;
    }
    for (std::size_t i = 0; i < trace.size(); ++i) {
        if (trace[i] == 0x5803B0) ++found;
        if (trace[i] == 0xA3) ++freed;
        if (trace[i] == 0x566A00) ++destroyedArray;
    }
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}

int main(int argc, char** argv) {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return 2;
    const u32 seeds = 4000;
    if (argc > 1 && !std::strcmp(argv[1], "--mutate")) {
        struct Mutation { u32 va, offset; u8 mask; };
        const Mutation mutations[] = {
            { 0x55CD60, 0x12, 1 },  // desplazamiento de la cuenta
            { 0x55CE20, 0xBD, 1 },  // vtable final
            { 0x55CEF0, 0x02, 1 },  // this que recibe 0x0055CF00
            { 0x55CF00, 0xAF, 1 },  // identificador del tercer miembro
            { 0x55D650, 0x01, 4 },  // dirección del global
            { 0x55D660, 0x0C, 1 },  // bit de flags que libera
            { 0x584660, 0x21, 4 },  // desplazamiento del segundo miembro
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            Entry(m.va)[m.offset] ^= m.mask;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/7\n", detected);
        return detected == 7 ? 0 : 1;
    }
    Load();
    for (const auto& b : fixture::Bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    if (!found || !freed || !destroyedArray) { std::printf("rama sin cubrir\n"); return 1; }
    std::printf("7 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
