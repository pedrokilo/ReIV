// Banco aislado de rage::fragTuneStruct: cuerpos originales leídos del EXE contra source/. Las llamadas
// externas (registro, baja y asignador) son stubs que anotan argumentos y un resumen de la memoria, y
// la modifican para ver orden y relecturas. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/suite/src/fragment/fragTuneStruct.h"

using u32 = std::uint32_t;
using reiv::rage::fragTuneStruct;
using reiv::rage::fragTuneStructDependencies;
static unsigned char arena[0x2000];
static unsigned char* const self = arena + 0x100;                              // 0x848 bytes
static u32* const globals = reinterpret_cast<u32*>(arena + 0xA00);             // 10 globales
static u32* const managers = reinterpret_cast<u32*>(arena + 0xB00);            // 4 de 0x40 bytes
static u32* const blocks = reinterpret_cast<u32*>(arena + 0xC00);              // 2 de 0x60 bytes
static u32* const allocators = reinterpret_cast<u32*>(arena + 0xD00);          // 4 de 4 bytes
static u32* const slots = reinterpret_cast<u32*>(arena + 0xD40);
static unsigned char* const heap = arena + 0x1000;                             // punteros que se liberan
// Orden de globals[]: EBE668, E93650, E7DE90, EBE5EC, E0348C, E03490, E91DB8, 108434C, 18A8448, 19AB8DC
static const u32 kGlobals[10] = { 0xEBE668, 0xE93650, 0xE7DE90, 0xEBE5EC, 0xE0348C, 0xE03490, 0xE91DB8,
                                  0x108434C, 0x18A8448, 0x19AB8DC };
static u32 slotsAddress;                                  // lo que el original lee en lugar de fs:[0x2C]
static void* allocatorTable[4];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static u32 RandomAllocator() { return U(allocators + Random() % 4); }
static u32 RandomMemory() { return (Random() & 3) ? U(heap + 16 * (Random() % 64)) : 0; }

static void Log(u32 id, u32 a, u32 b = 0, u32 c = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, hash });
}
static void Disturb() {
    if (!(Random() % 2)) { const u32 at[3] = { 0x60, 0x828, 0x838 }; Put32(self + at[Random() % 3], RandomMemory()); }
    if (!(Random() % 3)) globals[Random() % 9] = Random();
    if (!(Random() % 3)) globals[9] = U(managers + 16 * (Random() % 4));
    if (!(Random() % 3)) managers[16 * (Random() % 4) + 10] = Random();
    if (!(Random() % 3)) slots[0] = U(blocks + 24 * (Random() % 2));
    if (!(Random() % 3)) {
        u32* const block = blocks + 24 * (Random() % 2);
        block[0x50 / 4] = RandomAllocator();
        block[0x4C / 4] = Random() % 3;
    }
    if (!(Random() % 4)) Put32(self + 4 * (Random() % 0x212), Random());
}
static void __cdecl RegisterStub() { Log(1, 0); Disturb(); }
static void __stdcall UnregisterStub(void* manager, void* structure) { Log(2, U(manager), U(structure)); Disturb(); }
static void* __fastcall AllocateStub(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Log(3, U(allocator), size, alignment); Log(4, extra);
    const u32 result = RandomMemory();
    Disturb();
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}
static void __fastcall FreeStub(void* allocator, void*, void* memory) { Log(5, U(allocator), U(memory)); Disturb(); }

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static fragTuneStructDependencies deps;

struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0x534560, 515, 0 }, { 0x5347A0, 226, 0x300 }, { 0x534770, 44, 0x400 }, { 0x534410, 6, 0x500 } };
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
// Cambia el disp32 que está en `offset` y debe valer `address`.
static bool PatchAbsolute(u32 va, u32 offset, u32 address, const u32* replacement) {
    unsigned char* const at = Entry(va) + offset;
    u32 found; std::memcpy(&found, at, 4);
    if (found != address) return false;
    Put32(at, U(replacement));
    return true;
}
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
        // fs:[0x2C] -> [slotsAddress]: el prefijo FS pasa a NOP.
        for (u32 i = 0; i + 7 <= b.size; ++i) {
            unsigned char* const p = code + b.at + i;
            u32 length = 0;
            if (p[0] == 0x64 && p[1] == 0xA1) length = 2;
            else if (p[0] == 0x64 && p[1] == 0x8B && (p[2] == 0x0D || p[2] == 0x15)) length = 3;
            u32 displacement = 0;
            if (length) std::memcpy(&displacement, p + length, 4);
            if (!length || displacement != 0x2C) continue;
            p[0] = 0x90;
            Put32(p + length, U(&slotsAddress));
        }
    }
    // Lecturas absolutas: (cuerpo, posición del disp32, índice en globals)
    struct Read { u32 va, offset, index; };
    static const Read reads[] = {
        { 0x534560, 0x05, 0 }, { 0x534560, 0x2C, 1 }, { 0x534560, 0x18, 2 }, { 0x534560, 0x0D, 3 },
        { 0x534560, 0x43, 4 }, { 0x534560, 0x50, 5 }, { 0x534560, 0x5D, 6 }, { 0x534560, 0x6A, 7 },
        { 0x534560, 0x11C, 9 }, { 0x5347A0, 0x28, 9 }, { 0x5347A0, 0x58, 8 }, { 0x534410, 0x01, 8 } };
    for (const auto& r : reads)
        if (!PatchAbsolute(r.va, r.offset, kGlobals[r.index], globals + r.index)) return false;
    return PatchCall(0x534560, 0x14D, 0x534420, reinterpret_cast<void*>(RegisterStub))
        && PatchCall(0x5347A0, 0x5E, 0x5ADA30, reinterpret_cast<void*>(UnregisterStub))
        && PatchCall(0x534770, 0x03, 0x5347A0, Entry(0x5347A0));
}

