// Banco aislado de rage::ProceduralTextureVerletWater: cuerpos originales leídos del EXE contra source/.
// Las llamadas externas son stubs que anotan argumentos y un resumen de la memoria, y la modifican para
// ver orden y relecturas. Las de convención por registros se adaptan con bytes de código máquina.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/suite/src/shadercontrollers/ProceduralTextureVerletWater.h"

using u32 = std::uint32_t;
using Class = reiv::rage::ProceduralTextureVerletWater;
using reiv::rage::ProceduralTextureVerletWaterDependencies;
static unsigned char arena[0x6000];
static unsigned char* const self = arena + 0x100;
static unsigned char* Item(u32 i) { return arena + 0x400 + 0x100 * i; }        // 16 objetos
static u32* Array(u32 i) { return reinterpret_cast<u32*>(arena + 0x1400 + 0x80 * i) + 4; }  // +4,+C,+14,+1C
static u32* const globals = reinterpret_cast<u32*>(arena + 0x1700);            // 10 globales
static u32* const names = reinterpret_cast<u32*>(arena + 0x1800);              // 8 nombres de 0x20
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x1A00);
static u32* const block = reinterpret_cast<u32*>(arena + 0x1A10);
static u32* const slots = reinterpret_cast<u32*>(arena + 0x1A20);
static u32* const device = reinterpret_cast<u32*>(arena + 0x1A30);
static unsigned char* const pool = arena + 0x2000;
static u32 poolUsed, slotsAddress;
static void* objectTable[2];
static void* allocatorTable[4];
static void* deviceTable[4];
static void* deviceObject;
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static void Put16(void* at, u32 v) { std::memcpy(at, &v, 2); }
static u32 RandomItem() { return U(Item(Random() % 16)); }

static void Log(u32 id, u32 a, u32 b = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, hash });
}
static void Disturb() {
    if (!(Random() % 3)) Put32(self + 0x84 + 4 * (Random() % 3), RandomItem());
    if (!(Random() % 3)) Put32(self + 0x2C, Random() % 9);
    if (!(Random() % 4)) Put16(self + 8 + 8 * (Random() % 4), Random() % 5);
    if (!(Random() % 4)) Put16(Item(Random() % 16) + 0x0A, Random() % 3);
    if (!(Random() % 4)) globals[Random() % 10] = Random();
    if (!(Random() % 4)) Array(2)[Random() % 12] = RandomItem();
}
static void __fastcall DeleteStub(void* o, void*, u32 flags) { Log(1, U(o), flags); Disturb(); }
static void __fastcall ReloadStub(void* o) { Log(2, U(o)); Disturb(); }
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(3, U(a), U(memory)); Disturb(); }
static void* __fastcall AllocStub(void* a, void*, u32 size, u32 align, u32 zero) {
    Log(4, U(a), size); Log(4, align, zero); Disturb();
    return pool + 0x40 * (poolUsed++ % 16);
}
static u32 __fastcall TextureStub(void* d, void*, void* name, u32 zero) { Log(5, U(d), U(name)); Log(5, zero, 0); Disturb(); return Random(); }
static void __cdecl Register54AEE0(void* o, u32 g) { Log(6, U(o), g); Disturb(); }
static void __cdecl Register54AF90(void* o, u32 g) { Log(7, U(o), g); Disturb(); }
static void __cdecl Register54B040(void* o, u32 g) { Log(8, U(o), g); Disturb(); }
static void __cdecl Call548C70(u32 g, u32 v) { Log(9, g, v); Disturb(); }
static bool __cdecl Compare5AFA50(void* delegate, const void* candidate) {
    const u32* c = static_cast<const u32*>(candidate);
    Log(10, U(delegate), c[0]); Log(10, c[2], c[3]);  // c[1] es pila sin inicializar en el original
    Disturb();
    return !(Random() & 1);
}
static void __cdecl ThunkStub(void* delegate, void* owner) { Log(11, U(delegate), U(owner)); Disturb(); }
static void __stdcall Render549B60(void* o) { Log(12, U(o)); Disturb(); }
static void __fastcall Load575E60(void* item, void*, void* owner) { Log(13, U(item), U(owner)); Disturb(); }
static void __cdecl Load575FD0(void* item, void* owner) { Log(14, U(item), U(owner)); Disturb(); }

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static ProceduralTextureVerletWaterDependencies deps;

struct Body { u32 va, size, at; };
static const Body bodies[] = {
    { 0x549690, 0x150, 0 }, { 0x549810, 0x45, 0x200 }, { 0x5497E0, 0x2C, 0x280 }, { 0x549860, 0x21A, 0x300 },
    { 0x549A80, 0x66, 0x600 }, { 0x549AF0, 0x5A, 0x680 }, { 0x549B50, 7, 0x700 }, { 0x548B40, 6, 0x720 },
    { 0x575C00, 0x1FB, 0x800 }, { 0x575E00, 0x56, 0xA00 } };
