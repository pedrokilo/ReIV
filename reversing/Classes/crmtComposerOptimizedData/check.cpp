// Banco aislado de rage::crmtComposerOptimizedData: cuerpos originales leídos del EXE
// contra la clase C++ sobre la misma memoria sintética. Con --mutate altera un byte de
// cada original y exige ver la diferencia. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "rage/suite/src/crmotiontree/crmtComposerOptimizedData.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::rage::crmtComposerOptimizedData;
using Deps = reiv::rage::crmtComposerOptimizedDataDependencies;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;                 // hasta 0x2B1C
static unsigned char* const fake = arena + 0x3000;                 // vtables, TLS, asignadores
static unsigned char* Obj(unsigned i) { return arena + 0x4000 + i * 0x40; }       // 0..63
static unsigned char* Table(unsigned i) { return arena + 0x5000 + i * 0x100; }    // 0..1

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }

static std::vector<u32> trace;
static void Log(std::initializer_list<u32> v) { trace.insert(trace.end(), v); }

static void** VtableAlloc() { return reinterpret_cast<void**>(fake); }
static void** VtableOwner() { return reinterpret_cast<void**>(fake + 0x40); }
static void** VtableElement() { return reinterpret_cast<void**>(fake + 0x80); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x100); }
static unsigned char* Block(unsigned i) { return fake + 0x200 + i * 0x40; }
static unsigned char* Allocator(unsigned i) { return fake + 0x300 + i * 0x40; }
static void* const* BankSlots(void*) { return Slots(); }
static void** originalSlots;  // lo que el original lee de fs:[0x2C]

static u32 __fastcall FreeStub(void* allocator, void*, void* memory) {
    Log({ 0xA3, U(allocator), U(memory) });
    // Obliga a releer TLS y campos después de liberar.
    if (Random() & 1) Slots()[0] = Block(Random() & 1);
    if (Random() & 1) W(self, 4, U(Obj(Random() % 64)));
    if (Random() & 1) W(self, 0x18, Random());
    return Random();
}
static void Pool() {  // cambios en el subobjeto this+4 durante una liberación
    if (Random() % 4 == 0) W(self, 4, U(Table(Random() & 1)));
    if (Random() % 4 == 0) W(self, 8, Random() % 9);
    if (Random() % 4 == 0) W(self, 0xC, U(Obj(Random() % 4)));
}
static void __fastcall ReleaseStub(void* owner, void*, u32 entry) { Log({ 0xF2, U(owner), entry }); Pool(); }
static void __fastcall ElementStub(void* element, void*) {
    Log({ 0xF1, U(element) });
    W(element, 0x2C, Random());
    if (Random() % 8 == 0) W(self, 0xBF0, Random());
    if (Random() % 8 == 0) W(self, 0x20 + (Random() % 63) * 0x30, Random());
}
static void Vector(void* array, u32 size, u32 count, u32 constructor) {
    Log({ 0x401020, U(array), size, count, constructor });
    auto* const bytes = static_cast<unsigned char*>(array);
    for (u32 i = 0; i < count; ++i) {
        for (u32 o = 0; o < size; o += 4) W(bytes + i * size, o, Random());
        if (size == 0x34) W(bytes + i * size, 0, U(VtableElement()));
    }
}
static void VectorContext(void*, void* a, u32 s, u32 n, u32 c) { Vector(a, s, n, c); }
static void __stdcall VectorNative(void* a, u32 s, u32 n, u32 c) { Vector(a, s, n, c); }

static const Deps deps = { nullptr, BankSlots, 0xEB6B88, 0xEB6B78, 0xD52950, VectorContext, 0x50A640, 0x512990 };

// ---- originales -----------------------------------------------------------
struct Body { u32 va, size; };
static const Body bodies[] = { { 0x509A60, 0x89 }, { 0x509AF0, 0x2C }, { 0x509B20, 0x6A },
    { 0x509BD0, 0x4B }, { 0x5099D0, 0x78 }, { 0x514500, 0x50 } };
