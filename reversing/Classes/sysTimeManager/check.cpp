// Banco aislado de rage::sysTimeManager: cuerpos originales leídos del EXE, copiados y reubicados
// sobre memoria sintética, contra la reconstrucción en C++ sobre la misma memoria. Son sustitutos
// registrados el contador 0x005AFB70, la inicialización 0x005AFDC0 y el asignador TLS. En el
// original, MOV EAX,FS:[0x2C] se cambia por la dirección de la tabla sintética.
// Compara EAX (solo en las dos funciones que devuelven valor), control/estado/etiquetas x87, MXCSR,
// traza de llamadas con la memoria en cada una, toda la memoria sintética, bytes desapilados,
// EBX/ESI/EDI y la dirección del fallo. Con --mutate altera un byte de cada original.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/system/sysTimeManager.h"

using u32 = std::uint32_t;
using u64 = std::uint64_t;
using u8 = std::uint8_t;
using reiv::rage::sysTimeManager;
using reiv::rage::sysTimeManagerDependencies;

static constexpr u32 kSize = 0x400;
static unsigned char arena[kSize];
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }

static unsigned char* const object = arena + 0x100;   // también la instancia estática
static unsigned char* const globals = arena + 0x300;
enum Global { kFrame, kSixty, kOne, kZero, kTenth, kTiny, kScale, kGlobals };
static const u32 globalVa[] = { 0x010C0300, 0x00E86A68, 0x00E93650, 0x00E93B54, 0x00E7DE90, 0x00E776D8, 0x018A85D8 };
static const u32 globalReal[] = { 0x3C888889, 0x42700000, 0x3F800000, 0, 0x3DCCCCCD, 0x38D1B717, 0x33D6BF95 };
static float* Value(int g) { return reinterpret_cast<float*>(globals + 4 * g); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static u64 ticks[2];
static unsigned tickCalls, frees, constructs;

static void Record(u32 id, u32 a) {
    trace.push_back(id);
    trace.push_back(a);
    for (u32 at = 0; at < 0x60; at += 4) trace.push_back(G32(object, at));
}
static std::uint64_t __cdecl Ticks() {
    Record(0x5AFB70, tickCalls);
    return ticks[tickCalls++ & 1];
}
static void __fastcall ConstructTimer(void* timer) {
    ++constructs;
    Record(0x5AFDC0, U(timer));
    W(timer, 0, static_cast<u32>(ticks[0]));
    W(timer, 4, static_cast<u32>(ticks[0] >> 32));
}
static void __fastcall AllocatorFree(void* self, void*, void* memory) {
    ++frees;
    Record(0x5B1C10, U(memory));
    trace.push_back(U(self));
}
static void* allocatorTable[4];
static void* allocator[1] = { allocatorTable };
static void* threadBlock[3];
static void* threadSlot[1] = { threadBlock };
static void* const* ThreadSlots(void*) { return threadSlot; }

static sysTimeManagerDependencies deps;

struct Range { u32 va, size; };
static const Range ranges[] = { { 0x5C12D0, 0xED }, { 0x5C13C0, 0x29 }, { 0x5C13F0, 0x40 }, { 0x5C1430, 0x1CF } };
static constexpr u32 kFirst = 0x5C12D0, kLast = 0x5C1600;
static unsigned char* code;
static u8* Entry(u32 va) { return code + (va - kFirst); }

static bool Redirect(u32 site, u32 target, const void* replacement) {
    u8* const at = Entry(site);
    if (*at != 0xE8 || site + 5 + G32(at, 1) != target) return false;
    W(at, 1, U(replacement) - U(at) - 5);
    return true;
}

static unsigned relocated;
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
    const u32 base = nt->OptionalHeader.ImageBase;
    auto Raw = [&](u32 va) -> const u8* {
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const u32 start = base + section[i].VirtualAddress;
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

    deps = {};
    deps.threadSlots = &ThreadSlots;
    deps.vtable00EBA01C = 0x00EBA01C;
    deps.ticks005AFB70 = &Ticks;
    deps.construct005AFDC0 = &ConstructTimer;
    deps.global010C0300 = Value(kFrame);
    deps.constant00E86A68 = Value(kSixty);
    deps.constant00E93650 = Value(kOne);
    deps.constant00E93B54 = Value(kZero);
    deps.constant00E7DE90 = Value(kTenth);
    deps.constant00E776D8 = Value(kTiny);
    deps.global018A85D8 = Value(kScale);
    deps.global019A5AB8 = object;

    // Reubicación: cada entrada de .reloc dentro de un cuerpo copiado pasa a su sustituto.
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    const u8* at = Raw(base + directory.VirtualAddress);
    if (!at) return false;
    for (const u8* const end = at + directory.Size; at < end && G32(at, 4); at += G32(at, 4))
        for (u32 i = 8; i < G32(at, 4); i += 2) {
            const u32 entry = at[i] | at[i + 1] << 8;
            if (entry >> 12 != IMAGE_REL_BASED_HIGHLOW) continue;
            const u32 va = base + G32(at) + (entry & 0xFFF);
            for (const auto& r : ranges)
                if (va + 4 > r.va && va < r.va + r.size) {
                    u8* const target = Entry(r.va) + (va - r.va);
                    const u32 original = G32(target);
                    u32 to = 0;
                    for (int g = 0; g < kGlobals; ++g)
                        if (original == globalVa[g]) to = U(Value(g));
                    if (original >= 0x19A5AB8 && original < 0x19A5B18) to = U(object) + (original - 0x19A5AB8);
                    if (original == 0x00EBA01C) to = original;
                    if (!to) { std::printf("sin sustituto: %08X en %08X\n", original, va); return false; }
                    W(target, 0, to);
                    ++relocated;
                }
        }
    // MOV EAX,FS:[0x2C] (6 bytes) -> MOV EAX,tabla; NOP.
    u8* const tls = Entry(0x5C13D0);
    const u8 expected[] = { 0x64, 0xA1, 0x2C, 0, 0, 0 };
    if (std::memcmp(tls, expected, 6)) return false;
    tls[0] = 0xB8;
    W(tls, 1, U(threadSlot));
    tls[5] = 0x90;
    return Redirect(0x5C1364, 0x5AFDC0, &ConstructTimer) && Redirect(0x5C143E, 0x5AFB70, &Ticks) &&
           Redirect(0x5C149D, 0x5AFB70, &Ticks);
}

// Reconstrucción con la misma convención que los originales.
static void* __fastcall OurScalar(void* self, void*, u32 flags) { return sysTimeManager::ScalarDeletingDestructor(self, flags, deps); }
static void __fastcall OurReset(void* self) { sysTimeManager::Reset(self, deps); }
static void __fastcall OurUpdate(void* self, void*, float seconds) { sysTimeManager::Update(self, seconds, deps); }
static void* __cdecl OurStatic() { return sysTimeManager::ConstructStaticInstance(deps); }

struct Case { u32 va; const char* name; unsigned arguments; bool returns; const void* ours; };
static const Case cases[] = {
    { 0x5C13C0, "ScalarDeletingDestructor", 1, true, reinterpret_cast<const void*>(&OurScalar) },
    { 0x5C13F0, "Reset", 0, false, reinterpret_cast<const void*>(&OurReset) },
    { 0x5C1430, "Update", 1, false, reinterpret_cast<const void*>(&OurUpdate) },
    { 0x5C12D0, "ConstructStaticInstance", 0, true, reinterpret_cast<const void*>(&OurStatic) },
};

struct Machine {
    u32 eax, popped, preserved, mxcsr;
    u8 fpu[108];
};
static u32 controlWord, mxcsrWord;
static void Invoke(const void* target, void* self, u32 argument, u32 count, Machine& out) {
    u32 result, before, after, b, s, d, mx;
    u32 cw = controlWord, csr = mxcsrWord, clean = 0x1F80;
    u8* const fpu = out.fpu;
    __asm {
        push ebx
        push esi
        push edi
        fninit
        fldcw word ptr cw
        ldmxcsr csr
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov edi, 0x33333333
        mov before, esp
        cmp count, 0
        je go
        push argument
    go:
        mov ecx, self
        mov eax, target
        call eax
        mov after, esp
        mov esp, before
        mov result, eax
        mov b, ebx
        mov s, esi
        mov d, edi
        stmxcsr mx
        mov eax, fpu
        fnsave [eax]
        ldmxcsr clean
        pop edi
        pop esi
        pop ebx
    }
    out.eax = result;
    out.mxcsr = mx;
    out.popped = count * 4 - (before - after);
    out.preserved = b == 0x11111111 && s == 0x22222222 && d == 0x33333333;
}

static u32 Float() {
    static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0xFFC01234,
                                   0x7FA00001, 0xFF800002, 1, 0x80000007, 0x007FFFFF, 0x00800000, 0x7F7FFFFF, 0x3D088889,
                                   0x3DCCCCCD, 0x38D1B717, 0x3C888889, 0x42700000 };
    switch (Pick(4)) {
    case 0: return special[Pick(sizeof special / 4)];
    case 1: return Random();
    default: { const float f = static_cast<float>(static_cast<int>(Pick(20001)) - 5000) / (Pick(2) ? 100000.0f : 30000.0f); return G32(&f); }
    }
}

