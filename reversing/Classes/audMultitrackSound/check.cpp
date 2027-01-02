// Banco aislado de rage::audMultitrackSound: los 4 cuerpos originales leídos del EXE contra source/ sobre
// la misma memoria sintética. Toda dirección absoluta de los cuerpos se localiza con .reloc y se
// sustituye; las llamadas externas son stubs que anotan argumentos y un resumen de la memoria y la
// modifican para fijar orden y relecturas. Compara EAX (AL en la ranura 7, nada en el destructor), la
// traza y 128 KB; en los originales, además, bytes desapilados y EBX/ESI/EDI. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/audioengine/audMultitrackSound.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::rage::audMultitrackSound;
using reiv::rage::audMultitrackSoundDependencies;

static constexpr u32 kSize = 0x20000, kStride = 0x100, kVtable = 0x5A5A1234;
static unsigned char arena[kSize];
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p) { u32 x; std::memcpy(&x, p, 4); return x; }
static void P32(void* p, u32 x) { std::memcpy(p, &x, 4); }
static unsigned char* const object = arena + 0x100;
static unsigned char* const metadata = arena + 0x400;      // dos bloques alternativos de 0x80 bytes
static u32* const slotSize = reinterpret_cast<u32*>(arena + 0x500);
static u32* const pool = reinterpret_cast<u32*>(arena + 0x504);
static unsigned char* const factory = arena + 0x600;
static unsigned char* const soundPool = arena + 0x700;
static unsigned char* const parameters = arena + 0x800;    // tercer argumento de la ranura 7 (24 bytes)
static unsigned char* const banks = arena + 0x1000;        // 4 bancos de 0x6F40

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0) {
    u32 hash = 2166136261u;
    for (u32 i = 0; i < kSize; i += 4) hash = (hash ^ G32(arena + i)) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, d, e, hash });
}

// Cobertura.
static unsigned deleted, emptyAddress, created, notCreated, emptySlot, rejected, freed, tooMany, complete, incomplete, thirdChild;

static u32 ChildIndex() { return Random() % 4 ? Random() % 0xFF : 0xFF; }
static void SetBank(u32 bank, u32 array) { P32(banks + bank * 0x6F40 + 0x6F10, array); }
static u32 RandomMetadata() { return U(metadata + 0x80 * (Random() % 2)); }
// Cambia lo que el original vuelve a leer (o no debe volver a leer) después de una llamada.
static void Disturb() {
    if (Random() % 4 == 0) object[0x40] = static_cast<u8>(Random() % 4);
    if (Random() % 4 == 0) object[0x48 + Random() % 8] = static_cast<u8>(ChildIndex());
    if (Random() % 6 == 0) P32(object + 0x94, RandomMetadata());
    if (Random() % 4 == 0) P32(object, Random());
    if (Random() % 6 == 0) P32(object + 0xB0, Random() % 9);
    if (Random() % 6 == 0) *slotSize = Random() % 2 ? kStride : 0x70;
    if (Random() % 6 == 0) SetBank(Random() % 4, Random());
    if (Random() % 3 == 0) P32(parameters + 4 * (Random() % 6), Random());
    if (Random() % 4 == 0) P32(metadata + 4 * (Random() % 0x40), Random());
}
static void __fastcall ConstructorStub(void* self) {
    Log(1, U(self));
    for (unsigned i = 0; i < 0xB8; ++i) object[i] = static_cast<u8>(Random());
}
static void __fastcall DestructorStub(void* self) { Log(2, U(self)); Disturb(); }
static void __fastcall DeleteStub(void* self, void*, u32 child) { ++deleted; Log(3, U(self), child); Disturb(); }
// Devuelve bool: los 24 bits altos de EAX son basura a propósito.
static u32 __fastcall InitialiseStub(void* self, void*, u32 first, u32 second, u32 third) {
    Log(4, U(self), first, second, third);
    // La base deja el puntero a los metadatos y el número de hijos que lee la ranura 7.
    P32(object + 0x94, RandomMetadata());
    for (unsigned i = 0; i < 2; ++i)
        metadata[0x80 * i] = static_cast<u8>(Random() % 8 ? Random() % 9 : 9 + Random() % 247);
    if (Random() % 2) object[0x72] = static_cast<u8>((object[0x72] & ~0x0C) | 0x04);
    const u32 high = Random() & 0xFFFFFF00u;
    if (Random() % 8) {
        if (metadata[G32(object + 0x94) - U(metadata)] > 8) ++tooMany;
        return high | 1;
    }
    ++rejected;
    return high;
}
static void* __fastcall CreateStub(void* self, void*, u32 id, void* parent, u32 second, u32 third) {
    Log(5, U(self), id, U(parent), second, third);
    ++created;
    if (trace.size() > 3 * 7) ++thirdChild;  // ya hubo base y al menos dos creaciones
    Disturb();
    const u32 choice = Random() % 24;
    if (choice == 0) { ++notCreated; return nullptr; }
    if (choice == 1) {
        // Puntero cuyo hueco resulta tener dirección cero.
        const u32 k = 1 + Random() % 0xFE;
        ++emptySlot;
        SetBank(object[0x40], 0u - *slotSize * k);
        return reinterpret_cast<void*>(G32(banks + object[0x40] * 0x6F40 + 0x6F10) + *slotSize * k);
    }
    return reinterpret_cast<void*>(Random() | 1);
}
static void __fastcall FreeStub(void* self, void*, void* sound, u32 bank) { ++freed; Log(6, U(self), U(sound), bank); Disturb(); }

