// Isolated bank: complete original bodies of CPed vtable slots 27, 31, 65 and 70
// against CPed.cpp. The original side runs original code, including its leaf
// helpers (0x009E9440, 0x00441ED0, 0x005171A0, 0x00535080); 0x005BE050 and
// 0x00513430 are not reconstructed and both sides run the original copies, as they
// do for the buffer helpers 0x005D3060/3090/3260/32F0/3390/34D0 of slot 65.
// External callees are deterministic stubs that log their arguments and change
// the objects so that re-reads are observed.
//
// Two approved differences, and nothing else (the 3 register bytes of the flags
// given to 0x008A2980 were approved explicitly for 0x008A7D70):
// 1. Stack residue the original never computes is not compared; the rebuild must
//    deliver zero there (checked). Slot 27: output+0x0C and output+0x1C. Slot 31:
//    fourth float of the vector given to 0x00924D90 and virtual +0x08. Slot 70:
//    fourth column of the matrix given to virtual +0x04 and fourth float of the
//    vector given to 0x00A47750. Slot 65: upper three bytes of the flags given to
//    0x008A2980 (register leftovers in the original) and, only when the frame
//    argument is not zero, of the dword given to 0x0089D3A0.
// 2. Addresses of caller locals are not compared; their computed contents are.
//    Slot 31: the vector of 0x00924D90 and virtual +0x08. Slot 70: the matrix of
//    virtual +0x04 and the vector of 0x00A47750. Slot 65: the 0xCC4-byte buffer of
//    0x005D36C0, compared whole.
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
#include "final-fixture.h"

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

static const u32 stringGlobals[] = { 0xd694e4, 0xd694f0, 0xd694fc, 0xd69504 };
static unsigned char* Global(u32 va) {
    unsigned i = 0;
    for (unsigned k = 0; k < 4; ++k) // strings passed by address: kept apart and terminated
        if (va == stringGlobals[k]) return globals + 0x200 + k * 8;
    for (const auto& v : final_fixture::Values) { if (v.va == va) return globals + i * 4; ++i; }
    if (va == 0x1666880) return globals + 0x100;
    return nullptr;
}
static const void* typeTable[8];
static unsigned char* const outputArgument = arena + 0x3E00;
static unsigned char* const stringArea = arena + 0x9000;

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

// Side being run, for the check of the bytes the rebuild defines and the original does not.
static bool rebuiltSide;
static unsigned long long undefinedDefects, undefinedChecks;
static void Zero(u32 value) {
    if (!rebuiltSide) return;
    ++undefinedChecks;
    if (value) ++undefinedDefects;
}
// Three computed floats of a caller local; the fourth is residue.
static void Vector(u32 id, const float* v) {
    Log(id, { G32(v, 0), G32(v, 4), G32(v, 8) });
    Zero(rebuiltSide ? G32(v, 12) : 0);
}
static bool sourcePresent, extraPresent;
static u32 frameArgument;
static unsigned long long events;
static unsigned extraCalls;

// ---- virtual stubs (same for both sides) ----------------------------------
static u32 __fastcall VA0(void* s, void*) { Log(0x10A0, { U(s) }); After(); return sourcePresent ? U(R(2)) : 0; }
static void __fastcall V04(void* s, void*, const float* m, u32 a, u32 b) {
    Log(0x1004, { U(s), a, b });
    for (unsigned row = 0; row < 4; ++row) {
        Vector(0x1005, m + row * 4);
    }
    After();
}
static void __fastcall V08(void* s, void*, const float* v, u32 a, u32 b) {
    Log(0x1008, { U(s), a, b }); Vector(0x1009, v); After();
}
static void __fastcall V0C(void* s, void*, u32 a) { Log(0x100C, { U(s), a }); After(); }
static void __fastcall V10(void* s, void*, u32 a) { Log(0x1010, { U(s), a }); After(); }
static void __fastcall VB4(void* s, void*, u32 a) { Log(0x10B4, { U(s), a }); After(); }
static void __fastcall VBC(void* s, void*) { Log(0x10BC, { U(s) }); After(); }
static void __fastcall V114(void* s, void*, u32 a) { Log(0x1114, { U(s), a }); After(); }
static u32 __fastcall TaskKind(void* s, void*) { Log(0x200C, { U(s) }); const u32 v = Next(); After(); return (v & 1) ? 3 : v; }
static void __fastcall FoundC(void* s, void*) { Log(0x300C, { U(s) }); After(); }

// ---- CRT ------------------------------------------------------------------
static double Result(u32 id, std::initializer_list<double> values) {
    u32 s = 0x5bd1e995u ^ id;
    for (double x : values) {
        u32 bits[2];
        std::memcpy(bits, &x, 8);
        Log(id, { bits[0], bits[1] });
        s = (s * 2654435761u) ^ bits[0] ^ (bits[1] * 977u);
    }
    if (!s) s = 1;
    Step(s); Step(s);
    unsigned long long out;
    if (s % 37 == 0) out = 0x7FF8000000000000ull | s;
    else if (s % 11 == 0) out = static_cast<unsigned long long>(s & 1) << 63;
    else {
        const unsigned long long exponent = 1023 + 1 - (s % 6);
        out = (static_cast<unsigned long long>(s & 1) << 63) | (exponent << 52) |
              (static_cast<unsigned long long>(Step(s)) << 20) | (Step(s) & 0xFFFFF);
    }
    double result;
    std::memcpy(&result, &out, 8);
    return result;
}
static double __vectorcall oCos(double x) { return Result(0xD112E3, { x }); }
static double __vectorcall oSin(double x) { return Result(0xD1112B, { x }); }
static double __vectorcall oAtan(double y, double x) { return Result(0xD123AC, { y, x }); }
static double cCos(void*, double x) { return Result(0xD112E3, { x }); }
static double cSin(void*, double x) { return Result(0xD1112B, { x }); }
static double cAtan(void*, double y, double x) { return Result(0xD123AC, { y, x }); }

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
#define CDECL0(va) \
    static void c##va(void*) { Log(0x##va, {}); After(); } \
    static void __cdecl o##va() { c##va(X); }