#ifdef FRAGTUNE_HOOKED
#include "../../../source/hooks/ReplacementsBatch5.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0xEBE668) return globals + 0;
    if (va == 0xE93650) return globals + 1;
    if (va == 0xE7DE90) return globals + 2;
    if (va == 0xEBE5EC) return globals + 3;
    if (va == 0xE0348C) return globals + 4;
    if (va == 0xE03490) return globals + 5;
    if (va == 0xE91DB8) return globals + 6;
    if (va == 0x108434C) return globals + 7;
    if (va == 0x18A8448) return globals + 8;
    if (va == 0x19AB8DC) return globals + 9;
    if (va == 0x534420) return reinterpret_cast<void*>(&RegisterStub);
    if (va == 0x5ADA30) return reinterpret_cast<void*>(&UnregisterStub);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static u32 coverage[4];  // cambia de asignador: no / sí; libera this: no / sí
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    slotsAddress = U(slots);
    allocatorTable[2] = reinterpret_cast<void*>(AllocateStub);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    for (unsigned i = 0; i < 4; ++i) allocators[i] = U(allocatorTable);
    for (unsigned i = 0; i < 2; ++i) {
        u32* const block = blocks + 24 * i;
        block[0x08 / 4] = RandomAllocator();
        block[0x18 / 4] = (Random() & 1) ? block[0x08 / 4] : RandomAllocator();
        block[0x4C / 4] = Random() % 3;
        block[0x50 / 4] = RandomAllocator();
    }
    slots[0] = U(blocks + 24 * (Random() % 2));
    globals[9] = U(managers + 16 * (Random() % 4));
    for (u32 offset : { 0x60u, 0x828u, 0x838u }) Put32(self + offset, RandomMemory());
    const u32 flags = Random();
    if (!original) { ++coverage[(managers[(globals[9] - U(managers)) / 4 + 10] >> 17) & 1]; ++coverage[2 + (flags & 1)]; }
    trace.clear();
    u32 eax = 0;
    void* entry = original ? Entry(va) : nullptr;
#ifdef FRAGTUNE_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        entry = reiv::hooks::HookedByVa(va);
    }
#endif
    if (va == 0x534560) {
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*)>(entry)(self) : U(fragTuneStruct::Construct(self, deps));
    } else if (va == 0x5347A0) {  // void: no se compara EAX
        if (entry) reinterpret_cast<void(__fastcall*)(void*)>(entry)(self);
        else fragTuneStruct::Destruct(self, deps);
    } else if (va == 0x534770) {
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(entry)(self, nullptr, flags)
                       : U(fragTuneStruct::ScalarDeletingDestructor(self, flags, deps));
    } else {
        eax = entry ? reinterpret_cast<u32(__cdecl*)()>(entry)() : fragTuneStruct::Slot1(deps);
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
    deps = { nullptr, 0xEB78F8, 0xD52950, 0xD55F2C, 0xE7626C, globals, globals + 1, globals + 2, globals + 3,
             globals + 4, globals + 5, globals + 6, globals + 7, globals + 8, globals + 9, Slots,
             RegisterStub, UnregisterStub };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; unsigned char bits; };
        const Mutation mutations[] = {
            { 0x534560, 0x0B1, 1 },   // capacidad 0x800 en +0x58
            { 0x534560, 0x125, 1 },   // bit del objeto global que cambia de asignador
            { 0x534560, 0x18C, 1 },   // primera clave en +0x2FC
            { 0x5347A0, 0x00A, 4 },   // vtable inicial
            { 0x5347A0, 0x05D, 4 },   // puntero liberado en +0x838
            { 0x5347A0, 0x078, 1 },   // decremento del anidamiento
            { 0x534770, 0x00C, 1 },   // bit de flags que libera
            { 0x534410, 0x001, 4 },   // global que devuelve la ranura 1
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            if (!Load()) return 2;
            Entry(m.va)[m.offset] ^= m.bits;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/8\n", detected);
        return detected == 8 ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    for (u32 c : coverage) if (!c) { std::printf("rama sin cubrir\n"); return 1; }
    std::printf("4 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