static void Construct(void*, void* self) { ConstructorStub(self); }
static void Destruct(void*, void* self) { DestructorStub(self); }
static bool Initialise(void*, void* self, u32 a, u32 b, u32 c) { return (InitialiseStub(self, nullptr, a, b, c) & 0xFF) != 0; }
static void Delete(void*, void* self, u32 child) { DeleteStub(self, nullptr, child); }
static void* Create(void*, void* f, u32 id, void* parent, u32 b, u32 c) { return CreateStub(f, nullptr, id, parent, b, c); }
static void Free(void*, void* p, void* sound, u32 bank) { FreeStub(p, nullptr, sound, bank); }
static audMultitrackSoundDependencies deps;

static constexpr u32 kFirst = 0xCFE890, kLength = 0xCFF059 - 0xCFE890;
struct Range { u32 va, size; };
static const Range ranges[] = { { 0xCFE890, 0x33 }, { 0xCFE8D0, 0x62 }, { 0xCFE940, 0x179 }, { 0xCFF030, 0x29 } };
static unsigned char* code;
static std::vector<u8> image;
static u8* Entry(u32 va) { return code + (va - kFirst); }

static bool Redirect(u32 site, u8 opcode, u32 target, const void* replacement) {
    u8* const at = Entry(site);
    if (*at != opcode || site + 5 + G32(at + 1) != target) return false;
    P32(at + 1, U(replacement) - U(at) - 5);
    return true;
}
static unsigned relocated;
static bool Load() {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* section = IMAGE_FIRST_SECTION(nt);
    const u32 base = nt->OptionalHeader.ImageBase;
    auto Raw = [&](u32 va) -> const u8* {
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const u32 start = base + section[i].VirtualAddress;
            if (va >= start && va < start + section[i].SizeOfRawData) return image.data() + section[i].PointerToRawData + (va - start);
        }
        return nullptr;
    };
    std::memset(code, 0xCC, kLength);
    for (const auto& r : ranges) {
        if (!Raw(r.va)) return false;
        std::memcpy(Entry(r.va), Raw(r.va), r.size);
    }
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    const u8* at = Raw(base + directory.VirtualAddress);
    if (!at) return false;
    relocated = 0;
    for (const u8* const end = at + directory.Size; at < end && G32(at + 4); at += G32(at + 4))
        for (u32 i = 8; i < G32(at + 4); i += 2) {
            const u32 entry = at[i] | at[i + 1] << 8;
            if (entry >> 12 != IMAGE_REL_BASED_HIGHLOW) continue;
            const u32 va = base + G32(at) + (entry & 0xFFF);
            for (const auto& r : ranges) {
                if (va + 4 <= r.va || va >= r.va + r.size) continue;
                u32 value = G32(Entry(va));
                switch (value) {
                case 0xDDF694: value = kVtable; break;
                case 0x171903C: value = U(slotSize); break;
                case 0x1719060: value = U(pool); break;
                case 0x1716F18: value = U(factory); break;
                case 0x1718F78: value = U(soundPool); break;
                default: return false;  // dirección absoluta no prevista
                }
                P32(Entry(va), value);
                ++relocated;
            }
        }
    return relocated == 10
        && Redirect(0xCFE893, 0xE8, 0xCE0B00, reinterpret_cast<void*>(&ConstructorStub))
        && Redirect(0xCFE919, 0xE8, 0xCEBE90, reinterpret_cast<void*>(&DeleteStub))
        && Redirect(0xCFE92D, 0xE9, 0xCE1160, reinterpret_cast<void*>(&DestructorStub))
        && Redirect(0xCFE958, 0xE8, 0xCE3560, reinterpret_cast<void*>(&InitialiseStub))
        && Redirect(0xCFEA10, 0xE8, 0xCEF2F0, reinterpret_cast<void*>(&CreateStub))
        && Redirect(0xCFF04E, 0xE8, 0xCFA900, reinterpret_cast<void*>(&FreeStub));
}

