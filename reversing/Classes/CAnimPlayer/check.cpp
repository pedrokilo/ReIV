// Banco aislado de CAnimPlayer: cuerpos originales leídos del EXE, copiados y reubicados sobre
// globales sintéticos, contra la reconstrucción en C++ sobre la misma memoria. Son sustitutos
// registrados 0x0050B710, 0x009C0A70, 0x005B1C10 (y su asignador TLS) y las virtuales del
// observador. 0x0096D520 no se sustituye: se copia el original y se compara con CPool::New.
// Compara EAX completo, ST0 (80 bits), palabras de control/estado/etiquetas x87, MXCSR, traza de
// llamadas con la memoria en cada una, toda la memoria sintética, bytes desapilados, EBX/ESI/EDI y
// la dirección del fallo cuando ambos fallan. Con --mutate altera un byte de cada original.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "game/animation/CAnimPlayer.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::game::CAnimPlayer;
using reiv::game::CAnimPlayerDependencies;

static constexpr u32 kSize = 0x2000;
static unsigned char arena[kSize];
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }

static unsigned char* const object = arena + 0x100;     // CAnimPlayer
static unsigned char* const animation = arena + 0x200;  // objeto de +0x40
static unsigned char* const observer = arena + 0x220;   // observador ya asignado (destructor)
static unsigned char* const poolAt = arena + 0x300;     // CPool
static unsigned char* const flagsAt = arena + 0x340;
static unsigned char* const storage = arena + 0x400;    // 16 huecos de hasta 0x40
static unsigned char* const globals = arena + 0x1000;   // sustitutos de las direcciones absolutas
enum Global { kMinusOne, kOne, kMinusFour, kThirty, kStep, kPool };
static float* Constant(Global g) { return reinterpret_cast<float*>(globals + 4 * g); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static void* observerTable[4];
static u32 releaseResult, virtualResult;
static unsigned constructs, releases, frees, slot1s, slot2s;

static void Record(u32 id, u32 a) {
    trace.push_back(id);
    trace.push_back(a);
    for (u32 at = 0; at < 0x90; at += 4) trace.push_back(G32(object, at));
    for (u32 at = 0x300; at < 0x360; at += 4) trace.push_back(G32(arena, at));
}
static void __fastcall ConstructObserver(void* self) {
    ++constructs;
    Record(0x50B710, U(self));
    W(self, 0, 0x00EB6B98);
    W(self, 4, 0);
    W(self, 8, 0);
    W(self, 0xC, 0);
}
static std::uint32_t __cdecl Release(std::int32_t index) {
    ++releases;
    Record(0x9C0A70, static_cast<u32>(index));
    return releaseResult;
}
static void __cdecl Free(void* memory) {  // sustituto de 0x005B1C10 para el original
    if (memory) { ++frees; Record(0x5B1C10, U(memory)); }
}
static void __fastcall AllocatorFree(void*, void*, void* memory) { Free(memory); }
static void* allocatorTable[4];
static void* allocator[1] = { allocatorTable };
static void* threadBlock[3];
static void* threadSlot[1] = { threadBlock };
static void* const* ThreadSlots(void*) { return threadSlot; }
static u32 __fastcall ObserverSlot1(void* self) { ++slot1s; Record(1, U(self)); return virtualResult; }
static u32 __fastcall ObserverSlot2(void* self) { ++slot2s; Record(2, U(self)); return virtualResult ^ 0x5A5A5A5A; }

static CAnimPlayerDependencies deps;

struct Range { u32 va, size; };
static const Range ranges[] = { { 0xA4C280, 0xA2 }, { 0xA4C3B0, 0x2C }, { 0xA4D670, 0x66 }, { 0xA4D920, 0x55 },
                                { 0xA4D980, 0x37 }, { 0xA4DC50, 0x1E }, { 0x96D520, 0x72 } };
static constexpr u32 kFirst = 0xA4C280, kLast = 0xA4DC6E, kPoolVa = 0x96D520;
static unsigned char* code;
static unsigned char* poolCode;
static u8* Entry(u32 va) { return va == kPoolVa ? poolCode : code + (va - kFirst); }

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
    poolCode = static_cast<u8*>(VirtualAlloc(nullptr, 0x80, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code || !poolCode) return false;
    std::memset(code, 0xCC, kLast - kFirst);
    for (const auto& r : ranges) {
        if (!Raw(r.va)) return false;
        std::memcpy(Entry(r.va), Raw(r.va), r.size);
    }

    deps.memory = { nullptr, &ThreadSlots, 0 };
    deps.vtable00D8ACB8 = 0x00D8ACB8;
    deps.vtable00D8ACA4 = U(observerTable);  // la vtable que escribe Construct se usa enseguida
    deps.function00C28820 = 0x00C28820;
    deps.constant00EBDED4 = Constant(kMinusOne);
    deps.constant00D50398 = Constant(kOne);
    deps.constant00D886BC = Constant(kMinusFour);
    deps.constant00D50978 = Constant(kThirty);
    deps.global011DDE7C = Constant(kStep);
    deps.global016397C8 = reinterpret_cast<reiv::CPool* const*>(Constant(kPool));
    deps.release009C0A70 = &Release;
    deps.construct0050B710 = &ConstructObserver;

    // Reubicación: cada entrada de .reloc dentro de un cuerpo copiado pasa a su sustituto.
    struct Map { u32 from, to; };
    const Map map[] = {
        { 0x00EBDED4, U(Constant(kMinusOne)) }, { 0x00D50398, U(Constant(kOne)) }, { 0x00D886BC, U(Constant(kMinusFour)) },
        { 0x00D50978, U(Constant(kThirty)) }, { 0x011DDE7C, U(Constant(kStep)) }, { 0x016397C8, U(Constant(kPool)) },
        { 0x00D8ACB8, deps.vtable00D8ACB8 }, { 0x00D8ACA4, deps.vtable00D8ACA4 }, { 0x00C28820, deps.function00C28820 } };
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
                    bool found = false;
                    for (const auto& m : map)
                        if (m.from == original) { W(target, 0, m.to); found = true; ++relocated; break; }
                    if (!found) { std::printf("sin sustituto: %08X en %08X\n", original, va); return false; }
                }
        }
    // Las llamadas entre cuerpos de 0xA4xxxx conservan su desplazamiento.
    return Redirect(0xA4D935, kPoolVa, poolCode) && Redirect(0xA4D942, 0x50B710, &ConstructObserver) &&
           Redirect(0xA4D992, 0x9C0A70, &Release) && Redirect(0xA4DC60, 0x5B1C10, &Free);
}