static const unsigned bodyCount = sizeof bodies / sizeof bodies[0];
static unsigned char* code;
static std::vector<unsigned char> image;
static const Body& Find(u32 va) { for (const auto& b : bodies) if (b.va == va) return b; return bodies[0]; }
static unsigned char* Entry(u32 va) { return code + Find(va).at; }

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
    if ((call[0] != 0xE8 && call[0] != 0xE9) || va + offset + 5 + relative != target) return false;
    Put32(call + 1, U(replacement) - U(call) - 5);
    return true;
}
static unsigned PatchWord(u32 va, u32 value, const void* replacement) {
    unsigned count = 0;
    for (u32 i = 0; i + 4 <= Find(va).size; ++i)
        if (!std::memcmp(Entry(va) + i, &value, 4)) { Put32(Entry(va) + i, U(replacement)); ++count; i += 3; }
    return count;
}
// mov eax, fs:[0x2C] / mov reg, fs:[0x2C] -> lectura de slotsAddress (prefijo 64 sustituido por nop).
static unsigned PatchTls(u32 va) {
    unsigned count = 0;
    unsigned char* const p = Entry(va);
    for (u32 i = 0; i + 7 <= Find(va).size; ++i) {
        if (p[i] != 0x64) continue;
        const u32 at = p[i + 1] == 0xA1 ? i + 2 : (p[i + 1] == 0x8B && (p[i + 2] & 0xC7) == 5) ? i + 3 : 0;
        u32 disp = 0;
        if (at) std::memcpy(&disp, p + at, 4);
        if (disp != 0x2C) continue;
        p[i] = 0x90; Put32(p + at, U(&slotsAddress)); ++count;
    }
    return count;
}
static unsigned char* Emit(u32 at, const std::vector<unsigned char>& bytes, u32 offset, const void* target, bool relative) {
    unsigned char* const p = code + at;
    std::memcpy(p, bytes.data(), bytes.size());
    Put32(p + offset, relative ? U(target) - U(p) - offset - 4 : U(target));
    return p;
}
// push edi; push eax; mov ecx, stub; call ecx; add esp, 8; ret
static unsigned char* EaxEdi(u32 at, const void* stub) {
    return Emit(at, { 0x57, 0x50, 0xB9, 0, 0, 0, 0, 0xFF, 0xD1, 0x83, 0xC4, 8, 0xC3 }, 3, stub, false);
}
// push [esp+4]; push eax; mov ecx, stub; call ecx; add esp, 8; ret 4
static unsigned char* EaxStack(u32 at, const void* stub) {
    return Emit(at, { 0xFF, 0x74, 0x24, 4, 0x50, 0xB9, 0, 0, 0, 0, 0xFF, 0xD1, 0x83, 0xC4, 8, 0xC2, 4, 0 }, 6, stub, false);
}
// push esi; mov esi, ecx; mov eax, body; call eax; pop esi; ret
static unsigned char* EsiEntry(u32 at, const void* target) {
    return Emit(at, { 0x56, 0x8B, 0xF1, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0x5E, 0xC3 }, 4, target, false);
}
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
    }
    const u32 ctor = 0x549690;
    bool ok = PatchWord(ctor, 0xDCE034, globals) == 1 && PatchWord(ctor, 0x1084450, globals + 1) == 1
        && PatchWord(ctor, 0xE03490, globals + 2) == 1 && PatchWord(ctor, 0xE93650, globals + 3) == 1
        && PatchWord(ctor, 0xEBE13C, globals + 4) == 1 && PatchWord(ctor, 0xEBDFE4, globals + 5) == 1
        && PatchWord(0x549860, 0xE91DB4, globals + 6) == 1 && PatchWord(0x549860, 0x18A8630, &deviceObject) == 2
        && PatchWord(0x549860, 0x19AC988, globals + 7) == 5 && PatchWord(0x548B40, 0x18A8454, globals + 8) == 1;
    ok = ok && PatchTls(0x5497E0) == 1 && PatchTls(0x549860) == 3 && PatchTls(0x575C00) == 4;
    return ok && PatchCall(0x5497E0, 3, 0x549810, Entry(0x549810))
        && PatchCall(0x549810, 0x40, 0x575C00, Entry(0x575C00))
        && PatchCall(0x549860, 0x549A6E - 0x549860, 0x54B040, EaxEdi(0xC00, reinterpret_cast<void*>(Register54B040)))
        && PatchCall(0x549860, 0x54993C - 0x549860, 0x54AEE0, EaxEdi(0xC20, reinterpret_cast<void*>(Register54AEE0)))
        && PatchCall(0x549860, 0x5499D5 - 0x549860, 0x54AF90, EaxEdi(0xC40, reinterpret_cast<void*>(Register54AF90)))
        && PatchCall(0x549860, 0x54994C - 0x549860, 0x548C70, EaxStack(0xC60, reinterpret_cast<void*>(Call548C70)))
        && PatchCall(0x549860, 0x5499E6 - 0x549860, 0x548C70, code + 0xC60)
        && PatchCall(0x549A80, 0x43, 0x5AFA50, reinterpret_cast<void*>(Compare5AFA50))
        && PatchCall(0x549A80, 0x59, 0x575E00, Entry(0x575E00))
        && PatchCall(0x549B50, 1, 0x549B60, reinterpret_cast<void*>(Render549B60))
        && PatchCall(0x575E00, 0x17, 0x575E60, reinterpret_cast<void*>(Load575E60))
        && PatchCall(0x575E00, 0x37, 0x575FD0, EaxStack(0xC80, reinterpret_cast<void*>(Load575FD0)));
}

