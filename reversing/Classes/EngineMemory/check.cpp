// Banco aislado de la parte P1 de la base del motor: cuerpos originales, leídos del EXE, contra el C++
// sobre la misma memoria sintética. TLS y los dos asignadores son sustitutos. Compara EAX (solo donde
// la función devuelve valor), bytes desapilados, registros preservados, traza y 64 KB.
// Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "rage/base/src/data/datBase.h"
#include "rage/base/src/system/engineMemory.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Memory = reiv::rage::engineMemory;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x100; }
static void* tableA[4];
static void* tableB[4];
static void* slots[1];

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }

static std::vector<u32> trace;
static unsigned allocations, frees;  // cobertura

static void Log(std::initializer_list<u32> values) {
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x100; o += 4) { u32 x; std::memcpy(&x, self + o, 4); trace.push_back(x); }
}
static u32 __fastcall AllocA(void* a, void*, u32 size, u32 alignment, u32 extra) {
    Log({ 0xA2, U(a), size, alignment, extra }); ++allocations; return Random();
}
static u32 __fastcall AllocB(void* a, void*, u32 size, u32 alignment, u32 extra) {
    Log({ 0xB2, U(a), size, alignment, extra }); ++allocations; return Random();
}
static u32 __fastcall FreeA(void* a, void*, void* memory) { Log({ 0xA3, U(a), U(memory) }); ++frees; return Random(); }
static u32 __fastcall FreeB(void* a, void*, void* memory) { Log({ 0xB3, U(a), U(memory) }); ++frees; return Random(); }

static std::vector<unsigned char> image;
static unsigned char* code;

struct Case { u32 va; const char* name; unsigned size; unsigned stack; unsigned popped; bool value; unsigned at; u8 flip; };
static const Case cases[] = {
    { 0x4011D0, "New", 0x1C, 1, 0, true, 0x17, 0x04 },                   // alineación
    { 0x5D4FE0, "NewFromAllocator18", 0x1C, 1, 0, true, 0x0A, 0x10 },    // asignador
    { 0x5B1C10, "Delete", 0x1D, 1, 0, false, 0x13, 0x10 },               // asignador
    { 0x5ABB60, "FreeMember00", 0x1B, 0, 0, false, 0x11, 0x10 },         // asignador
    { 0x4018F0, "FreeMemberF4", 0x1F, 0, 0, false, 0x02, 0x04 },         // miembro
    { 0x401910, "FreeMember04", 0x1C, 0, 0, false, 0x02, 0x0C },         // miembro
    { 0x46D1A0, "DeletingDestructor", 0x29, 1, 4, true, 0x04, 0x02 },    // máscara de flags
    { 0x50E980, "Destructor0050E980", 0x16, 0, 0, true, 0x04, 0x04 },    // campo puesto a cero
};
static unsigned char* Entry(const Case& c) { return code + 0x40 * (&c - cases); }

static bool Load(const char* path) {
    FILE* file = nullptr;
    if (fopen_s(&file, path, "rb")) return false;
    std::fseek(file, 0, SEEK_END);
    image.resize(std::ftell(file));
    std::fseek(file, 0, SEEK_SET);
    const bool read = std::fread(image.data(), 1, image.size(), file) == image.size();
    std::fclose(file);
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code) return false;
    std::memset(code, 0xCC, 0x1000);
    const auto* const nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(
        image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* const section = IMAGE_FIRST_SECTION(nt);
    for (const auto& c : cases) {
        const u32 rva = c.va - nt->OptionalHeader.ImageBase;
        unsigned patched = 0;
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            if (rva < section[i].VirtualAddress || rva >= section[i].VirtualAddress + section[i].SizeOfRawData) continue;
            std::memcpy(Entry(c), image.data() + section[i].PointerToRawData + rva - section[i].VirtualAddress, c.size);
        }
        if (Entry(c)[c.size - 1] != 0xC3 && Entry(c)[c.size - 3] != 0xC2) return false;  // acaba en ret / ret n
        // mov eax|ecx, fs:[0x2C]  ->  mov eax|ecx, &tabla de ranuras sintética
        static const u8 viaEax[] = { 0x64, 0xa1, 0x2c, 0, 0, 0 };
        static const u8 viaEcx[] = { 0x64, 0x8b, 0x0d, 0x2c, 0, 0, 0 };
        for (unsigned i = 0; i + 6 <= c.size; ++i) {
            unsigned char* const at = Entry(c) + i;
            const bool eax = !std::memcmp(at, viaEax, 6);
            if (!eax && (i + 7 > c.size || std::memcmp(at, viaEcx, 7))) continue;
            std::memset(at, 0x90, eax ? 6 : 7);
            at[0] = eax ? 0xB8 : 0xB9;
            W(at, 1, U(slots));
            ++patched;
        }
        if (patched != (c.va == 0x50E980 ? 0u : 1u)) return false;
    }
    return true;
}