// Reconstrucción con la misma convención que los originales.
static u32 __fastcall OurReset(void* self) { return CAnimPlayer::Reset(self, deps); }
static void* __fastcall OurConstruct(void* self) { return CAnimPlayer::Construct(self, deps); }
static u32 __fastcall OurDestruct(void* self) { return CAnimPlayer::Destruct(self, deps); }
static void* __fastcall OurScalar(void* self, void*, u32 flags) { return CAnimPlayer::ScalarDeletingDestructor(self, flags, deps); }
static double __fastcall OurSlot1(void* self) { return CAnimPlayer::Slot1(self, deps); }
static double __fastcall OurSlot2(void* self) { return CAnimPlayer::Slot2(self, deps); }

struct Case { u32 va; const char* name; unsigned arguments; bool x87; const void* ours; };
static const Case cases[] = {
    { 0xA4C280, "Reset", 0, false, reinterpret_cast<const void*>(&OurReset) },
    { 0xA4C3B0, "Slot1", 0, true, reinterpret_cast<const void*>(&OurSlot1) },
    { 0xA4D670, "Slot2", 0, true, reinterpret_cast<const void*>(&OurSlot2) },
    { 0xA4D920, "Construct", 0, false, reinterpret_cast<const void*>(&OurConstruct) },
    { 0xA4D980, "Destruct", 0, false, reinterpret_cast<const void*>(&OurDestruct) },
    { 0xA4DC50, "ScalarDeletingDestructor", 1, false, reinterpret_cast<const void*>(&OurScalar) },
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
                                   0x41F00000, 0xC0800000, 0x3C888889, 0x3F7FFFFF };
    switch (Pick(4)) {
    case 0: return special[Pick(sizeof special / 4)];
    case 1: return Random();
    default: { const float f = static_cast<float>(static_cast<int>(Pick(20001)) - 10000) / (Pick(2) ? 100.0f : 3000.0f); return G32(&f); }
    }
}