THIS0(9E1F70) THIS0(A47660) THIS0(9E1190) THIS0(A4A890) THIS0(8AB200) CDECL0(923A20)
THIS1U(9C4DF0) THIS1U(89C2C0)
#define THIS1PC(va) \
    static void c##va(void*, void* s, const void* a) { Log(0x##va, { U(s), U(a) }); After(); } \
    static void __fastcall o##va(void* s, void*, const void* a) { c##va(X, s, a); }
THIS1P(9E6580) THIS1PC(5D35A0) THIS1U(69AE50) THIS1P(7C8C00)
static void c89C390(void*, void* s, u32 a, u32 b) { Log(0x89C390, { U(s), a, b }); After(); }
static void __fastcall o89C390(void* s, void*, u32 a, u32 b) { c89C390(X, s, a, b); }
static u32 c8A6910(void*, void* s, u32 a, u32 b, u32 c) { Log(0x8A6910, { U(s), a, b, c }); const u32 v = Next(); After(); return v; }
static u32 __fastcall o8A6910(void* s, void*, u32 a, u32 b, u32 c) { return c8A6910(X, s, a, b, c); }
static u32 c8AAC50(void*, void* s) { Log(0x8AAC50, { U(s) }); const u32 v = Next(); After(); return v; }
static u32 __fastcall o8AAC50(void* s, void*) { return c8AAC50(X, s); }
static void c924D90(void*, const float* v) { Vector(0x924D90, v); After(); }
static void __cdecl o924D90(const float* v) { c924D90(X, v); }
static void cA47750(void*, void* s, const float* v) { Log(0xA47750, { U(s) }); Vector(0xA47751, v); After(); }
static void __fastcall oA47750(void* s, void*, const float* v) { cA47750(X, s, v); }
static void c688F70(void*, void* s, u32 a) {
    Log(0x688F70, { U(s), a, G32(s, 8) });
    const u32 v = Next();
    if (v & 1) W(s, 8, (v & 2) ? G32(s, 8) ^ 0x80000000u : special[(v >> 2) % 16]);
    After();
}
static void __fastcall o688F70(void* s, void*, u32 a) { c688F70(X, s, a); }
static void c6A3960(void*, void* s, u32 a, u32 b) { Log(0x6A3960, { U(s), a, b }); After(); }
static void __fastcall o6A3960(void* s, void*, u32 a, u32 b) { c6A3960(X, s, a, b); }
static void c6A4470(void*, void* s, u32 a, float value, u32 b) { Log(0x6A4470, { U(s), a, G32(&value), b }); After(); }
static void __fastcall o6A4470(void* s, void*, u32 a, float value, u32 b) { c6A4470(X, s, a, value, b); }
static void* c9E7080(void*, void* s) {
    Log(0x9E7080, { U(s) });
    const u32 v = Next();
    After();
    if (extraCalls++ == 0 && !extraPresent) return nullptr;
    return R(8 + (v & 1));
}
static void* __fastcall o9E7080(void* s, void*) { return c9E7080(X, s); }
static void c9EA460(void*, void* s) { Log(0x9EA460, { U(s) }); W(s, 0x20, U(R(7))); After(); }
static void __fastcall o9EA460(void* s, void*) { c9EA460(X, s); }
static u8 c462F90(void*) { Log(0x462F90, {}); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u8 __cdecl o462F90() { return c462F90(X); }
static u32 c447A20(void*, void* s) { Log(0x447A20, { U(s) }); const u32 v = Next(); After(); return (v & 3) ? v | 1 : 0; }
static u32 __fastcall o447A20(void* s, void*) { return c447A20(X, s); }
static const void* c447A60(void*, void* s, u32 a) { Log(0x447A60, { U(s), a }); const u32 v = Next(); After(); return R(6 + (v & 1)); }
static const void* __fastcall o447A60(void* s, void*, u32 a) { return c447A60(X, s, a); }
// Deterministic "normalised angle": mostly small values, sometimes special ones.
static float cA4E400(void*, float angle) {
    const u32 bits = G32(&angle);
    Log(0xA4E400, { bits });
    u32 s = bits * 2654435761u ^ 0x9E3779B9u ^ (returns[callIndex & 15]);
    if (!s) s = 1;
    Step(s); Step(s);
    float result;
    if (s % 13 == 0) std::memcpy(&result, &special[(s >> 8) % 16], 4);
    else result = (static_cast<int>(s % 80001) - 40000) / 10000.0f;
    After();
    return result;
}
static float __cdecl oA4E400(float angle) { return cA4E400(X, angle); }

// ---- slot 65 --------------------------------------------------------------
static u32 __fastcall InfoKind(void* s, void*) { Log(0x400C, { U(s) }); const u32 v = Next(); After(); return (v & 3) ? 0x191 : v; }
// Null only on the first call of a run: the original dereferences later results.
static bool memberPresent;
static unsigned memberCalls;
static u32 __fastcall MemberE0(void* s, void*) {
    Log(0x50E0, { U(s) });
    After();
    if (memberCalls++ == 0 && !memberPresent) return 0;
    return U(R(9));
}
static std::int32_t __fastcall State50(void* s, void*) { Log(0x6050, { U(s) }); const u32 v = Next(); After(); return (v & 3) ? static_cast<std::int32_t>(v >> 8) : -1; }
static float __fastcall Value24(void* s, void*) { Log(0x7024, { U(s) }); const u32 v = Next(); float f; std::memcpy(&f, (v & 1) ? &v : &special[(v >> 1) % 16], 4); After(); return f; }
#define THIS1F(va) \
    static void c##va(void*, void* s, float a) { Log(0x##va, { U(s), G32(&a) }); After(); } \
    static void __fastcall o##va(void* s, void*, float a) { c##va(X, s, a); }
THIS0(8A7890) THIS0(8A28B0) THIS0(8A23C0) THIS1F(C72BD0) THIS1F(89D270) THIS1U(5D3740) THIS1P(89BF80)
static void* c89EA80(void*, void* s) { Log(0x89EA80, { U(s) }); const u32 v = Next(); After(); return (v & 7) ? R(10) : nullptr; }
static void* __fastcall o89EA80(void* s, void*) { return c89EA80(X, s); }
// Few distinct results, so that both name comparisons succeed often.
static u32 c5B1C30(void*, const void* text, u32 seed) { Log(0x5B1C30, { U(text), seed }); const u32 v = Next(); After(); return 0x5A5A0100u | (v & 1); }
static u32 __cdecl o5B1C30(const void* text, u32 seed) { return c5B1C30(X, text, seed); }
static u8 c9C2960(void*, void* s, float a) { Log(0x9C2960, { U(s), G32(&a) }); const u32 v = Next(); After(); return static_cast<u8>((v & 1) ? v >> 8 : 0); }
static u8 __fastcall o9C2960(void* s, void*, float a) { return c9C2960(X, s, a); }
static u8 c497360(void*, void* s) { Log(0x497360, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u8 __fastcall o497360(void* s, void*) { return c497360(X, s); }
static u8 c4967C0(void*, const void* s) { Log(0x4967C0, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u8 __fastcall o4967C0(void* s, void*) { return c4967C0(X, s); }
// The dword whose upper bytes the original does not define on later frames.
static u8 c89D3A0(void*, void* s, u32 a) {
    if (frameArgument) { Zero(rebuiltSide ? a >> 8 : 0); Log(0x89D3A0, { U(s), a & 0xFF }); }
    else Log(0x89D3A0, { U(s), a });
    const u32 v = Next();
    After();
    return static_cast<u8>((v & 7) == 0);
}
static u8 __fastcall o89D3A0(void* s, void*, u32 a) { return c89D3A0(X, s, a); }
static void c8A2980(void*, void* s, float step, u32 flags) {
    Zero(rebuiltSide ? flags >> 8 : 0);
    Log(0x8A2980, { U(s), G32(&step), flags & 0xFF });
    After();
}
static void __fastcall o8A2980(void* s, void*, float step, u32 flags) { c8A2980(X, s, step, flags); }
static const void* cA4B940(void*, void* s, u32 a) { Log(0xA4B940, { U(s), a }); const u32 v = Next(); After(); return stringArea + 0x100 + (v & 3) * 0x40; }
static const void* __cdecl oA4B940(void* s, u32 a) { return cA4B940(X, s, a); }
static void* c9E86F0(void*, void* s) { Log(0x9E86F0, { U(s) }); After(); return R(11); }
static void* __fastcall o9E86F0(void* s, void*) { return c9E86F0(X, s); }
static void c5D36C0(void*, void* s, const void* name, void* buffer) {
    Log(0x5D36C0, { U(s), U(name) });
    for (unsigned at = 0; at < 0xCC4; at += 4) trace.push_back(G32(buffer, at));
    ++events;
    After();
}
static void __fastcall o5D36C0(void* s, void*, const void* name, void* buffer) { c5D36C0(X, s, name, buffer); }
static void __cdecl oD0ECA0(void* to, const void* from, unsigned size) { std::memcpy(to, from, size); }
static void __cdecl oD0FF80(void* to, int value, unsigned size) { std::memset(to, value, size); }
static void __fastcall oD0CDB8(u32) {}

static const std::pair<u32, void*> originals[] = {
#define T(va) { 0x##va, reinterpret_cast<void*>(o##va) }
    T(447A20), T(447A60), T(462F90), T(5D35A0), T(688F70), T(69AE50), T(6A3960), T(6A4470), T(7C8C00), T(89C2C0),
    T(89C390), T(8A6910), T(8AAC50), T(8AB200), T(923A20), T(924D90), T(9C4DF0), T(9E1190), T(9E1F70), T(9E6580),
    T(9E7080), T(9EA460), T(A47660), T(A47750), T(A4A890), T(A4E400),
    T(8A7890), T(8A28B0), T(8A23C0), T(C72BD0), T(89D270), T(5D3740), T(89BF80), T(89EA80), T(5B1C30), T(9C2960),
    T(497360), T(4967C0), T(89D3A0), T(8A2980), T(A4B940), T(9E86F0), T(5D36C0), T(D0ECA0), T(D0FF80), T(D0CDB8),
#undef T
    { 0xD112E3, reinterpret_cast<void*>(oCos) }, { 0xD1112B, reinterpret_cast<void*>(oSin) },
    { 0xD123AC, reinterpret_cast<void*>(oAtan) },
};

static std::vector<unsigned char*> code;
static unsigned char* Code(u32 va) {
    unsigned i = 0;
    for (const auto& b : final_fixture::Bodies) { if (b.va == va) return code[i]; ++i; }
    return nullptr;
}
static void c5BE050(void*, float* matrix, const void* quaternion) {
    reinterpret_cast<void(__thiscall*)(float*, const void*)>(Code(0x5be050))(matrix, quaternion);
}
static void c513430(void*, float* matrix, const float* other) {
    reinterpret_cast<void(__thiscall*)(float*, const float*)>(Code(0x513430))(matrix, other);
}
static unsigned char* const manager = reinterpret_cast<unsigned char*>(0x110A890); // identity only

template <class F> static F Helper(u32 va) { return reinterpret_cast<F>(Code(va)); }
static void c5D3060(void*, void* b) { Helper<void(__thiscall*)(void*)>(0x5d3060)(b); }
static void c5D3090(void*, void* b) { Helper<void(__thiscall*)(void*)>(0x5d3090)(b); }
static void c5D3260(void*, void* b, const void* n, const void* t) { Helper<void(__thiscall*)(void*, const void*, const void*)>(0x5d3260)(b, n, t); }
static void c5D32F0(void*, void* b, const void* n, float v) { Helper<void(__thiscall*)(void*, const void*, float)>(0x5d32f0)(b, n, v); }
static void c5D3390(void*, void* b, const void* n, u32 v) { Helper<void(__thiscall*)(void*, const void*, u32)>(0x5d3390)(b, n, v); }
static void c5D34D0(void*, void* b, const void* n, float x, float y, float z) { Helper<void(__thiscall*)(void*, const void*, float, float, float)>(0x5d34d0)(b, n, x, y, z); }

static Deps MakeDeps() {
    Deps d = {};
    d.table015F73B0 = typeTable;
    d.g01666880 = reinterpret_cast<u32*>(Global(0x1666880));
    d.g00D5A154 = reinterpret_cast<float*>(Global(0xd5a154));
    d.g00D50398 = reinterpret_cast<float*>(Global(0xd50398));
    d.g0108A350 = reinterpret_cast<float*>(Global(0x108a350));
    d.g0108A354 = reinterpret_cast<float*>(Global(0x108a354));
    d.g0108A358 = reinterpret_cast<float*>(Global(0x108a358));
    d.g00EBE060 = reinterpret_cast<u32*>(Global(0xebe060));
    d.g00EBDED0 = reinterpret_cast<float*>(Global(0xebded0));
    d.g00EBDEE4 = reinterpret_cast<float*>(Global(0xebdee4));
    d.g00EBDFF0 = reinterpret_cast<float*>(Global(0xebdff0));
    d.g00EBDFFC = reinterpret_cast<float*>(Global(0xebdffc));
    d.address0110A890 = manager;
    d.cos00D112E3 = cCos; d.sin00D1112B = cSin; d.atan200D123AC = cAtan;
    d.call009C4DF0 = c9C4DF0; d.call00923A20 = c923A20; d.call00924D90 = c924D90; d.call008A6910 = c8A6910;
    d.call0089C390 = c89C390; d.call009E6580 = c9E6580; d.call009E1F70 = c9E1F70; d.call00A47660 = cA47660;
    d.call009E7080 = c9E7080; d.call005D35A0 = c5D35A0; d.call0069AE50 = c69AE50; d.call009E1190 = c9E1190;
    d.call00688F70 = c688F70; d.call006A3960 = c6A3960; d.call006A4470 = c6A4470; d.call007C8C00 = c7C8C00;
    d.call00A4A890 = cA4A890; d.call008AB200 = c8AB200; d.call00462F90 = c462F90; d.call008AAC50 = c8AAC50;
    d.call009EA460 = c9EA460; d.call00447A20 = c447A20; d.call00447A60 = c447A60; d.call00A4E400 = cA4E400;
    d.call005BE050 = c5BE050; d.call00513430 = c513430; d.call0089C2C0 = c89C2C0; d.call00A47750 = cA47750;
    d.g012308BC = reinterpret_cast<u32*>(Global(0x12308bc));
    d.g00F36DFC = reinterpret_cast<u32*>(Global(0xf36dfc));
    d.g00F40494 = reinterpret_cast<const void* const*>(Global(0xf40494));
    d.g00F4049C = reinterpret_cast<const void* const*>(Global(0xf4049c));
    d.g00F404A0 = reinterpret_cast<const void* const*>(Global(0xf404a0));
    d.g00F404A4 = reinterpret_cast<const void* const*>(Global(0xf404a4));
    d.g00D6982C = reinterpret_cast<float*>(Global(0xd6982c));
    d.g00D694DC = reinterpret_cast<float*>(Global(0xd694dc));
    d.g00EBE02C = reinterpret_cast<u32*>(Global(0xebe02c));
    d.address00D694E4 = Global(0xd694e4); d.address00D694F0 = Global(0xd694f0);
    d.address00D694FC = Global(0xd694fc); d.address00D69504 = Global(0xd69504);
    d.call0089BF80 = c89BF80; d.call0089EA80 = c89EA80; d.call005B1C30 = c5B1C30; d.call008A7890 = c8A7890;
    d.call008A28B0 = c8A28B0; d.call009C2960 = c9C2960; d.call00497360 = c497360; d.query0089D3A0 = c89D3A0;
    d.call00A4B940 = cA4B940; d.call009E86F0 = c9E86F0; d.call005D36C0 = c5D36C0; d.call00C72BD0 = cC72BD0;
    d.call008A23C0 = c8A23C0; d.call008A2980 = c8A2980; d.call0089D270 = c89D270; d.call005D3740 = c5D3740;
    d.call004967C0 = c4967C0; d.call005D3060 = c5D3060; d.call005D3090 = c5D3090; d.call005D3260 = c5D3260;
    d.call005D32F0 = c5D32F0; d.call005D3390 = c5D3390; d.call005D34D0 = c5D34D0;
    return d;
}

// ---- execution and comparison ---------------------------------------------
static u32 vtable[128], taskTable[8], foundTable[8];
static u32 infoTable[8], memberTable[64], vehicleTable[64], providerTable[16];

static void Fill(u32 s) {
    rngState = 0x9E3779B9u ^ (s * 2654435761u + 1); if (!rngState) rngState = 1;
    for (unsigned i = 0; i < 0x8000; ++i) arena[i] = static_cast<unsigned char>(i * 37 + s * 19 + (i >> 8));
    std::memset(arena + 0x8000, 0, ArenaSize - 0x8000);
    for (const auto& v : final_fixture::Values) W(Global(v.va), 0, v.bits);
    trace.clear(); changes.clear(); callIndex = 0; extraCalls = 0;
    for (unsigned i = 0; i < 16; ++i) returns[i] = Random();
    std::memset(vtable, 0, sizeof vtable);
    const std::pair<unsigned, void*> entries[] = { { 0x4, V04 }, { 0x8, V08 }, { 0xC, V0C }, { 0x10, V10 },
        { 0xA0, VA0 }, { 0xB4, VB4 }, { 0xBC, VBC }, { 0x114, V114 } };
    for (const auto& e : entries) vtable[e.first / 4] = U(e.second);
    taskTable[3] = U(TaskKind);
    foundTable[3] = U(FoundC);
    infoTable[3] = U(InfoKind); memberTable[0xE0 / 4] = U(MemberE0); vehicleTable[0x50 / 4] = U(State50);
    providerTable[0x24 / 4] = U(Value24);
    // Short strings in the arena: the original buffer helpers copy them.
    for (unsigned i = 0; i < 12; ++i) {
        unsigned char* const text = stringArea + 0x100 + i * 0x40;
        const unsigned length = (s + i * 7) % 12;
        for (unsigned k = 0; k < 0x40; ++k) text[k] = static_cast<unsigned char>(k < length ? 'a' + (s + i + k) % 26 : 0);
    }
    for (unsigned i = 0; i < 4; ++i)
        W(Global(stringGlobals[i]), 0, ('a' + (s + i) % 26) | (('b' + i) << 8));
    const u32 names[] = { 0xf40494, 0xf4049c, 0xf404a0, 0xf404a4 };
    for (unsigned i = 0; i < 4; ++i) W(Global(names[i]), 0, U(stringArea + 0x200 + i * 0x40));
    W(obj, 0, U(vtable));
    mutationState = Random() | 1;
    mutate = Pick(3) == 0;
    sourcePresent = Pick(3) != 0;
    extraPresent = Pick(3) != 0;
    memberCalls = 0; memberPresent = Pick(4) != 0;
}

struct Outcome {
    std::vector<unsigned char> memory;
    std::vector<u32> log;
    u32 value = 0;
    unsigned short status = 0;
    unsigned mxcsr = 0;
    bool operator==(const Outcome& o) const {
        return memory == o.memory && log == o.log && value == o.value && status == o.status && mxcsr == o.mxcsr;
    }
};
static unsigned short control;
static unsigned mxcsr;
static void Begin() { unsigned short c = control; __asm { fninit } __asm { fldcw c } _mm_setcsr(mxcsr); }
static void End(Outcome& r) {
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
    std::printf("access=%08lx eax=%08lx ecx=%08lx esi=%08lx edi=%08lx\n", static_cast<unsigned long>(info->ExceptionRecord->ExceptionInformation[1]), info->ContextRecord->Eax, info->ContextRecord->Ecx, info->ContextRecord->Esi, info->ContextRecord->Edi);
    std::fflush(stdout);
    ExitProcess(6);
}

// Non-zero results prove that each body actually did something in the bank.
static unsigned long long calls;
template <class Setup, class Original, class Rebuilt, class Mask>
static void Run(const char* name, u32 va, unsigned scenarios, Setup setup, Original original, Rebuilt rebuilt, Mask mask) {
    counts.push_back({ name, 0 });
    const unsigned precisions[] = { 0, 0x200, 0x300 };
    for (unsigned s = 0; s < scenarios; ++s) {
        // Every data scenario runs under three environments spread over the 48.
        for (unsigned variant = 0; variant < 3; ++variant) {
            const unsigned e = (s % 48 + variant * 17) % 48, rc = e & 3, pc = (e >> 2) % 3, dz = (e >> 4) & 3;
            control = static_cast<unsigned short>(0x7F | precisions[pc] | (rc << 10));
            mxcsr = 0x1F80 | (rc << 13) | ((dz & 1) ? 0x40 : 0) | ((dz & 2) ? 0x8000 : 0);
            Outcome a, b;
            running = name; runningScenario = s; runningSide = 0; rebuiltSide = false;
            Fill(s); setup(); Begin(); original(Code(va), a); End(a);
            runningSide = 1; rebuiltSide = true;
            Fill(s); setup(); Begin(); rebuilt(b); End(b);
            mask(a, b);
            ++comparisons; ++counts.back().second;
            calls += a.log.size();
            if (!(a == b) && ++failures < 20)
                std::printf("FAIL %s scenario=%u cw=%04x mxcsr=%04x value=%08x/%08x mem=%d log=%d sw=%04x/%04x csr=%04x/%04x\n", name, s,
                    control, mxcsr, a.value, b.value, a.memory != b.memory, a.log != b.log, a.status, b.status, a.mxcsr, b.mxcsr);
        }
    }
}

static Deps deps;
static u32 MatrixPointer(u32 r) { return U(R(6 + (r & 1))); }
static u32 HeldOrNot(u32 r) { return (r & 1) ? U(R(1)) : 0; }
static u32 ModelObject(u32 r) { return U(R(3 + (r & 1) * 2)); }
static u32 NaN() { return (Random() & 0x807FFFFFu) | 0x7F800001u; }
static void Floats(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) W(at, i * 4, Pattern()); }
static void NaNs(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) if (Pick(2)) W(at, i * 4, NaN()); }
static void Small(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) F(at, i * 4, Real(3.0f)); }

static void SetupBox() {
    W(obj, 0x2E, (Random() & 0xFFFF0000u) | Pick(8));
    W(obj, 0x20, Pick(2) ? U(R(6)) : 0);
    W(obj, 0x38, Pick(2) ? U(R(2)) : 0);
    Floats(obj + 0x10, 4);
    Floats(R(6), 16); Floats(R(7), 16);
    W(R(2), 4, U(R(3)));
    W(R(3), 0xC, U(R(4)));
    Floats(R(4), 16);
    for (unsigned i = 0; i < 8; ++i) typeTable[i] = R(8 + (i & 1));
    Floats(R(8), 16); Floats(R(9), 16);
    if (Pick(4) == 0) {
        for (u32 va : { 0x108a350u, 0x108a354u, 0x108a358u }) W(Global(va), 0, Pattern());
        for (unsigned char* block : { R(4), R(6), R(7), R(8), R(9), obj + 0x10 })
            NaNs(block, block == obj + 0x10 ? 4 : 16);
    }
    Watch(obj + 0x20, 4, MatrixPointer);
    Watch(obj + 0x38, 4, [](u32 r) { return (r & 1) ? U(R(2)) : 0u; });
}

static void SetupReset() {
    Floats(outputArgument, 4);
    const u32 held = Pick(3) ? U(R(1)) : 0;
    W(obj, 0x38, held);
    W(obj, 0x7C4, Pick(3) == 0 ? held : Pick(6) ? U(R(3)) : 0);
    obj[0x219] = static_cast<u8>(Pick(3) ? 1 : 0);
    W(obj, 0x224, U(R(12)));
    W(R(12), 0x54, Pick(2) ? U(R(13)) : 0);
    W(R(13), 0, U(taskTable));
    W(obj, 0x6C, Pick(2) ? U(R(14)) : 0);
    R(14)[0xE] = static_cast<u8>(Pick(2));
    W(obj, 0x20, U(R(6)));
    Small(R(6) + 0x30, 3);
    if (Pick(4) == 0) { Floats(R(6), 16); Floats(outputArgument, 4); }
    if (Pick(8) == 0) { NaNs(R(6), 16); NaNs(outputArgument, 4); }
    Floats(R(7), 16);
    W(obj, 0x78, U(R(15)));
    W(obj, 0x16C, Pick(2) ? U(R(11)) : 0);
    W(obj, 0x26C, Random());
    W(obj, 0xBF0, Random());
    W(obj, 0xAB0, Pattern());
    W(obj, 0x118, Random());
    W(obj, 0x7C8, Pick(3) ? Pick(8) : Random());
    for (unsigned i : { 1u, 3u, 5u }) {
        W(R(i), 0, U(vtable));
        W(R(i), 8, Pick(4) ? Pick(16) : 0xFFFF);
        W(R(i), 4, U(R(10)));
    }
    W(R(10), 0xC, U(R(4)));
    W(R(4), 8, Pattern());
    W(Global(0x1666880), 0, U(R(0)));
    W(R(0), 0x70, U(nodes));
    for (unsigned i = 0; i < 16; ++i) W(nodes, i * 8 + 4, Random());
    for (unsigned i : { 8u, 9u }) { W(R(i), 0, U(foundTable)); W(R(i), 0x18, Pick(2) ? U(R(11)) : 0); }
    Watch(obj + 0x38, 4, HeldOrNot);
    Watch(obj + 0x7C4, 4, ModelObject);
    Watch(obj + 0x20, 4, MatrixPointer);
    Watch(obj + 0x219, 1, SmallBits);
    Watch(obj + 0xAB0, 4, AnyFloat);
    Watch(obj + 0x26C, 4, AnyBits);
    Watch(obj + 0x118, 4, AnyBits);
    Watch(obj + 0xBF0, 4, AnyBits);
    Watch(obj + 0x16C, 4, HeldOrNot);
}

static void SetupAttachment() {
    const unsigned kind = Pick(4) ? 5 + Pick(2) : Pick(16);
    const u32 state = (kind | (Random() & 0x07F0u) | (Pick(4) == 0 ? 0x800u : 0u)) & 0xFFFF;
    const u32 bone = Pick(2) ? Pick(64) : 0xFFFF;
    W(obj, 0x1E0, bone | (state << 16));
    W(obj, 0x1BC, Pick(8) ? U(R(1)) : 0);
    obj[0x211] = static_cast<u8>(Pick(3) ? 0 : 1);
    const u32 held = Pick(2) ? U(R(3)) : 0;
    W(obj, 0x38, held);
    W(obj, 0x7C4, Pick(2) ? held : Pick(2) ? U(R(4)) : 0);
    W(R(1), 0x20, Pick(3) ? U(R(6)) : 0);
    W(R(1), 0x28, Pick(8) << 6);
    Small(R(1) + 0x10, 4);
    Small(R(6), 16); Small(R(7), 16);
    Small(obj + 0x1C0, 3);
    Small(obj + 0x1D0, 4);
    W(obj, 0xD58, Bits(Real(2.0f)));
    W(obj, 0xD5C, Bits(Pick(4) ? (Pick(1000)) / 1000.0f : Real(2.0f)));
    W(obj, 0xAB0, Pattern());
    W(obj, 0x26C, Random());
    for (unsigned i : { 3u, 4u }) Small(R(i) + 0x40, 3);
    if (Pick(4) == 0) {
        Floats(R(6), 16); Floats(R(7), 16); Floats(obj + 0x1C0, 3); Floats(obj + 0x1D0, 4);
        Floats(R(3) + 0x40, 3); Floats(R(4) + 0x40, 3); W(obj, 0xD58, Pattern()); W(obj, 0xD5C, Pattern());
    }
    if (Pick(8) == 0) {
        NaNs(R(6), 16); NaNs(R(7), 16); NaNs(obj + 0x1C0, 3); NaNs(obj + 0xD58, 2);
        NaNs(R(3) + 0x40, 3); NaNs(R(4) + 0x40, 3);
    }
    Watch(obj + 0x1BC, 4, [](u32) { return U(R(1)); });
    Watch(obj + 0x1E0, 2, AnyBits);
    Watch(obj + 0x38, 4, HeldOrNot);
    Watch(obj + 0xD58, 4, AnyFloat);
    Watch(obj + 0xD5C, 4, AnyFloat);
    Watch(obj + 0xAB0, 4, AnyFloat);
    Watch(obj + 0x26C, 4, AnyBits);
    Watch(obj + 0x1C0, 4, AnyFloat);
}

static u32 VehicleObject(u32 r) { return U(R(3 + (r & 1) * 2)); }
static void SetupProcess() {
    const auto bit = [&](u32 mask) { return Pick(3) ? mask : 0u; };
    W(obj, 0x26C, (Random() & ~0x2003u) | bit(1) | bit(2) | (Pick(5) ? 0u : 0x2000u));
    W(obj, 0xAC0, Pick(3) ? U(R(11)) : 0);
    frameArgument = Pick(2) ? 0 : Pick(2) ? 1000u : Random();
    W(Global(0xf36dfc), 0, Pick(2) ? 1001u : Random());
    W(outputArgument, 0, Pattern());
    outputArgument[4] = static_cast<u8>(Pick(3) == 0);
    W(obj, 0x224, Pick(6) ? U(R(12)) : 0);
    W(R(10), 0, U(infoTable));
    const u32 index = Pick(8);
    W(obj, 0x2E, (Random() & 0xFFFF0000u) | index);
    W(Global(0x12308bc), 0, Pick(2) ? index : Random());
    W(obj, 0x20, Pick(5) ? U(R(6)) : 0);
    W(R(2), 0, U(memberTable));
    W(R(9), 8, Pick(2) ? U(R(6)) : Random());
    W(obj, 0x29C, Random());
    W(obj, 0x6C, Pick(2) ? U(R(14)) : 0);
    const u32 held = Pick(4) ? U(R(3)) : 0;
    W(obj, 0x38, held);
    W(obj, 0x7C4, Pick(4) ? U(R(3)) : U(R(5)));
    for (unsigned i : { 3u, 5u }) {
        W(R(i), 0, U(vehicleTable));
        W(R(i), 8, Pick(10) ? Pick(16) : 0xFFFF);
        W(R(i), 0x2A0, Pick(2) ? Random() : 0);
    }
    W(obj, 0x2DC, Pick(6) ? U(R(13)) : 0);
    R(13)[0x24] = static_cast<u8>(Pick(4) ? 1 : 0);
    W(R(13), 0x38, Pick(5) ? Random() : 0);
    W(R(13), 0x20, Pick(2) ? U(R(7)) : 0);
    Floats(R(13) + 0x10, 3); Floats(R(7) + 0x30, 3);
    W(R(11), 0, U(providerTable));
    W(obj, 0x2A0, Random());
    W(obj, 0x7C8, Pick(2) ? 3 : Pick(8));
    W(Global(0x1666880), 0, U(R(0)));
    W(R(0), 0x26, Pick(3) ? 16 : Pick(16));
    W(R(0), 0x70, U(nodes));
    for (unsigned i = 0; i < 16; ++i) W(nodes, i * 8 + 4, Random() & (Pick(2) ? ~3u : ~0u));
    Floats(obj + 0xAD0, 8);
    if (Pick(2)) Small(obj + 0xAD0, 8);
    if (Pick(2)) F(obj, 0xAD8, Real(2.0f));
    if (Pick(8) == 0) { NaNs(obj + 0xAD0, 8); }
    // The previous vector, often within the squared distance threshold of the new one.
    Floats(obj + 0xAE0, 4);
    if (Pick(2))
        for (unsigned i = 0; i < 4; ++i) {
            float value;
            std::memcpy(&value, obj + 0xAD0 + i * 4, 4);
            F(obj, 0xAE0 + i * 4, value + Real(0.3f));
        }
    // R(2) is the source seen through +0xA0; its +0xE0 returns R(9) or null.
    Watch(obj + 0x20, 4, MatrixPointer);
    Watch(obj + 0x38, 4, [](u32 r) { return (r & 1) ? U(R(3)) : 0u; });
    Watch(obj + 0x7C4, 4, VehicleObject);
    Watch(obj + 0x26C, 4, AnyBits);
    Watch(obj + 0x29C, 4, AnyBits);
    Watch(obj + 0x7C8, 4, [](u32 r) { return (r & 1) ? 3u : r; });
    Watch(obj + 0xAC0, 4, [](u32 r) { return (r & 1) ? U(R(11)) : 0u; });
    Watch(obj + 0xAD8, 4, AnyFloat);
    Watch(obj + 0xAD0, 4, AnyFloat);
    Watch(obj + 0x2A0, 4, AnyBits);
}

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : final_fixture::Bodies) {
        unsigned char* at = memory + used;
        std::memcpy(at, b.bytes, b.size);
        code.push_back(at);
        used += (b.size + 31) & ~15u;
    }
    if (used > 0x10000) return 5;
    unsigned i = 0;
    for (const auto& b : final_fixture::Bodies) {
        unsigned char* at = code[i++];
        for (const auto& p : final_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = Code(p.target);
                for (const auto& t : originals)
                    if (t.first == p.target) target = t.second;
                if (!target) { std::printf("missing stub %08x\n", p.target); return 3; }
                const u32 displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : final_fixture::Absolutes)
            if (!std::strcmp(p.name, b.name)) {
                const u32 address = p.target == 0x15f73b0 ? U(typeTable) : U(Global(p.target));
                if (!address) { std::printf("missing global %08x\n", p.target); return 3; }
                std::memcpy(at + p.offset, &address, 4);
            }
    }
    DWORD previous;
    if (!VirtualProtect(memory, 0x10000, PAGE_EXECUTE_READ, &previous)) return 4;
    FlushInstructionCache(GetCurrentProcess(), memory, 0x10000);
    deps = MakeDeps();
    codeBase = memory;
    SetUnhandledExceptionFilter(Fault);

    Run("S27", 0x9e0bd0, 32768, SetupBox,
        [](const void* c, Outcome& r) {
            r.value = U(reinterpret_cast<void*(__thiscall*)(void*, void*)>(const_cast<void*>(c))(obj, outputArgument));
        },
        [](Outcome& r) {
            r.value = U(CPed::ComputeBoundingBoxSlot27(obj, reinterpret_cast<float*>(outputArgument), deps));
        },
        [](Outcome& a, Outcome& b) {
            // output+0x0C and output+0x1C: residue in the original, zero in the rebuild.
            for (unsigned at : { 0x3E0Cu, 0x3E1Cu }) {
                ++undefinedChecks;
                if (G32(b.memory.data() + at)) ++undefinedDefects;
                W(a.memory.data() + at, 0, 0);
                W(b.memory.data() + at, 0, 0);
            }
        });
    const auto none = [](Outcome&, Outcome&) {};
    Run("S31", 0x8a8cc0, 32768, SetupReset,
        [](const void* c, Outcome&) {
            reinterpret_cast<void(__thiscall*)(void*, const void*, u32, u32)>(const_cast<void*>(c))(
                obj, outputArgument, 0, G32(outputArgument, 12) & 0xFFFFFF01u);
        },
        [](Outcome&) {
            CPed::ResetAtPositionSlot31(obj, reinterpret_cast<const float*>(outputArgument),
                static_cast<u8>(G32(outputArgument, 12) & 1), deps);
        }, none);
    Run("S65", 0x8a7d70, 32768, SetupProcess,
        [](const void* c, Outcome& r) {
            r.value = reinterpret_cast<u32(__thiscall*)(void*, u32, u32, u32)>(const_cast<void*>(c))(
                obj, G32(outputArgument), outputArgument[4], frameArgument);
        },
        [](Outcome& r) {
            float step;
            std::memcpy(&step, outputArgument, 4);
            r.value = CPed::ProcessSlot65(obj, step, outputArgument[4], frameArgument, deps);
        }, none);
    Run("S70", 0x8ac540, 32768, SetupAttachment,
        [](const void* c, Outcome&) { reinterpret_cast<void(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Outcome&) { CPed::UpdateAttachmentSlot70(obj, deps); }, none);

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    std::printf("undefined bytes checked=%llu defects=%llu\n", undefinedChecks, undefinedDefects);
    if (failures || undefinedDefects) { std::printf("FAILED comparisons=%llu failures=%llu\n", comparisons, failures); return 1; }
    std::printf("PASS comparisons=%llu bodies=%u failures=0\n", comparisons, static_cast<unsigned>(counts.size()));
    std::printf("buffers compared=%llu\n", events);
    std::printf("trace words=%llu\n", calls);
    return 0;
}