static u32 Setup(u32 va, u32 seed) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) W(arena, at, Random());
    allocatorTable[3] = reinterpret_cast<void*>(&AllocatorFree);
    threadBlock[2] = allocator;
    tickCalls = 0;

    // Precisión 24/53/64, los cuatro redondeos; MXCSR con redondeo, FTZ y DAZ.
    const u32 precision[] = { 0x000, 0x200, 0x300 };
    controlWord = 0x007F | precision[Pick(3)] | Pick(4) << 10;
    mxcsrWord = 0x1F80 | (Pick(2) ? Pick(4) << 13 : 0) | (Pick(3) ? 0 : 0x8000) | (Pick(3) ? 0 : 0x0040);

    // Casi siempre los valores reales; a veces otros, para ver que se leen.
    for (int g = 0; g < kGlobals; ++g) W(globals, 4 * g, Pick(6) ? globalReal[g] : Float());

    for (u32 at = 0x04; at < 0x60; at += 4) W(object, at, Float());
    for (u32 at : { 0x30u, 0x31u, 0x32u, 0x40u, 0x41u }) object[at] = Pick(2) ? 0 : static_cast<u8>(Pick(255) + 1);
    W(object, 0x34, Pick(2) ? 0 : Random() | 1);
    if (!Pick(3)) W(object, 0x1C, Pick(2) ? G32(globals, 4 * kZero) : 0x80000000);
    W(object, 0x28, Random());

    const u64 last = static_cast<u64>(Random()) << 32 | Random();
    W(object, 0x38, static_cast<u32>(last));
    W(object, 0x3C, static_cast<u32>(last >> 32));
    u64 delta;
    switch (Pick(4)) {
    case 0: delta = Pick(1000000); break;
    case 1: delta = static_cast<u64>(Random()) << 32 | Random(); break;
    case 2: delta = (1ull << (20 + Pick(44))) + Pick(5) - 2; break;  // bordes de redondeo a 24 y 53 bits
    default: delta = 0ull - Pick(1000000); break;
    }
    ticks[0] = last + delta;
    ticks[1] = static_cast<u64>(Random()) << 32 | Random();

    if (va == 0x5C13C0) return Random();
    if (va == 0x5C1430) return Pick(3) ? Float() : Pick(2) ? 0xBF800000 : 0;
    return 0;
}