static u32 Setup(u32 va, u32 seed) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) W(arena, at, Random());
    observerTable[1] = reinterpret_cast<void*>(&ObserverSlot1);
    observerTable[2] = reinterpret_cast<void*>(&ObserverSlot2);
    allocatorTable[3] = reinterpret_cast<void*>(&AllocatorFree);
    threadBlock[2] = allocator;
    releaseResult = Random();
    virtualResult = Random();

    // Precisión 24/53/64, los cuatro redondeos; MXCSR con redondeo, FTZ y DAZ.
    const u32 precision[] = { 0x000, 0x200, 0x300 };
    controlWord = 0x007F | precision[Pick(3)] | Pick(4) << 10;
    mxcsrWord = 0x1F80 | (Pick(2) ? Pick(4) << 13 : 0) | (Pick(3) ? 0 : 0x8000) | (Pick(3) ? 0 : 0x0040);

    // Casi siempre las constantes reales; a veces otras, para ver que se leen.
    const u32 real[] = { 0xBF800000, 0x3F800000, 0xC0800000, 0x41F00000 };
    for (int g = kMinusOne; g <= kThirty; ++g) W(globals, 4 * g, Pick(8) ? real[g] : Float());
    W(globals, 4 * kStep, Float());
    W(globals, 4 * kPool, U(poolAt));

    const u32 count = Pick(16) + 1, entry = 0x10 + 4 * Pick(13);
    W(poolAt, 0, U(storage));
    W(poolAt, 4, U(flagsAt));
    W(poolAt, 8, count);
    W(poolAt, 0xC, entry);
    W(poolAt, 0x10, Pick(count + 1) - 1);
    const u32 fill = Pick(4);  // lleno, vacío, un hueco, mezcla
    const u32 hole = Pick(count);
    for (u32 i = 0; i < count; ++i) {
        const bool free = fill == 1 || (fill == 2 && i == hole) || (fill == 3 && Pick(2));
        const u32 generation = Pick(3) ? Pick(128) : Pick(2) ? 127 : Pick(2);
        flagsAt[i] = static_cast<u8>((free ? 0x80 : 0) | generation);
    }

    const u32 marker = G32(globals, 4 * kMinusOne);
    W(object, 0x14, Pick(2) ? 0xFFFFFFFF : Random());
    W(object, 0x2C, Pick(2) ? marker : Float());
    W(object, 0x30, Pick(3) ? marker : Float());
    W(object, 0x40, U(animation));
    W(object, 0x54, Float());
    W(object, 0x60, Float());
    W(object, 0x84, Pick(3) ? U(observer) : 0);
    W(observer, 0, U(observerTable));
    W(animation, 0xC, Float());
    return va == 0xA4DC50 ? Random() : 0;
}

#ifdef ANIMPLAYER_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    switch (va) {
    case 0x9C0A70: return code(&Release);
    case 0x50B710: return code(&ConstructObserver);
    case 0xEBDED4: return Constant(kMinusOne);
    case 0xD50398: return Constant(kOne);
    case 0xD886BC: return Constant(kMinusFour);
    case 0xD50978: return Constant(kThirty);
    case 0x11DDE7C: return Constant(kStep);
    case 0x16397C8: return Constant(kPool);
    case 0xD8ACA4: return observerTable;
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
#endif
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

