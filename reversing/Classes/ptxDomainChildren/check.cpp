// Banco aislado de rage::ptxDomainVortex y rage::ptxDomainSphere: cuerpos originales leídos del EXE
// contra source/. Los externos son stubs que anotan argumentos y un resumen de la memoria, y la
// modifican para ver orden y relecturas; los de ABI con registros se adaptan con bytes de código.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "rage/suite/src/rmptfx/ptxDomainVortex.h"
#include "rage/suite/src/rmptfx/ptxDomainSphere.h"

using u32 = std::uint32_t;
using reiv::rage::ptxDomainVortex;
using reiv::rage::ptxDomainSphere;
using reiv::rage::ptxDomainChildDependencies;
static unsigned char arena[0x800];
static unsigned char* const self = arena + 0x100;
static unsigned char* const keys = arena + 0x300;                  // 3 tramos de 4 keyframes
static u32* const globals = reinterpret_cast<u32*>(arena + 0x600);  // 1.0, 2^-22, 2^-23, pi/180, semilla x2, slot6 x2
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x640);
static u32* const block = reinterpret_cast<u32*>(arena + 0x650);
static u32* const slots = reinterpret_cast<u32*>(arena + 0x660);
static unsigned char* const matrixArea = arena + 0x680;
static unsigned char* const pointArea = arena + 0x6C0;
static unsigned char* const outArea = arena + 0x6E0;
static u32 slotsAddress, localMatrix;
static void* allocatorTable[16];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 Bits(float value) { u32 bits; std::memcpy(&bits, &value, 4); return bits; }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static u32 RandomBits() {
    switch (Random() % 10) {
    case 0: return 0x7F800000u | (Random() & 0x807FFFFFu);   // NaN o infinito
    case 1: return Random() & 0x807FFFFFu;                   // denormal o cero
    case 2: return Random();
    default: return Bits(static_cast<float>(static_cast<int>(Random() % 20001) - 10000) / 97.0f);
    }
}
static std::vector<u32> trace;
static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, d, hash });
}
static void Words(const void* p, unsigned count) {
    const u32* w = static_cast<const u32*>(p);
    trace.insert(trace.end(), w, w + count);
}
// Cambia campos que el original relee: escala, vectores, matriz, banderas y conjunto de +0x11C.
static void Disturb() {
    static const u32 offsets[] = { 0x04, 0x0C, 0xB0, 0xC0, 0xC4, 0xC8, 0xD0, 0xE0, 0xE4, 0xE8, 0xF0, 0xF4, 0x130, 0x134, 0x138 };
    if (!(Random() % 2)) Put32(self + offsets[Random() % (sizeof offsets / 4)], RandomBits());
    if (!(Random() % 6)) self[0x124 + Random() % 2] ^= 1;
    if (!(Random() % 6) && *reinterpret_cast<u32*>(self + 0x11C)) Put32(self + 0x11C, Random() | 1);
    if (!(Random() % 5)) Put32(matrixArea + 4 * (Random() % 16), RandomBits());
    if (!(Random() % 8)) globals[0] = RandomBits();
}

static void __stdcall BaseStub(void* object, u32 argument, u32 shape) { Log(1, U(object), argument, shape); Disturb(); }
static void __fastcall Slot1Stub(void* object) { Log(2, U(object)); Disturb(); }
static void __fastcall NormalizeStub(float* vector) {
    Log(3);
    Words(vector, 3);
    for (unsigned i = 0; i < 3; ++i) { const u32 bits = RandomBits(); std::memcpy(vector + i, &bits, 4); }
    Disturb();
}
static u32 __stdcall KeyStub(u32 set, float* out, u32 time, void* member, u32 row, u32 index) {
    Log(4, set, time, U(member), row);
    trace.push_back(index);
    Words(out, 4);
    for (unsigned i = 0; i < 4; ++i) if (Random() % 2) { const u32 bits = RandomBits(); std::memcpy(out + i, &bits, 4); }
    Disturb();
    return Random();
}
static void __fastcall RotationStub(float* matrix, void*, const float* axis, u32 angle) {
    Log(5, angle);
    Words(axis, 3);
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned i = 0; i < 3; ++i) { const u32 bits = RandomBits(); std::memcpy(matrix + 4 * row + i, &bits, 4); }
    Disturb();
}
static u32 __fastcall LocalMultiplyStub(void* object, void*, const float* matrix) {
    Log(6, U(object));
    for (unsigned row = 0; row < 3; ++row) Words(matrix + 4 * row, 3);
    Disturb();
    return localMatrix = U(matrix);
}
static u32 __fastcall MultiplyStub(void* object, void*, const void* matrix) {
    Log(7, U(object), U(matrix));
    Disturb();
    return Random();
}
static u32 __fastcall InitializingStub(void* object) {
    Log(8, U(object));
    const u32 result = (Random() & ~0xFFu) | (Random() & 1);  // solo AL cuenta
    Disturb();
    return result;
}

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static void Base(void*, void* object, u32 argument, u32 shape) { BaseStub(object, argument, shape); }
static void Slot1(void*, void* object) { Slot1Stub(object); }
static void Normalize(void*, float* vector) { NormalizeStub(vector); }
static u32 Key(void*, u32 set, float* out, float time, void* member, u32 row, u32 index) {
    return KeyStub(set, out, Bits(time), member, row, index);
}
static void Rotation(void*, float* matrix, const float* axis, float angle) { RotationStub(matrix, nullptr, axis, Bits(angle)); }
static u32 LocalMultiply(void*, void* object, const float* matrix) { return LocalMultiplyStub(object, nullptr, matrix); }
static u32 Multiply(void*, void* object, const void* matrix) { return MultiplyStub(object, nullptr, matrix); }
static ptxDomainChildDependencies deps;

struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0x558CC0, 0xCE, 0 }, { 0x5591D0, 0xDE, 0x100 }, { 0x558D90, 0x437, 0x200 },
    { 0x5574E0, 6, 0x640 }, { 0x5592B0, 0xCE, 0x700 }, { 0x559720, 0x210, 0x800 }, { 0x559380, 0x395, 0xA80 },
    { 0x557560, 6, 0xE40 } };
static unsigned char* code;
static std::vector<unsigned char> image;
static unsigned char* Entry(u32 va) { for (const auto& b : bodies) if (b.va == va) return code + b.at; return nullptr; }
static const unsigned char* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
static bool Calls(u32 va, std::initializer_list<u32> offsets, u32 target, const void* replacement) {
    for (u32 offset : offsets) {
        unsigned char* const call = Entry(va) + offset;
        u32 relative; std::memcpy(&relative, call + 1, 4);
        if (call[0] != 0xE8 || va + offset + 5 + relative != target) return false;
        Put32(call + 1, U(replacement) - U(call) - 5);
    }
    return true;
}
// Redirige todas las apariciones de una dirección absoluta y exige el número esperado.
static bool Global(u32 va, u32 address, const u32* replacement, unsigned expected) {
    unsigned found = 0;
    for (const auto& b : bodies) {
        if (b.va != va) continue;
        for (u32 i = 0; i + 4 <= b.size; ++i)
            if (!std::memcmp(code + b.at + i, &address, 4)) { Put32(code + b.at + i, U(replacement)); ++found; }
    }
    return found == expected;
}
static unsigned char* Stub(u32 at, const std::vector<unsigned char>& bytes, u32 immediate, const void* target) {
    unsigned char* const p = code + at;
    std::memcpy(p, bytes.data(), bytes.size());
    Put32(p + immediate, U(target));
    return p;
}
static const void* hookedBase;
static const void* hookedKey;
static bool Load() {
    std::memset(code, 0xCC, 0x2000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
    }
    // 0x557300: push [esp+8]; push [esp+8]; push esi; mov eax, stub; call eax; ret 8
    const auto* base = Stub(0x1000, { 0xFF, 0x74, 0x24, 0x08, 0xFF, 0x74, 0x24, 0x08, 0x56, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0xC2, 0x08, 0 }, 10, BaseStub);
    hookedBase = base;
    // 0x557230: push edi; push edx; push [esp+0x18] x4; mov eax, stub; call eax; ret 0x10
    const auto* key = Stub(0x1040, { 0x57, 0x52, 0xFF, 0x74, 0x24, 0x18, 0xFF, 0x74, 0x24, 0x18, 0xFF, 0x74, 0x24, 0x18,
        0xFF, 0x74, 0x24, 0x18, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0xC2, 0x10, 0 }, 19, KeyStub);
    hookedKey = key;
    for (u32 va : { 0x558CC0u, 0x5592B0u }) {
        unsigned char* const tls = Entry(va) + 0xAC;  // mov ecx, fs:[0x2C]
        if (tls[0] != 0x64 || tls[1] != 0x8B || tls[2] != 0x0D) return false;
        tls[0] = 0x8B; tls[1] = 0x0D; Put32(tls + 2, U(&slotsAddress)); tls[6] = 0x90;
        if (!Calls(va, { 0x06 }, 0x557300, base) || !Calls(va, { 0xC5 }, 0x557F80, Slot1Stub)
            || !Global(va, 0xE93650, globals, 1)) return false;
    }
    return Calls(0x5591D0, { 0x6A }, 0x42F5D0, NormalizeStub)
        && Calls(0x559720, { 0xB6 }, 0x42F5D0, NormalizeStub)
        && Calls(0x558D90, { 0x161, 0x185 }, 0x557230, key)
        && Calls(0x559380, { 0x15D, 0x181 }, 0x557230, key)
        && Calls(0x558D90, { 0x29C, 0x2E9, 0x336 }, 0x528550, RotationStub)
        && Calls(0x558D90, { 0x2A8, 0x2F5, 0x342 }, 0x424CA0, LocalMultiplyStub)
        && Calls(0x558D90, { 0x382 }, 0x513430, MultiplyStub)
        && Calls(0x559380, { 0x2E0 }, 0x513430, MultiplyStub)
        && Global(0x558D90, 0xE93650, globals, 3) && Global(0x558D90, 0xEBE128, globals + 3, 3)
        && Global(0x559380, 0xE93650, globals, 1)
        && Global(0x559720, 0xE93650, globals, 1) && Global(0x559720, 0xEBE440, globals + 1, 1)
        && Global(0x559720, 0xEBE274, globals + 2, 1)
        && Global(0x559720, 0x108BCB0, globals + 4, 3) && Global(0x559720, 0x108BCB4, globals + 5, 3)
        && Global(0x5574E0, 0x18A848C, globals + 6, 1) && Global(0x557560, 0x18A8490, globals + 7, 1);
}