struct Outcome {
    Machine machine{};
    bool faulted = false;
    u32 faultAddress = 0;
    std::vector<u32> trace;
    std::vector<u8> memory;
};
static int Filter(EXCEPTION_POINTERS* info, Outcome& out) {
    out.faulted = true;
    out.faultAddress = info->ExceptionRecord->NumberParameters > 1 ? static_cast<u32>(info->ExceptionRecord->ExceptionInformation[1]) : 0;
    return EXCEPTION_EXECUTE_HANDLER;
}
static void Guarded(const void* target, u32 argument, unsigned count, Outcome& out) {
    __try {
        Invoke(target, object, argument, count, out.machine);
    } __except (Filter(GetExceptionInformation(), out)) {
        const u32 clean = 0x1F80;
        __asm {
            fninit
            ldmxcsr clean
        }
    }
}

#ifdef TIMEMANAGER_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    const auto word = [](std::uint32_t v) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(v)); };
    switch (va) {
    case 0x5AFB70: return code(&Ticks);
    case 0x5AFDC0: return code(&ConstructTimer);
    case 0x10C0300: return Value(kFrame);
    case 0xE86A68: return Value(kSixty);
    case 0xE93650: return Value(kOne);
    case 0xE93B54: return Value(kZero);
    case 0xE7DE90: return Value(kTenth);
    case 0xE776D8: return Value(kTiny);
    case 0x18A85D8: return Value(kScale);
    case 0x19A5AB8: return object;
    default: return word(va);
    }
}
#endif
static unsigned faults, measured, overridden, firstFrame, laterFrame;
static Outcome Run(const Case& c, u32 seed, bool original) {
    const u32 argument = Setup(c.va, seed);
    trace.clear();
    Outcome out;
    const void* entry = original ? static_cast<const void*>(Entry(c.va)) : c.ours;
#ifdef TIMEMANAGER_HOOKED
    reiv::hooks::ThreadSlotsBinding = ThreadSlots;
    if (!original) entry = reiv::hooks::HookedByVa(c.va);
#endif
    Guarded(entry, argument, c.arguments, out);
    out.trace = trace;
    out.memory.assign(arena, arena + kSize);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const Outcome b = Run(c, seed, false);
    if (a.faulted) ++faults;
    bool same = a.faulted == b.faulted && a.faultAddress == b.faultAddress && a.trace == b.trace && a.memory == b.memory;
    if (same && !a.faulted) {
        const Machine& m = a.machine;
        const Machine& n = b.machine;
        same = m.popped == c.arguments * 4 && n.popped == m.popped && m.preserved && n.preserved && m.mxcsr == n.mxcsr;
        // fnsave: control en 0, estado en 4, etiquetas en 8.
        same = same && G32(m.fpu) == G32(n.fpu) && (G32(m.fpu, 4) & 0xFFFF) == (G32(n.fpu, 4) & 0xFFFF) &&
               (G32(m.fpu, 8) & 0xFFFF) == (G32(n.fpu, 8) & 0xFFFF);
        if (c.returns) same = same && m.eax == n.eax;
        if (c.va == 0x5C1430) {  // cobertura: +0x50 igual al argumento o no; bandera +0x30
            Setup(c.va, seed);
            ++(object[0x30] ? firstFrame : laterFrame);
            ++(G32(a.memory.data() + 0x100, 0x50) == Setup(c.va, seed) ? overridden : measured);
        }
    }
    if (!same && verbose) {
        std::printf("FAIL %s semilla %u fallo %d/%d eax %08X/%08X sw %04X/%04X mxcsr %04X/%04X traza %u/%u memoria %d cw %04X csr %04X\n",
                    c.name, seed, a.faulted, b.faulted, a.machine.eax, b.machine.eax,
                    G32(a.machine.fpu, 4) & 0xFFFF, G32(b.machine.fpu, 4) & 0xFFFF, a.machine.mxcsr, b.machine.mxcsr,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.memory == b.memory,
                    controlWord, mxcsrWord);
        for (u32 at = 0; at < kSize; at += 4)
            if (G32(a.memory.data(), at) != G32(b.memory.data(), at))
                std::printf("  +%03X %08X/%08X\n", at, G32(a.memory.data(), at), G32(b.memory.data(), at));
    }
    return same;
}

