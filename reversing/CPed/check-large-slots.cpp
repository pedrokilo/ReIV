// Isolated bank: complete original bodies of CPed vtable slots 3, 5, 26 and 29
// against CPed.cpp. The original side runs original code, including its leaf
// helpers; external callees are deterministic stubs that log their arguments and
// change the objects so that re-reads are observed. No pointer into either
// side's stack reaches a stub: the helpers that receive one are original code.
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>
#include "game/Peds/CPed.h"
#include "large-fixture.h"

using reiv::game::CPed;
using Deps = reiv::game::PedSlotDependencies;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

// One arena holds every synthetic object and global, so snapshots cover all of them.
constexpr unsigned ArenaSize = 0x38000;
__declspec(align(16)) static unsigned char arena[ArenaSize];
static unsigned char* const obj = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x200; } // 0..15
static unsigned char* const nodes = arena + 0x4000;
static unsigned char* const globals = arena + 0x8000;
static unsigned char* const fineGrid = arena + 0x8800;    // 0x011A7160, 0x1400 bytes
static unsigned char* const wideGrid = arena + 0x9C00;    // 0x011A8568, 0x2A300 bytes
static unsigned char* const coarseGrid = arena + 0x34000; // 0x011D2870, 0xE10 bytes

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 x) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void F(void* p, unsigned o, float x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static const u32 scalarGlobals[] = { 0x11dde7c, 0x11ddf38, 0x1666880, 0x16b7758, 0x16b775c, 0x11dc4e0 };
static unsigned char* Global(u32 va) {
    if (va >= 0x11a7160 && va < 0x11a8560) return fineGrid + (va - 0x11a7160);
    if (va >= 0x11a8568 && va < 0x11d2868) return wideGrid + (va - 0x11a8568);
    if (va >= 0x11d2870 && va < 0x11d3680) return coarseGrid + (va - 0x11d2870);
    if (va >= 0x11dc4e0 && va < 0x11dc4ec) return globals + 0x100 + (va - 0x11dc4e0);
    for (unsigned i = 0; i < 5; ++i)
        if (scalarGlobals[i] == va) return globals + i * 16;
    for (unsigned i = 0; i < sizeof large_fixture::Values / sizeof large_fixture::Values[0]; ++i)
        if (large_fixture::Values[i].va == va) return globals + 0x200 + i * 4;
    return nullptr;
}
static const void* typeTable[8];

// ---- per-run state --------------------------------------------------------
static u32 rngState, returns[16], callIndex, mutationState, allocations;
static bool mutate;
static std::vector<u32> trace;
static u32 Step(u32& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static u32 Random() { return Step(rngState); }
static u32 Pick(u32 n) { return Random() % n; }
static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 1, 0x807FFFFF, 0x00800000, 0x7F7FFFFF,
    0x7F800000, 0xFF800000, 0x7F800001, 0xFFA12345, 0x7FC00000, 0xFFC54321, 0x3F7F7CFF, 0x3F800001 };
static u32 Bits(float f) { u32 x; std::memcpy(&x, &f, 4); return x; }
static float Real(float scale) { return (static_cast<int>(Random() % 200001) - 100000) / 100000.0f * scale; }
// Mostly ordinary magnitudes, sometimes special patterns or raw bits.
static u32 Pattern() {
    const u32 k = Pick(16);
    if (k == 0) return Random();
    if (k < 3) return special[Pick(16)];
    return Bits(Real(k < 8 ? 2.0f : k < 12 ? 100.0f : 5000.0f));
}
static u32 Next() { return returns[callIndex++ & 15]; }
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
// Fields of the current body that a stub may change.
struct Change { unsigned char* at; unsigned size; u32 (*value)(u32 random); };
static std::vector<Change> changes;
static void After() {
    if (!mutate || changes.empty()) return;
    const u32 r = Step(mutationState);
    if (r & 3) return;
    const Change& c = changes[Step(mutationState) % changes.size()];
    const u32 value = c.value(Step(mutationState));
    std::memcpy(c.at, &value, c.size);
}
static void Watch(unsigned char* at, unsigned size, u32 (*value)(u32)) { changes.push_back({ at, size, value }); }
static u32 AnyBits(u32 r) { return r; }
static u32 AnyFloat(u32 r) { return (r & 1) ? special[(r >> 1) % 16] : Bits((static_cast<int>(r % 4001) - 2000) / 100.0f); }
static u32 SmallBits(u32 r) { return r & 0x40; }

// ---- virtual stubs (same for both sides) ----------------------------------
static void __fastcall Attach(void* s, void*, void* o) { Log(0x1004, { U(s), U(o) }); After(); }
static void __fastcall V8(void* s, void*) { Log(0x1008, { U(s) }); After(); }
static void __fastcall V120(void* s, void*) { Log(0x1120, { U(s) }); After(); }
static u32 __fastcall VD0(void* s, void*) { Log(0x10D0, { U(s) }); const u32 v = Next(); After(); return v; }
static bool sourcePresent, adjustPresent;
static u32 __fastcall VA0(void* s, void*) { Log(0x10A0, { U(s) }); After(); return sourcePresent ? U(R(2)) : 0; }
static u32 __fastcall V40(void* s, void*) { Log(0x1040, { U(s) }); After(); return adjustPresent ? U(R(5)) : 0; }

// ---- CRT: cosine, sine and arc cosine -------------------------------------
// Deterministic results from the argument bits, with low bits that make the
// narrowing to single depend on the rounding mode.
static double Crt(u32 id, double x) {
    u32 bits[2];
    std::memcpy(bits, &x, 8);
    Log(id, { bits[0], bits[1] });
    u32 s = (bits[0] * 2654435761u) ^ (bits[1] + id * 977u) ^ 0x5bd1e995u;
    if (!s) s = 1;
    Step(s); Step(s);
    unsigned long long out;
    if (s % 37 == 0) {
        out = 0x7FF8000000000000ull | s;
    } else if (s % 11 == 0) {
        out = static_cast<unsigned long long>(s & 1) << 63; // signed zeros
    } else {
        const unsigned long long exponent = 1023 - 1 - (s % 5);
        out = (static_cast<unsigned long long>(s & 1) << 63) | (exponent << 52) |
              (static_cast<unsigned long long>(Step(s)) << 20) | (Step(s) & 0xFFFFF);
    }
    double result;
    std::memcpy(&result, &out, 8);
    return result;
}
static double __vectorcall oCos(double x) { return Crt(0xD112E3, x); }
static double __vectorcall oSin(double x) { return Crt(0xD1112B, x); }
static double __vectorcall oAcos(double x) { return Crt(0xD13156, x); }
static double cCos(void*, double x) { return Crt(0xD112E3, x); }
static double cSin(void*, double x) { return Crt(0xD1112B, x); }

// ---- callees: context form (rebuild) and register form (original) ---------
#define X nullptr
#define THIS0(va) \
    static void c##va(void*, void* s) { Log(0x##va, { U(s) }); After(); } \
    static void __fastcall o##va(void* s, void*) { c##va(X, s); }
#define THIS1U(va) \
    static void c##va(void*, void* s, u32 a) { Log(0x##va, { U(s), a }); After(); } \
    static void __fastcall o##va(void* s, void*, u32 a) { c##va(X, s, a); }
#define THIS1P(va) \
    static void c##va(void*, void* s, void* a) { Log(0x##va, { U(s), U(a) }); After(); } \
    static void __fastcall o##va(void* s, void*, void* a) { c##va(X, s, a); }
THIS0(446970) THIS0(AAF6F0) THIS0(A5CF70) THIS0(C28820) THIS0(9E6630) THIS1P(89EAB0) THIS0(9C4590) THIS0(A49290)
THIS0(CFAEE0) THIS0(89CE20) THIS0(9C4940) THIS0(89FFB0) THIS1P(9AC500) THIS1U(89D3A0) THIS0(89D6C0)
THIS0(89FE30) THIS0(8A0720) THIS0(8A74E0) THIS0(8A02D0) THIS0(8AACD0) THIS1P(972470) THIS0(8A2F00)
THIS1U(8AA480) THIS0(8A2CF0)
static u32 c426850(void*, void* s, u32 a) { Log(0x426850, { U(s), a }); const u32 v = Next(); After(); return (v & 3) ? 0 : v | 4; }
static u32 __fastcall o426850(void* s, void*, u32 a) { return c426850(X, s, a); }
static void cD0D21A(void*) { Log(0xD0D21A, {}); After(); }
static void __cdecl oD0D21A() { cD0D21A(X); }
static void c9F70A0(void*, u32 a, u32 b, u32 c, u32 d) { Log(0x9F70A0, { a, b, c, d }); After(); }
static void __cdecl o9F70A0(u32 a, u32 b, u32 c, u32 d) { c9F70A0(X, a, b, c, d); }
static void c83B900(void*, u32 a) { Log(0x83B900, { a }); After(); }
static void __cdecl o83B900(u32 a) { c83B900(X, a); }
static u8 c8A5700(void*, void* s) { Log(0x8A5700, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>((v & 3) != 0); }
static u8 __fastcall o8A5700(void* s, void*) { return c8A5700(X, s); }
static u8 c9E6BD0(void*, void* s, u32 a) { Log(0x9E6BD0, { U(s), a }); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u8 __fastcall o9E6BD0(void* s, void*, u32 a) { return c9E6BD0(X, s, a); }
static bool extraPresent;
static unsigned extraCalls;
// Presence is fixed per run for the first call; the original dereferences later results.
static void* c9E7080(void*, void* s) {
    Log(0x9E7080, { U(s) });
    const u32 v = Next();
    After();
    if (extraCalls++ == 0 && !extraPresent) return nullptr;
    return R(8 + (v & 1));
}
static void* __fastcall o9E7080(void* s, void*) { return c9E7080(X, s); }
static void c6A3960(void*, void* s, u32 a, u32 b) { Log(0x6A3960, { U(s), a, b }); After(); }
static void __fastcall o6A3960(void* s, void*, u32 a, u32 b) { c6A3960(X, s, a, b); }
static void c818110(void*, std::int32_t x, std::int32_t y, std::int32_t p, void* o) {
    Log(0x818110, { static_cast<u32>(x), static_cast<u32>(y), static_cast<u32>(p), U(o) });
    After();
}
static void __cdecl o818110(std::int32_t x, std::int32_t y, std::int32_t p, void* o) { c818110(X, x, y, p, o); }
static void* c96D520(void*, void* pool) {
    Log(0x96D520, { U(pool) });
    After();
    return nodes + (allocations++ % 1024) * 12;
}
static void* __fastcall o96D520(void* pool, void*) { return c96D520(X, pool); }

static const std::pair<u32, void*> originals[] = {
#define T(va) { 0x##va, reinterpret_cast<void*>(o##va) }
    T(426850), T(446970), T(6A3960), T(818110), T(83B900), T(89CE20), T(89D3A0), T(89D6C0), T(89EAB0), T(89FE30),
    T(89FFB0), T(8A02D0), T(8A0720), T(8A2CF0), T(8A2F00), T(8A5700), T(8A74E0), T(8AA480), T(8AACD0), T(96D520),
    T(972470), T(9AC500), T(9C4590), T(9C4940), T(9E6630), T(9E6BD0), T(9E7080), T(9F70A0), T(A49290), T(A5CF70),
    T(AAF6F0), T(C28820), T(CFAEE0), T(D0D21A),
#undef T
    { 0xD112E3, reinterpret_cast<void*>(oCos) }, { 0xD1112B, reinterpret_cast<void*>(oSin) },
    { 0xD13156, reinterpret_cast<void*>(oAcos) },
};

static std::vector<unsigned char*> code;
static unsigned char* Code(u32 va) {
    unsigned i = 0;
    for (const auto& b : large_fixture::Bodies) { if (b.va == va) return code[i]; ++i; }
    return nullptr;
}
// The rebuild reaches the original rotation adjustment through its dependency,
// so both sides run the same callee on their own matrix.
static void c506C80(void*, float* matrix, const float* vector, const void* other) {
    reinterpret_cast<void(__thiscall*)(float*, const float*, const void*)>(Code(0x506c80))(matrix, vector, other);
}

static Deps MakeDeps() {
    Deps d = {};
    d.table015F73B0 = typeTable;
    d.g01666880 = reinterpret_cast<u32*>(Global(0x1666880));
    d.g016B775C = reinterpret_cast<u32*>(Global(0x16b775c));
    d.g016B7758 = Global(0x16b7758);
    d.g011DDF38 = reinterpret_cast<u32*>(Global(0x11ddf38));
    d.g011DDE7C = reinterpret_cast<float*>(Global(0x11dde7c));
    d.g011DC4E0 = reinterpret_cast<float*>(Global(0x11dc4e0));
    d.address011A7160 = fineGrid; d.address011A8568 = wideGrid; d.address011D2870 = coarseGrid;
    d.cos00D112E3 = cCos; d.sin00D1112B = cSin; d.call00506C80 = c506C80; d.call006A3960 = c6A3960;
    d.call00818110 = c818110; d.call0096D520 = c96D520; d.call009E7080 = c9E7080;
    d.call00446970 = c446970; d.call00AAF6F0 = cAAF6F0; d.call00A5CF70 = cA5CF70; d.call00C28820 = cC28820;
    d.call009E6630 = c9E6630; d.call0089EAB0 = c89EAB0; d.call009C4590 = c9C4590; d.call00A49290 = cA49290;
    d.call00CFAEE0 = cCFAEE0; d.call0089CE20 = c89CE20; d.call009C4940 = c9C4940; d.call0089FFB0 = c89FFB0;
    d.call009AC500 = c9AC500; d.call0089D3A0 = c89D3A0; d.call00426850 = c426850; d.call0089D6C0 = c89D6C0;
    d.call0089FE30 = c89FE30; d.call008A0720 = c8A0720; d.call008A74E0 = c8A74E0; d.call008A02D0 = c8A02D0;
    d.call008AACD0 = c8AACD0; d.call00972470 = c972470; d.call00D0D21A = cD0D21A; d.call009F70A0 = c9F70A0;
    d.call0083B900 = c83B900; d.call008A2F00 = c8A2F00; d.call008A5700 = c8A5700; d.call009E6BD0 = c9E6BD0;
    d.call008AA480 = c8AA480; d.call008A2CF0 = c8A2CF0;
    return d;
}

// ---- execution and comparison ---------------------------------------------
static u32 vtable[128];

static void Fill(u32 s) {
    rngState = 0x9E3779B9u ^ (s * 2654435761u + 1); if (!rngState) rngState = 1;
    for (unsigned i = 0; i < 0x8000; ++i) arena[i] = static_cast<unsigned char>(i * 37 + s * 19 + (i >> 8));
    std::memset(arena + 0x8000, 0, ArenaSize - 0x8000);
    for (const auto& v : large_fixture::Values) W(Global(v.va), 0, v.bits);
    trace.clear(); changes.clear(); callIndex = 0; extraCalls = 0; allocations = 0;
    for (unsigned i = 0; i < 16; ++i) returns[i] = Random();
    std::memset(vtable, 0, sizeof vtable);
    const std::pair<unsigned, void*> entries[] = { { 0x4, Attach }, { 0x8, V8 }, { 0x40, V40 }, { 0xA0, VA0 },
        { 0xD0, VD0 }, { 0x120, V120 } };
    for (const auto& e : entries) vtable[e.first / 4] = U(e.second);
    W(obj, 0, U(vtable));
    mutationState = Random() | 1;
    mutate = Pick(3) == 0;
    sourcePresent = Pick(3) != 0;
    adjustPresent = Pick(3) != 0;
    extraPresent = Pick(3) != 0;
}

struct Result {
    std::vector<unsigned char> memory;
    std::vector<u32> log;
    u32 value = 0;
    unsigned short status = 0;
    unsigned mxcsr = 0;
    bool operator==(const Result& o) const {
        return memory == o.memory && log == o.log && value == o.value && status == o.status && mxcsr == o.mxcsr;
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
    r.memory.assign(arena, arena + ArenaSize); r.log = trace;
}

static unsigned long long comparisons, failures;
static std::vector<std::pair<std::string, unsigned long long>> counts;
static const char* running;
static unsigned runningScenario, runningSide;
static unsigned char* codeBase;
// A fault means a fixture or reconstruction error: report where and stop.
static LONG WINAPI Fault(EXCEPTION_POINTERS* info) {
    const auto at = static_cast<const unsigned char*>(info->ExceptionRecord->ExceptionAddress);
    std::printf("FAULT %s scenario=%u side=%s code=%08lx originalOffset=%d\n", running, runningScenario,
        runningSide ? "rebuilt" : "original", info->ExceptionRecord->ExceptionCode, static_cast<int>(at - codeBase));
    std::fflush(stdout);
    ExitProcess(6);
}

// Non-zero results prove that each body actually did something in the bank.
static unsigned long long calls;
template <class Setup, class Original, class Rebuilt>
static void Run(const char* name, u32 va, unsigned scenarios, Setup setup, Original original, Rebuilt rebuilt) {
    counts.push_back({ name, 0 });
    const unsigned precisions[] = { 0, 0x200, 0x300 };
    for (unsigned s = 0; s < scenarios; ++s) {
        // Every data scenario runs under three environments spread over the 48.
        for (unsigned variant = 0; variant < 3; ++variant) {
            const unsigned e = (s % 48 + variant * 17) % 48, rc = e & 3, pc = (e >> 2) % 3, dz = (e >> 4) & 3;
            control = static_cast<unsigned short>(0x7F | precisions[pc] | (rc << 10));
            mxcsr = 0x1F80 | (rc << 13) | ((dz & 1) ? 0x40 : 0) | ((dz & 2) ? 0x8000 : 0);
            Result a, b;
            running = name; runningScenario = s; runningSide = 0;
            Fill(s); setup(); Begin(); original(Code(va), a); End(a);
            runningSide = 1;
            Fill(s); setup(); Begin(); rebuilt(b); End(b);
            ++comparisons; ++counts.back().second;
            calls += a.log.size();
            if (!(a == b) && ++failures < 20)
                std::printf("FAIL %s scenario=%u cw=%04x mxcsr=%04x value=%08x/%08x mem=%d log=%d sw=%04x/%04x csr=%04x/%04x\n", name, s,
                    control, mxcsr, a.value, b.value, a.memory != b.memory, a.log != b.log, a.status, b.status, a.mxcsr, b.mxcsr);
        }
    }
}

static Deps deps;
static float heading;
static unsigned char* const rectArgument = arena + 0x3E00;

static u32 MatrixPointer(u32 r) { return U(R(6 + (r & 1))); }
static u32 MaybeObject38(u32 r) { return (r & 1) ? U(R(1)) : U(R(3)); }
static u32 AnimationPointer(u32 r) { return U(R(10 + (r & 1))); }
static u32 Object224(u32 r) { return U(R(12 + (r & 1))); }

static void Floats(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) W(at, i * 4, Pattern()); }

// Quiet and signaling NaNs with distinct payloads: the result shows which operand
// of each SSE operation came first.
static u32 NaN() { return (Random() & 0x807FFFFFu) | 0x7F800001u; }
static void NaNs(unsigned char* at, unsigned count) {
    for (unsigned i = 0; i < count; ++i) if (Pick(2)) W(at, i * 4, NaN());
}

static void SetupHeading() {
    const u32 bits = Pattern();
    std::memcpy(&heading, &bits, 4);
    const u32 held = Pick(8) ? U(R(1)) : 0;
    W(obj, 0x38, held);
    W(obj, 0x7C4, Pick(8) ? U(R(3)) : held);
    W(obj, 0x20, Pick(3) ? U(R(6)) : 0);
    W(obj, 0xAB0, Pattern());
    W(obj, 0xA90, U(R(10)));
    for (unsigned i = 1; i <= 11; ++i) Floats(R(i), 0x100 / 4);
    W(R(10), 0, U(vtable)); W(R(11), 0, U(vtable));
    // Matrix words read by the dependency and by the tilt test.
    for (unsigned i : { 1u, 3u }) {
        W(R(i), 8, Pick(4) ? (Random() & 0xFFFF) : 0xFFFFFFFFu);
        F(R(i), 0x38, Pick(2) ? Real(2.0f) : 1.0f);
    }
    // Direction returned by virtual +0x40: unit-like vectors exercise the rotation.
    float x = Real(1.0f), y = Real(1.0f), z = Real(1.0f);
    const float length = sqrtf(x * x + y * y + z * z);
    if (Pick(4) && length > 0.001f) { x /= length; y /= length; z /= length; }
    if (!Pick(10)) { x = 0; y = 0; z = Pick(2) ? 1.0f : -1.0f; }
    F(R(5), 0, x); F(R(5), 4, y); F(R(5), 8, z);
    W(Global(0x1666880), 0, Random());
    Watch(obj + 0xAB0, 4, AnyFloat);
    Watch(obj + 0xA90, 4, AnimationPointer);
    Watch(obj + 0x38, 4, MaybeObject38);
}

static void SetupRect() {
    W(obj, 0x2E, (Random() & 0xFFFF0000u) | Pick(8));
    W(obj, 0x20, Pick(3) ? U(R(6)) : 0);
    W(obj, 0x38, Pick(2) ? U(R(2)) : 0);
    W(obj, 0x1C, Pattern());
    Floats(obj + 0x10, 3);
    Floats(R(6), 16); Floats(R(7), 16);
    // source +4 -> +0xC -> bounds.
    W(R(2), 4, U(R(3)));
    W(R(3), 0xC, U(R(4)));
    Floats(R(4), 16);
    for (unsigned i = 0; i < 8; ++i) { typeTable[i] = R(8 + (i & 1)); }
    Floats(R(8), 16); Floats(R(9), 16);
    Floats(rectArgument, 4);
    // Degenerate geometry made of signed zeros, where equal values differ in bits.
    if (Pick(8) == 0)
        for (unsigned char* block : { R(4), R(6), R(7), R(8), R(9), obj + 0x10 })
            for (unsigned i = 0; i < (block == obj + 0x10 ? 3u : 16u); ++i) W(block, i * 4, Pick(2) ? 0x80000000u : 0u);
    if (Pick(8) == 0) {
        for (unsigned char* block : { R(4), R(6), R(7), R(8), R(9) }) NaNs(block, 16);
        NaNs(obj + 0x10, 4);
    }
    Watch(obj + 0x20, 4, MatrixPointer);
    Watch(obj + 0x1C, 4, AnyFloat);
}

// Rectangles whose cell ranges are small or empty. A NaN or +infinity lower
// bound makes the original walk about 2^31 cells, so it is never generated.
static void SetupSectors() {
    const bool coarse = Pick(3) == 0;
    const float size = coarse ? 600.0f : 120.0f;
    const auto origin = [&] {
        const u32 k = Pick(10);
        if (k == 0) return -3000.0f - Real(40.0f);
        if (k == 1) return 2999.0f + Real(40.0f);
        if (k == 2) { const u32 v[] = { 0xFF800000, 0x80000000, 1, 0x80000001, 0xF149F2CA, 0 }; float f; const u32 b = v[Pick(6)]; std::memcpy(&f, &b, 4); return f; }
        return Real(2900.0f);
    };
    const auto end = [&](float start) {
        const u32 k = Pick(12);
        if (k == 0) return Pick(2) ? -3100.0f : -1.0e30f;
        if (k == 1) { float f; const u32 v[] = { 0x7FC00000, 0x7F800001, 0xFF800000 }; const u32 b = v[Pick(3)]; std::memcpy(&f, &b, 4); return f; }
        if (start > 2800.0f) return Pick(2) ? 3000.0f : Pick(2) ? 1.0e30f : 2999.5f;
        return (start < -2999.0f ? -3000.0f : start) + Real(size) + (Pick(4) ? size * 0.5f : 0.0f);
    };
    // rect: minimum X, maximum Y, maximum X, minimum Y.
    const float minX = origin(), minY = origin();
    F(rectArgument, 0, minX); F(rectArgument, 12, minY);
    F(rectArgument, 8, end(minX)); F(rectArgument, 4, end(minY));
    if (coarse) obj[0x24] |= 0x40; else obj[0x24] &= ~0x40;
    const u32 kind = Pick(8) + 1;
    W(obj, 0x28, (Random() & ~0x3C0u) | (Pick(3) ? kind << 6 : 1u << 6));
    W(obj, 0x2E, (Random() & 0xFFFF0000u) | Pick(8));
    W(obj, 0x20, Pick(2) ? U(R(6)) : 0);
    Floats(obj + 0x10, 4);
    Floats(R(6), 16);
    for (unsigned i = 0; i < 8; ++i) typeTable[i] = R(8 + (i & 1));
    for (unsigned i = 8; i < 10; ++i) Floats(R(i), 16);
    W(Global(0x16b7758), 0, U(R(14)));
    W(Global(0x16b775c), 0, U(R(15)));
    // Some list heads already hold a node, so that the back link is written.
    unsigned char* const previous = nodes + 0x3400;
    for (unsigned i = 0; i < 0x1400 / 4; ++i) if (Pick(3) == 0) W(fineGrid, i * 4, U(previous));
    for (unsigned i = 0; i < 0x2A300 / 4; i += 1 + Pick(5)) W(wideGrid, i * 4, U(previous + 12));
    for (unsigned i = 0; i < 0xE10 / 4; ++i) if (Pick(2)) W(coarseGrid, i * 4, Random());
    if (Pick(6) == 0) {
        for (unsigned char* block : { R(6), R(8), R(9) }) NaNs(block, 16);
        NaNs(obj + 0x10, 4);
    }
    Watch(obj + 0x24, 1, SmallBits);
}

static u32 Offset20(u32 r) { return U(R(6 + (r & 1))); }
static u32 HeldOrNot(u32 r) { return (r & 1) ? U(R(1)) : 0; }

static void SetupUpdate() {
    const auto bit = [&](u32 mask) { return Pick(2) ? mask : 0u; };
    W(obj, 0x68, Pick(12) ? 0xFFFFFFFFu : Random());
    W(obj, 0x2C, Random());
    W(obj, 0x2E, Random());
    W(Global(0x11ddf38), 0, Pick(2) ? Random() : (0u - obj[0x2C]) & 0x1F);
    W(obj, 0x26C, Random() & ~(Pick(2) ? 7u : 0u));
    W(obj, 0x20, U(R(6)));
    Floats(R(6), 16); Floats(R(7), 16);
    W(obj, 0x22C, Pick(3) ? U(R(9)) : 0);
    W(R(9), 0, U(vtable));
    W(obj, 0xA90, U(R(10)));
    W(R(10), 0, U(vtable)); W(R(11), 0, U(vtable));
    W(obj, 0x224, U(R(12)));
    W(obj, 0x21C, Random());
    const u32 held = Pick(3) ? U(R(1)) : 0;
    W(obj, 0x38, held);
    W(obj, 0x7C4, Pick(2) ? held : U(R(3)));
    W(obj, 0x264, (Random() & ~0x20040u) | bit(0x40) | (Pick(3) ? 0u : 0x20000u));
    W(obj, 0x230, Pattern()); W(obj, 0x234, Pattern());
    W(Global(0x11dde7c), 0, Pattern());
    W(obj, 0x260, (Random() & ~0x100000u) | bit(0x100000));
    obj[0xD43] = static_cast<u8>(Pick(2) ? 0 : Random());
    // Positions around the reference point so that both distance outcomes occur.
    for (unsigned i = 0; i < 3; ++i) F(Global(0x11dc4e0 + i * 4), 0, Real(100.0f));
    for (unsigned i = 0; i < 2; ++i)
        for (unsigned j = 0; j < 3; ++j)
            if (Pick(8)) F(R(6 + i), 0x30 + j * 4, Real(120.0f));
    W(obj, 0x270, Random());
    obj[0x219] = static_cast<u8>(Pick(3) ? 0 : Random());
    W(obj, 0xB40, Pick(3) ? Random() : 0);
    W(obj, 0xE50, Pick(2) ? Bits(5.0f + Real(2.0f)) : Pattern());
    W(obj, 0xE14, Pick(3) ? Random() : 0);
    W(obj, 0xE18, Pattern());
    W(obj, 0x118, Random());
    W(obj, 0xE60, Pick(2) ? Bits(60.0f + Real(2.0f)) : Pattern());
    obj[0xF4] = static_cast<u8>(Random());
    if (Pick(4) == 0) {
        for (unsigned offset : { 0x230u, 0x234u, 0xE50u, 0xE18u, 0xE60u }) NaNs(obj + offset, 1);
        NaNs(Global(0x11dde7c), 1);
        for (unsigned i = 0; i < 3; ++i) NaNs(Global(0x11dc4e0 + i * 4), 1);
        NaNs(R(6) + 0x30, 3);
    }
    Watch(obj + 0x68, 4, AnyBits);
    Watch(obj + 0x26C, 4, AnyBits);
    Watch(obj + 0x38, 4, HeldOrNot);
    Watch(obj + 0x7C4, 4, HeldOrNot);
    Watch(obj + 0x264, 4, AnyBits);
    Watch(obj + 0x230, 4, AnyFloat);
    Watch(obj + 0x234, 4, AnyFloat);
    Watch(obj + 0x224, 4, Object224);
    Watch(obj + 0x21C, 4, AnyBits);
    Watch(obj + 0x260, 4, AnyBits);
    Watch(obj + 0xD43, 1, AnyBits);
    Watch(obj + 0x20, 4, Offset20);
    Watch(obj + 0x270, 4, AnyBits);
    Watch(obj + 0x219, 1, SmallBits);
    Watch(obj + 0xB40, 4, HeldOrNot);
    Watch(obj + 0xE50, 4, AnyFloat);
    Watch(obj + 0xE14, 4, HeldOrNot);
    Watch(obj + 0xE18, 4, AnyFloat);
    Watch(obj + 0x118, 1, AnyBits);
    Watch(obj + 0xE60, 4, AnyFloat);
    Watch(obj + 0xF4, 1, AnyBits);
    Watch(obj + 0x2E, 2, AnyBits);
    Watch(obj + 0x2C, 1, AnyBits);
    Watch(obj + 0xA90, 4, AnimationPointer);
    Watch(Global(0x11ddf38), 4, AnyBits);
    Watch(Global(0x11dde7c), 4, AnyFloat);
}

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x8000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : large_fixture::Bodies) {
        unsigned char* at = memory + used;
        std::memcpy(at, b.bytes, b.size);
        code.push_back(at);
        used += (b.size + 31) & ~15u;
    }
    if (used > 0x8000) return 5;
    unsigned i = 0;
    for (const auto& b : large_fixture::Bodies) {
        unsigned char* at = code[i++];
        for (const auto& p : large_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = Code(p.target);
                for (const auto& t : originals)
                    if (t.first == p.target) target = t.second;
                if (!target) { std::printf("missing stub %08x\n", p.target); return 3; }
                const u32 displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : large_fixture::Absolutes)
            if (!std::strcmp(p.name, b.name)) {
                u32 address = 0;
                if (p.target == 0x15f73b0) address = U(typeTable);
                else if (p.target == large_fixture::JumpTableVa) address = U(at + large_fixture::JumpTableOffset);
                else address = U(Global(p.target));
                if (!address) { std::printf("missing global %08x\n", p.target); return 3; }
                std::memcpy(at + p.offset, &address, 4);
            }
        if (b.va == 0x9e9e10)
            for (unsigned k = 0; k < 8; ++k)
                W(at, large_fixture::JumpTableOffset + k * 4, U(at + large_fixture::JumpTargets[k]));
    }
    DWORD previous;
    if (!VirtualProtect(memory, 0x8000, PAGE_EXECUTE_READ, &previous)) return 4;
    FlushInstructionCache(GetCurrentProcess(), memory, 0x8000);
    deps = MakeDeps();
    codeBase = memory;
    SetUnhandledExceptionFilter(Fault);

    Run("S3", 0x89ed00, 16384, SetupHeading,
        [](const void* c, Result&) {
            reinterpret_cast<void(__thiscall*)(void*, u32)>(const_cast<void*>(c))(obj, G32(&heading));
        },
        [](Result&) { CPed::SetHeadingSlot3(obj, heading, deps); });
    Run("S5", 0x9e9e10, 4096, SetupSectors,
        [](const void* c, Result&) {
            reinterpret_cast<void(__thiscall*)(void*, const void*)>(const_cast<void*>(c))(obj, rectArgument);
        },
        [](Result&) { CPed::AddToSectorsSlot5(obj, reinterpret_cast<const float*>(rectArgument), deps); });
    Run("S26", 0x9e06c0, 16384, SetupRect,
        [](const void* c, Result& r) {
            r.value = U(reinterpret_cast<void*(__thiscall*)(void*, void*)>(const_cast<void*>(c))(obj, rectArgument));
        },
        [](Result& r) { r.value = U(CPed::ComputeRectSlot26(obj, reinterpret_cast<float*>(rectArgument), deps)); });
    Run("S29", 0x8aadc0, 32768, SetupUpdate,
        [](const void* c, Result& r) { r.value = reinterpret_cast<u8(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Result& r) { r.value = CPed::UpdateSlot29(obj, deps); });

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    if (failures) { std::printf("FAILED comparisons=%llu failures=%llu\n", comparisons, failures); return 1; }
    std::printf("PASS comparisons=%llu bodies=%u failures=0\n", comparisons, static_cast<unsigned>(counts.size()));
    std::printf("trace words=%llu\n", calls);
    return 0;
}
