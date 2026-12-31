// Isolated bank: complete original bodies of CPed vtable slots 4, 35, 39 and 42
// against CPed.cpp. Every external callee is a deterministic stub that logs its
// arguments and changes the objects so that re-reads are observed.
//
// Two relaxations, approved for these four slots only:
//  (1) Stack residue the original never computes is not compared:
//      S39, blended case: output+0x0C.
//      S35: the upper 3 bytes of 7C2B00 argument 5, 7C30E0 argument 3, 7C2BF0
//      arguments 6 and 8, 7C2D50 argument 7, and 7C2D50 argument 5 only when the
//      body took the direct branch (arguments counted from 0).
//      The rebuild must hand over zero in every one of those bytes.
//  (2) Addresses of the caller's locals are not compared, their contents are:
//      S4: the four dwords behind the arguments of 9E0090.
//      S42: the three floats behind the vector argument of 6AC410.
// Everything else is compared bit for bit.
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>
#include "game/Peds/CPed.h"
#include "residue-fixture.h"

using reiv::game::CPed;
using Deps = reiv::game::PedSlotDependencies;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

// One arena holds every synthetic object and global, so snapshots cover all of them.
constexpr unsigned ArenaSize = 0x38000;
__declspec(align(16)) static unsigned char arena[ArenaSize];
static unsigned char* const obj = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x200; } // 0..15
static unsigned char* const nodes = arena + 0x4000;                       // 512 of 32 bytes
static unsigned char* const globals = arena + 0x8000;
static unsigned char* const fineGrid = arena + 0x8800; // 0x011A7160, 0x1400 bytes
static unsigned char* const wideGrid = arena + 0x9C00; // 0x011A8568, 0x2A300 bytes
static unsigned char* Found(u32 i) { return arena + 0x34000 + (i & 1) * 0x1400; } // results of 426AB0
static unsigned char* const settings = arena + 0x36800; // block of *0x015349DC
static unsigned char* const output = arena + 0x37400;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 x) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static const u32 pointerGlobals[] = { 0x1706658, 0x1706660, 0x1706e98, 0x16b775c, 0x1135bcc, 0x15349dc };
static unsigned char* Global(u32 va) {
    if (va >= 0x11a7160 && va < 0x11a8560) return fineGrid + (va - 0x11a7160);
    if (va >= 0x11a8568 && va < 0x11d2868) return wideGrid + (va - 0x11a8568);
    for (unsigned i = 0; i < 6; ++i)
        if (pointerGlobals[i] == va) return globals + i * 16;
    for (unsigned i = 0; i < sizeof residue_fixture::Values / sizeof residue_fixture::Values[0]; ++i)
        if (residue_fixture::Values[i].va == va) return globals + 0x200 + i * 4;
    return nullptr;
}
static const void* typeTable[8];

// ---- per-run state --------------------------------------------------------
static u32 rngState, returns[64], callIndex, mutationState, allocations, queries;
static bool mutate, rebuilding, foundPresent;
static std::vector<u32> trace;
static u32 Step(u32& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static u32 Random() { return Step(rngState); }
static u32 Pick(u32 n) { return Random() % n; }
static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 1, 0x807FFFFF, 0x00800000, 0x7F7FFFFF,
    0x7F800000, 0xFF800000, 0x7F800001, 0xFFA12345, 0x7FC00000, 0xFFC54321, 0x3F7F7CFF, 0x3F800001 };
static u32 Bits(float f) { u32 x; std::memcpy(&x, &f, 4); return x; }
static u32 PatternFrom(u32 r) {
    const u32 k = r & 15;
    if (k == 0) return r;
    if (k < 5) return special[(r >> 4) & 15];
    return Bits((static_cast<int>((r >> 4) % 200001) - 100000) / 100.0f);
}
static u32 Pattern() { return PatternFrom(Random()); }
static void Floats(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) W(at, i * 4, Pattern()); }
static u32 Next() { return returns[callIndex++ & 63]; }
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
    if (r & 1) return;
    const Change& c = changes[Step(mutationState) % changes.size()];
    const u32 value = c.value(Step(mutationState));
    std::memcpy(c.at, &value, c.size);
}
static void Watch(unsigned char* at, unsigned size, u32 (*value)(u32)) { changes.push_back({ at, size, value }); }
static u32 AnyBits(u32 r) { return r; }
static u32 AnyFloat(u32 r) { return PatternFrom(r); }