// Devuelve el argumento de pila.
static u32 Setup(const Case& c, u32 seed) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    tableA[2] = reinterpret_cast<void*>(&AllocA); tableA[3] = reinterpret_cast<void*>(&FreeA);
    tableB[2] = reinterpret_cast<void*>(&AllocB); tableB[3] = reinterpret_cast<void*>(&FreeB);
    slots[0] = R(0);
    W(R(0), 0x08, U(R(1)));
    W(R(0), 0x18, U(R(2)));
    W(R(1), 0, U(tableA));
    W(R(2), 0, U(tableB));
    for (unsigned field : { 0x00u, 0x04u, 0xF4u }) W(self, field, Random() % 3 ? U(R(10 + Random() % 30)) : 0);
    if (c.va == 0x5B1C10) return Random() % 3 ? U(R(10 + Random() % 30)) : 0;
    return c.va == 0x46D1A0 ? Random() % 4 : Random();
}

static void* const* BankSlots(void*) { return slots; }

static u32 Ours(u32 va, u32 argument) {
    const reiv::rage::engineMemoryDependencies deps = { nullptr, BankSlots, 0x00D52950 };
    switch (va) {
    case 0x4011D0: return U(Memory::New(argument, deps));
    case 0x5D4FE0: return U(Memory::NewFromAllocator18(argument, deps));
    case 0x5B1C10: Memory::Delete(reinterpret_cast<void*>(static_cast<std::uintptr_t>(argument)), deps); return 0;
    case 0x5ABB60: Memory::FreeMember00(self, deps); return 0;
    case 0x4018F0: Memory::FreeMemberF4(self, deps); return 0;
    case 0x401910: Memory::FreeMember04(self, deps); return 0;
    case 0x46D1A0: return U(reiv::rage::datBase::DeletingDestructor(self, argument, deps));
    case 0x50E980: return Memory::Destructor0050E980(self, deps);
    }
    return 0;
}

// ECX = objeto. Devuelve EAX, los bytes desapilados por la función y si conservó EBX, ESI, EDI y EBP.
static u32 Invoke(void* entry, unsigned total, u32 argument, u32* popped, u32* preserved) {
    const u32 object = U(self);
    u32 result, before, after, changed;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        cmp total, 1
        jb ready
        push argument
    ready:
        mov ecx, object
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov edi, 0x33333333
        mov eax, 0x44444444
        call entry
        mov result, eax
        mov after, esp
        xor ebx, 0x11111111
        xor esi, 0x22222222
        xor edi, 0x33333333
        or ebx, esi
        or ebx, edi
        mov changed, ebx
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    *popped = after - (before - total * 4);
    *preserved = !changed;
    return result;
}

#ifdef ENGINEMEMORY_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
static void* BankMap(std::uint32_t va) {
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Outcome { u32 result; std::vector<u32> trace; std::vector<unsigned char> memory; bool abi; };

static Outcome Run(const Case& c, u32 seed, bool original) {
    const u32 argument = Setup(c, seed);
    trace.clear();
    Outcome out;
    u32 popped = c.popped, preserved = 1;
    void* entry = original ? Entry(c) : nullptr;
#ifdef ENGINEMEMORY_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(entry, c.stack, argument, &popped, &preserved) : Ours(c.va, argument);
    if (!c.value) out.result = 0;
    out.abi = popped == c.popped && preserved;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.abi && a.result == b.result && a.trace == b.trace && a.memory == b.memory) return true;
    if (report)
        std::printf("FAIL %s seed=%u eax %08x/%08x traza %u/%u abi %d\n", c.name, seed, a.result, b.result,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.abi);
    return false;
}

static unsigned crashes;
static bool Guarded(const Case& c, u32 seed) {
    __try {
        return Matches(c, seed, false);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        return false;
    }
}

int main(int count, char** arguments) {
    const bool mutate = count > 2 && std::strcmp(arguments[2], "--mutate") == 0;
    if (count < 2 || !Load(arguments[1])) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0, total = 0;
    for (const auto& c : cases) {
        ++total;
        if (mutate) {
            unsigned char* const at = Entry(c) + c.at;
            *at ^= c.flip;
            u32 seed = 1;
            while (seed <= 4000 && Guarded(c, seed)) ++seed;
            *at ^= c.flip;
            if (seed > 4000) { std::printf("FAIL mutación sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= 4000; ++seed)
                if (!Matches(c, seed, true)) { ++failures; break; }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u casos iguales, 4000 semillas cada uno; reservas %u, liberaciones %u\n",
                    total - failures, total, allocations / 2, frees / 2);
    return failures ? 1 : 0;
}