struct Case { u32 va; const char* name; unsigned arguments; u32 mask; };
static const Case cases[] = { { 0xCFE890, "Constructor", 0, 0xFFFFFFFF }, { 0xCFE8D0, "Destructor", 0, 0 },
    { 0xCFE940, "Initialise", 3, 0xFF }, { 0xCFF030, "DeletingDestructor", 1, 0xFFFFFFFF } };

#ifdef MULTITRACKSOUND_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    const auto word = [](std::uint32_t v) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(v)); };
    switch (va) {
    case 0xCE0B00: return code(&ConstructorStub);
    case 0xCE1160: return code(&DestructorStub);
    case 0xCE3560: return code(&InitialiseStub);
    case 0xCEBE90: return code(&DeleteStub);
    case 0xCEF2F0: return code(&CreateStub);
    case 0xCFA900: return code(&FreeStub);
    case 0xDDF694: return word(kVtable);
    case 0x171903C: return slotSize;
    case 0x1719060: return pool;
    case 0x1716F18: return factory;
    case 0x1718F78: return soundPool;
    default: return word(va);
    }
}
#endif
static u32 popped, preserved;
static u32 Invoke(const void* target, u32 ecxValue, const u32* arguments, unsigned count) {
    u32 result, before, after, b, s, d;
    __asm {
        push ebx
        push esi
        push edi
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov edi, 0x33333333
        mov before, esp
        mov ecx, count
        mov edx, arguments
    next:
        test ecx, ecx
        jz done
        push dword ptr [edx + ecx * 4 - 4]
        dec ecx
        jmp next
    done:
        mov ecx, ecxValue
        mov eax, target
        call eax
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
    popped = count * 4 - (before - after);
    preserved = b == 0x11111111 && s == 0x22222222 && d == 0x33333333;
    return result;
}

static void Setup(u32 va, u32 seed, u32 (&a)[3]) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) P32(arena + at, Random());
    *slotSize = Random() % 2 ? kStride : 0x70;
    *pool = U(banks);
    for (u32 i = 0; i < 4; ++i) SetBank(i, Random());
    object[0x40] = static_cast<u8>(Random() % 4);
    for (u32 i = 0; i < 8; ++i) object[0x48 + i] = static_cast<u8>(ChildIndex());
    P32(object + 0x94, U(metadata));
    P32(object + 0xB0, Random() % 10 ? Random() % 9 : 9 + Random() % 24);
    // Hueco con dirección cero: el original no borra ese hijo.
    if (va != 0xCFE940 && Random() % 3 == 0) {
        SetBank(object[0x40], 0u - *slotSize * object[0x48 + Random() % 8]);
        ++emptyAddress;
    }
    a[0] = Random();
    a[1] = Random();
    a[2] = va == 0xCFE940 ? U(parameters) : Random();
}

static u32 Ours(u32 va, const u32 (&a)[3]) {
    switch (va) {
    case 0xCFE890: return U(audMultitrackSound::Constructor(object, deps));
    case 0xCFE8D0: audMultitrackSound::Destructor(object, deps); return 0;
    case 0xCFE940: return audMultitrackSound::Initialise(object, a[0], a[1], parameters, deps);
    default: return U(audMultitrackSound::DeletingDestructor(object, a[0], deps));
    }
}

struct Outcome { u32 eax; std::vector<u32> trace; std::vector<u8> memory; };
static Outcome Run(const Case& c, u32 seed, bool original) {
    u32 a[3];
    Setup(c.va, seed, a);
    trace.clear();
    Outcome out;
    const void* entry = original ? Entry(c.va) : nullptr;
#ifdef MULTITRACKSOUND_HOOKED
    if (!original) entry = reiv::hooks::HookedByVa(c.va);
#endif
    out.eax = (entry ? Invoke(entry, U(object), a, c.arguments) : Ours(c.va, a)) & c.mask;
    out.trace = trace;
    if (original && c.va == 0xCFE940) ++((out.eax) ? complete : incomplete);
    out.memory.assign(arena, arena + kSize);
    return out;
}
static unsigned crashes;
static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const bool convention = popped == c.arguments * 4 && preserved;
    const Outcome b = Run(c, seed, false);
#ifdef MULTITRACKSOUND_HOOKED
    if (popped != c.arguments * 4 || !preserved) return false;
