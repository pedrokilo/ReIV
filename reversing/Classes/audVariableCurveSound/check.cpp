// Banco aislado de rage::audVariableCurveSound: los 3 cuerpos originales leídos del EXE, con sus
// direcciones absolutas reubicadas a globales del banco, contra la clase C++ sobre la misma memoria
// sintética. Las 9 rutinas externas y la ranura 4 de la vtable son sustitutos que registran ECX, sus
// argumentos y el estado de la memoria y alteran campos para fijar el orden de las relecturas.
// Compara retorno (solo AL en Slot7), traza y memoria; en los originales comprueba además bytes
// desapilados y EBX/ESI/EDI. Ningún cuerpo usa coma flotante. Con --mutate altera un byte de cada
// original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/audioengine/audVariableCurveSound.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::rage::audVariableCurveSound;
using reiv::rage::audVariableCurveSoundDependencies;

static constexpr u32 kSize = 0x1000;
static u8 arena[kSize];
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }

static u8* const object = arena + 0x100;      // 0xE0 bytes y guarda detrás
static u8* const metadata = arena + 0x400;    // dos bloques de 0x40
static u8* const factory = arena + 0x500;     // this de 0x00CEF2F0
static u8* const releasePool = arena + 0x540; // this de 0x00CFA900
static void* tables[2][10];

// Globales del juego que leen los cuerpos.
static u32 slotSize, managerBase;
static constexpr u32 kBankStride = 0x6F40, kBankPool = 0x6F10, kVtable = 0x5EED5EEDu;
static u8 manager[2][256 * kBankStride + 0x20];

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return n ? Random() % n : 0; }

static std::vector<u32> trace;
static unsigned hits[10];

static u32 Hash() {
    u32 sum = 2166136261u;
    for (u32 i = 0; i < kSize; ++i) sum = (sum ^ arena[i]) * 16777619u;
    return sum;
}
static void Record(u32 id, const void* self, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0) {
    trace.insert(trace.end(), { id, U(self), a, b, c, d, Hash(), slotSize, managerBase });
}
static u32 NonZeroOrNot() { return Pick(4) ? Random() | 1 : 0; }
static void Disturb() {
    if (Pick(5) == 0) object[0x40] = static_cast<u8>(Random());
    if (Pick(5) == 0) object[0x48] = static_cast<u8>(Pick(3) ? Pick(8) : 0xFF);
    if (Pick(5) == 0) W(object, 0x94, U(metadata + 0x40 * Pick(2)));
    if (Pick(5) == 0) W(object, 0xB0, NonZeroOrNot());
    if (Pick(5) == 0) W(object, 0xB4, Random());
    if (Pick(5) == 0) object[0xDE] = static_cast<u8>(Pick(3) ? Pick(256) : 0);
    if (Pick(5) == 0) W(metadata + 0x40 * Pick(2), 4 * Pick(4), NonZeroOrNot());
    if (Pick(9) == 0) slotSize = Pick(0x400);
}

static void __fastcall BaseConstruct(void* self, void*) { ++hits[0]; Record(0xCE0B00, self); W(self, 0, Random()); Disturb(); }
static void __fastcall CurveConstruct(void* self, void*) { ++hits[1]; Record(0xCE4330, self); static_cast<u8*>(self)[0x26] = 1; Disturb(); }
static u8 __fastcall BaseInit(void* self, void*, u32 a, u32 b, u32 c) {
    ++hits[2];
    Record(0xCE3560, self, a, b, c);
    Disturb();
    const u8 result = static_cast<u8>(Pick(5) ? 1 + Pick(255) : 0);
    // Restos en los bits altos de EAX: el llamador solo puede mirar AL.
    const u32 raw = (Random() & 0xFFFFFF00u) | result;
    __asm mov eax, raw
}
static u32 __fastcall Create(void* self, void*, u32 child, void* parent, u32 a, u32 b) {
    ++hits[3]; Record(0xCEF2F0, self, child, U(parent), a, b); Disturb(); return Pick(5) ? Random() : 0;
}
static void __fastcall SetChild(void* self, void*, u32 index, u32 child) { ++hits[4]; Record(0xCE1110, self, index, child); Disturb(); }
static void __fastcall CurveInit(void* self, void*, u32 data) {
    ++hits[5];
    Record(0xCE4A50, self, data);
    Disturb();
    static_cast<u8*>(self)[0x26] = static_cast<u8>(Pick(4) ? 1 + Pick(255) : 0);
}
static void __fastcall BaseDestruct(void* self, void*) { ++hits[6]; Record(0xCE1160, self); Disturb(); }
static void __fastcall DeleteChild(void* self, void*, u32 index) { ++hits[7]; Record(0xCEBE90, self, index); Disturb(); }
static void __fastcall Release(void* self, void*, void* sound, u32 bank) { ++hits[8]; Record(0xCFA900, self, U(sound), bank); Disturb(); }
static u32 Find(u32 table, void* self, u32 name) {
    ++hits[9];
    Record(0x10 + table, self, name);
    Disturb();
    if (Pick(3) == 0) W(self, 0, U(tables[Pick(2)]));
    return NonZeroOrNot();
}
static u32 __fastcall Find0(void* self, void*, u32 name) { return Find(0, self, name); }
static u32 __fastcall Find1(void* self, void*, u32 name) { return Find(1, self, name); }