struct Mutation { u32 va, at; u8 mask; const char* name; };
static const Mutation mutations[] = {
    { 0x5C13C0, 0x0E, 0x01, "dtor: je -> jne" },
    { 0x5C13C0, 0x04, 0x03, "dtor: bit de liberar" },
    { 0x5C13F0, 0x0C, 0x0C, "Reset: campo +0x08" },
    { 0x5C13F0, 0x32, 0x01, "Reset: byte +0x30" },
    { 0x5C1430, 0x32, 0x08, "Update: fmul -> fadd" },
    { 0x5C1430, 0x43, 0x0C, "Update: campo +0x54" },
    { 0x5C1430, 0x55, 0x01, "Update: jae -> jb (argumento)" },
    { 0x5C1430, 0xCA, 0x01, "Update: jnp -> jp (+0x1C nulo)" },
    { 0x5C1430, 0xD3, 0x01, "Update: jbe -> ja (+0x1C > +0x08)" },
    { 0x5C1430, 0x113, 0xB8, "Update: xor bl,bl -> mov bl,bl" },
    { 0x5C1430, 0x14B, 0x04, "Update: divisor +0x18" },
    { 0x5C1430, 0x155, 0x04, "Update: origen x87 +0x1C" },
    { 0x5C1430, 0x15F, 0x01, "Update: borrar +0x30" },
    { 0x5C1430, 0x165, 0x04, "Update: contador +0x28" },
    { 0x5C1430, 0x17B, 0x01, "Update: minimo jbe -> ja" },
    { 0x5C1430, 0x185, 0x01, "Update: maximo ja -> jbe" },
    { 0x5C1430, 0x1AD, 0x01, "Update: je -> jne (acumular)" },
    { 0x5C12D0, 0x2F, 0x03, "static: EAX = 1" },
    { 0x5C12D0, 0x37, 0x04, "static: destino +0x20" },
    { 0x5C12D0, 0x44, 0x04, "static: ECX del subobjeto" },
};

