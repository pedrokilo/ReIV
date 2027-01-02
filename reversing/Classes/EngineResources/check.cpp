// Banco aislado de la parte P4 (recursos pg/dat): cuerpos originales leídos del EXE contra las clases
// C++ sobre la misma memoria sintética. Son sustitutos el TLS, el asignador y 0x005A8CB0.
// Compara EAX completo (salvo las dos void), la traza de llamadas y toda la memoria; en los originales
// comprueba además bytes desapilados y EBX/ESI/EDI. Con --mutate altera un byte de cada original.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/data/datResource.h"
#include "rage/base/src/paging/pgBase.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::rage::datResource;
using reiv::rage::datResourceMap;
using reiv::rage::pgBase;

static constexpr u32 kSize = 0x4000;
static unsigned char arena[kSize];
static unsigned char* At(u32 offset) { return arena + offset; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { const std::uint16_t v = static_cast<std::uint16_t>(x); std::memcpy(static_cast<u8*>(p) + o, &v, 2); }

static unsigned char* const object = arena + 0x100;
static unsigned char* const active = arena + 0x200;     // datResource del TLS
static unsigned char* const other = arena + 0x240;      // otro datResource, para `this` de GetFixup
static unsigned char* const map = arena + 0x400;
static unsigned char* const allocators = arena + 0x600;
static unsigned char* const tls = arena + 0x700;
static void* table[4];
static void* slots[1];
static void* const* BankSlots(void*) { return slots; }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static unsigned reports, frees, relocated, pages;  // cobertura

static void __cdecl Report(const void* data, u32 b, u32 c) {
    ++reports;
    trace.insert(trace.end(), { 0x5A8CB0u, U(data), b, c, G32(object), G32(object, 4) });
    // Obliga a sumar el desplazamiento sobre el campo leído después de la llamada.
    if (Pick(2)) W(object, 4, U(At(0x2000 + Pick(16) * 0x40)));
    // Sin recurso activo no se rellena el mapa y queda visible el 0 escrito en el BlockMap.
    if (Pick(2)) W(tls, 4, 0);
}
static void __fastcall Release(void* self, void*, void* memory) {
    ++frees;
    trace.insert(trace.end(), { 0xF4EEu, U(self), U(memory), G32(object), G32(object, 4) });
    if (Pick(2)) W(tls, 8, U(allocators + 0x20 * Pick(3)));
    if (Pick(4) == 0) W(object, 0, Random());
}

static constexpr u32 kFirst = 0x43B470, kLast = 0x5B4E80;
static unsigned char* code;
static u8* Entry(u32 va) { return code + (va - kFirst); }
struct Range { u32 va, size; };
static const Range ranges[] = { { 0x43B470, 0x42 }, { 0x43B4C0, 0x42 }, { 0x43B540, 0x4F }, { 0x5B4D30, 0x4B },
                                { 0x5B4D80, 0x71 }, { 0x5B4E00, 0x2C }, { 0x5B4E30, 0x4D } };

static bool Load(const char* path) {
    FILE* file = nullptr;
    if (fopen_s(&file, path, "rb")) return false;
    std::vector<u8> image;
    u8 block[65536];
    for (std::size_t n; (n = std::fread(block, 1, sizeof block, file)) != 0;) image.insert(image.end(), block, block + n);
    std::fclose(file);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data());
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + dos->e_lfanew);
    const auto* section = IMAGE_FIRST_SECTION(nt);
    code = static_cast<u8*>(VirtualAlloc(nullptr, kLast - kFirst, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, kLast - kFirst);
    for (const auto& r : ranges) {
        bool found = false;
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const u32 start = nt->OptionalHeader.ImageBase + section[i].VirtualAddress;
            if (r.va < start || r.va >= start + section[i].SizeOfRawData) continue;
            std::memcpy(Entry(r.va), image.data() + section[i].PointerToRawData + (r.va - start), r.size);
            found = true;
        }
        if (!found) return false;
    }
    // Las llamadas entre los 7 cuerpos conservan su desplazamiento; solo sale la de 0x005A8CB0.
    if (*Entry(0x43B581) != 0xE8) return false;
    W(Entry(0x43B581), 1, U(reinterpret_cast<void*>(&Report)) - U(Entry(0x43B581)) - 5);
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla sintética
    static const u32 sites[] = { 0x43B566, 0x5B4D40, 0x5B4D61, 0x5B4D89, 0x5B4DCE, 0x5B4E10 };
    for (u32 va : sites) {
        u8* const at = Entry(va);
        if (at[0] != 0x64) return false;
        u8 opcode;
        unsigned length;
        if (at[1] == 0xA1) { opcode = 0xB8; length = 6; }
        else if (at[1] == 0x8B && (at[2] & 0xC7) == 0x05) { opcode = static_cast<u8>(0xB8 + ((at[2] >> 3) & 7)); length = 7; }
        else return false;
        if (G32(at, length - 4) != 0x2C) return false;
        std::memset(at, 0x90, length);
        at[0] = opcode;
        W(at, 1, U(slots));
    }
    return true;
}

