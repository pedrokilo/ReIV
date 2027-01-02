// Banco aislado de rage::SkyDome: cuerpos originales leídos del EXE contra source/. Las llamadas
// externas son stubs que anotan argumentos y un resumen de la memoria, y la modifican para ver orden
// y relecturas. Las dos que reciben el objeto en ESI se adaptan con bytes de código máquina.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/suite/src/shadercontrollers/SkyDome.h"

using u32 = std::uint32_t;
using reiv::rage::SkyDome;
using reiv::rage::SkyDomeDependencies;
static unsigned char arena[0x2000];
static unsigned char* const self = arena + 0x100;        // 0x330 bytes
static u32* const objects = reinterpret_cast<u32*>(arena + 0x800);  // 16 objetos de 16 bytes
static u32* const globals = reinterpret_cast<u32*>(arena + 0xA00);  // 3 globales
static u32* const allocator = reinterpret_cast<u32*>(arena + 0xB00);
static u32* const block = reinterpret_cast<u32*>(arena + 0xB10);    // {0,0,asignador}
static u32* const slots = reinterpret_cast<u32*>(arena + 0xB20);
static u32 slotsAddress;                                  // lo que el original lee en lugar de fs:[0x2C]
static void* objectTable[1];
static void* allocatorTable[4];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static void Put16(void* at, u32 v) { std::memcpy(at, &v, 2); }
static u32 RandomObject() { return (Random() & 3) ? U(objects + 4 * (Random() % 16)) : 0; }

static void Log(u32 id, u32 a, u32 b = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, hash });
}
static void Disturb() {
    if (!(Random() % 2)) Put32(self + 0x2C4 + 4 * (Random() % 10), RandomObject());
    if (!(Random() % 3)) Put16(reinterpret_cast<unsigned char*>(objects + 4 * (Random() % 16)) + 0x0A, Random() % 3);
    if (!(Random() % 4)) globals[Random() % 3] = Random();
    if (!(Random() % 4)) Put32(self, Random());
}
static void __fastcall DeleteStub(void* object, void*, u32 flags) { Log(1, U(object), flags); Disturb(); }
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(2, U(a), U(memory)); Disturb(); }
static void __fastcall Construct52C1B0(void* o) { Log(3, U(o)); Disturb(); }
static void __fastcall Construct54A220(void* o) { Log(4, U(o)); Disturb(); }
static void __fastcall Destruct52C330(void* o) { Log(5, U(o)); Disturb(); }
static void __fastcall Release61FEE0(void* o) { Log(6, U(o)); Disturb(); }
static void __cdecl Destroy52E8B0(void* o) { Log(7, U(o)); Disturb(); }
static void __cdecl Destruct54A2E0(void* o) { Log(8, U(o)); Disturb(); }

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static SkyDomeDependencies deps;
static void __fastcall OwnDestruct(void* object) { SkyDome::Destruct(object, deps); }

// rva original, tamaño, posición en la copia
struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0xC826B0, 200, 0 }, { 0x52E6F0, 438, 0x200 }, { 0x52DA30, 44, 0x400 } };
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
static bool PatchGlobal(u32 offset, u32 address, const u32* replacement) {
    unsigned char* const at = Entry(0xC826B0) + offset + 4;  // movss xmm0, [abs]
    u32 found; std::memcpy(&found, at, 4);
    if (found != address) return false;
    Put32(at, U(replacement));
    return true;
}
// push esi; mov eax, stub; call eax; add esp, 4; ret
static unsigned char* EsiAdapter(u32 at, const void* stub) {
    unsigned char* const p = code + at;
    const unsigned char bytes[] = { 0x56, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0x83, 0xC4, 0x04, 0xC3 };
    std::memcpy(p, bytes, sizeof bytes);
    Put32(p + 2, U(stub));
    return p;
}
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
    }
    unsigned char* const tls = Entry(0x52DA30) + 0x13;  // mov eax, fs:[0x2C]
    if (tls[0] != 0x64 || tls[1] != 0xA1) return false;
    tls[0] = 0xA1; Put32(tls + 1, U(&slotsAddress)); tls[5] = 0x90;
    return PatchCall(0xC826B0, 0x0C, 0x52C1B0, reinterpret_cast<void*>(Construct52C1B0))
        && PatchCall(0xC826B0, 0x17, 0x54A220, reinterpret_cast<void*>(Construct54A220))
        && PatchGlobal(0x1C, 0xD8F340, globals) && PatchGlobal(0x69, 0xDC4D5C, globals + 1)
        && PatchGlobal(0xA2, 0xD7817C, globals + 2)
        && PatchCall(0x52E6F0, 0x14, 0x52E8B0, EsiAdapter(0x600, reinterpret_cast<void*>(Destroy52E8B0)))
        && PatchCall(0x52E6F0, 0x18B, 0x61FEE0, reinterpret_cast<void*>(Release61FEE0))
        && PatchCall(0x52E6F0, 0x1A0, 0x54A2E0, EsiAdapter(0x620, reinterpret_cast<void*>(Destruct54A2E0)))
        && PatchCall(0x52E6F0, 0x1A8, 0x52C330, reinterpret_cast<void*>(Destruct52C330))
        && PatchCall(0x52DA30, 0x03, 0x52E6F0, Entry(0x52E6F0));
}