int main(int count, char** arguments) {
    constexpr u32 seeds = 200000;
    const bool mutate = count > 2 && std::strcmp(arguments[2], "--mutate") == 0;
    if (count < 2 || !Load(arguments[1])) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0;
    if (mutate) {
        for (const auto& m : mutations) {
            const Case* c = cases;
            while (c->va != m.va) ++c;
            u8* const at = Entry(m.va) + m.at;
            const u8 before = *at;
            *at ^= m.mask;
            u32 seed = 1;
            while (seed <= seeds && Matches(*c, seed, false)) ++seed;
            *at ^= m.mask;
            if (seed > seeds) { std::printf("FAIL mutación sin detectar: %s\n", m.name); ++failures; }
            else std::fprintf(stderr, "  %s (byte %02X): semilla %u\n", m.name, before, seed);
        }
        const unsigned total = static_cast<unsigned>(sizeof mutations / sizeof *mutations);
        std::printf("%u/%u mutaciones detectadas\n", total - failures, total);
    } else {
        const unsigned total = static_cast<unsigned>(sizeof cases / sizeof *cases);
        for (const auto& c : cases)
            for (u32 seed = 1; seed <= seeds; ++seed)
                if (!Matches(c, seed, true)) { ++failures; break; }
        std::printf("%u/%u funciones iguales, %u semillas cada una; %u absolutas reubicadas; liberar %u, subobjeto %u, Update con +0x30 activo %u / inactivo %u, +0x50 = argumento %u / otro %u, fallos %u\n",
                    total - failures, total, seeds, relocated, frees / 2, constructs / 2, firstFrame, laterFrame,
                    overridden, measured, faults);
    }
    return failures ? 1 : 0;
}