static constexpr u32 kFirst = 0xCFDE20, kLast = 0xCFE220;
static u8* code;
static u8* Entry(u32 va) { return code + (va - kFirst); }
struct Range { u32 va, size; };
static const Range ranges[] = { { 0xCFDE20, 0x1D }, { 0xCFDE40, 0xA5 }, { 0xCFE1B0, 0x67 } };
struct External { u32 site, target; const void* replacement; };
struct Absolute { u32 at, original; u32 replacement; };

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
    auto Raw = [&](u32 va) -> const u8* {
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const u32 start = nt->OptionalHeader.ImageBase + section[i].VirtualAddress;
            if (va >= start && va < start + section[i].SizeOfRawData) return image.data() + section[i].PointerToRawData + (va - start);
        }
        return nullptr;
    };
    code = static_cast<u8*>(VirtualAlloc(nullptr, kLast - kFirst, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, kLast - kFirst);
    for (const auto& r : ranges) {
        if (!Raw(r.va)) return false;
        std::memcpy(Entry(r.va), Raw(r.va), r.size);
    }
    // Reubicación: las entradas de .reloc dentro de los cuerpos deben ser exactamente estas seis.
    const Absolute absolutes[] = {
        { 0xCFDE30, 0xDDF3A4, kVtable }, { 0xCFDE75, 0x1716F18, U(factory) }, { 0xCFE1BE, 0xDDF3A4, kVtable },
        { 0xCFE1CA, 0x171903C, U(&slotSize) }, { 0xCFE1D8, 0x1719060, U(&managerBase) }, { 0xCFE208, 0x1718F78, U(releasePool) } };
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    const u8* at = Raw(nt->OptionalHeader.ImageBase + directory.VirtualAddress);
    if (!at) return false;
    unsigned relocated = 0;
    for (const u8* const end = at + directory.Size; at < end && G32(at, 4); at += G32(at, 4))
        for (u32 i = 8; i < G32(at, 4); i += 2) {
            const u32 entry = at[i] | at[i + 1] << 8;
            if (entry >> 12 != IMAGE_REL_BASED_HIGHLOW) continue;
            const u32 va = nt->OptionalHeader.ImageBase + G32(at) + (entry & 0xFFF);
            for (const auto& r : ranges) {
                if (va + 4 <= r.va || va >= r.va + r.size) continue;
                bool known = false;
                for (const auto& a : absolutes)
                    if (a.at == va && G32(Entry(va)) == a.original) { W(Entry(va), 0, a.replacement); known = true; ++relocated; }
                if (!known) return false;
            }
        }
    if (relocated != sizeof absolutes / sizeof *absolutes) return false;
    const External externals[] = {
        { 0xCFDE23, 0xCE0B00, reinterpret_cast<const void*>(&BaseConstruct) },
        { 0xCFDE34, 0xCE4330, reinterpret_cast<const void*>(&CurveConstruct) },
        { 0xCFDE54, 0xCE3560, reinterpret_cast<const void*>(&BaseInit) },
        { 0xCFDE79, 0xCEF2F0, reinterpret_cast<const void*>(&Create) },
        { 0xCFDE83, 0xCE1110, reinterpret_cast<const void*>(&SetChild) },
        { 0xCFDE92, 0xCE4A50, reinterpret_cast<const void*>(&CurveInit) },
        { 0xCFE1EE, 0xCEBE90, reinterpret_cast<const void*>(&DeleteChild) },
        { 0xCFE1F5, 0xCE1160, reinterpret_cast<const void*>(&BaseDestruct) },
        { 0xCFE20C, 0xCFA900, reinterpret_cast<const void*>(&Release) } };
    for (const auto& e : externals) {
        u8* const site = Entry(e.site);
        if (*site != 0xE8 || e.site + 5 + G32(site, 1) != e.target) return false;
        W(site, 1, U(e.replacement) - U(site) - 5);
    }
    return true;
}

