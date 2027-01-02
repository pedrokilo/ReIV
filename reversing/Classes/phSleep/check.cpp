// Banco aislado de rage::phSleep: cuerpos originales leídos del EXE contra source/. Las llamadas
// externas son stubs que anotan argumentos y un resumen de la memoria, y la modifican para ver orden
// y relecturas. 0x0069AEA0 recibe this en ESI y una salida en EDI: se adapta con bytes de código
// máquina. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/physics/phSleep.h"

using u32 = std::uint32_t;
using reiv::rage::phSleep;
using reiv::rage::phSleepDependencies;
static unsigned char arena[0x400];
static unsigned char* const self = arena + 0x100;
static u32* const globals = reinterpret_cast<u32*>(arena + 0x200);    // 0xFD2858, 0xFD285C, 0x10BF564
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x300);
static u32* const block = reinterpret_cast<u32*>(arena + 0x310);      // {0,0,asignador}
static u32* const slots = reinterpret_cast<u32*>(arena + 0x320);
static u32 slotsAddress;                                              // lo que el original lee en lugar de fs:[0x2C]
static const void* slot1Entry;                                        // lo que lee en 0x00EBBCE4
static void* allocatorTable[4];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
// Pocos valores distintos para que haya igualdades, mayores, menores y no ordenados.
static u32 RandomBits() {
    static const u32 values[] = { 0, 0x80000000u, 0x3F800000u, 0x40000000u, 0xBF800000u, 0x7F800000u,
        0xFF800000u, 0x7FC00001u, 0x7F800001u, 0x00000001u, 0x80000001u, 0x3F800001u };
    return Random() % 4 ? values[Random() % 12] : Random();
}
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }

static void Log(u32 id, u32 a, u32 b = 0, u32 c = 0, u32 d = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, d, hash });
}
static void Disturb() { if (!(Random() % 2)) Put32(self + 4 * (Random() % 12), RandomBits()); }
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(1, U(a), U(memory)); Disturb(); }
static void __stdcall VectorStub(void* array, u32 size, u32 count, u32 destructor) {
    Log(2, U(array), size, count, destructor);
    Disturb();
}
static void __fastcall Slot1Stub(void* object) { Log(3, U(object)); Disturb(); }
// Escribe las cinco salidas sin leerlas, como el original.
static void __stdcall MeasureStub(void* object, float* out1, u32 first, u32 second, float* out2, float* out3,
    float* out4, float* out5) {
    Log(4, U(object), first, second);
    for (float* out : { out1, out2, out3, out4, out5 }) Put32(out, RandomBits());
    Disturb();
}
static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static void Vector(void*, void* array, u32 size, u32 count, u32 destructor) { VectorStub(array, size, count, destructor); }
static void Measure(void*, void* object, float* out1, u32 first, u32 second, float* out2, float* out3, float* out4,
    float* out5) {
    MeasureStub(object, out1, first, second, out2, out3, out4, out5);
}
static phSleepDependencies deps;

struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0x697E40, 0x6C, 0 }, { 0x6975C0, 7, 0x80 }, { 0x697EB0, 0x43, 0x100 },
    { 0x69AD80, 0x67, 0x180 }, { 0x69AE90, 8, 0x200 }, { 0x69B1F0, 0x8C, 0x280 } };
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
static bool PatchGlobal(u32 va, u32 offset, u32 address, const void* replacement) {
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
    // mov ecx, fs:[0x2C] -> mov ecx, [slotsAddress]; nop
    unsigned char* tls = Entry(0x697E40) + 0x2B;
    if (tls[0] != 0x64 || tls[1] != 0x8B || tls[2] != 0x0D) return false;
    tls[0] = 0x8B; tls[1] = 0x0D; Put32(tls + 2, U(&slotsAddress)); tls[6] = 0x90;
    // mov eax, fs:[0x2C] -> mov eax, [slotsAddress]; nop
    tls = Entry(0x697E40) + 0x52;
    if (tls[0] != 0x64 || tls[1] != 0xA1) return false;
    tls[0] = 0xA1; Put32(tls + 1, U(&slotsAddress)); tls[5] = 0x90;
    // pop eax; push edi; push esi; push eax; jmp MeasureStub
    unsigned char* const adapter = code + 0x400;
    const unsigned char bytes[] = { 0x58, 0x57, 0x56, 0x50, 0xE9, 0, 0, 0, 0 };
    std::memcpy(adapter, bytes, sizeof bytes);
    Put32(adapter + 5, U(reinterpret_cast<void*>(MeasureStub)) - U(adapter + 9));
    return PatchCall(0x697E40, 0x1D, 0x401240, reinterpret_cast<void*>(VectorStub))
        && PatchCall(0x69B1F0, 0x31, 0x69AEA0, adapter)
        && PatchGlobal(0x697EB0, 0x0A, 0xFD2858, globals)
        && PatchGlobal(0x697EB0, 0x17, 0xFD285C, globals + 1)
        && PatchGlobal(0x697EB0, 0x24, 0x10BF564, globals + 2)
        && PatchGlobal(0x69AD80, 0x13, 0xFD2858, globals)
        && PatchGlobal(0x69AD80, 0x20, 0xFD285C, globals + 1)
        && PatchGlobal(0x69AD80, 0x2D, 0x10BF564, globals + 2)
        && PatchGlobal(0x69AD80, 0x5D, 0xEBBCE4, &slot1Entry);
}

