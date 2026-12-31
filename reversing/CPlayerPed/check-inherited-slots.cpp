// Isolated bank: complete original bodies of CPlayerPed slots shared with CPed
// against CPed.cpp. External callees are deterministic stubs.
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "game/Peds/CPed.h"
#include "inherited-fixture.h"

using reiv::game::CPed;
using Deps = reiv::game::PedSlotDependencies;

// One arena holds every synthetic object, so snapshots cover all of them.
static unsigned char arena[0x5000];
static unsigned char* const obj = arena + 0x1000;
static unsigned char* const rel = arena + 0x2800;
static unsigned char* const rel2 = arena + 0x3400;
static unsigned char* const rel3 = arena + 0x3A00;
static std::uint32_t vtable[64], childTable[64], childTable2[64];
static const void* typeStorage[8];
// Biased so that negative signed indices stay inside the array.
static const void** const typeTable = typeStorage + 4;
static unsigned char types[8 * 0x40];
static unsigned scenario;
static std::vector<std::uint32_t> trace;
static unsigned mutation, queryResult;

static std::uint32_t U(const void* p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }
static std::uint32_t R(const void* p, unsigned o) { std::uint32_t x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, std::uint32_t x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void Log(std::uint32_t id, const void* self, std::uint32_t argument) { trace.insert(trace.end(), { id, U(self), argument }); }

static void* __fastcall Query(void* self, void*) {
    Log(0xA0, self, 0);
    if (mutation & 1) W(obj, 0x38, (mutation & 2) ? 0 : U(rel2));
    if (mutation & 4) W(obj, 0xFC, 0x40490FDB);
    return queryResult ? rel : nullptr;
}
static void __fastcall Notify(void* self, void*, std::uint32_t a) { Log(0xB4, self, a); }
static void __fastcall Child30(void* self, void*, std::uint32_t a) {
    Log(0x30, self, a);
    for (unsigned o = 0xD68; o < 0xD74; o += 4)
        if (R(obj, o) == U(self)) {
            if (mutation & 1) W(obj, o + 4, 0);
            if (mutation & 2) W(obj, o + 4, U(rel3));
        }
    if (mutation & 4) W(obj, 0x24, R(obj, 0x24) ^ 0xFFFFFFFF);
}
static void __fastcall Child8(void* self, void*, std::uint32_t a) {
    Log(0x08, self, a);
    if (self == rel && (mutation & 1)) W(obj, 0x7C4, (mutation & 2) ? 0 : U(rel3));
}
static void __cdecl Call00A4AF20(void*, void* self) { Log(0x00A4AF20, self, 0); W(obj, 0x300, R(obj, 0x300) + 1); }
static void* __cdecl Call009E7080(void*, void* self) { Log(0x009E7080, self, 0); return queryResult ? ((mutation & 1) ? static_cast<void*>(obj + 0x200) : static_cast<void*>(rel)) : nullptr; }
static std::uint32_t __cdecl Call008AAC50(void*, void* self) { Log(0x008AAC50, self, 0); return 0xAAC50000u + mutation; }
static std::uint32_t __cdecl Call00A476B0(void*, void* self) { Log(0x00A476B0, self, 0); return 0x476B0000u + mutation; }
static const void* __cdecl Call009E6AF0(void*, void* self) { Log(0x009E6AF0, self, 0); return rel3 + 0x20; }
static const void* __cdecl Call009E6B00(void*, void* self) { Log(0x009E6B00, self, 0); return rel3 + 0x30; }
static Deps MakeDeps() {
    Deps d = {};
    d.table015F73B0 = typeTable;
    d.call00A4AF20 = Call00A4AF20; d.call009E7080 = Call009E7080; d.call008AAC50 = Call008AAC50;
    d.call00A476B0 = Call00A476B0; d.call009E6AF0 = Call009E6AF0; d.call009E6B00 = Call009E6B00;
    return d;
}
static const Deps deps = MakeDeps();

// thiscall views of the same stubs for the original bytes (no context argument).
static void __fastcall O00A4AF20(void* s, void*) { Call00A4AF20(nullptr, s); }
static void* __fastcall O009E7080(void* s, void*) { return Call009E7080(nullptr, s); }
static std::uint32_t __fastcall O008AAC50(void* s, void*) { return Call008AAC50(nullptr, s); }
static std::uint32_t __fastcall O00A476B0(void* s, void*) { return Call00A476B0(nullptr, s); }
static const void* __fastcall O009E6AF0(void* s, void*) { return Call009E6AF0(nullptr, s); }
static const void* __fastcall O009E6B00(void* s, void*) { return Call009E6B00(nullptr, s); }
static void* Target(unsigned va) {
    switch (va) {
    case 0x00A4AF20: return reinterpret_cast<void*>(O00A4AF20);
    case 0x009E7080: return reinterpret_cast<void*>(O009E7080);
    case 0x008AAC50: return reinterpret_cast<void*>(O008AAC50);
    case 0x00A476B0: return reinterpret_cast<void*>(O00A476B0);
    case 0x009E6AF0: return reinterpret_cast<void*>(O009E6AF0);
    case 0x009E6B00: return reinterpret_cast<void*>(O009E6B00);
    }
    return nullptr;
}

static const std::uint32_t patterns[] = {
    0, 0x80000000, 0x3F800000, 0xBF800000, 0x7F800000, 0xFF800000, 0x7FC00001, 0xFFC12345,
    0x7F800001, 0xFF800001, 1, 0x80000001, 0x007FFFFF, 0x00800000, 0x7F7FFFFF, 0x3EAAAAAB
};
static void Fill(unsigned seed) {
    for (unsigned i = 0; i < sizeof arena; ++i) arena[i] = static_cast<unsigned char>(i * 37 + seed * 19 + (i >> 8));
    trace.clear();
    for (unsigned i = 0; i < sizeof types; ++i) types[i] = static_cast<unsigned char>(i * 11 + seed);
    for (unsigned i = 0; i < 8; ++i) typeStorage[i] = types + i * 0x40;
    vtable[0xA0 / 4] = U(reinterpret_cast<void*>(Query));
    vtable[0xB4 / 4] = U(reinterpret_cast<void*>(Notify));
    childTable[8 / 4] = childTable2[8 / 4] = U(reinterpret_cast<void*>(Child8));
    childTable[0x30 / 4] = childTable2[0x30 / 4] = U(reinterpret_cast<void*>(Child30));
    W(obj, 0, U(vtable)); W(rel, 0, U(childTable)); W(rel2, 0, U(childTable2)); W(rel3, 0, U(childTable));
}

struct Result {
    std::vector<unsigned char> memory;
    std::vector<std::uint32_t> log;
    std::uint32_t value = 0;
    unsigned char extended[10] = {};
    unsigned short status = 0;
    unsigned mxcsr = 0;
    bool operator==(const Result& o) const {
        return memory == o.memory && log == o.log && value == o.value && !std::memcmp(extended, o.extended, 10) && status == o.status && mxcsr == o.mxcsr;
    }
};
static unsigned short control;
static unsigned mxcsr;
static void Begin() { unsigned short c = control; __asm { fninit } __asm { fldcw c } _mm_setcsr(mxcsr); }
static void End(Result& r) {
    unsigned short s; __asm { fnstsw s }
    r.status = s; r.mxcsr = _mm_getcsr();
    __asm { fninit }
    _mm_setcsr(0x1F80);
    r.memory.assign(arena, arena + sizeof arena); r.memory.insert(r.memory.end(), types, types + sizeof types); r.log = trace;
}
// Raw ST0 capture: storing through a float return type would hide narrowing.
static void OriginalSt0(const void* fn, void* self, unsigned char* st0) {
    __asm { mov ecx, self
            call fn
            mov eax, st0
            fstp tbyte ptr [eax] }
}
static void RebuiltSt0(void* self, unsigned char* st0) {
    const Deps* d = &deps;
    float (*fn)(void*, const Deps&) = CPed::GetHeightWithOffsetFC;
    __asm { push d
            push self
            call fn
            add esp, 8
            mov eax, st0
            fstp tbyte ptr [eax] }
}

static std::vector<const unsigned char*> code;
static const void* Code(const char* name) {
    unsigned i = 0;
    for (const auto& b : inherited_fixture::Bodies) { if (!std::strcmp(b.name, name)) return code[i]; ++i; }
    return nullptr;
}
static unsigned long long comparisons, failures;
static std::string current;
static std::vector<std::pair<std::string, unsigned long long>> counts;
static void Compare(const Result& a, const Result& b, unsigned scenario) {
    ++comparisons; ++counts.back().second;
    if (!(a == b) && ++failures < 10)
        std::printf("FAIL %s scenario=%u cw=%04x mxcsr=%04x value=%08x/%08x mem=%d log=%d sw=%04x/%04x\n", current.c_str(), scenario, control, mxcsr,
            a.value, b.value, a.memory != b.memory, a.log != b.log, a.status, b.status);
}
static void Section(const char* name) { current = name; counts.push_back({ name, 0 }); }
// Runs setup + body twice under every FP environment and compares everything.
template <class Setup, class Original, class Rebuilt>
static void Run(const char* name, unsigned scenarios, Setup setup, Original original, Rebuilt rebuilt) {
    Section(name);
    const unsigned precisions[] = { 0, 0x200, 0x300 };
    for (unsigned rounding = 0; rounding < 4; ++rounding)
        for (unsigned precision = 0; precision < 3; ++precision)
            for (unsigned denorm = 0; denorm < 4; ++denorm)
                for (unsigned s = 0; s < scenarios; ++s) {
                    control = static_cast<unsigned short>(0x7F | precisions[precision] | (rounding << 10));
                    mxcsr = 0x1F80 | (rounding << 13) | ((denorm & 1) ? 0x40 : 0) | ((denorm & 2) ? 0x8000 : 0);
                    Result a, b;
                    mutation = 0; queryResult = 0; scenario = s;
                    Fill(s); setup(s); Begin(); original(Code(name), a); End(a);
                    mutation = 0; queryResult = 0; scenario = s;
                    Fill(s); setup(s); Begin(); rebuilt(b); End(b);
                    Compare(a, b, s);
                }
}
using P = const void*;
using This0 = std::uint32_t(__thiscall*)(void*);
using This1 = std::uint32_t(__thiscall*)(void*, std::uint32_t);

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : inherited_fixture::Bodies) {
        unsigned char* at = memory + used;
        std::memcpy(at, b.bytes, b.size);
        for (const auto& p : inherited_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = Target(p.target);
                if (!target) return 3;
                const std::uint32_t displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : inherited_fixture::Tables)
            if (!std::strcmp(p.name, b.name)) { const std::uint32_t address = U(typeTable); std::memcpy(at + p.offset, &address, 4); }
        code.push_back(at);
        used += (b.size + 31) & ~15u;
    }
    DWORD previous;
    if (!VirtualProtect(memory, 0x4000, PAGE_EXECUTE_READ, &previous)) return 4;
    FlushInstructionCache(GetCurrentProcess(), memory, 0x4000);

    // Constant bodies. Only the register width defined by each original is compared.
    const auto none = [](unsigned) {};
    Run("F9", 4, none, [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj) & 0xFF; }, [](Result& r) { r.value = CPed::ReturnFalseSlot9(); });
    Run("T28", 4, none, [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj) & 0xFF; }, [](Result& r) { r.value = CPed::ReturnTrueSlot28(); });
    Run("F30", 4, none, [](P c, Result& r) { r.value = reinterpret_cast<std::uint32_t(__thiscall*)(void*, int, int, int)>(c)(obj, 1, 2, 3) & 0xFF; }, [](Result& r) { r.value = CPed::ReturnFalseSlot30(); });
    Run("O66", 4, none, [](P c, Result& r) { r.value = reinterpret_cast<std::uint32_t(__thiscall*)(void*, int, int)>(c)(obj, 1, 2); }, [](Result& r) { r.value = CPed::ReturnOneSlot66(); });
    Run("E37", 4, none, [](P c, Result&) { reinterpret_cast<void(__thiscall*)(void*, int)>(c)(obj, 7); }, [](Result&) { CPed::EmptySlot37(); });
    Run("E49", 4, none, [](P c, Result&) { reinterpret_cast<void(__thiscall*)(void*)>(c)(obj); }, [](Result&) { CPed::EmptySlot49(); });

    // Plain field reads.
    const auto field = [](unsigned offset) { return [offset](unsigned s) { W(obj, offset, patterns[s % 16] ^ (s * 0x01010101u)); }; };
    Run("G40", 64, field(0x7C4), [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); }, [](Result& r) { r.value = CPed::GetField7C4(obj); });
    Run("G41", 64, field(0x7BC), [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); }, [](Result& r) { r.value = CPed::GetField7BC(obj); });
    Run("G52", 64, field(0x21C), [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); }, [](Result& r) { r.value = CPed::GetField21C(obj); });
    Run("G56", 64, field(0x118), [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); }, [](Result& r) { r.value = CPed::GetInvertedBit3Field118(obj); });

    // Vector copy to +0x200, every overlap from -20 to +20 bytes.
    Run("C67", 16 * 41, [](unsigned s) { for (unsigned i = 0; i < 4; ++i) W(obj, 0x200 + s / 16 - 20 + i * 4, patterns[(s % 16 + i * 3) % 16]); },
        [](P c, Result&) { reinterpret_cast<void(__thiscall*)(void*, const void*)>(c)(obj, obj + 0x200 + scenario / 16 - 20); },
        [](Result&) { CPed::CopyBlock200(obj, obj + 0x200 + scenario / 16 - 20); });

    // Slot 2. Matrix pointer: none, separate, or aliasing the object so that the
    // copy lands on +0x20 (re-read before the notification) or on +0x10.
    static const unsigned char* input;
    static std::uint32_t skip;
    const auto vectorSetup = [](unsigned s) {
        const unsigned pointer = s % 4, pattern = (s / 4) % 16, alias = (s / 64) % 9;
        unsigned char* matrix = pointer == 0 ? nullptr : pointer == 1 ? rel : pointer == 2 ? obj - 0x10 : obj - 0x20;
        W(obj, 0x20, U(matrix));
        const int delta = (static_cast<int>(alias) - 4) * 4;
        unsigned char* at = rel3 + 0x40;
        if (pointer == 1 && alias != 8) at = rel + 0x30 + delta;
        if (pointer != 1 && alias > 0 && alias < 5) at = obj + 0x10 + delta; // spares the vtable and +0x20
        for (unsigned i = 0; i < 4; ++i) W(at, i * 4, patterns[(pattern + i * 3) % 16]);
        input = at;
        const std::uint32_t skips[] = { 0, 1, 0x100, 0xFF };
        skip = skips[(s / 576) % 4];
    };
    Run("V2", 4 * 16 * 9 * 4, vectorSetup,
        [](P c, Result&) { reinterpret_cast<void(__thiscall*)(void*, const void*, std::uint32_t, std::uint32_t)>(c)(obj, input, skip, 0x12345678u + scenario); },
        [](Result&) { CPed::SetVectorSlot2(obj, input, static_cast<std::uint8_t>(skip), 0x12345678u + scenario); });

    // Slot 59. Source null or present; output separate or overlapping the source.
    static unsigned char* output;
    const auto velocitySetup = [](unsigned s) {
        queryResult = s & 1; mutation = (s >> 1) & 1;
        unsigned char* source = mutation ? obj + 0x200 : rel;
        const unsigned pattern = (s / 4) % 16, alias = (s / 64) % 8;
        for (unsigned i = 0; i < 3; ++i) W(source, 0x110 + i * 4, patterns[(pattern + i * 5) % 16]);
        output = alias == 7 ? rel3 : source + 0x110 + static_cast<int>(alias) * 4 - 12;
    };
    Run("V59", 4 * 16 * 8, velocitySetup,
        [](P c, Result& r) { r.value = reinterpret_cast<This1>(c)(obj, U(output)); },
        [](Result& r) { r.value = U(CPed::GetVectorSlot59(obj, output, deps)); });

    // Slot 71. Includes a source aliasing the object so that the first store feeds the second load.
    const auto syncSetup = [](unsigned s) {
        obj[0x26C] = static_cast<unsigned char>((s & 1 ? 4 : 0) | ((s >> 4) & 0xFB));
        unsigned char* sources[] = { nullptr, rel, obj, obj - 0xF4, obj + 0xF4 };
        unsigned char* source = sources[(s / 2) % 5];
        W(obj, 0xB40, U(source));
        W(obj, 0x24, patterns[(s / 10) % 16] ^ 0x5A5A5A5Au); W(obj, 0x118, patterns[(s / 160) % 16] ^ 0x00080000u);
        if (source == rel) { W(rel, 0x24, patterns[(s / 7) % 16] ^ (s << 20)); W(rel, 0x118, s << 13); }
    };
    Run("S71", 2560, syncSetup,
        [](P c, Result&) { reinterpret_cast<void(__thiscall*)(void*)>(c)(obj); },
        [](Result&) { CPed::SyncFlagsFromObjectB40(obj, deps); });

    // Slot 12. Four children re-read after each callback, which may replace them.
    static std::uint32_t argument;
    const auto forwardSetup = [](unsigned s) {
        unsigned char* children[] = { nullptr, rel, rel2 };
        unsigned n = s % 81;
        for (unsigned o = 0xD68; o < 0xD78; o += 4, n /= 3) W(obj, o, U(children[n % 3]));
        mutation = (s / 81) % 8;
        const std::uint32_t arguments[] = { 0, 1, 2, 3, 0xFF, 0x100, 0x101, 0xFFFFFF00u, 0xFFFFFFFFu, 0x80000001u };
        argument = arguments[(s / 648) % 10];
        W(obj, 0x24, patterns[(s / 5) % 16] ^ (s * 0x21u));
    };
    Run("S12", 81 * 8 * 10, forwardSetup,
        [](P c, Result&) { reinterpret_cast<This1>(c)(obj, argument); },
        [](Result&) { CPed::SetFlag24Bit5AndForward(obj, argument); });

    // Slot 19.
    Run("S19", 9 * 4 * 4, [](unsigned s) {
            unsigned char* children[] = { nullptr, rel, rel2 };
            W(obj, 0x7C0, U(children[s % 3])); W(obj, 0x7C4, U(children[(s / 3) % 3]));
            mutation = (s / 9) % 4; argument = patterns[s / 36];
        },
        [](P c, Result&) { reinterpret_cast<This1>(c)(obj, argument); },
        [](Result&) { CPed::ForwardToObjects7C0(obj, argument); });

    // Slots 22, 24 and 25: source from virtual +0xA0, from +0x38, or the type table.
    const auto matrixSetup = [](unsigned s) {
        queryResult = s & 1; mutation = (s >> 2) & 7;
        W(obj, 0x38, (s & 2) ? U(rel2) : 0);
        const unsigned first = (s / 32) % 16, second = (s / 512) % 16;
        for (unsigned char* source : { rel, rel2 }) {
            W(source, 4, U(source + 0x100)); W(source + 0x100, 0xC, U(source + 0x200));
            W(source + 0x200, 8, patterns[(first + (source == rel2)) % 16]);
        }
        W(obj, 0xFC, patterns[second]);
        const std::int16_t index = static_cast<std::int16_t>(static_cast<int>(s % 8) - 4);
        std::memcpy(obj + 0x2E, &index, 2);
        for (unsigned i = 0; i < 8; ++i) W(types + i * 0x40, 0x1C, patterns[(first + i) % 16]);
    };
    Run("S22", 8192, matrixSetup,
        [](P c, Result& r) { OriginalSt0(c, obj, r.extended); },
        [](Result& r) { RebuiltSt0(obj, r.extended); });
    Run("S24", 512, matrixSetup,
        [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); },
        [](Result& r) { r.value = U(CPed::GetMatrixRow20(obj, deps)); });
    Run("S25", 512, matrixSetup,
        [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); },
        [](Result& r) { r.value = U(CPed::GetMatrixRow10(obj, deps)); });

    // Slot 55: tail transfer selected by the pointer at +0x6C and its byte +0xE.
    Run("D55", 4 * 256, [](unsigned s) {
            W(obj, 0x6C, (s & 1) ? U(rel) : 0);
            rel[0xE] = static_cast<unsigned char>(s >> 2); mutation = (s >> 1) & 1;
        },
        [](P c, Result& r) { r.value = reinterpret_cast<This0>(c)(obj); },
        [](Result& r) { r.value = CPed::DispatchByByte6C(obj, deps); });

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    std::printf("%s comparisons=%llu bodies=%u failures=%llu\n", failures ? "FAIL" : "PASS", comparisons, static_cast<unsigned>(counts.size()), failures);
    return failures ? 1 : 0;
}