#ifdef VERLETWATER_HOOKED
#include "../../../source/hooks/ReplacementsBatch8.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0xDCE034) return globals + 0;
    if (va == 0x1084450) return globals + 1;
    if (va == 0xE03490) return globals + 2;
    if (va == 0xE93650) return globals + 3;
    if (va == 0xEBE13C) return globals + 4;
    if (va == 0xEBDFE4) return globals + 5;
    if (va == 0xE91DB4) return globals + 6;
    if (va == 0x19AC988) return globals + 7;
    if (va == 0x18A8454) return globals + 8;
    if (va == 0x18A8630) return &deviceObject;
    if (va == 0x54AEE0) return code + 0xC20;
    if (va == 0x54AF90) return code + 0xC40;
    if (va == 0x54B040) return code + 0xC00;
    if (va == 0x548C70) return code + 0xC60;
    if (va == 0x575FD0) return code + 0xC80;
    if (va == 0x5AFA50) return reinterpret_cast<void*>(&Compare5AFA50);
    if (va == 0x549B60) return reinterpret_cast<void*>(&Render549B60);
    if (va == 0x575E60) return reinterpret_cast<void*>(&Load575E60);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static void Setup(u32 seed) {
    state = seed * 2654435761u | 1;
    for (auto& b : arena) b = static_cast<unsigned char>(Random());
    poolUsed = 0;
    slotsAddress = U(slots);
    objectTable[0] = reinterpret_cast<void*>(DeleteStub);
    objectTable[1] = reinterpret_cast<void*>(ReloadStub);
    allocatorTable[2] = reinterpret_cast<void*>(AllocStub);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    deviceTable[3] = reinterpret_cast<void*>(TextureStub);
    device[0] = U(deviceTable);
    deviceObject = device;
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    for (u32 i = 0; i < 16; ++i) {
        unsigned char* const o = Item(i);
        Put32(o, U(objectTable));
        o[8] = static_cast<unsigned char>(Random() % 6);
        Put16(o + 0x0A, Random() % 3);
        unsigned char* const name = reinterpret_cast<unsigned char*>(names) + 0x20 * (i % 8);
        Put32(o + 0xC8, U(name));
        Put32(name + 0x10, U(name + 0x18));
        Put32(name + 0x14, (Random() & 1) ? U(name + 0x10) : Random());
    }
    for (u32 a = 0; a < 4; ++a) {
        for (int i = -4; i < 24; ++i) Array(a)[i] = RandomItem();
        // Solo +4, +C y +1C comprueban nulos; Slot1 usa los dos primeros de +C y +1C.
        if (a != 2) for (int i = 0; i < 5; ++i) if (!(Random() % 4) && (a == 0 || i >= 2)) Array(a)[i] = 0;
        Put32(self + 4 + 8 * a, U(Array(a)));
        Put16(self + 8 + 8 * a, Random() % 5);
        Put16(self + 0x0A + 8 * a, Random() % 2);
    }
    Put32(self, U(objectTable));
    Put32(self + 0x2C, Random() % 9);
    for (u32 offset = 0x84; offset <= 0x8C; offset += 4) Put32(self + offset, RandomItem());
    Put32(self + 0x9C, U(reinterpret_cast<void*>(ThunkStub)));
    if (!(seed % 8)) Put32(self + 0x28, 0x7FA00000u | seed);   // sNaN: fld/fstp lo vuelve silencioso
    if (!(seed % 7)) globals[0] = 0x7F800001u + seed;
}
static Result Run(u32 va, u32 seed, bool original) {
    Setup(seed);
    if (va == 0x549810 || va == 0x5497E0) {
        if (!(Random() % 3)) Put32(self + 0x84, 0);
        if (!(Random() % 3)) Put32(self + 0x88, 0);
    }
    const u32 flags = Random();
    trace.clear();
    u32 eax = 0;
    void* hooked = original ? static_cast<void*>(Entry(va)) : nullptr;
#ifdef VERLETWATER_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        hooked = reiv::hooks::HookedByVa(va);
    }
