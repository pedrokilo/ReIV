// Banco aislado de rage::CPostFX: cuerpos originales contra source/. Externos: stubs que anotan
// argumentos y un resumen de la memoria, y modifican memoria para ver orden y relecturas.
// Con --mutate se altera un byte de un original y debe verse la diferencia. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "fixture.h"
#include "rage/base/src/grpostfx/CPostFX.h"

using u32 = std::uint32_t;
using u64 = std::uint64_t;
static unsigned char arena[0x2000];
static unsigned char* const self = arena + 0x100;          // 0x390 bytes
static unsigned char* const shader = arena + 0x800;
static unsigned char* const globals = arena + 0x900;       // +0 float, +4 0x11E8F10, +6 0x11E8F12
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u64 memoryResult;
static void* shaderTable[1];
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }

static void Log(u32 id, u32 argument) {
    u32 hash = 2166136261u;
    for (unsigned char b : arena) hash = (hash ^ b) * 16777619u;
    trace.insert(trace.end(), { id, argument, hash });
}
static void c881F20(void*, void* member) { Log(0x881F20, U(member)); Put32(member, U(member)); Put32(globals, U(member) ^ 0x5A5A); }
static void c882800(void*, u32 value) { Log(0x882800, value); globals[4] = 0x77; }
static u64 c5A8A80(void*) { Log(0x5A8A80, 0); return memoryResult; }
static void c5B1C10(void*, void* memory) { Log(0x5B1C10, U(memory)); }
static void c59BCA0(void*, void* object) { Log(0x59BCA0, U(object)); Put32(object, 0xD52950); }
static void __fastcall o881F20(void* member, void*) { c881F20(nullptr, member); }
static void __cdecl o882800(u32 value) { c882800(nullptr, value); }
static u64 __cdecl o5A8A80() { return c5A8A80(nullptr); }
static void __cdecl o5B1C10(void* memory) { c5B1C10(nullptr, memory); }
static void __fastcall o59BCA0(void* object, void*) { c59BCA0(nullptr, object); }
static void __fastcall DeleteShader(void* object, void*, u32 flags) {
    Log(0xF0, U(object)); Log(0xF1, flags);
    Put32(self, Random()); Put32(self + 0x60, Random());
}

static unsigned char* code;
static unsigned char* Entry(u32 va) { return code + (va == 0x882590 ? 0 : va == 0x882B70 ? 0x100 : 0x300); }
static void Call(u32 va, u32 offset, const void* target) {  // reubica un rel32
    unsigned char* const at = Entry(va) + offset;
    Put32(at + 1, U(target) - U(at) - 5);
}
static void Load() {
    using namespace cpostfx_fixture;
    std::memset(code, 0xCC, 0x1000);
    std::memcpy(Entry(0x882590), B882590, sizeof B882590);
    std::memcpy(Entry(0x882B70), B882B70, sizeof B882B70);
    std::memcpy(Entry(0x882C70), B882C70, sizeof B882C70);
    Call(0x882590, 0x1B, o59BCA0);
    Call(0x882B70, 0x18, o881F20);
    Call(0x882B70, 0xD3, o882800);
    Call(0x882B70, 0xE1, o5A8A80);
    Call(0x882C70, 0x03, Entry(0x882590));
    Call(0x882C70, 0x10, o5B1C10);
    Put32(Entry(0x882B70) + 0x2C, U(globals));      // movss xmm0, [0xD50398]
    Put32(Entry(0x882B70) + 0xDD, U(globals + 4));  // mov [0x11E8F10], bl
    Put32(Entry(0x882B70) + 0xF5, U(globals + 6));  // mov [0x11E8F12], bl
}

static reiv::rage::CPostFXDependencies Deps() {
    return { nullptr, 0xD666C8, reinterpret_cast<const u32*>(globals), globals + 4, globals + 6,
        c881F20, c882800, c5A8A80, c5B1C10, c59BCA0 };
}
#ifdef CPOSTFX_HOOKED
#include "../../../source/hooks/ReplacementsBatch2.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#endif
#ifdef CPOSTFX_HOOKED
static void* BankMap(std::uint32_t va) {
    switch (va) {
    case 0x881F20: return reinterpret_cast<void*>(o881F20);
    case 0x882800: return reinterpret_cast<void*>(o882800);
    case 0x5A8A80: return reinterpret_cast<void*>(o5A8A80);
    case 0x5B1C10: return reinterpret_cast<void*>(o5B1C10);
    case 0x59BCA0: return reinterpret_cast<void*>(o59BCA0);
    case 0xD50398: return globals;
    case 0x11E8F10: return globals + 4;
    case 0x11E8F12: return globals + 6;
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    shaderTable[0] = reinterpret_cast<void*>(DeleteShader);
    Put32(shader, U(shaderTable));
    Put32(self + 0x60, (Random() & 3) ? U(shader) : 0);
    const u64 samples[] = { 0, 0x5999997Full, 0x59999980ull, 0x59999981ull, 0xFFFFFFFFull, 0x100000000ull, 0x8000000000000000ull };
    memoryResult = samples[Random() % 7];
    const u32 flags = Random();
    trace.clear();
    u32 eax = 0;
    const auto deps = Deps();
    using reiv::rage::CPostFX;
#ifdef CPOSTFX_HOOKED
    void* const hooked = original ? nullptr : reiv::hooks::HookedByVa(va);
#else
    void* const hooked = nullptr;
#endif
    if (hooked) {
        if (va == 0x882590) reinterpret_cast<void(__thiscall*)(void*)>(hooked)(self);
        else if (va == 0x882B70) eax = reinterpret_cast<u32(__thiscall*)(void*)>(hooked)(self);
        else eax = reinterpret_cast<u32(__thiscall*)(void*, u32)>(hooked)(self, flags);
    } else if (va == 0x882590) {  // void: no se compara EAX
        if (original) reinterpret_cast<void(__thiscall*)(void*)>(Entry(va))(self);
        else CPostFX::Destruct(self, deps);
    } else if (va == 0x882B70) {
        eax = original ? reinterpret_cast<u32(__thiscall*)(void*)>(Entry(va))(self) : U(CPostFX::Construct(self, deps));
    } else {
        eax = original ? reinterpret_cast<u32(__thiscall*)(void*, u32)>(Entry(va))(self, flags)
                       : U(CPostFX::ScalarDeletingDestructor(self, flags, deps));
    }
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}

int main(int argc, char** argv) {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return 2;
    const u32 bodies[] = { 0x882590, 0x882B70, 0x882C70 };
    const u32 seeds = 4000;
    if (argc > 1 && !std::strcmp(argv[1], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0x882590, 0x15 },  // push 1 del borrado del shader
            { 0x882B70, 0xB5 },  // valor 2 en +0x260
            { 0x882B70, 0xED },  // umbral de memoria física
            { 0x882C70, 0x0C },  // bit de flags que libera
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            Entry(m.va)[m.offset] ^= 1;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/4\n", detected);
        return detected == 4 ? 0 : 1;
    }
    Load();
    for (u32 va : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(va, s)) { std::printf("diferencia en %06X, semilla %u\n", va, s); return 1; }
    std::printf("3 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