#ifdef SLEEP_HOOKED
#include "../../../source/hooks/ReplacementsBatch7.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x69AEA0) return code + 0x400;
    if (va == 0xFD2858) return globals;
    if (va == 0xFD285C) return globals + 1;
    if (va == 0x10BF564) return globals + 2;
    if (va == 0xEBBCE4) return &slot1Entry;
    if (va == 0x401240) return reinterpret_cast<void*>(&VectorStub);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, RandomBits());
    slotsAddress = U(slots);
    slot1Entry = reinterpret_cast<void*>(Slot1Stub);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    const u32 flags = Random(), pointer = Random() % 3 ? Random() : 0, first = RandomBits(), second = RandomBits();
    float a, b; std::memcpy(&a, &first, 4); std::memcpy(&b, &second, 4);
    trace.clear();
    u32 eax = 0;
    void* entry = original ? Entry(va) : nullptr;
#ifdef SLEEP_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        entry = reiv::hooks::HookedByVa(va);
    }
#endif
    using Thiscall1 = u32(__fastcall*)(void*, void*, u32);
    switch (va) {
    case 0x697E40:
        eax = entry ? reinterpret_cast<Thiscall1>(entry)(self, nullptr, flags)
                    : U(phSleep::DeletingDestructor(self, flags, deps));
        break;
    case 0x6975C0:  // void: EAX no se compara
        if (entry) reinterpret_cast<void(__fastcall*)(void*)>(entry)(self);
        else phSleep::Destructor(self, deps);
        break;
    case 0x697EB0:  // void: EAX no se compara
        if (entry) reinterpret_cast<void(__fastcall*)(void*)>(entry)(self);
        else phSleep::DefaultConstructor(self, deps);
        break;
    case 0x69AD80:
        eax = entry ? reinterpret_cast<Thiscall1>(entry)(self, nullptr, pointer)
                    : U(phSleep::Constructor(self, pointer, deps));
        break;
    case 0x69AE90:  // void: EAX no se compara
        if (entry) reinterpret_cast<void(__fastcall*)(void*)>(entry)(self);
        else phSleep::Slot1(self);
        break;
    default:  // bool: solo AL
        eax = entry ? reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32)>(entry)(self, nullptr, first, second) & 0xFF
                    : static_cast<u32>(phSleep::Slot2(self, a, b, deps));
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
    deps = { nullptr, 0xEBBCE0, 0x6975C0, globals, globals + 1, globals + 2, &slot1Entry, Slots, Vector, Measure };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 20000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; };
        const Mutation mutations[] = {
            { 0x697E40, 0x1B },  // tamaño de elemento del vector
            { 0x6975C0, 0x02 },  // vtable
            { 0x697EB0, 0x30 },  // constante +0x10
            { 0x69AD80, 0x4C },  // constante +0x20
            { 0x69AE90, 0x03 },  // valor de +0x18
            { 0x69B1F0, 0x3A },  // desplazamiento del límite +0x08
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            Entry(m.va)[m.offset] ^= 1;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/6\n", detected);
        return detected == 6 ? 0 : 1;
    }
    unsigned truths = 0;
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s) {
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
            if (b.va == 0x69B1F0) truths += Run(b.va, s, false).eax;
        }
    if (!truths || truths == seeds) { std::printf("Slot2 sin cubrir ambos resultados\n"); return 1; }
    std::printf("6 funciones x %u semillas sin diferencias (Slot2 cierto en %u)\n", seeds, truths);
    return 0;
}