static void Arrange(u32 seed) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, RandomBits());
    slotsAddress = U(slots);
    for (auto& entry : allocatorTable) entry = nullptr;
    allocatorTable[15] = reinterpret_cast<void*>(InitializingStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    const u32 constants[] = { 0x3F800000u, 0x34800000u, 0x34000000u, 0x3C8EFA35u };
    for (unsigned i = 0; i < 4; ++i) if (Random() % 4) globals[i] = constants[i];
    globals[4] = Random(); globals[5] = Random();
    const u32 members[] = { 0x10, 0x38, 0x60 };
    for (unsigned m = 0; m < 3; ++m) {
        Put32(self + members[m] + 0x18, U(keys + 0xC0 * m));
        *reinterpret_cast<std::uint16_t*>(self + members[m] + 0x1C) = static_cast<std::uint16_t>(Random() % 5);
    }
    if (!(Random() % 3)) Put32(self + 0x11C, 0);
    self[0x124] = Random() & 1; self[0x125] = Random() & 1;
}

#ifdef PTXSHAPES_HOOKED
#include "../../../source/hooks/ReplacementsBatch6.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x557300) return const_cast<void*>(hookedBase);
    if (va == 0x557230) return const_cast<void*>(hookedKey);
    if (va == 0x557F80) return reinterpret_cast<void*>(&Slot1Stub);
    if (va == 0x528550) return reinterpret_cast<void*>(&RotationStub);
    if (va == 0x424CA0) return reinterpret_cast<void*>(&LocalMultiplyStub);
    if (va == 0x513430) return reinterpret_cast<void*>(&MultiplyStub);
    if (va == 0xE93650) return globals;
    if (va == 0xEBE440) return globals + 1;
    if (va == 0xEBE274) return globals + 2;
    if (va == 0xEBE128) return globals + 3;
    if (va == 0x108BCB0) return globals + 4;
    if (va == 0x18A848C) return globals + 6;
    if (va == 0x18A8490) return globals + 7;
    if (va == 0x42F5D0) return reinterpret_cast<void*>(&NormalizeStub);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    Arrange(seed);
    const u32 argument = Random(), timeBits = RandomBits();
    float time; std::memcpy(&time, &timeBits, 4);
    // Matriz del llamante: nula, propia o solapada con el objeto.
    unsigned char* const matrices[] = { nullptr, matrixArea, matrixArea, self + 0xB0, self + 0xC0 };
    const unsigned char* const matrix = matrices[Random() % 5];
    // Punto y salida pueden solaparse con el objeto o entre sí.
    float* const point = reinterpret_cast<float*>(Random() % 4 ? (Random() % 3 ? pointArea : self + 0xD0 + 4 * (Random() % 8)) : nullptr);
    float* const out = reinterpret_cast<float*>(Random() % 2 ? outArea : Random() % 2 ? pointArea : self + 0xB0 + 4 * (Random() % 21));
    trace.clear();
    localMatrix = 0;
    u32 eax = 0;
    using Three = u32(__fastcall*)(void*, void*, float*, const float*);
    using Timed = u32(__fastcall*)(void*, void*, u32, const void*);
    void* entry = original ? Entry(va) : nullptr;