#ifdef ENGINERESOURCES_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x5A8CB0) return reinterpret_cast<void*>(&Report);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
static bool hookedRun;
// Llama a una entrada con ECX, EAX y hasta un argumento; devuelve EAX.
static u32 popped, preserved;
static u32 Invoke(u32 va, u32 ecxValue, u32 eaxValue, u32 argument) {
    const void* target = Entry(va);
#ifdef ENGINERESOURCES_HOOKED
    if (hookedRun) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        target = reiv::hooks::HookedByVa(va);
    }
#endif
    u32 result, before, after, b, s, d;
    __asm {
        push ebx
        push esi
        push edi
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov edi, 0x33333333
        mov before, esp
        push argument
        mov edx, target
        mov ecx, ecxValue
        mov eax, eaxValue
        call edx
        mov after, esp
        mov esp, before
        mov result, eax
        mov b, ebx
        mov s, esi
        mov d, edi
        pop edi
        pop esi
        pop ebx
    }
    popped = 4 - (before - after);
    preserved = b == 0x11111111 && s == 0x22222222 && d == 0x33333333;
    return result;
}

static u32 AnySize() {
    switch (Pick(5)) {
    case 0: return 0;
    case 1: return 1u << Pick(32);
    case 2: return Random();
    case 3: return Pick(0x40) + 1;
    default: return 0x100u << Pick(6);
    }
}

struct Input { u32 self, argument; };