static unsigned faults, computed, passthrough;
static Outcome Run(const Case& c, u32 seed, bool original) {
    const u32 argument = Setup(c.va, seed);
    trace.clear();
    Outcome out;
    const void* entry = original ? static_cast<const void*>(Entry(c.va)) : c.ours;
#ifdef ANIMPLAYER_HOOKED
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
        // fnsave: control en 0, estado en 4, etiquetas en 8, ST0 en 28.
        same = same && G32(m.fpu) == G32(n.fpu) && (G32(m.fpu, 4) & 0xFFFF) == (G32(n.fpu, 4) & 0xFFFF) &&
               (G32(m.fpu, 8) & 0xFFFF) == (G32(n.fpu, 8) & 0xFFFF);
        // EAX de las virtuales x87 es residuo: el original no lo calcula como resultado.
        if (c.x87) same = same && std::memcmp(m.fpu + 28, n.fpu + 28, 10) == 0;
        else same = same && m.eax == n.eax;
        if (c.x87) {  // qué rama se tomó: marca -1 (se calcula) o el float tal cual
            const u32 field = 0x100 + (c.va == 0xA4C3B0 ? 0x2C : 0x30);
            float value, marker;
            std::memcpy(&value, a.memory.data() + field, 4);
            std::memcpy(&marker, a.memory.data() + 0x1000 + 4 * kMinusOne, 4);
            ++(value == marker ? computed : passthrough);
        }
    }
    if (!same && verbose) {
        std::printf("FAIL %s semilla %u fallo %d/%d eax %08X/%08X sw %04X/%04X mxcsr %04X/%04X traza %u/%u memoria %d\n",
                    c.name, seed, a.faulted, b.faulted, a.machine.eax, b.machine.eax,
                    G32(a.machine.fpu, 4) & 0xFFFF, G32(b.machine.fpu, 4) & 0xFFFF, a.machine.mxcsr, b.machine.mxcsr,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), a.memory == b.memory);
        std::printf("  ST0 ");
        for (int i = 9; i >= 0; --i) std::printf("%02X", a.machine.fpu[28 + i]);
        std::printf(" / ");
        for (int i = 9; i >= 0; --i) std::printf("%02X", b.machine.fpu[28 + i]);
        std::printf(" cw %04X\n", controlWord);
    }
    return same;
}

struct Mutation { u32 va, at; u8 mask; const char* name; };
static const Mutation mutations[] = {
    { 0xA4C280, 0x19, 0x04, "Reset: desplazamiento +0x2C" },
    { 0xA4C280, 0x6A, 0x01, "Reset: puntero a codigo de +0x20" },
    { 0xA4C3B0, 0x1A, 0x01, "Slot1: jp -> jnp" },
    { 0xA4C3B0, 0x1E, 0x04, "Slot1: campo +0x60" },
    { 0xA4D670, 0x3F, 0x01, "Slot2: jbe -> ja" },
    { 0xA4D670, 0x54, 0x08, "Slot2: fdiv -> fdivr" },
    { 0xA4D670, 0x58, 0x04, "Slot2: campo +0x54" },
    { 0x96D520, 0x3D, 0x03, "pool: generacion +1 -> +2" },
    { 0xA4D920, 0x39, 0x0C, "Construct: virtual del observador (4 -> 8)" },
    { 0xA4D920, 0x31, 0x04, "Construct: campo +0x84" },
    { 0xA4D980, 0x08, 0x01, "Destruct: indice -1" },
    { 0xA4D980, 0x28, 0x0C, "Destruct: virtual del observador (8 -> 4)" },
    { 0xA4DC50, 0x0C, 0x03, "Scalar: bit de liberar" },
};

int main(int count, char** arguments) {
    constexpr u32 seeds = 100000;
    const bool mutate = count > 2 && std::strcmp(arguments[2], "--mutate") == 0;
    if (count < 2 || !Load(arguments[1])) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0;
    if (mutate) {
        for (const auto& m : mutations) {
            const Case* c = cases;
            const u32 owner = m.va == kPoolVa ? 0xA4D920 : m.va;  // el pool se ejerce desde Construct
            while (c->va != owner) ++c;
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
        std::printf("%u/%u funciones iguales, %u semillas cada una; %u absolutas reubicadas; construir %u, soltar %u, liberar %u, virtuales %u/%u, x87 calculado %u / devuelto %u, fallos por pool lleno %u\n",
                    total - failures, total, seeds, relocated, constructs / 2, releases / 2, frees / 2, slot1s / 2, slot2s / 2,
                    computed, passthrough, faults);
    }
    return failures ? 1 : 0;
}
