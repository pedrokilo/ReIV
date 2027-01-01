// Banco aislado de rage::rmPtfxShader: cuerpos originales leídos del EXE contra source/. Las llamadas
// externas (borrado de elementos y asignador) son stubs que anotan argumentos y un resumen de la
// memoria, y la modifican para ver orden y relecturas. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/suite/src/rmptfx/rmPtfxShader.h"

using u32 = std::uint32_t;
using reiv::rage::rmPtfxShader;
static unsigned char arena[0x1000];
static unsigned char* const self = arena + 0x100;
static unsigned char* const fresh = arena + 0x200;   // bloque que "reserva" Create
static u32* const arrays = reinterpret_cast<u32*>(arena + 0x300);     // 2 x 16
static u32* const elements = reinterpret_cast<u32*>(arena + 0x400);   // 16 objetos de 1 dword
static u32* const slots = reinterpret_cast<u32*>(arena + 0x500);      // slots[0] -> bloque
static u32* const blocks = reinterpret_cast<u32*>(arena + 0x600);     // 2 x {0,0,asignador}
static u32* const allocators = reinterpret_cast<u32*>(arena + 0x700); // 2 objetos
static u32* const global = reinterpret_cast<u32*>(arena + 0x800);
static u32 slotsAddress;                              // lo que el original lee en lugar de fs:[0x2C]
static void* elementTable[1];
static void* allocatorTable[4];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static void Put16(void* at, u32 v) { std::memcpy(at, &v, 2); }

static void Log(u32 id, u32 a, u32 b = 0, u32 c = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, hash });
}
static void Disturb() {
    if (Random() & 1) slots[0] = U(blocks + 4 * (Random() & 1));
    if (!(Random() % 3)) Put16(self + 0x18, Random() % 9);
    if (!(Random() % 3)) Put16(self + 0x1A, Random() & 1);
    if (!(Random() % 3)) Put32(self + 0x14, U(arrays + 16 * (Random() & 1)));
    if (!(Random() % 4)) Put32(self + 0x08, (Random() & 1) ? 0x22220000 + (Random() & 0xFFF) : 0);
    if (!(Random() % 4)) Put32(self + 0x04, (Random() & 1) ? 0x33330000 + (Random() & 0xFFF) : 0);
}
static void __fastcall DeleteElement(void* object, void*, u32 flags) { Log(1, U(object), flags); Disturb(); }
static void __fastcall FreeStub(void* allocator, void*, void* memory) { Log(2, U(allocator), U(memory)); Disturb(); }
static void* __fastcall AllocateStub(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Log(3, U(allocator), size, alignment); trace.push_back(extra);
    return (Random() & 3) ? fresh : nullptr;
}

struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0x554B30, 0x8A, 0 }, { 0x554BC0, 6, 0x100 }, { 0x554BD0, 0x2C, 0x200 }, { 0x556740, 0x45, 0x300 } };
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
// mov reg, fs:[0x2C] -> mov reg, [slotsAddress] + nop
static bool PatchTls(u32 va, u32 offset) {
    unsigned char* const p = Entry(va) + offset;
    if (p[0] != 0x64) return false;
    if (p[1] == 0xA1) { p[0] = 0xA1; Put32(p + 1, U(&slotsAddress)); p[5] = 0x90; }
    else if (p[1] == 0x8B) { p[0] = 0x8B; p[1] = p[2]; Put32(p + 2, U(&slotsAddress)); p[6] = 0x90; }
    else return false;
    return true;
}
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
    }
    unsigned char* const call = Entry(0x554BD0) + 3;
    u32 relative; std::memcpy(&relative, call + 1, 4);
    if (call[0] != 0xE8 || 0x554BD8 + relative != 0x554B30) return false;
    Put32(call + 1, U(Entry(0x554B30)) - U(call) - 5);
    u32 address; std::memcpy(&address, Entry(0x554BC0) + 1, 4);
    if (address != 0x18A847C) return false;
    Put32(Entry(0x554BC0) + 1, U(global));
    return PatchTls(0x554B30, 0x3D) && PatchTls(0x554B30, 0x58) && PatchTls(0x554B30, 0x73)
        && PatchTls(0x554BD0, 0x13) && PatchTls(0x556740, 0);
}

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }

#ifdef SHADER_HOOKED
#include "../../../source/hooks/ReplacementsBatch3.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* const* BankSlots(void*) { return reinterpret_cast<void* const*>(slots); }
static void* BankMap(std::uint32_t va) {
    if (va == 0x18A847C) return global;
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    slotsAddress = U(slots);
    elementTable[0] = reinterpret_cast<void*>(DeleteElement);
    allocatorTable[2] = reinterpret_cast<void*>(AllocateStub);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    for (unsigned i = 0; i < 2; ++i) { blocks[4 * i + 2] = U(allocators + i); allocators[i] = U(allocatorTable); }
    slots[0] = U(blocks);
    for (unsigned i = 0; i < 16; ++i) elements[i] = U(elementTable);
    for (unsigned i = 0; i < 32; ++i) arrays[i] = (Random() & 3) ? U(elements + Random() % 16) : 0;
    Put32(self + 0x14, (Random() & 7) ? U(arrays) : 0);
    u32 count = Random() % 9;
    u32 array; std::memcpy(&array, self + 0x14, 4);
    if (!array) count = 0;  // array nulo solo sin elementos
    Put16(self + 0x18, count);
    Put16(self + 0x1A, (Random() & 3) ? 8 + Random() % 9 : 0);
    Put32(self + 0x08, (Random() & 1) ? 0x22220000 + (Random() & 0xFFF) : 0);
    Put32(self + 0x04, (Random() & 1) ? 0x33330000 + (Random() & 0xFFF) : 0);
    const u32 flags = Random();
    trace.clear();
    u32 eax = 0;
    void* entry = original ? Entry(va) : nullptr;
#ifdef SHADER_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        void* const hook = reiv::hooks::HookedByVa(va);
        entry = hook;
    }
#endif
    const reiv::rage::rmPtfxShaderDependencies deps = { nullptr, 0xEB858C, global, Slots };
    if (va == 0x554B30) {  // void: no se compara EAX
        if (entry) reinterpret_cast<void(__thiscall*)(void*)>(entry)(self);
        else rmPtfxShader::Destruct(self, deps);
    } else if (va == 0x554BC0) {
        eax = entry ? reinterpret_cast<u32(__cdecl*)()>(entry)() : rmPtfxShader::Slot1(deps);
    } else if (va == 0x554BD0) {
        eax = entry ? reinterpret_cast<u32(__thiscall*)(void*, u32)>(entry)(self, flags)
                       : U(rmPtfxShader::ScalarDeletingDestructor(self, flags, deps));
    } else {
        eax = entry ? reinterpret_cast<u32(__cdecl*)()>(entry)() : U(rmPtfxShader::Create(deps));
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
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0x554B30, 0x21 },  // flags del borrado de cada elemento
            { 0x554BC0, 0x01 },  // dirección de la global
            { 0x554BD0, 0x0C },  // bit de flags que libera
            { 0x556740, 0x3E },  // valor 1 en +0x1C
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
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    std::printf("4 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
