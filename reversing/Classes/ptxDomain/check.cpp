// Banco aislado de rage::ptxDomain: cuerpos originales leídos del EXE contra source/. Las llamadas
// externas son stubs que anotan argumentos y un resumen de la memoria, y la modifican para ver orden
// y relecturas. 0x005802A0 recibe el objeto en ESI: se adapta con bytes de código máquina.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/suite/src/rmptfx/ptxDomain.h"

using u32 = std::uint32_t;
using reiv::rage::ptxDomain;
using reiv::rage::ptxDomainDependencies;
static unsigned char arena[0x800];
static unsigned char* const self = arena + 0x100;
static u32* const globals = reinterpret_cast<u32*>(arena + 0x400);  // 0xE93650, 0x18A8484 y uno más
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x500);
static u32* const block = reinterpret_cast<u32*>(arena + 0x510);    // {0,0,asignador}
static u32* const slots = reinterpret_cast<u32*>(arena + 0x520);
static u32 slotsAddress;                                            // lo que el original lee en lugar de fs:[0x2C]
static void* allocatorTable[4];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
// Uno de cada tres valores es un NaN (señalizador o no), un infinito o un denormal.
static u32 RandomBits() {
    switch (Random() % 6) {
    case 0: return 0x7F800000u | (Random() & 0x807FFFFFu);
    case 1: return Random() & 0x807FFFFFu;
    default: return Random();
    }
}
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }

static void Log(u32 id, u32 a, u32 b = 0, u32 c = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, hash });
}
static u32 Disturb() {
    if (!(Random() % 2)) Put32(self + 4 * (Random() % 0x40), RandomBits());
    if (!(Random() % 3)) globals[Random() % 2] = RandomBits();
    return Random();
}
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(1, U(a), U(memory)); Disturb(); }
static void __cdecl MemberStub(void* member) { Log(2, U(member)); Disturb(); }
static u32 __stdcall KeyStub(void* member, u32 key, const u32* value) {
    Log(3, U(member), key);
    trace.insert(trace.end(), value, value + 4);
    return Disturb();
}
template <u32 Id> static u32 __fastcall ShapeStub(void* object, void*, u32 time, u32 argument) {
    Log(Id, U(object), time, argument);
    return Disturb();
}
static u32 Bits(float value) { u32 bits; std::memcpy(&bits, &value, 4); return bits; }

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static void Member(void*, void* member) { MemberStub(member); }
static u32 Key(void*, void* member, float key, const float* value) {
    return KeyStub(member, Bits(key), reinterpret_cast<const u32*>(value));
}
template <u32 Id> static u32 Shape(void*, void* object, float time, u32 argument) {
    return ShapeStub<Id>(object, nullptr, Bits(time), argument);
}
static ptxDomainDependencies deps;

struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0x557500, 0x54, 0 }, { 0x557F80, 0xA2, 0x100 }, { 0x557450, 0x21, 0x200 },
    { 0x557480, 0x21, 0x240 }, { 0x5574B0, 0x18, 0x280 }, { 0x558030, 0x5A, 0x300 }, { 0x5574D0, 6, 0x380 } };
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
static bool PatchCall(u32 va, u32 offset, u32 target, const void* replacement) {
    unsigned char* const call = Entry(va) + offset;
    u32 relative; std::memcpy(&relative, call + 1, 4);
    if (call[0] != 0xE8 || va + offset + 5 + relative != target) return false;
    Put32(call + 1, U(replacement) - U(call) - 5);
    return true;
}
static bool PatchGlobal(u32 va, u32 offset, u32 address, const u32* replacement) {
    u32 found; std::memcpy(&found, Entry(va) + offset, 4);
    if (found != address) return false;
    Put32(Entry(va) + offset, U(replacement));
    return true;
}
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
    }
    unsigned char* const tls = Entry(0x557500) + 0x3A;  // mov eax, fs:[0x2C]
    if (tls[0] != 0x64 || tls[1] != 0xA1) return false;
    tls[0] = 0xA1; Put32(tls + 1, U(&slotsAddress)); tls[5] = 0x90;
    // push esi; mov eax, stub; call eax; add esp, 4; ret
    unsigned char* const adapter = code + 0x400;
    const unsigned char bytes[] = { 0x56, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0x83, 0xC4, 0x04, 0xC3 };
    std::memcpy(adapter, bytes, sizeof bytes);
    Put32(adapter + 2, U(reinterpret_cast<void*>(MemberStub)));
    for (u32 offset : { 0x10u, 0x18u, 0x20u, 0x28u })
        if (!PatchCall(0x557500, offset, 0x5802A0, adapter)) return false;
    for (u32 offset : { 0x36u, 0x4Au, 0x61u, 0x98u })
        if (!PatchCall(0x557F80, offset, 0x5803B0, reinterpret_cast<void*>(KeyStub))) return false;
    return PatchGlobal(0x557F80, 0x6C, 0xE93650, globals)
        && PatchGlobal(0x5574D0, 1, 0x18A8484, globals + 1)
        && PatchCall(0x558030, 0x4F, 0x558190, reinterpret_cast<void*>(&ShapeStub<4>))
        && PatchCall(0x558030, 0x39, 0x559380, reinterpret_cast<void*>(&ShapeStub<5>))
        && PatchCall(0x558030, 0x23, 0x559A30, reinterpret_cast<void*>(&ShapeStub<6>));
}

