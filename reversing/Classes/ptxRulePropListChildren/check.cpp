// Banco aislado de rage::ptxSpriteRulePropList y rage::ptxModelRulePropList: cuerpos originales
// (incluidos los del padre que llaman) contra source/ sobre memoria sintética.
// Externos: stubs que anotan argumentos (los locales del llamante por contenido) y un resumen de la
// memoria, y la modifican para ver orden y relecturas. Las convenciones por registro se adaptan con
// pasarelas de código máquina. Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <cstdlib>
#include <vector>
#include "fixture.h"
#include "rage/suite/src/rmptfx/ptxSpriteRulePropList.h"
#include "rage/suite/src/rmptfx/ptxModelRulePropList.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Sprite = reiv::rage::ptxSpriteRulePropList;
using Model = reiv::rage::ptxModelRulePropList;

static unsigned char arena[0x1000];
static unsigned char* const self = arena + 0x100;  // hasta 0x524 bytes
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
    Put32(self + 0x10 + (Random() % 25) * 0x34 + 0x20, Random());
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
static u32 globals[4];                     // 0x018A8570..0x018A857C
static const float five = 5.0f;            // 0x00D82338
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

static const void* externals[2];  // 0x00584880, 0x005803B0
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
        { 0x55CD60, Entry(0x55CD60) },
        { 0x55CE20, Entry(0x55CE20) },
        { 0x55CF00, Entry(0x55CF00) },
        { 0x584660, Entry(0x584660) },
        { 0x55DA20, Entry(0x55DA20) },
        { 0x56A8F0, Entry(0x56A8F0) },
    };
    externals[0] = targets[5].address; externals[1] = targets[6].address;
    for (unsigned i = 0; i < 5; ++i) registerThunks[i] = targets[i].address;  // 55CCF0..584610
    for (const auto& b : fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    for (const auto& c : fixture::Calls) {
        unsigned char* const at = Entry(c.va) + c.offset;
        bool linked = false;
        for (const auto& t : targets)
            if (t.va == c.target) { Put32(at + 1, U(t.address) - U(at) - 5); linked = true; }
        if (!linked) { std::printf("llamada sin enlazar %06X+%X\n", c.va, c.offset); std::exit(3); }
    }
    for (const auto& a : fixture::Absolutes) {
        const void* to = a.target == 0xE93650 ? static_cast<const void*>(&one)
            : a.target == 0xD82338 ? static_cast<const void*>(&five)
            : static_cast<const void*>(&globals[(a.target - 0x18A8570) / 4]);
        Put32(Entry(a.va) + a.offset, U(to));
    }
    for (const auto& s : fixture::Tls) {  // mov eax, fs:[0x2C] -> mov eax, [slotsPointer]; nop
        unsigned char* const at = Entry(s.va) + s.offset;
        at[0] = 0xA1; Put32(at + 1, U(&slotsPointer)); at[5] = 0x90;
    }
}
static reiv::rage::ptxRulePropListDependencies ParentDeps() {
    reiv::rage::ptxRulePropListDependencies d{};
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
    return d;
}
static reiv::rage::ptxSpriteRulePropListDependencies SpriteDeps() {
    reiv::rage::ptxSpriteRulePropListDependencies d{};
    d.base = ParentDeps();
    d.base.context = Entry(0x55DA20);
    d.vtable00EB8760 = 0xEB8760;
    d.global018A8574 = &globals[1];
    d.call0055DA20 = [](void* context, void* object) {
        invoke(context, 0, 0, U(object), 0, 0, 0);
    };
    return d;
}
static reiv::rage::ptxModelRulePropListDependencies ModelDeps() {
    reiv::rage::ptxModelRulePropListDependencies d{};
    d.base = ParentDeps();
    d.base.context = Entry(0x56A8F0);
    d.vtable00EB8924 = 0xEB8924;
    d.global018A8578 = &globals[2];
    d.call0056A8F0 = [](void* context, void* object) {
        invoke(context, 0, 0, U(object), 0, 0, 0);
    };
    return d;
}