#ifdef PTXSHAPES_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        entry = reiv::hooks::HookedByVa(va);
    }
#endif
    // Constructores: mov eax, [esp+4]; mov edx, entrada; call edx; ret 4
    const auto construct = reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(
        Stub(0x1080, { 0x8B, 0x44, 0x24, 0x04, 0xBA, 0, 0, 0, 0, 0xFF, 0xD2, 0xC2, 0x04, 0 }, 5, entry ? static_cast<const unsigned char*>(entry) : Entry(va)));
    switch (va) {
    case 0x558CC0: eax = entry ? construct(self, nullptr, argument) : U(ptxDomainVortex::Construct(self, argument, deps)); break;
    case 0x5592B0: eax = entry ? construct(self, nullptr, argument) : U(ptxDomainSphere::Construct(self, argument, deps)); break;
    case 0x5591D0:
        eax = entry ? reinterpret_cast<Three>(entry)(self, nullptr, out, point) : U(ptxDomainVortex::Slot4(self, out, point, deps));
        break;
    case 0x559720:
        eax = entry ? reinterpret_cast<Three>(entry)(self, nullptr, out, point) : U(ptxDomainSphere::Slot4(self, out, point, deps));
        Put32(out + 3, 0);  // float de pila sin inicializar en el original
        break;
    case 0x558D90:
        eax = entry ? reinterpret_cast<Timed>(entry)(self, nullptr, timeBits, matrix) : ptxDomainVortex::Slot5(self, time, matrix, deps);
        break;
    case 0x559380:
        eax = entry ? reinterpret_cast<Timed>(entry)(self, nullptr, timeBits, matrix) : ptxDomainSphere::Slot5(self, time, matrix, deps);
        break;
    case 0x5574E0: eax = entry ? reinterpret_cast<u32(__fastcall*)(void*)>(entry)(self) : ptxDomainVortex::Slot6(deps); break;
    default: eax = entry ? reinterpret_cast<u32(__fastcall*)(void*)>(entry)(self) : ptxDomainSphere::Slot6(deps);
    }
    // EAX = matriz local del llamante: se compara como "local", su contenido va en la traza.
    if (localMatrix && eax == localMatrix) eax = 0x10CA1;
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    FILE* file = nullptr;
    if (fopen_s(&file, argv[1], "rb") || !file) return 2;
    std::fseek(file, 0, SEEK_END);
    image.resize(std::ftell(file));
    std::fseek(file, 0, SEEK_SET);
    const bool read = std::fread(image.data(), 1, image.size(), file) == image.size();
    std::fclose(file);
    const auto* f = reinterpret_cast<const float*>(globals);
    deps = { nullptr, 0xEB85C0, 0xEB8600, f, f + 1, f + 2, f + 3, globals + 4, globals + 6, globals + 7,
        Slots, Base, Slot1, Normalize, Key, Rotation, LocalMultiply, Multiply };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 20000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0x558CC0, 0x02 },  // forma pasada a 0x557300
            { 0x5591D0, 0x40 },  // origen +0xE0
            { 0x558D90, 0x16 },  // destino del tiempo (+0x114)
            { 0x5574E0, 0x01 },  // dirección del global
            { 0x5592B0, 0x02 },  // forma pasada a 0x557300
            { 0x559720, 0x13 },  // multiplicador del generador
            { 0x559380, 0x16 },  // destino del tiempo (+0x114)
            { 0x557560, 0x01 },  // dirección del global
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            if (!Load()) return 2;
            Entry(m.va)[m.offset] ^= m.va == 0x5574E0 || m.va == 0x557560 ? 4 : 1;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/8\n", detected);
        return detected == 8 ? 0 : 1;
    }
    unsigned failed = 0;
    for (const auto& b : bodies) {
        unsigned bad = 0; u32 first = 0;
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { if (!bad++) first = s; }
        if (bad) { ++failed; std::printf("diferencia en %06X: %u semillas, primera %u\n", b.va, bad, first); }
    }
    if (failed) return 1;
    std::printf("8 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