#ifdef PTXDOMAIN_HOOKED
#include "../../../source/hooks/ReplacementsBatch5.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x5802A0) return code + 0x400;
    if (va == 0xE93650) return globals;
    if (va == 0x18A8484) return globals + 1;
    if (va == 0x5803B0) return reinterpret_cast<void*>(&KeyStub);
    if (va == 0x558190) return reinterpret_cast<void*>(&ShapeStub<4>);
    if (va == 0x559380) return reinterpret_cast<void*>(&ShapeStub<5>);
    if (va == 0x559A30) return reinterpret_cast<void*>(&ShapeStub<6>);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, RandomBits());
    slotsAddress = U(slots);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    if (Random() % 8) Put32(self + 8, Random() % 4);  // selector de Slot5
    const u32 flags = Random(), argument = Random(), timeBits = RandomBits();
    float time; std::memcpy(&time, &timeBits, 4);
    // La salida puede solaparse con el vector de origen.
    float* const out = reinterpret_cast<float*>(Random() % 2 ? self + 0xD8 + 4 * (Random() % 10) : arena + 0x600);
    trace.clear();
    u32 eax = 0;
    void* entry = original ? Entry(va) : nullptr;
#ifdef PTXDOMAIN_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        entry = reiv::hooks::HookedByVa(va);
    }
#endif
    using Vector = u32(__fastcall*)(void*, void*, float*);
    switch (va) {
    case 0x557500:
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(entry)(self, nullptr, flags)
                    : U(ptxDomain::ScalarDeletingDestructor(self, flags, deps));
        break;
    case 0x557F80:
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*)>(entry)(self) : ptxDomain::Slot1(self, deps);
        break;
    case 0x557450:
        eax = entry ? reinterpret_cast<Vector>(entry)(self, nullptr, out) : U(ptxDomain::Slot2(self, out));
        break;
    case 0x557480:
        eax = entry ? reinterpret_cast<Vector>(entry)(self, nullptr, out) : U(ptxDomain::Slot3(self, out));
        break;
    case 0x5574B0:
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, float*, u32)>(entry)(self, nullptr, out, argument)
                    : U(ptxDomain::Slot4(out));
        break;
    case 0x558030:
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32)>(entry)(self, nullptr, timeBits, argument)
                    : ptxDomain::Slot5(self, time, argument, deps);
        break;
    default:
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*)>(entry)(self) : ptxDomain::Slot6(deps);
    }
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
    deps = { nullptr, 0xEB85A0, 0xD52950, Slots, globals, globals + 1, Member, Key, Shape<4>, Shape<5>, Shape<6> };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0x557500, 0x06 },  // primer miembro destruido (+0x88)
            { 0x557F80, 0x1C },  // desplazamiento del primer miembro (+0x10)
            { 0x557450, 0x06 },  // origen +0xF4
            { 0x557480, 0x06 },  // origen +0xE4
            { 0x5574B0, 0x0F },  // destino del segundo cero
            { 0x558030, 0x0B },  // selector del primer caso
            { 0x5574D0, 0x01 },  // dirección del global
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            Entry(m.va)[m.offset] ^= 1;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/7\n", detected);
        return detected == 7 ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    std::printf("7 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