// Regiones: {antigua, nueva, tamaño}. Las antiguas viven en 0x20000000 y las nuevas en la memoria.
static void Setup(u32 va, u32 seed, Input& in) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) W(arena, at, Random());
    const u32 first = Pick(5), second = Pick(3), count = first + second;
    W16(map, 0, first);
    W16(map, 2, second);
    for (u32 i = 0; i < 8; ++i) {
        u8* const region = map + 4 + i * 12;
        W(region, 0, Pick(8) ? 0x20000000u + Pick(4) * 0x400 : 0xFFFFFF00u + Pick(0x100));
        W(region, 4, Pick(8) ? U(At(0x1000 + Pick(8) * 0x100)) : 0xFFFFFF00u + Pick(0x100));
        W(region, 8, AnySize());
    }
    for (unsigned i = 0; i < 3; ++i) W(allocators + 0x20 * i, 0, U(table));
    table[3] = reinterpret_cast<void*>(&Release);
    slots[0] = tls;
    const bool resource = va != 0x5B4D80 || Pick(5);
    W(tls, 4, resource ? U(active) : 0);
    W(tls, 8, U(allocators));
    W(active, 0, U(map));
    W(other, 0, U(map));
    *(active + 0x0C) = Pick(2) ? 0 : static_cast<u8>(Pick(255) + 1);

    // Puntero cerca de los bordes de una región (antigua si column == 0, nueva si 4).
    auto Probe = [&](u32 column) -> u32 {
        const u8* const region = map + 4 + Pick(8) * 12;
        const u32 start = G32(region, column), size = G32(region, 8);
        const u32 values[] = { start - 1, start, start + 1, start + size - 1, start + size, start + size + 1,
                               start + (size ? Pick(size) : 0), 0, 0xFFFFFFFF, Random() };
        return values[Pick(10)];
    };
    in.self = U(map);
    in.argument = 0;
    if (va == 0x43B470) in.argument = Probe(0);
    if (va == 0x43B4C0) in.argument = Probe(4);
    if (va == 0x43B540) { in.self = U(other); in.argument = Probe(0); }
    if (va == 0x5B4E30) {
        // A veces el BlockMap se solapa con el mapa para fijar el orden de lectura.
        W(object, 4, Pick(4) ? U(At(0x2000 + Pick(16) * 0x40)) : U(map + Pick(12) * 4));
        in.argument = U(object);
    }
    if (va == 0x5B4D30 || va == 0x5B4E00 || va == 0x5B4D80) {
        in.self = U(object);
        in.argument = va == 0x5B4D30 ? (Pick(2) ? Pick(4) : Random()) : 0;
        const u32 target = U(At(0x2000 + Pick(16) * 0x40));
        W(object, 4, Pick(4) ? target : 0);
        if (va == 0x5B4D80 && count) {
            if (Pick(4)) {  // una región nueva cubre &object[4], con bordes
                u8* const region = map + 4 + Pick(count) * 12;
                const u32 lead = Pick(3) ? 4 * Pick(8) : 0;
                W(region, 4, U(object + 4) - lead + (Pick(8) ? 0 : 1));
                W(region, 8, lead + (Pick(8) ? Pick(0x40) + 1 : 0));
            }
            if (Pick(2)) {  // el campo guarda un puntero antiguo que hay que reubicar
                u8* const region = map + 4 + Pick(count) * 12;
                const u32 old = 0x10000000u + Pick(4) * 0x1000;  // por debajo de las demás antiguas
                W(region, 0, old);
                W(region, 4, target);  // fuera del objeto: rellenar el mapa no pisa el campo
                W(region, 8, 0x40 + Pick(0x100));
                W(object, 4, old);
            }
        }
    }
}

static reiv::rage::datResourceDependencies ResourceDeps() {
    return { nullptr, BankSlots, Report, reinterpret_cast<const void*>(0xE9EC6Cu) };
}
static reiv::rage::pgBaseDependencies BaseDeps() { return { ResourceDeps(), 0xDB43E8, 0xD52950 }; }

struct Case { u32 va; const char* name; unsigned popped; bool result; };
static const Case cases[] = {
    { 0x43B470, "FindOld", 4, true }, { 0x43B4C0, "FindNew", 4, true }, { 0x43B540, "GetFixup", 4, true },
    { 0x5B4D30, "DeletingDestructor", 4, true }, { 0x5B4D80, "Constructor", 0, true },
    { 0x5B4E00, "Destructor", 0, false }, { 0x5B4E30, "FillPageMap", 4, false },
};

static u32 Ours(u32 va, const Input& in) {
    void* const self = reinterpret_cast<void*>(in.self);
    switch (va) {
    case 0x43B470: return static_cast<u32>(datResourceMap::FindOld(self, in.argument));
    case 0x43B4C0: return static_cast<u32>(datResourceMap::FindNew(self, in.argument));
    case 0x43B540: return datResource::GetFixup(self, in.argument, ResourceDeps());
    case 0x5B4D30: return U(pgBase::DeletingDestructor(self, in.argument, BaseDeps()));
    case 0x5B4D80: return U(pgBase::Constructor(self, BaseDeps()));
    case 0x5B4E00: pgBase::Destructor(self, BaseDeps()); return 0;
    default: datResourceMap::FillPageMap(self, reinterpret_cast<void*>(in.argument)); return 0;
    }
}

