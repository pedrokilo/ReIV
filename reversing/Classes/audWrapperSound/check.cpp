// Banco aislado de rage::audWrapperSound: los 4 cuerpos originales leídos del EXE contra source/ sobre
// la misma memoria sintética. Toda dirección absoluta de los cuerpos se localiza con .reloc y se
// sustituye; las llamadas externas son stubs que anotan argumentos y un resumen de la memoria y la
// modifican para fijar orden y relecturas. Compara EAX (AL en la ranura 7, nada en el destructor), la
// traza y 128 KB; en los originales, además, bytes desapilados y EBX/ESI/EDI. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/audioengine/audWrapperSound.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::rage::audWrapperSound;
using reiv::rage::audWrapperSoundDependencies;

static constexpr u32 kSize = 0x20000, kStride = 0x100, kVtable = 0x5A5A1234;
static unsigned char arena[kSize];
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p) { u32 x; std::memcpy(&x, p, 4); return x; }
static void P32(void* p, u32 x) { std::memcpy(p, &x, 4); }
static unsigned char* const object = arena + 0x100;
static unsigned char* const metadata = arena + 0x400;      // dos dwords alternativos
static u32* const slotSize = reinterpret_cast<u32*>(arena + 0x500);
static u32* const pool = reinterpret_cast<u32*>(arena + 0x504);
static unsigned char* const factory = arena + 0x600;
static unsigned char* const soundPool = arena + 0x700;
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
static unsigned deleted, emptyAddress, created, notCreated, rejected, freed;

static u32 ChildIndex() { return Random() % 3 ? Random() % 0xFF : 0xFF; }
static void SetBank(u32 bank, u32 array) { P32(banks + bank * 0x6F40 + 0x6F10, array); }
// Cambia lo que el original vuelve a leer después de una llamada.
static void Disturb() {
    if (Random() % 3 == 0) object[0x39] = static_cast<u8>(Random());
    if (Random() % 3 == 0) object[0x40] = static_cast<u8>(Random() % 4);
    if (Random() % 3 == 0) object[0x48] = static_cast<u8>(ChildIndex());
    if (Random() % 3 == 0) P32(object + 0x94, U(metadata + 4 * (Random() % 2)));
    if (Random() % 3 == 0) P32(object, Random());
    if (Random() % 4 == 0) *slotSize = Random() % 2 ? kStride : 0x70;
    if (Random() % 4 == 0) SetBank(Random() % 4, Random());
}
static void __fastcall ConstructorStub(void* self) {
    Log(1, U(self));
    for (unsigned i = 0; i < 0xB0; ++i) object[i] = static_cast<u8>(Random());
}
static void __fastcall DestructorStub(void* self) { Log(2, U(self)); Disturb(); }
static void __fastcall DeleteStub(void* self, void*, u32 child) { ++deleted; Log(3, U(self), child); Disturb(); }
// Devuelve bool: los 24 bits altos de EAX son basura a propósito.
static u32 __fastcall InitialiseStub(void* self, void*, u32 first, u32 second, u32 third) {
    Log(4, U(self), first, second, third);
    Disturb();
    const u32 high = Random() & 0xFFFFFF00u;
    if (Random() % 4) return high | 1;
    ++rejected;
    return high;
}
static void* __fastcall CreateStub(void* self, void*, u32 id, void* parent, u32 second, u32 third) {
    Log(5, U(self), id, U(parent), second, third);
    Disturb();
    if (Random() % 4 == 0) { ++notCreated; return nullptr; }
    ++created;
    return reinterpret_cast<void*>(Random() | 1);
}
static void __fastcall FreeStub(void* self, void*, void* sound, u32 bank) { ++freed; Log(6, U(self), U(sound), bank); Disturb(); }

static void Construct(void*, void* self) { ConstructorStub(self); }
static void Destruct(void*, void* self) { DestructorStub(self); }
static bool Initialise(void*, void* self, u32 a, u32 b, u32 c) { return (InitialiseStub(self, nullptr, a, b, c) & 0xFF) != 0; }
static void Delete(void*, void* self, u32 child) { DeleteStub(self, nullptr, child); }
static void* Create(void*, void* f, u32 id, void* parent, u32 b, u32 c) { return CreateStub(f, nullptr, id, parent, b, c); }
static void Free(void*, void* p, void* sound, u32 bank) { FreeStub(p, nullptr, sound, bank); }
static audWrapperSoundDependencies deps;

static constexpr u32 kFirst = 0xD02AB0, kLength = 0xD02D69 - 0xD02AB0;
struct Range { u32 va, size; };
static const Range ranges[] = { { 0xD02AB0, 0x12 }, { 0xD02AD0, 0x51 }, { 0xD02B30, 0x7A }, { 0xD02D40, 0x29 } };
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
                case 0xDDFF6C: value = kVtable; break;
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
    return relocated == 8
        && Redirect(0xD02AB3, 0xE8, 0xCE0B00, reinterpret_cast<void*>(&ConstructorStub))
        && Redirect(0xD02B14, 0xE8, 0xCEBE90, reinterpret_cast<void*>(&DeleteStub))
        && Redirect(0xD02B1C, 0xE9, 0xCE1160, reinterpret_cast<void*>(&DestructorStub))
        && Redirect(0xD02B44, 0xE8, 0xCE3560, reinterpret_cast<void*>(&InitialiseStub))
        && Redirect(0xD02B64, 0xE8, 0xCEF2F0, reinterpret_cast<void*>(&CreateStub))
        && Redirect(0xD02D5E, 0xE8, 0xCFA900, reinterpret_cast<void*>(&FreeStub));
}