static unsigned char* code;
static unsigned char* Copy(u32 va) {
    u32 at = 0;
    for (const Body& b : bodies) { if (b.va == va) return code + at; at += 0x100; }
    std::printf("sin copia %08X\n", va);
    std::exit(2);
}
static std::vector<u8> image;
static const u8* Image(u32 va) {
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data());
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + dos->e_lfanew);
    const u32 rva = va - nt->OptionalHeader.ImageBase;
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s)
        if (rva >= s->VirtualAddress && rva < s->VirtualAddress + s->SizeOfRawData)
            return image.data() + s->PointerToRawData + rva - s->VirtualAddress;
    std::exit(2);
}
static unsigned patches[3];  // llamadas relativas, llamadas al iterador, lecturas de fs
static void Load(const char* exe) {
    FILE* f = nullptr;
    if (fopen_s(&f, exe, "rb") || !f) std::exit(2);
    std::fseek(f, 0, SEEK_END);
    image.resize(std::ftell(f));
    std::fseek(f, 0, SEEK_SET);
    if (std::fread(image.data(), 1, image.size(), f) != image.size()) std::exit(2);
    std::fclose(f);
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    std::memset(code, 0xCC, 0x1000);
    for (const Body& b : bodies) std::memcpy(Copy(b.va), Image(b.va), b.size);
    auto relative = [](u32 owner, u32 offset, void* target) {
        unsigned char* const at = Copy(owner) + offset;
        if (*at != 0xE8 && *at != 0xE9) std::exit(3);
        W(at, 1, U(target) - (U(at) + 5));
    };
    relative(0x509AF0, 0x509AF3 - 0x509AF0, Copy(0x509B20));
    relative(0x509B20, 0x509B85 - 0x509B20, Copy(0x5099D0));
    relative(0x509BD0, 0x509BD7 - 0x509BD0, Copy(0x514500));
    patches[0] = 3;
    relative(0x509A60, 0x509A93 - 0x509A60, reinterpret_cast<void*>(&VectorNative));
    relative(0x509A60, 0x509AA8 - 0x509A60, reinterpret_cast<void*>(&VectorNative));
    patches[1] = 2;
    // mov r32, fs:[0x2C] -> mov r32, [originalSlots]
    for (const Body& b : bodies) {
        unsigned char* const p = Copy(b.va);
        for (u32 i = 0; i + 7 <= b.size; ++i) {
            if (p[i] != 0x64) continue;
            if (p[i + 1] == 0xA1 && *reinterpret_cast<u32*>(p + i + 2) == 0x2C) {
                p[i] = 0xA1; W(p + i, 1, U(&originalSlots)); p[i + 5] = 0x90; ++patches[2];
            } else if (p[i + 1] == 0x8B && *reinterpret_cast<u32*>(p + i + 3) == 0x2C) {
                p[i] = 0x8B; p[i + 1] = p[i + 2]; W(p + i, 2, U(&originalSlots)); p[i + 6] = 0x90; ++patches[2];
            }
        }
    }
    if (patches[2] != 4) { std::printf("fs parcheados: %u\n", patches[2]); std::exit(3); }
}

// push esi; mov esi,[esp+8]; call ctor; pop esi; ret  (el constructor recibe this en ESI)
static u32 CallConstructor(void* object) {
    static unsigned char* thunk = nullptr;
    if (!thunk) {
        thunk = code + 0x800;
        const unsigned char bytes[] = { 0x56, 0x8B, 0x74, 0x24, 0x08, 0xE8, 0, 0, 0, 0, 0x5E, 0xC3 };
        std::memcpy(thunk, bytes, sizeof bytes);
        W(thunk, 6, U(Copy(0x509A60)) - (U(thunk) + 10));
    }
    return reinterpret_cast<u32(__cdecl*)(void*)>(thunk)(object);
}

// push esi; mov esi,[esp+8]; call [esp+0xC]; pop esi; ret  (this en ESI, destino como 2.º argumento)
static u32 CallEsi(void* object, const void* target) {
    static unsigned char* thunk = nullptr;
    if (!thunk) {
        thunk = code + 0x840;
        const unsigned char bytes[] = { 0x56, 0x8B, 0x74, 0x24, 0x08, 0xFF, 0x54, 0x24, 0x0C, 0x5E, 0xC3 };
        std::memcpy(thunk, bytes, sizeof bytes);
    }
    return reinterpret_cast<u32(__cdecl*)(void*, const void*)>(thunk)(object, target);
}

static void Setup(u32 seed) {
    state = seed * 2654435761u | 1;
    for (u32 o = 0; o < sizeof arena; o += 4) W(arena, o, Random());
    VtableAlloc()[3] = reinterpret_cast<void*>(&FreeStub);
    VtableOwner()[2] = reinterpret_cast<void*>(&ReleaseStub);
    VtableElement()[1] = reinterpret_cast<void*>(&ElementStub);
    for (unsigned i = 0; i < 2; ++i) { W(Block(i), 8, U(Allocator(i))); W(Allocator(i), 0, U(VtableAlloc())); }
    Slots()[0] = Block(0);
    originalSlots = Slots();
    for (unsigned i = 0; i < 4; ++i) W(Obj(i), 0, U(VtableOwner()));
    for (unsigned t = 0; t < 2; ++t)
        for (unsigned i = 0; i < 16; ++i) W(Table(t), i * 4, (Random() % 3) ? U(Obj(8 + Random() % 40)) : 0);
    W(self, 8, Random() % 9);                       // número de entradas
    W(self, 0xC, (Random() % 5) ? U(Obj(Random() % 4)) : 0);
    // field_4 solo puede ser nulo sin objeto liberador: si no, el original lo desreferencia.
    W(self, 4, (seed % 3 == 0) ? 0 : U(Table(0)));
    if (seed % 3 == 0 && Random() % 2) W(self, 0xC, 0);
    else if (seed % 3 == 0) W(self, 8, 0);
}