struct Case { u32 va; const char* name; unsigned arguments; u32 mask; };
static const Case cases[] = {
    { 0xCFDE20, "Construct", 0, 0xFFFFFFFF }, { 0xCFDE40, "Slot7", 3, 0xFF },
    { 0xCFE1B0, "DeletingDestructor", 1, 0xFFFFFFFF },
};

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

static u32 arguments[3];
static u32 entryAt[2];  // posiciones de la entrada de banco escrita en cada bloque
static void Setup(u32 va, u32 seed) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) W(arena, at, Random());
    for (u32 t = 0; t < 2; ++t) tables[t][4] = reinterpret_cast<void*>(t ? &Find1 : &Find0);
    W(object, 0, U(tables[Pick(2)]));
    object[0x48] = static_cast<u8>(Pick(4) ? Pick(8) : 0xFF);
    W(object, 0x94, U(metadata + 0x40 * Pick(2)));
    W(object, 0xB0, NonZeroOrNot());
    for (u32 m = 0; m < 2; ++m)
        for (u32 i = 0; i < 4; ++i) W(metadata + 0x40 * m, 4 * i, NonZeroOrNot());
    slotSize = Pick(0x400);
    managerBase = U(manager[Pick(2)]);
    // La entrada del banco actual y las vecinas; a veces la suma da cero (con desbordamiento).
    const u32 bank = object[0x40], child = object[0x48];
    const u32 pool = Pick(3) == 0 ? 0u - slotSize * child : Pick(4) ? Random() : 0;
    for (u32 m = 0; m < 2; ++m) {
        entryAt[m] = bank * kBankStride + kBankPool;
        W(manager[m], entryAt[m], pool);
    }
    for (auto& a : arguments) a = Random();
    if (va == 0xCFE1B0) arguments[0] = Pick(2) ? Random() | 1 : Random() & ~1u;
}

static audVariableCurveSoundDependencies Deps() {
    return { kVtable, factory, releasePool, &slotSize, &managerBase, BaseConstruct, CurveConstruct, BaseInit,
             Create, SetChild, CurveInit, BaseDestruct, DeleteChild, Release };
}
static u32 Ours(u32 va) {
    const auto deps = Deps();
    switch (va) {
    case 0xCFDE20: return U(audVariableCurveSound::Construct(object, deps));
    case 0xCFDE40: return audVariableCurveSound::Slot7(object, arguments[0], arguments[1], arguments[2], deps);
    default: return U(audVariableCurveSound::DeletingDestructor(object, arguments[0], deps));
    }
}