struct Case { u32 va; const char* name; unsigned arguments; u32 mask; };
static const Case cases[] = { { 0xD02AB0, "Constructor", 0, 0xFFFFFFFF }, { 0xD02AD0, "Destructor", 0, 0 },
    { 0xD02B30, "Initialise", 3, 0xFF }, { 0xD02D40, "DeletingDestructor", 1, 0xFFFFFFFF } };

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
    object[0x39] = static_cast<u8>(Random());
    object[0x40] = static_cast<u8>(Random() % 4);
    object[0x48] = static_cast<u8>(ChildIndex());
    P32(object + 0x94, U(metadata));
    // Hueco con dirección cero: el original no borra el hijo.
    if (va != 0xD02B30 && Random() % 4 == 0) {
        SetBank(object[0x40], 0u - *slotSize * object[0x48]);
        ++emptyAddress;
    }
    a[0] = Random();
    a[1] = Random();
    a[2] = Random();
}

static u32 Ours(u32 va, const u32 (&a)[3]) {
    switch (va) {
    case 0xD02AB0: return U(audWrapperSound::Constructor(object, deps));
    case 0xD02AD0: audWrapperSound::Destructor(object, deps); return 0;
    case 0xD02B30: return audWrapperSound::Initialise(object, a[0], a[1], a[2], deps);
    default: return U(audWrapperSound::DeletingDestructor(object, a[0], deps));
    }
}

#ifdef WRAPPERSOUND_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    switch (va) {
    case 0xCE0B00: return code(&ConstructorStub);
    case 0xCE1160: return code(&DestructorStub);
    case 0xCE3560: return code(&InitialiseStub);
    case 0xCEBE90: return code(&DeleteStub);
    case 0xCEF2F0: return code(&CreateStub);
    case 0xCFA900: return code(&FreeStub);
    case 0xDDFF6C: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kVtable));
    case 0x171903C: return slotSize;
    case 0x1719060: return pool;
    case 0x1716F18: return factory;
    case 0x1718F78: return soundPool;
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
#endif

struct Outcome { u32 eax; std::vector<u32> trace; std::vector<u8> memory; };
static Outcome Run(const Case& c, u32 seed, bool original) {
    u32 a[3];
    Setup(c.va, seed, a);
    trace.clear();
    Outcome out;
    const void* entry = original ? Entry(c.va) : nullptr;
#ifdef WRAPPERSOUND_HOOKED
    if (!original) entry = reiv::hooks::HookedByVa(c.va);
#endif
    out.eax = (entry ? Invoke(entry, U(object), a, c.arguments) : Ours(c.va, a)) & c.mask;
    out.trace = trace;
    out.memory.assign(arena, arena + kSize);
    return out;
}
static unsigned crashes;
static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const bool convention = popped == c.arguments * 4 && preserved;
    const Outcome b = Run(c, seed, false);
#ifdef WRAPPERSOUND_HOOKED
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
    { 0xD02AB0, 0x0A, 0x01, "Constructor: vtable" },
    { 0xD02AB0, 0x0F, 0x01, "Constructor: retorno" },
    { 0xD02AD0, 0x06, 0x20, "Destructor: bit de +0x39" },
    { 0xD02AD0, 0x14, 0x01, "Destructor: centinela 0xFF" },
    { 0xD02AD0, 0x35, 0x04, "Destructor: desplazamiento del array del banco" },
    { 0xD02AD0, 0x3E, 0x01, "Destructor: hueco cero" },
    { 0xD02AD0, 0x41, 0x01, "Destructor: argumento de DeleteChild" },
    { 0xD02B30, 0x25, 0x04, "Initialise: +0x94" },
    { 0xD02B30, 0x50, 0x04, "Initialise: desplazamiento del array del banco" },
    { 0xD02B30, 0x60, 0x01, "Initialise: +0x48" },
    { 0xD02B30, 0x6B, 0x01, "Initialise: centinela sin hijo" },
    { 0xD02D40, 0x0C, 0x02, "DeletingDestructor: bit de flags" },
    { 0xD02D40, 0x16, 0x01, "DeletingDestructor: byte del banco" },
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
        std::printf("%u/%u funciones iguales, %u semillas cada una; borrar hijo %u, hueco cero %u, crear %u, sin hijo %u, base falla %u, liberar %u\n",
                    total - failures, total, seeds, deleted / 2, emptyAddress / 2, created / 2, notCreated / 2, rejected / 2, freed / 2);
        if (!deleted || !emptyAddress || !created || !notCreated || !rejected || !freed) { std::puts("FAIL ramas sin cubrir"); return 1; }
    }
    return failures ? 1 : 0;
}