#ifdef COMPOSERDATA_HOOKED
#include "../../../source/hooks/ReplacementsBatch2.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#endif
#ifdef COMPOSERDATA_HOOKED
static void* BankMap(std::uint32_t va) {
    if (va == 0x401020) return reinterpret_cast<void*>(&VectorNative);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
static const u32 functions[] = { 0x509A60, 0x509AF0, 0x509B20, 0x509BD0, 0x5099D0, 0x514500 };
static u32 Run(u32 va, bool original, u32 flags) {
#ifdef COMPOSERDATA_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        if (void* const hooked = reiv::hooks::HookedByVa(va)) {
            if (va == 0x509A60) return CallEsi(self, hooked);
            if (va == 0x514500) { CallEsi(self + 4, hooked); return 0; }
            return va == 0x509AF0 ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(hooked)(self, nullptr, flags)
                                  : reinterpret_cast<u32(__fastcall*)(void*)>(hooked)(self);
        }
    }
#endif
    switch (va) {
    case 0x509A60:
        return original ? CallConstructor(self) : U(Class::Construct(self, deps));
    case 0x509AF0:
        return original ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(Copy(va))(self, nullptr, flags)
                        : U(Class::ScalarDeletingDestructor(self, flags, deps));
    case 0x509B20:
        return original ? reinterpret_cast<u32(__fastcall*)(void*)>(Copy(va))(self) : Class::Destruct(self, deps);
    case 0x509BD0:
        return original ? reinterpret_cast<u32(__fastcall*)(void*)>(Copy(va))(self) : Class::Slot2(self);
    case 0x514500:  // void
        if (original) CallEsi(self + 4, Copy(va)); else Class::ReleaseEntries00514500(self + 4);
        return 0;
    default:
        return original ? reinterpret_cast<u32(__fastcall*)(void*)>(Copy(va))(self) : Class::ParentDestruct(self, deps);
    }
}

static unsigned char before[sizeof arena], after[sizeof arena];
static bool Equal(u32 va, u32 seed) {
    const u32 flags = seed;
    Setup(seed);
    std::memcpy(before, arena, sizeof arena);
    const u32 stubState = state;
    trace.clear();
    const u32 expected = Run(va, true, flags);
    const std::vector<u32> expectedTrace = trace;
    std::memcpy(after, arena, sizeof arena);

    std::memcpy(arena, before, sizeof arena);
    state = stubState;
    trace.clear();
    const u32 actual = Run(va, false, flags);
    return expected == actual && expectedTrace == trace && !std::memcmp(after, arena, sizeof arena);
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    Load(argv[1]);
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 owner, va; u8 expected, replacement; };
        const Mutation mutations[] = {
            { 0x509A60, 0x509AC5, 0x3F, 0x3E },  // enlaces del constructor
            { 0x509AF0, 0x509AFC, 0x01, 0x02 },  // bit de flags
            { 0x509B20, 0x509B69, 0x3F, 0x3E },  // elementos destruidos
            { 0x509BD0, 0x509BE3, 0x40, 0x3F },  // elementos limpiados
            { 0x5099D0, 0x509A45, 0xFF, 0x7F },  // field_14 final
            { 0x509BD0, 0x514549, 0xFF, 0x7F },  // field_10 del subobjeto (0x00514500)
        };
        unsigned detected = 0;
        for (const Mutation& m : mutations) {
            const u32 body = (m.va >= 0x514500) ? 0x514500 : m.owner;
            unsigned char* const at = Copy(body) + (m.va - body);
            if (*at != m.expected) { std::printf("byte inesperado en %08X: %02X\n", m.va, *at); return 3; }
            *at = m.replacement;
            bool seen = false;
            for (u32 seed = 1; seed <= 200 && !seen; ++seed) seen = !Equal(m.owner, seed);
            *at = m.expected;
            if (seen) ++detected; else std::printf("sin detectar %08X\n", m.va);
        }
        std::printf("mutaciones detectadas: %u/%zu\n", detected, sizeof mutations / sizeof *mutations);
        return detected == sizeof mutations / sizeof *mutations ? 0 : 1;
    }
    for (u32 va : functions)
        for (u32 seed = 1; seed <= seeds; ++seed)
            if (!Equal(va, seed)) { std::printf("FALLA %08X semilla %u\n", va, seed); return 1; }
    std::printf("%zu funciones x %u semillas: iguales\n", sizeof functions / 4, seeds);
    return 0;
}