#endif
    if (convention && a.eax == b.eax && a.trace == b.trace && a.memory == b.memory) return true;
    if (verbose)
        std::printf("FAIL %s semilla %u eax %08X/%08X traza %u/%u desapila %u conserva %u\n", c.name, seed, a.eax, b.eax,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), popped, preserved);
    return false;
}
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
    { 0xCFE890, 0x09, 0x01, "Constructor: relleno 0xFF" },
    { 0xCFE890, 0x0C, 0x01, "Constructor: vtable" },
    { 0xCFE890, 0x12, 0x01, "Constructor: +0x48" },
    { 0xCFE890, 0x2A, 0x02, "Constructor: +0xB4" },
    { 0xCFE890, 0x2E, 0x01, "Constructor: valor de +0xB4" },
    { 0xCFE8D0, 0x08, 0x04, "Destructor: contador +0xB0" },
    { 0xCFE8D0, 0x18, 0x01, "Destructor: array de hijos" },
    { 0xCFE8D0, 0x1A, 0x01, "Destructor: centinela 0xFF" },
    { 0xCFE8D0, 0x3B, 0x04, "Destructor: desplazamiento del array del banco" },
    { 0xCFE8D0, 0x44, 0x01, "Destructor: hueco cero" },
    { 0xCFE8D0, 0x46, 0x01, "Destructor: argumento de DeleteChild" },
    { 0xCFE8D0, 0x57, 0x04, "Destructor: condición del bucle" },
    { 0xCFE940, 0x34, 0x04, "Initialise: máscara de +0x70" },
    { 0xCFE940, 0x3F, 0x04, "Initialise: valor comparado de +0x70" },
    { 0xCFE940, 0x4C, 0x01, "Initialise: máximo de hijos" },
    { 0xCFE940, 0x4F, 0x01, "Initialise: +0xB5" },
    { 0xCFE940, 0x8B, 0x04, "Initialise: +0x9C" },
    { 0xCFE940, 0x96, 0x01, "Initialise: segundo dword de la entrada" },
    { 0xCFE940, 0xC5, 0x08, "Initialise: reposición del tercer bloque" },
    { 0xCFE940, 0xC8, 0x01, "Initialise: identificador de la entrada" },
    { 0xCFE940, 0xFE, 0x01, "Initialise: índice sin hijo" },
    { 0xCFE940, 0x104, 0x01, "Initialise: límite de 2 segundos dwords" },
    { 0xCFE940, 0x108, 0x01, "Initialise: array de hijos" },
    { 0xCFE940, 0x149, 0x01, "Initialise: marca de fallo" },
    { 0xCFE940, 0x154, 0x04, "Initialise: paso entre entradas" },
    { 0xCFF030, 0x0C, 0x02, "DeletingDestructor: bit de flags" },
    { 0xCFF030, 0x16, 0x01, "DeletingDestructor: byte del banco" },
};

int main(int count, char** arguments) {
    constexpr u32 seeds = 20000;
    if (count < 2) return 2;
    FILE* file = nullptr;
    if (fopen_s(&file, arguments[1], "rb") || !file) return 2;
    u8 block[65536];
    for (std::size_t n; (n = std::fread(block, 1, sizeof block, file)) != 0;) image.insert(image.end(), block, block + n);
    std::fclose(file);
    code = static_cast<u8*>(VirtualAlloc(nullptr, kLength, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    deps = { nullptr, kVtable, slotSize, pool, factory, soundPool, Construct, Destruct, Initialise, Delete, Create, Free };
    if (!code || !Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    const unsigned total = static_cast<unsigned>(sizeof cases / sizeof *cases);
    unsigned failures = 0;
    if (count > 2 && std::strcmp(arguments[2], "--mutate") == 0) {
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
        const unsigned all = static_cast<unsigned>(sizeof mutations / sizeof *mutations);
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", all - failures, all, crashes);
    } else {
        for (const auto& c : cases)
            for (u32 seed = 1; seed <= seeds; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        std::printf("%u/%u funciones iguales, %u semillas cada una; borrar hijo %u, hueco cero %u, crear %u (a partir del tercero %u), sin hijo %u, hueco nuevo cero %u, demasiados %u, base falla %u, ranura 7 true/false %u/%u, liberar %u\n",
                    total - failures, total, seeds, deleted / 2, emptyAddress / 2, created / 2, thirdChild / 2, notCreated / 2,
                    emptySlot / 2, tooMany / 2, rejected / 2, complete, incomplete, freed / 2);
        if (!deleted || !emptyAddress || !created || !notCreated || !emptySlot || !tooMany || !rejected || !complete || !incomplete || !freed) {
            std::puts("FAIL ramas sin cubrir");
            return 1;
        }
    }
    return failures ? 1 : 0;
}