#ifdef PTXCHILDREN_HOOKED
#include "../../../source/hooks/ReplacementsBatch5.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* const* BankSlots(void*) { return slots; }
static void* BankMap(std::uint32_t va) {
    if (va == 0x55CCF0) return const_cast<void*>(registerThunks[0]);
    if (va == 0x5802A0) return const_cast<void*>(registerThunks[1]);
    if (va == 0x566A00) return const_cast<void*>(registerThunks[2]);
    if (va == 0x585000) return const_cast<void*>(registerThunks[3]);
    if (va == 0x584610) return const_cast<void*>(registerThunks[4]);
    if (va == 0x55DA20) return Entry(0x55DA20);
    if (va == 0x56A8F0) return Entry(0x56A8F0);
    if (va >= 0x18A8570 && va < 0x18A8580) return &globals[(va - 0x18A8570) / 4];
    if (va == 0x584880) return const_cast<void*>(externals[0]);
    if (va == 0x5803B0) return const_cast<void*>(externals[1]);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif

// Las doce funciones propias: tipo y VA original.
enum class Kind { Construct, ResourceConstruct, Destruct, Slot1, Slot2, Scalar };
struct Case { Kind kind; u32 va; };
static const Case cases[] = {
    { Kind::Construct, 0x55D690 }, { Kind::ResourceConstruct, 0x584740 }, { Kind::Destruct, 0x55DA20 },
    { Kind::Slot1, 0x55D710 }, { Kind::Slot2, 0x55D9E0 }, { Kind::Scalar, 0x55D9F0 },
    { Kind::Construct, 0x56A530 }, { Kind::ResourceConstruct, 0x5847E0 }, { Kind::Destruct, 0x56A8F0 },
    { Kind::Slot1, 0x56A5C0 }, { Kind::Slot2, 0x56A8B0 }, { Kind::Scalar, 0x56A8C0 },
};

template <class C, class D>
static u32 Rebuilt(Kind kind, const D& d, void* resource, u32 flags) {
    switch (kind) {
    case Kind::Construct: return U(C::Construct(self, d));
    case Kind::ResourceConstruct: return U(C::ResourceConstruct(self, resource, d));
    case Kind::Destruct: C::Destruct(self, d); return 0;
    case Kind::Slot1: C::Slot1(self, d); return 0;
    case Kind::Slot2: return C::Slot2(d);
    default: return U(C::ScalarDeletingDestructor(self, flags, d));
    }
}

static unsigned added, freed, destroyedArray;  // cobertura
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(const Case& c, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    if (!(Random() % 3)) { self[0x0A] = 0; self[0x0B] = 0; }
    block[2] = U(allocator);
    for (u32& g : globals) g = Random();
    const u32 flags = Random();
    u32 const resource = Random();
    trace.clear();
    const u32 me = U(self), junk = U(arena + 0x800);
    const void* e = Entry(c.va);
    bool native = original;
#ifdef PTXCHILDREN_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        void* const hook = reiv::hooks::HookedByVa(c.va);
        if (hook) { e = hook; native = true; }
    }
#endif
    u32 eax = 0;
    if (native) {
        switch (c.kind) {  // convención de cada original
        case Kind::Construct: eax = invoke(e, junk, junk, junk, me, 0, 0); break;
        case Kind::ResourceConstruct: eax = invoke(e, junk, junk, junk, me, 0, resource); break;
        case Kind::Destruct: invoke(e, junk, junk, me, junk, 0, 0); break;
        case Kind::Slot1: invoke(e, me, junk, junk, junk, 0, 0); break;
        case Kind::Slot2: eax = invoke(e, me, junk, junk, junk, 0, 0); break;
        case Kind::Scalar: eax = invoke(e, me, junk, junk, junk, 0, flags); break;
        }
    } else {
        void* const r = reinterpret_cast<void*>(static_cast<std::uintptr_t>(resource));
        const bool sprite = &c - cases < 6;
        eax = sprite ? Rebuilt<Sprite>(c.kind, SpriteDeps(), r, flags) : Rebuilt<Model>(c.kind, ModelDeps(), r, flags);
    }
    for (u32 v : trace) {
        if (v == 0x5803B0) ++added;
        if (v == 0xA3) ++freed;
        if (v == 0x566A00) ++destroyedArray;
    }
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(const Case& c, u32 seed) {
    const Result a = Run(c, seed, true), b = Run(c, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}

int main(int argc, char** argv) {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return 2;
    const u32 seeds = 4000;
    if (argc > 1 && !std::strcmp(argv[1], "--mutate")) {
        struct Mutation { unsigned index; u32 offset; u8 mask; };
        const Mutation mutations[] = {
            { 0, 0x11, 1 }, { 6, 0x11, 1 },  // vtable del constructor
            { 1, 0x11, 4 }, { 7, 0x11, 4 },  // desplazamiento del primer miembro recolocado
            { 2, 0x03, 4 }, { 8, 0x03, 4 },  // desplazamiento del primer miembro destruido
            { 3, 0x1D, 1 }, { 9, 0x1D, 1 },  // identificador de la primera propiedad
            { 4, 0x01, 4 }, { 10, 0x01, 4 }, // dirección del global
            { 5, 0x0C, 1 }, { 11, 0x0C, 1 }, // bit de flags que libera
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            const Case& c = cases[m.index];
            Entry(c.va)[m.offset] ^= m.mask;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(c, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", c.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/12\n", detected);
        return detected == 12 ? 0 : 1;
    }
    Load();
    for (const auto& c : cases)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(c, s)) { std::printf("diferencia en %06X, semilla %u\n", c.va, s); return 1; }
    if (!added || !freed || !destroyedArray) { std::printf("rama sin cubrir\n"); return 1; }
    std::printf("12 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