#endif
    unsigned char* const entry = static_cast<unsigned char*>(hooked);
    using Thiscall = u32(__fastcall*)(void*);
    switch (va) {
    case 0x549690:
        if (entry) eax = reinterpret_cast<Thiscall>(Emit(0xD00, { 0x8B, 0xC1, 0xE9, 0, 0, 0, 0 }, 3, entry, true))(self);
        else eax = U(Class::Construct(self, deps));
        // +0x94 y +0xA4: el original copia pila sin inicializar.
        std::memset(self + 0x94, 0, 4); std::memset(self + 0xA4, 0, 4);
        break;
    case 0x549810: if (entry) reinterpret_cast<Thiscall>(EsiEntry(0xD20, entry))(self); else Class::Destruct(self, deps); break;
    case 0x5497E0:
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(entry)(self, nullptr, flags)
                       : U(Class::ScalarDeletingDestructor(self, flags, deps));
        break;
    case 0x549860: if (entry) reinterpret_cast<Thiscall>(entry)(self); else Class::Slot1(self, deps); break;
    case 0x549A80:
        eax = entry ? reinterpret_cast<Thiscall>(entry)(self) & 0xFF : static_cast<u32>(Class::Slot2(self, deps));
        break;
    case 0x549AF0: if (entry) reinterpret_cast<Thiscall>(entry)(self); else Class::Slot3(self); break;
    case 0x549B50: if (entry) reinterpret_cast<Thiscall>(entry)(self); else Class::Slot4(self, deps); break;
    case 0x548B40: eax = entry ? reinterpret_cast<Thiscall>(entry)(self) : Class::Slot5(deps); break;
    case 0x575C00: if (entry) reinterpret_cast<Thiscall>(entry)(self); else Class::ParentDestruct(self, deps); break;
    default: if (entry) reinterpret_cast<Thiscall>(EsiEntry(0xD40, entry))(self); else Class::ParentLoad(self, deps); break;
    }
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}

// Con un cuerpo mutado, una excepción también cuenta como detección.
static bool SameMutated(u32 va, u32 seed) {
    __try { return Same(va, seed); } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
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
    deps = { nullptr, 0xEB807C, 0xEB7FE0, 0xD52950, 0xEB7FFC, 0xEB801C, 0xEB803C, 0x549100, 0x54B230, 0x54B240,
             globals, globals + 1, globals + 2, globals + 3, globals + 4, globals + 5, globals + 6,
             &deviceObject, globals + 7, globals + 8, Slots,
             Register54AEE0, Register54AF90, Register54B040, Call548C70, Compare5AFA50, Render549B60,
             Load575E60, Load575FD0 };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) { std::printf("no carga\n"); return 2; }
    const u32 seeds = 4000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        // Un byte alterado en cada cuerpo original (desplazamiento o inmediato).
        struct Mutation { u32 va, address; };
        const Mutation mutations[] = {
            { 0x549690, 0x5496F2 },  // inmediato 2 de +0x2C
            { 0x549810, 0x54982A },  // +0x84 puesto a cero
            { 0x5497E0, 0x5497EC },  // bit de flags
            { 0x549860, 0x549894 },  // tamaño 0x100
            { 0x549A80, 0x549AE0 },  // retorno bool
            { 0x549AF0, 0x549AFB },  // destino del fstp
            { 0x549B50, 0x549B50 },  // push ecx -> push edx
            { 0x548B40, 0x548B41 },  // global leído
            { 0x575C00, 0x575C7D },  // tipo 4 que borra
            { 0x575E00, 0x575E52 },  // desplazamiento +0x24
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            unsigned char* const at = Entry(m.va) + (m.address - m.va);
            if (m.va == 0x549B50) *at = 0x52;
            else if (m.va == 0x548B40) Put32(at, U(globals + 9));
            else *at ^= m.va == 0x549A80 ? 1 : 4;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !SameMutated(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X\n", m.address);
        }
        std::printf("mutaciones detectadas: %u/%u\n", detected, bodyCount);
        return detected == bodyCount ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    std::printf("%u funciones x %u semillas sin diferencias\n", bodyCount, seeds);
    return 0;
}