static unsigned trueResults, falseResults;
#ifdef CURVESOUND_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    switch (va) {
    case 0xCE0B00: return code(&BaseConstruct);
    case 0xCE4330: return code(&CurveConstruct);
    case 0xCE3560: return code(&BaseInit);
    case 0xCEF2F0: return code(&Create);
    case 0xCE1110: return code(&SetChild);
    case 0xCE4A50: return code(&CurveInit);
    case 0xCE1160: return code(&BaseDestruct);
    case 0xCEBE90: return code(&DeleteChild);
    case 0xCFA900: return code(&Release);
    case 0xDDF3A4: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kVtable));
    case 0x1716F18: return factory;
    case 0x1718F78: return releasePool;
    case 0x171903C: return &slotSize;
    case 0x1719060: return &managerBase;
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
#endif
struct Outcome { u32 eax; std::vector<u32> trace; std::vector<u8> memory; u32 globals[4]; };
static Outcome Run(const Case& c, u32 seed, bool original) {
    Setup(c.va, seed);
    trace.clear();
    Outcome out;
    const void* entry = original ? Entry(c.va) : nullptr;
#ifdef CURVESOUND_HOOKED
    if (!original) entry = reiv::hooks::HookedByVa(c.va);
#endif
    out.eax = (entry ? Invoke(entry, U(object), arguments, c.arguments) : Ours(c.va)) & c.mask;
    out.trace = trace;
    out.memory.assign(arena, arena + kSize);
    out.globals[0] = slotSize;
    out.globals[1] = managerBase;
    for (u32 m = 0; m < 2; ++m) { out.globals[2 + m] = G32(manager[m], entryAt[m]); W(manager[m], entryAt[m], 0); }
    return out;
}
static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const bool convention = popped == c.arguments * 4 && preserved;
    const Outcome b = Run(c, seed, false);
#ifdef CURVESOUND_HOOKED
    if (popped != c.arguments * 4 || !preserved) return false;
#endif
    if (c.va == 0xCFDE40) ++(a.eax ? trueResults : falseResults);
    if (convention && a.eax == b.eax && a.trace == b.trace && a.memory == b.memory &&
        !std::memcmp(a.globals, b.globals, sizeof a.globals))
        return true;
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
        if (verbose) std::printf("FAIL %s semilla %u: excepcion\n", c.name, seed);
        return false;
    }
}

struct Mutation { u32 va, at; u8 mask; const char* name; };
static const Mutation mutations[] = {
    { 0xCFDE20, 0x0A, 0x04, "Construct: desplazamiento de la curva" },
    { 0xCFDE20, 0x1A, 0x01, "Construct: retorno" },
    { 0xCFDE40, 0x1B, 0x01, "Slot7: jne del init de la base" },
    { 0xCFDE40, 0x2E, 0x01, "Slot7: sin hijo" },
    { 0xCFDE40, 0x40, 0x01, "Slot7: indice del hijo" },
    { 0xCFDE40, 0x4A, 0x04, "Slot7: metadato de la curva" },
    { 0xCFDE40, 0x5E, 0x01, "Slot7: indicador de la curva" },
    { 0xCFDE40, 0x64, 0x0C, "Slot7: primera variable" },
    { 0xCFDE40, 0x88, 0x01, "Slot7: segunda variable nula" },
    { 0xCFDE40, 0x90, 0x01, "Slot7: primera variable nula" },
    { 0xCFE1B0, 0x08, 0x01, "Destructor: marca sin hijo" },
    { 0xCFE1B0, 0x20, 0x80, "Destructor: paso de banco" },
    { 0xCFE1B0, 0x2F, 0x04, "Destructor: campo del banco" },
    { 0xCFE1B0, 0x38, 0x01, "Destructor: ranura nula" },
    { 0xCFE1B0, 0x3B, 0x01, "Destructor: indice borrado" },
    { 0xCFE1B0, 0x4E, 0x03, "Destructor: bit de liberar" },
    { 0xCFE1B0, 0x54, 0x01, "Destructor: banco liberado" },
};

int main(int count, char** values) {
    constexpr u32 seeds = 50000;
    const bool mutate = count > 2 && std::strcmp(values[2], "--mutate") == 0;
    if (count < 2 || !Load(values[1])) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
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
            if (seed > seeds) { std::printf("FAIL mutacion sin detectar: %s\n", m.name); ++failures; }
        }
        const unsigned total = static_cast<unsigned>(sizeof mutations / sizeof *mutations);
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    } else {
        const unsigned total = static_cast<unsigned>(sizeof cases / sizeof *cases);
        for (const auto& c : cases)
            for (u32 seed = 1; seed <= seeds; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        std::printf("%u/%u funciones iguales, %u semillas cada una; Slot7 true %u / false %u; llamadas a sustitutos (x2):",
                    total - failures, total, seeds, trueResults, falseResults);
        for (unsigned h : hits) std::printf(" %u", h);
        std::printf("\n");
        for (unsigned h : hits)
            if (!h) ++failures;
    }
    return failures ? 1 : 0;
}