// ---- virtual stubs (same for both sides) ----------------------------------
static u32 __fastcall VD0(void* s, void*) {
    Log(0x10D0, { U(s) });
    ++queries;
    const u32 v = Next();
    After();
    return U(R(v & 3));
}
static u32 __fastcall V38(void* s, void*, u32 a) { Log(0x1038, { U(s), a }); const u32 v = Next(); After(); return v; }
static void __fastcall Attach(void* s, void*, void* a, void* b) { Log(0x1004, { U(s), U(a), U(b) }); After(); }
static void __fastcall Start(void* s, void*, u32 a) { Log(0x10A0, { U(s), a }); After(); }

// ---- callees: context form (rebuild) and register form (original) ---------
#define X nullptr
static void c9E6D80(void*, void* s) { Log(0x9E6D80, { U(s) }); After(); }
static void __fastcall o9E6D80(void* s, void*) { c9E6D80(X, s); }
static std::int32_t Bound(u32 r) {
    const u32 k = r % 4;
    if (k == 0) return static_cast<std::int32_t>((r >> 2) % 7) - 3;
    if (k == 1) return 115 + static_cast<std::int32_t>((r >> 2) % 9);
    return static_cast<std::int32_t>((r >> 2) % 120);
}
// (2): the contents are compared, the addresses are not.
static void c9E0090(void*, void* s, std::int32_t* a, std::int32_t* b, std::int32_t* c, std::int32_t* d) {
    Log(0x9E0090, { U(s), static_cast<u32>(*a), static_cast<u32>(*b), static_cast<u32>(*c), static_cast<u32>(*d) });
    *a = Bound(Next()); *b = Bound(Next());
    *c = *a + static_cast<std::int32_t>(Next() % 5) - 1;
    *d = *b + static_cast<std::int32_t>(Next() % 5) - 1;
    After();
}
static void __fastcall o9E0090(void* s, void*, std::int32_t* a, std::int32_t* b, std::int32_t* c, std::int32_t* d) {
    c9E0090(X, s, a, b, c, d);
}
static void* c96D520(void*, void* pool) {
    Log(0x96D520, { U(pool) });
    const u32 v = Next();
    After();
    // Slot 42 tolerates an empty first pool only.
    if (pool == R(6) && !(v & 3)) return nullptr;
    return nodes + (allocations++ % 512) * 32;
}
static void* __fastcall o96D520(void* pool, void*) { return c96D520(X, pool); }
static const void* c447A60(void*, void* s, u32 index) {
    Log(0x447A60, { U(s), index });
    unsigned char* const matrix = R(10 + (Next() & 1));
    Floats(matrix + 0x30, 4); // the same buffer may be returned again
    After();
    return matrix;
}
static const void* __fastcall o447A60(void* s, void*, u32 index) { return c447A60(X, s, index); }
static void* c426AB0(void*, void* s) {
    Log(0x426AB0, { U(s) });
    const u32 v = Next();
    After();
    return foundPresent ? Found(v) : nullptr;
}
static void* __fastcall o426AB0(void* s, void*) { return c426AB0(X, s); }
static u8 c444370(void*) { Log(0x444370, {}); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u32 __cdecl o444370() { const u8 v = c444370(X); return 0xA5A5A500u | v; }
static void* c7BDD80(void*, u32 size, u32 argument) {
    Log(0x7BDD80, { size, argument });
    const u32 v = Next();
    After();
    return (v % 5) ? R(12 + (v >> 8 & 1)) : nullptr;
}
static void* __cdecl o7BDD80(u32 size, u32 argument) { return c7BDD80(X, size, argument); }
static u32 c4479A0(void*, void* s) { Log(0x4479A0, { U(s) }); const u32 v = Next(); After(); return v; }
static u32 __fastcall o4479A0(void* s, void*) { return c4479A0(X, s); }
static u32 c447A20(void*, void* s) { Log(0x447A20, { U(s) }); const u32 v = Next(); After(); return v; }
static u32 __fastcall o447A20(void* s, void*) { return c447A20(X, s); }
static u8 c9E2390(void*, void* s) { Log(0x9E2390, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u8 __fastcall o9E2390(void* s, void*) { return c9E2390(X, s); }
// Constructors of slot 35: the context form logs what it receives.
static void* Created(u32 id, void* s, const u32* arguments, unsigned count) {
    trace.push_back(id);
    trace.push_back(U(s));
    trace.insert(trace.end(), arguments, arguments + count);
    const u32 v = Next();
    After();
    return R(14 + (v & 1));
}
static void* c7C2B00(void*, void* s, const u32* a) { return Created(0x7C2B00, s, a, 10); }
static void* c7C30E0(void*, void* s, const u32* a) { return Created(0x7C30E0, s, a, 5); }
static void* c7C2BF0(void*, void* s, const u32* a) { return Created(0x7C2BF0, s, a, 14); }
static void* c7C2D50(void*, void* s, const u32* a) { return Created(0x7C2D50, s, a, 10); }
// (1): only the original side drops the bytes it never computed; the rebuild is
// logged whole, so it must pass zero there.
static void* __fastcall o7C2B00(void* s, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    const u32 a[] = { a0, a1, a2, a3, a4, a5 & 0xFF, a6, a7, a8, a9 };
    return c7C2B00(X, s, a);
}
static void* __fastcall o7C30E0(void* s, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 a[] = { a0, a1, a2, a3 & 0xFF, a4 };
    return c7C30E0(X, s, a);
}
static void* __fastcall o7C2BF0(void* s, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
    u32 a9, u32 a10, u32 a11, u32 a12, u32 a13) {
    const u32 a[] = { a0, a1, a2, a3, a4, a5, a6 & 0xFF, a7, a8 & 0xFF, a9, a10, a11, a12, a13 };
    return c7C2BF0(X, s, a);
}
// The direct branch queries virtual +0xD0 once before 7C2D50 less than the other.
static void* __fastcall o7C2D50(void* s, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    const u32 a[] = { a0, a1, a2, a3, a4, queries == 2 ? a5 & 0xFF : a5, a6, a7 & 0xFF, a8, a9 };
    return c7C2D50(X, s, a);
}
static void c404E90(void*, void* s) { Log(0x404E90, { U(s) }); After(); }
static void __fastcall o404E90(void* s, void*) { c404E90(X, s); }
static void* c4011D0(void*, u32 size) {
    Log(0x4011D0, { size });
    const u32 v = Next();
    After();
    if (size == 0x380) return R(12);
    return (v & 3) ? R(13) : nullptr;
}
static void* __cdecl o4011D0(u32 size) { return c4011D0(X, size); }
static void* c6AC130(void*, void* s) { Log(0x6AC130, { U(s) }); const u32 v = Next(); After(); return R(12 + (v & 1) * 2); }
static void* __fastcall o6AC130(void* s, void*) { return c6AC130(X, s); }
static void* c69AD80(void*, void* s, u32 a) { Log(0x69AD80, { U(s), a }); const u32 v = Next(); After(); return R(7 + (v & 1) * 8); }
static void* __fastcall o69AD80(void* s, void*, u32 a) { return c69AD80(X, s, a); }
static void* c96Target(u32 v) { return R(2 + (v & 1)); }
static void* c_C70E60(void*, void* s, u32 a) { Log(0xC70E60, { U(s), a }); const u32 v = Next(); After(); return c96Target(v); }
static void* __fastcall o_C70E60(void* s, void*, u32 a) { return c_C70E60(X, s, a); }
static void c686A20(void*, void* s, u32 a, u32 b) { Log(0x686A20, { U(s), a, b }); After(); }
static void __fastcall o686A20(void* s, void*, u32 a, u32 b) { c686A20(X, s, a, b); }
static void c686AD0(void*, void* s, u32 a, u32 b) { Log(0x686AD0, { U(s), a, b }); After(); }
static void __fastcall o686AD0(void* s, void*, u32 a, u32 b) { c686AD0(X, s, a, b); }
static void c89C350(void*, void* s, void* a) { Log(0x89C350, { U(s), U(a) }); After(); }
static void __fastcall o89C350(void* s, void*, void* a) { c89C350(X, s, a); }
static void c89C370(void*, void* s, void* a) { Log(0x89C370, { U(s), U(a) }); After(); }
static void __fastcall o89C370(void* s, void*, void* a) { c89C370(X, s, a); }
// (2): the three computed floats are compared, the address is not.
static void c6AC410(void*, void* s, u32 a, const float* v) {
    Log(0x6AC410, { U(s), a, G32(v), G32(v, 4), G32(v, 8) });
    After();
}
static void __fastcall o6AC410(void* s, void*, u32 a, const float* v) { c6AC410(X, s, a, v); }
static void c69ADF0(void*, void* s, void* a) { Log(0x69ADF0, { U(s), U(a) }); After(); }
static void __fastcall o69ADF0(void* s, void*, void* a) { c69ADF0(X, s, a); }
static void* cC72280(void*, void* s, u32 a, u32 b, u32 c, u32 d) {
    Log(0xC72280, { U(s), a, b, c, d });
    const u32 v = Next();
    After();
    return R(4 + (v & 1));
}
static void* __fastcall oC72280(void* s, void*, u32 a, u32 b, u32 c, u32 d) { return cC72280(X, s, a, b, c, d); }
static u32 cC6E8E0(void*, void* s, void* f, u32 a, u32 b, void* o, u32 c) {
    Log(0xC6E8E0, { U(s), U(f), a, b, U(o), c });
    const u32 v = Next();
    After();
    return v;
}
static u32 __fastcall oC6E8E0(void* s, void*, void* f, u32 a, u32 b, void* o, u32 c) { return cC6E8E0(X, s, f, a, b, o, c); }

#define T(va, f) { 0x##va, reinterpret_cast<void*>(f) }
static const std::pair<u32, void*> originals[] = {
    T(9E6D80, o9E6D80), T(9E0090, o9E0090), T(96D520, o96D520), T(447A60, o447A60), T(426AB0, o426AB0),
    T(444370, o444370), T(7BDD80, o7BDD80), T(4479A0, o4479A0), T(447A20, o447A20), T(9E2390, o9E2390),
    T(7C2B00, o7C2B00), T(7C30E0, o7C30E0), T(7C2BF0, o7C2BF0), T(7C2D50, o7C2D50), T(404E90, o404E90),
    T(4011D0, o4011D0), T(6AC130, o6AC130), T(69AD80, o69AD80), T(C70E60, o_C70E60), T(686A20, o686A20),
    T(686AD0, o686AD0), T(89C350, o89C350), T(89C370, o89C370), T(6AC410, o6AC410), T(69ADF0, o69ADF0),
    T(C72280, oC72280), T(C6E8E0, oC6E8E0),
};
#undef T

static std::vector<unsigned char*> code;
static unsigned char* Code(u32 va) {
    unsigned i = 0;
    for (const auto& b : residue_fixture::Bodies) { if (b.va == va) return code[i]; ++i; }
    return nullptr;
}
static const float* GlobalFloat(u32 va) { return reinterpret_cast<const float*>(Global(va)); }
static const std::uint8_t* GlobalBytes(u32 va) { return Global(va); }

static Deps MakeDeps() {
    Deps d = {};
    d.table015F73B0 = typeTable;
    d.g016B775C = reinterpret_cast<const u32*>(Global(0x16b775c));
    d.g01706E98 = reinterpret_cast<const u32*>(Global(0x1706e98));
    d.g015349DC = reinterpret_cast<const u32*>(Global(0x15349dc));
    d.g01135BCC = GlobalBytes(0x1135bcc);
    d.g01706658 = GlobalBytes(0x1706658); d.g01706660 = GlobalBytes(0x1706660);
    d.address011A7160 = fineGrid; d.address011A8568 = wideGrid;
    d.g00D79274 = GlobalFloat(0xd79274); d.g00DCC5F8 = GlobalFloat(0xdcc5f8);
    d.g00D50398 = GlobalFloat(0xd50398); d.g00D85E58 = GlobalFloat(0xd85e58);
    d.call009E6D80 = c9E6D80; d.call009E0090 = c9E0090; d.call0096D520 = c96D520; d.call00447A60 = c447A60;
    d.call00426AB0 = c426AB0; d.call00444370 = c444370; d.call007BDD80 = c7BDD80; d.call004479A0 = c4479A0;
    d.call00447A20 = c447A20; d.call009E2390 = c9E2390; d.call007C2B00 = c7C2B00; d.call007C30E0 = c7C30E0;
    d.call007C2BF0 = c7C2BF0; d.call007C2D50 = c7C2D50; d.call00404E90 = c404E90; d.call004011D0 = c4011D0;
    d.call006AC130 = c6AC130; d.call0069AD80 = c69AD80; d.call00C70E60 = c_C70E60; d.call00686A20 = c686A20;
    d.call00686AD0 = c686AD0; d.call0089C350 = c89C350; d.call0089C370 = c89C370; d.call006AC410 = c6AC410;
    d.call0069ADF0 = c69ADF0; d.call00C72280 = cC72280; d.call00C6E8E0 = cC6E8E0;
    return d;
}

// ---- execution and comparison ---------------------------------------------
static u32 objectTable[64], infoTable[64], memberTable[8], startTable[64];

static void Fill(u32 s) {
    rngState = 0x9E3779B9u ^ (s * 2654435761u + 1); if (!rngState) rngState = 1;
    for (unsigned i = 0; i < 0x8000; ++i) arena[i] = static_cast<unsigned char>(i * 37 + s * 19 + (i >> 8));
    std::memset(arena + 0x8000, 0, ArenaSize - 0x8000);
    for (const auto& v : residue_fixture::Values) W(Global(v.va), 0, v.bits);
    trace.clear(); changes.clear(); callIndex = 0; allocations = 0; queries = 0;
    for (unsigned i = 0; i < 64; ++i) returns[i] = Random();
    objectTable[0xD0 / 4] = U(VD0); infoTable[0x38 / 4] = U(V38);
    memberTable[4 / 4] = U(Attach); startTable[0xA0 / 4] = U(Start);
    W(obj, 0, U(objectTable));
    mutationState = Random() | 1;
    mutate = Pick(3) == 0;
    foundPresent = Pick(4) != 0;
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

static unsigned long long comparisons, failures, calls, blended;
static std::vector<std::pair<std::string, unsigned long long>> counts;
static const char* running;
static unsigned runningScenario;
static unsigned char* codeBase;
// A fault means a fixture or reconstruction error: report where and stop.
static LONG WINAPI Fault(EXCEPTION_POINTERS* info) {
    const auto at = static_cast<const unsigned char*>(info->ExceptionRecord->ExceptionAddress);
    std::printf("FAULT %s scenario=%u side=%s code=%08lx originalOffset=%d\n", running, runningScenario,
        rebuilding ? "rebuilt" : "original", info->ExceptionRecord->ExceptionCode, static_cast<int>(at - codeBase));
    std::fflush(stdout);
    ExitProcess(6);
}

// (1) for slot 39: set by its setup when the blended branch will run.
static bool blendCase;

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
            running = name; runningScenario = s;
            blendCase = false; rebuilding = false;
            Fill(s); setup(); Begin(); original(Code(va), a); End(a);
            if (blendCase) { std::memset(a.memory.data() + (output + 12 - arena), 0, 4); ++blended; }
            rebuilding = true;
            Fill(s); setup(); Begin(); rebuilt(b); End(b);
            ++comparisons; ++counts.back().second;
            calls += a.log.size();
            if (!(a == b) && ++failures < 20)
                std::printf("FAIL %s scenario=%u cw=%04x mxcsr=%04x value=%08x/%08x mem=%d log=%d sw=%04x/%04x csr=%04x/%04x\n", name, s,
                    control, mxcsr, a.value, b.value, a.memory != b.memory, a.log != b.log, a.status, b.status, a.mxcsr, b.mxcsr);
        }
    }
}

static u32 ListHead() { return Pick(3) ? U(nodes + 0x3F00) : 0; }
static u32 SectorKind(u32 r) {
    const u32 kinds[] = { 2, 3, 4, 6 };
    return (r & ~0x3C0u) | (kinds[(r >> 12) & 3] << 6);
}
static void SetupSectors() {
    const u32 bits = SectorKind(Random());
    W(obj, 0x28, Pick(10) ? bits : (bits & ~0x3C0u) | 0x40u);
    W(obj, 0x70, ListHead());
    W(Global(0x1706e98), 0, U(R(14)));
    W(Global(0x16b775c), 0, U(R(15)));
    for (unsigned i = 0; i < 0x1400 / 4; ++i) if (Pick(3) == 0) W(fineGrid, i * 4, U(nodes + 0x3F40));
    for (unsigned i = 0; i < 0x2A300 / 4; i += 1 + Pick(5)) W(wideGrid, i * 4, U(nodes + 0x3F80));
    Watch(obj + 0x28, 4, SectorKind);
    Watch(obj + 0x70, 4, [](u32 r) { return (r & 1) ? U(nodes + 0x3FC0) : 0u; });
}

static void SetupTypes() {
    W(obj, 0x2E, (Random() & 0xFFFF0000u) | Pick(8));
    for (unsigned i = 0; i < 8; ++i) typeTable[i] = R(8 + (i & 1));
    for (unsigned i = 8; i < 10; ++i) W(R(i), 0, U(infoTable));
}

static void SetupPosition() {
    SetupTypes();
    const u32 held = Pick(2) ? U(R(1)) : 0;
    const u32 other = Pick(2) ? held : U(R(3));
    obj[0xF4] = static_cast<u8>(Pick(2) ? Random() | 0x40 : Random() & ~0x40u);
    W(obj, 0x38, held);
    W(obj, 0x7C4, other);
    W(obj, 0x20, U(R(6)));
    Floats(R(6) + 0x30, 4);
    Floats(output, 4);
    blendCase = (obj[0xF4] & 0x40) || (held && held == other);
    // Sometimes vary the two weights so that NaN operand order is observed.
    if (Pick(3) == 0) { W(Global(0xd79274), 0, Pattern()); W(Global(0xdcc5f8), 0, Pattern()); }
    Watch(obj + 0x2E, 2, [](u32 r) { return r & 7u; });
    Watch(Global(0xd79274), 4, AnyFloat);
}

static u32 Pointer32(u32 r) { return U(R(10 + (r & 1))); }
static u32 Saved(u32 r) { return r; }
static void SetupEffects() {
    SetupTypes();
    const auto bit = [&](u32 mask, u32 chance) { return Pick(chance) ? mask : 0u; };
    Global(0x1135bcc)[0] = static_cast<u8>(Pick(3) ? 0 : 1);
    for (unsigned i = 8; i < 10; ++i) {
        W(R(i), 0x128, U(R(4 + (i & 1))));
        R(i)[0x8C] = static_cast<u8>(Pick(2) ? Random() | 1 : 0);
    }
    for (unsigned i = 4; i < 6; ++i) R(i)[2] = static_cast<u8>(Pick(2) ? 0 : Random());
    for (unsigned i = 0; i < 4; ++i) R(i)[0x72] = static_cast<u8>(Random() & Random() | (Pick(2) ? Random() & 0x38 : 0));
    W(Global(0x15349dc), 0, U(settings));
    W(settings, 0x8E8, (Random() & ~0x1000000u) | bit(0x1000000u, 4));
    obj[0x24] = static_cast<u8>((Random() & ~0x20u) | bit(0x20, 12));
    obj[0x29C] = static_cast<u8>((Random() & ~2u) | (Pick(12) ? 0 : 2));
    obj[0x26C] = static_cast<u8>(Random());
    W(obj, 0xB40, Pick(3) ? U(R(7)) : 0);
    W(R(7), 0x6C, Pick(3) ? Random() : 0);
    obj[0x219] = static_cast<u8>(Pick(3) ? Random() : 0);
    // The clamp of the third argument dereferences 426AB0 without a check.
    if ((obj[0x26C] & 4) && G32(obj, 0xB40) && G32(R(7), 0x6C)) foundPresent = true;
    for (unsigned i = 0; i < 2; ++i) {
        Found(i)[0xFE8] = static_cast<u8>(0x50 + Pick(64));
        W(Found(i), 0x1354, Pick(2) ? 2 : Random());
    }
    W(obj, 0xEA8, U(R(10)));
    W(obj, 0xE1C, Pattern());
    obj[0x5B] = static_cast<u8>(Random());
    W(obj, 0x21C, Random());
    W(obj, 0x28, Random());
    W(obj, 0x254, Random());
    W(obj, 0x34, U(R(6)));
    W(R(6), 4, Random());
    Watch(obj + 0x2E, 2, [](u32 r) { return r & 7u; });
    Watch(obj + 0x5B, 1, AnyBits);
    Watch(obj + 0xEA8, 4, Pointer32);
    Watch(obj + 0x21C, 4, AnyBits);
    Watch(obj + 0x28, 4, AnyBits);
    Watch(obj + 0xE1C, 4, AnyFloat);
    Watch(obj + 0x254, 4, AnyBits);
    Watch(obj + 0x219, 1, [](u32 r) { return r & 0x40u; });
    Watch(R(6) + 4, 4, Saved);
    Watch(Found(0) + 0x1354, 4, [](u32 r) { return (r & 1) ? 2u : r; });
    Watch(R(0) + 0x72, 1, AnyBits);
    Watch(R(1) + 0x72, 1, AnyBits);
}
static u32 mode, secondArgument, thirdArgument;
static void SetupEffectsArguments() {
    SetupEffects();
    const u32 modes[] = { 0, 1, 2, 3 };
    mode = Pick(8) ? modes[Pick(4)] : Random();
    secondArgument = Random();
    thirdArgument = (Random() & 0xFFFFFF00u) | (0x50 + Pick(48));
}

static void SetupMembers() {
    SetupTypes();
    for (unsigned i = 8; i < 10; ++i) { W(R(i), 4, Random()); W(R(i), 8, Pick(3) ? Random() | 1 : 0); }
    W(Global(0x1706658), 0, U(R(6)));
    W(Global(0x1706660), 0, U(R(11)));
    W(obj, 0x20, Random());
    for (unsigned i : { 12u, 14u }) W(R(i), 0, U(memberTable));
    for (unsigned i : { 2u, 3u, 4u, 5u }) W(R(i), 0, U(startTable));
    W(obj, 0x7BC, Random());
    W(obj, 0x7C0, Random());
    W(obj, 0x7C4, Random());
    if (Pick(3) == 0) { W(Global(0xd50398), 0, Pattern()); W(Global(0xd85e58), 0, Pattern()); }
    Watch(obj + 0x2E, 2, [](u32 r) { return r & 7u; });
    Watch(obj + 0x20, 4, AnyBits);
    Watch(obj + 0x7BC, 4, [](u32 r) { return U(R(12 + (r & 1) * 2)); });
    Watch(obj + 0x7C0, 4, AnyBits);
    Watch(obj + 0x7C4, 4, AnyBits);
    Watch(R(8) + 4, 4, AnyBits);
    Watch(R(9) + 4, 4, AnyBits);
    Watch(R(8) + 8, 4, AnyBits);
    Watch(Global(0xd50398), 4, AnyFloat);
    Watch(Global(0xd85e58), 4, AnyFloat);
}

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : residue_fixture::Bodies) {
        unsigned char* at = memory + used;
        std::memcpy(at, b.bytes, b.size);
        code.push_back(at);
        used += (b.size + 31) & ~15u;
    }
    if (used > 0x4000) return 5;
    unsigned i = 0;
    for (const auto& b : residue_fixture::Bodies) {
        unsigned char* at = code[i++];
        for (const auto& p : residue_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = nullptr;
                for (const auto& t : originals)
                    if (t.first == p.target) target = t.second;
                if (!target) { std::printf("missing stub %08x\n", p.target); return 3; }
                const u32 displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : residue_fixture::Absolutes)
            if (!std::strcmp(p.name, b.name)) {
                u32 address = 0;
                if (p.target == 0x15f73b0) address = U(typeTable);
                else if (p.target == residue_fixture::JumpTableVa) address = U(at + residue_fixture::JumpTableOffset);
                else address = U(Global(p.target));
                if (!address) { std::printf("missing global %08x\n", p.target); return 3; }
                std::memcpy(at + p.offset, &address, 4);
            }
        if (b.va == 0x9e1960)
            for (unsigned k = 0; k < 5; ++k)
                W(at, residue_fixture::JumpTableOffset + k * 4, U(at + residue_fixture::JumpTargets[k]));
    }
    DWORD previous;
    if (!VirtualProtect(memory, 0x4000, PAGE_EXECUTE_READ, &previous)) return 4;
    FlushInstructionCache(GetCurrentProcess(), memory, 0x4000);
    static Deps deps = MakeDeps();
    codeBase = memory;
    SetUnhandledExceptionFilter(Fault);

    Run("S4", 0x9e1960, 8192, SetupSectors,
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Result&) { CPed::AddToSectorsSlot4(obj, deps); });
    Run("S35", 0x8a3b30, 65536, SetupEffectsArguments,
        [](const void* c, Result& r) {
            r.value = reinterpret_cast<u32(__thiscall*)(void*, u32, u32, u32, u32)>(const_cast<void*>(c))(
                obj, mode, secondArgument, thirdArgument, 0x12345678);
        },
        [](Result& r) { r.value = CPed::CreateEffectsSlot35(obj, mode, secondArgument, thirdArgument, deps); });
    Run("S39", 0x8a5060, 16384, SetupPosition,
        [](const void* c, Result& r) {
            r.value = U(reinterpret_cast<float*(__thiscall*)(void*, void*)>(const_cast<void*>(c))(obj, output));
        },
        [](Result& r) { r.value = U(CPed::GetPositionSlot39(obj, reinterpret_cast<float*>(output), deps)); });
    Run("S42", 0x8a6780, 16384, SetupMembers,
        [](const void* c, Result& r) { r.value = reinterpret_cast<u32(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Result& r) { r.value = CPed::CreateMembers7BCSlot42(obj, deps); });

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    if (failures) { std::printf("FAILED comparisons=%llu failures=%llu\n", comparisons, failures); return 1; }
    std::printf("PASS comparisons=%llu bodies=%u failures=0\n", comparisons, static_cast<unsigned>(counts.size()));
    std::printf("trace words=%llu blended=%llu\n", calls, blended);
    return 0;
}