struct Outcome { u32 eax; std::vector<u32> trace; std::vector<u8> memory; };
static Outcome Run(const Case& c, u32 seed, bool original) {
    Input in;
    Setup(c.va, seed, in);
    trace.clear();
    Outcome out;
#ifdef ENGINERESOURCES_HOOKED
    hookedRun = !original;
    const bool direct = false;
#else
    const bool direct = !original;
#endif
    if (direct) out.eax = Ours(c.va, in);
    else if (c.va == 0x5B4E30) out.eax = Invoke(c.va, 0xCCCCCCCC, in.self, in.argument);
    else out.eax = Invoke(c.va, in.self, 0xAAAAAAAA, in.argument);
    out.trace = trace;
    out.memory.assign(arena, arena + kSize);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const bool convention = popped == c.popped && preserved;
    const Outcome b = Run(c, seed, false);
    const bool replaced = popped == c.popped && preserved;
    if (c.va == 0x5B4D80 && G32(object, 4)) {
        ++relocated;
        if (G32(tls, 4)) ++pages;
    }
    if (convention && (hookedRun ? replaced : true) && (!c.result || a.eax == b.eax) && a.trace == b.trace && a.memory == b.memory) return true;
    if (verbose)
        std::printf("FAIL %s semilla %u eax %08X/%08X traza %u/%u desapila %u conserva %u\n", c.name, seed, a.eax, b.eax,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), popped, preserved);
    return false;
}
static unsigned crashes;
static bool Guarded(const Case& c, u32 seed, bool verbose) {
    __try {
        return Matches(c, seed, verbose);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        if (verbose) std::printf("FAIL %s semilla %u: excepción\n", c.name, seed);
        return false;
    }
}

struct Mutation { u32 va, at; u8 mask; const char* name; };
static const Mutation mutations[] = {
    { 0x43B470, 0x24, 0x04, "FindOld: jb -> jbe" },
    { 0x43B4C0, 0x24, 0x04, "FindNew: jb -> jbe" },
    { 0x43B540, 0x1B, 0x28, "GetFixup: sub -> add" },
    { 0x43B540, 0x36, 0x01, "GetFixup: condicion del aviso" },
    { 0x5B4D30, 0x28, 0x03, "DeletingDestructor: bit de liberacion" },
    { 0x5B4D80, 0x4A, 0x01, "Constructor: valor escrito en el BlockMap" },
    { 0x5B4E00, 0x26, 0x04, "Destructor: vtable final" },
    { 0x5B4E30, 0x2E, 0x01, "FillPageMap: 0x1F" },
};

int main(int count, char** arguments) {
    constexpr u32 seeds = 20000;
    const bool mutate = count > 2 && std::strcmp(arguments[2], "--mutate") == 0;
    if (count < 2 || !Load(arguments[1])) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0;
    if (mutate) {
        for (const auto& m : mutations) {
            const Case* c = cases;
            while (c->va != m.va) ++c;
            u8* const at = Entry(m.va) + m.at;
            *at ^= m.mask;
            u32 seed = 1;
            while (seed <= seeds && Guarded(*c, seed, false)) ++seed;
            *at ^= m.mask;
            if (seed > seeds) { std::printf("FAIL mutación sin detectar: %s\n", m.name); ++failures; }
        }
        const unsigned total = static_cast<unsigned>(sizeof mutations / sizeof *mutations);
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    } else {
        const unsigned total = static_cast<unsigned>(sizeof cases / sizeof *cases);
        for (const auto& c : cases)
            for (u32 seed = 1; seed <= seeds; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        std::printf("%u/%u funciones iguales, %u semillas cada una; avisos %u, liberaciones %u, constructor con BlockMap %u, rellenos de mapa %u\n",
                    total - failures, total, seeds, reports / 2, frees / 2, relocated, pages);
    }
    return failures ? 1 : 0;
}