#ifdef SKYDOME_HOOKED
#include "../../../source/hooks/ReplacementsBatch4.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x52E8B0) return code + 0x600;
    if (va == 0x54A2E0) return code + 0x620;
    if (va == 0xD8F340) return globals;
    if (va == 0xDC4D5C) return globals + 1;
    if (va == 0xD7817C) return globals + 2;
    if (va == 0x52C1B0) return reinterpret_cast<void*>(&Construct52C1B0);
    if (va == 0x54A220) return reinterpret_cast<void*>(&Construct54A220);
    if (va == 0x52C330) return reinterpret_cast<void*>(&Destruct52C330);
    if (va == 0x61FEE0) return reinterpret_cast<void*>(&Release61FEE0);
    if (va == 0x52E6F0) return reinterpret_cast<void*>(&OwnDestruct);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    slotsAddress = U(slots);
    objectTable[0] = reinterpret_cast<void*>(DeleteStub);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    for (unsigned i = 0; i < 16; ++i) {
        unsigned char* const o = reinterpret_cast<unsigned char*>(objects + 4 * i);
        Put32(o, U(objectTable));
        o[8] = static_cast<unsigned char>(Random() % 6);
        Put16(o + 0x0A, Random() % 3);
    }
    for (u32 offset = 0x2C4; offset <= 0x2E8; offset += 4) Put32(self + offset, RandomObject());
    const u32 flags = Random();
    trace.clear();
    u32 eax = 0;
    void* entry = original ? Entry(va) : nullptr;
#ifdef SKYDOME_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        entry = reiv::hooks::HookedByVa(va);
    }
#endif
    if (va == 0xC826B0) {
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*)>(entry)(self) : U(SkyDome::Construct(self, deps));
    } else if (va == 0x52E6F0) {  // void: no se compara EAX
        if (entry) reinterpret_cast<void(__fastcall*)(void*)>(entry)(self);
        else SkyDome::Destruct(self, deps);
    } else {
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(entry)(self, nullptr, flags)
                       : U(SkyDome::ScalarDeletingDestructor(self, flags, deps));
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
    deps = { nullptr, 0xDC4D64, 0xD52950, globals, globals + 1, globals + 2, Slots,
             Construct52C1B0, Construct54A220, Destruct52C330, Release61FEE0, Destroy52E8B0, Destruct54A2E0, OwnDestruct };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0xC826B0, 0x28 },   // desplazamiento del primer cero (+0x2C4)
            { 0xC826B0, 0xB8 },   // desplazamiento de la escritura en +0x32C
            { 0x52E6F0, 0x33 },   // tipo 2 que borra
            { 0x52E6F0, 0x1AF },  // vtable final
            { 0x52DA30, 0x0C },   // bit de flags que libera
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            Entry(m.va)[m.offset] ^= 1;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/5\n", detected);
        return detected == 5 ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    std::printf("3 funciones x %u semillas sin diferencias\n", seeds);
    return 0;
}
