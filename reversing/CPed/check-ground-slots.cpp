// Isolated bank: complete original bodies of CPed vtable slots 51 (0x008A8340)
// and 58 (0x008A15E0) against CPed.cpp. External callees are deterministic stubs
// that log their arguments and change the objects so that re-reads are observed.
//
// Two approved differences, and nothing else:
// 1. Stack residue the original never computes is not compared; the rebuild must
//    deliver zero there (checked): the fourth floats of the local vectors given
//    to 0x008C60E0, 0x00534930, 0x0089E930, 0x00A47C30 and virtual +0xEC.
// 2. Addresses of caller locals are not compared; their computed contents are:
//    those vectors, the matrix filled by 0x008A4D00, the segment built by
//    0x00534930, the result arrays of 0x006A6FC0/0x006A71C0 and the outputs of
//    0x008A13B0.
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
#include "ground-fixture.h"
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
// = arena + 0x8800;    // 0x011A7160, 0x1400 bytes
// = arena + 0x9C00;    // 0x011A8568, 0x2A300 bytes
// = arena + 0x34000; // 0x011D2870, 0xE10 bytes

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 x) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void F(void* p, unsigned o, float x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static const void* typeTable[8];
static unsigned char* const matrixArgument = arena + 0x3E00;
static unsigned char* Global(u32 va) {
    if (va >= 0x1230160 && va < 0x12301A8) return globals + 0x600 + (va - 0x1230160);
    if (va >= 0x11DC4E0 && va < 0x11DC4EC) return globals + 0x700 + (va - 0x11DC4E0);
    unsigned i = 0;
    for (const auto& v : ground_fixture::Values) { if (v.va == va) return globals + i * 4; ++i; }
    return nullptr;
}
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
static u32 genState;
static u32 Gen() { return Step(genState); }
static u32 GenFloat() {
    const u32 r = Gen();
    if (r % 16 == 0) return special[(r >> 4) % 16];
    return Bits((static_cast<int>(Gen() % 200001) - 100000) / 100000.0f * ((r & 32) ? 2.0f : 100.0f));
}
static float AsFloat(u32 x) { float f; std::memcpy(&f, &x, 4); return f; }
static void Fill4(float* out, unsigned n) { for (unsigned i = 0; i < n; ++i) { const u32 v = GenFloat(); std::memcpy(out + i, &v, 4); } }
static void Three(u32 id, const float* v) { Log(id, { G32(v, 0), G32(v, 4), G32(v, 8) }); }
static float* const velocity = reinterpret_cast<float*>(arena + 0x3F00);
static float* const speedResult = reinterpret_cast<float*>(arena + 0x3F40);
static u32 U32(const float& f) { return G32(&f); }

// ---- callees: context form (rebuild) and register form (original) ---------
#define X nullptr
#define THIS0(va) \
    static void c##va(void*, void* s) { Log(0x##va, { U(s) }); After(); } \
    static void __fastcall o##va(void* s, void*) { c##va(X, s); }
THIS0(9E14A0) THIS0(9DFED0) THIS0(959A20) THIS0(8A09E0)
static void cA4BCF0(void*, void* s, void* a) { Log(0xA4BCF0, { U(s), U(a) }); After(); }
static void __fastcall oA4BCF0(void* s, void*, void* a) { cA4BCF0(X, s, a); }
static void c5171A0(void*, void* s, const void* a) { Log(0x5171A0, { U(s), U(a) }); After(); }
static void __fastcall o5171A0(void* s, void*, const void* a) { c5171A0(X, s, a); }
static void c9E6580(void*, void* s, void* a) { Log(0x9E6580, { U(s), U(a), G32(a) }); After(); }
static void __fastcall o9E6580(void* s, void*, void* a) { c9E6580(X, s, a); }
static void c9E6550(void*, void* s, void* a) { Log(0x9E6550, { U(s), U(a), G32(a) }); After(); }
static void __fastcall o9E6550(void* s, void*, void* a) { c9E6550(X, s, a); }
static void c89C390(void*, void* s, u32 a, u32 b) { Log(0x89C390, { U(s), a, b }); After(); }
static void __fastcall o89C390(void* s, void*, u32 a, u32 b) { c89C390(X, s, a, b); }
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
static void c8A4D00(void*, void* s, float* matrix, u32 id) {
    Log(0x8A4D00, { U(s), id });
    Fill4(matrix, 16);
    After();
}
static void __fastcall o8A4D00(void* s, void*, float* matrix, u32 id) { c8A4D00(X, s, matrix, id); }
static void c8C60E0(void*, u32 a0, u32 a1, u32 a2, const float* first, const float* second, const float* third,
                    const float* fourth, u32 v, u32 a8, u32 a9, u32 width, u32 h0, u32 h1, u32 a13, u32 a14, u32 a15) {
    Log(0x8C60E0, { a0, a1, a2, v, a8, a9, width, h0, h1, a13, a14, a15 });
    for (const float* p : { first, second, third, fourth }) Vector(0x8C60E1, p);
    After();
}
static void __cdecl o8C60E0(u32 a0, u32 a1, u32 a2, const float* first, const float* second, const float* third,
                            const float* fourth, u32 v, u32 a8, u32 a9, u32 width, u32 h0, u32 h1, u32 a13, u32 a14,
                            u32 a15) {
    c8C60E0(X, a0, a1, a2, first, second, third, fourth, v, a8, a9, width, h0, h1, a13, a14, a15);
}
static void c89E930(void*, void* s, const float* v, u32 a, u32 b) { Log(0x89E930, { U(s), a, b }); Vector(0x89E931, v); After(); }
static void __fastcall o89E930(void* s, void*, const float* v, u32 a, u32 b) { c89E930(X, s, v, a, b); }
static void c401020(void*, void* buffer, u32 size, u32 count, const void* constructor) {
    Log(0x401020, { size, count, U(constructor) });
    std::memset(buffer, 0, size * count);
    After();
}
static void __stdcall o401020(void* buffer, u32 size, u32 count, const void* constructor) {
    c401020(X, buffer, size, count, constructor);
}
static u8 c8A13B0(void*, const float* position, float* minimum, float* maximum, float radius, float step, float length,
                  float* normal, u32* result) {
    Log(0x8A13B0, { U(position), U32(radius), U32(step), U32(length) });
    Fill4(minimum, 1);
    Fill4(maximum, 1);
    const u32 v = Next();
    if (v & 3) { Fill4(normal, 4); *result = Gen(); }
    After();
    return (v & 3) ? 1 : 0;
}
static u8 __cdecl o8A13B0(const float* position, float* minimum, float* maximum, float radius, float step, float length,
                          float* normal, u32* result) {
    return c8A13B0(X, position, minimum, maximum, radius, step, length, normal, result);
}
static const float* c69A800(void*) {
    Log(0x69A800, {});
    Fill4(velocity, 3);
    After();
    return velocity;
}
static const float* __cdecl o69A800() { return c69A800(X); }
static unsigned char* Provider() { return R(13); }
static void* c9E86F0(void*, void* s) { Log(0x9E86F0, { U(s) }); After(); return Provider(); }
static void* __fastcall o9E86F0(void* s, void*) { return c9E86F0(X, s); }
static void cA47C30(void*, void* s, float* v) { Log(0xA47C30, { U(s) }); Vector(0xA47C31, v); After(); }
static void __fastcall oA47C30(void* s, void*, float* v) { cA47C30(X, s, v); }
static void c534930(void*, void* segment, const float* first, const float* second) {
    Log(0x534930, {});
    Vector(0x534931, first);
    Vector(0x534932, second);
    Fill4(static_cast<float*>(segment), 8);
    After();
}
static void __fastcall o534930(void* s, void*, const float* first, const float* second) { c534930(X, s, first, second); }
static int Fill6(void* entries) {
    auto* bytes = static_cast<unsigned char*>(entries);
    for (unsigned i = 0; i < 16; ++i) {
        unsigned char* const e = bytes + i * 0x60;
        for (unsigned k = 0; k < 0x60; k += 4) W(e, k, GenFloat());
        W(e, 0, Gen() % 7);
        if (Gen() & 1) { // small values so that ties and order matter
            F(e, 0x18, static_cast<float>(Gen() % 5));
            F(e, 0x40, static_cast<float>(Gen() % 5));
        }
    }
    const u32 v = Gen();
    return v % 9 == 0 ? 16 : static_cast<int>(v % 7) - 1;
}
static int c6A6FC0(void*, void* world, const void* segment, void* entries, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    Log(0x6A6FC0, { U(world), a, b, c, d, e, f });
    for (unsigned i = 0; i < 8; ++i) Log(0x6A6FC1, { G32(segment, i * 4) });
    const int count = Fill6(entries);
    After();
    return count;
}
static int __fastcall o6A6FC0(void* world, void*, const void* segment, void* entries, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    return c6A6FC0(X, world, segment, entries, a, b, c, d, e, f);
}
static int c6A71C0(void*, void* world, const float* first, const float* second, float radius, void* entries, u32 a, u32 b,
                   u32 c, u32 d, u32 e, u32 f, u32 g) {
    Log(0x6A71C0, { U(world), U32(radius), a, b, c, d, e, f, g });
    Vector(0x6A71C1, first);
    Vector(0x6A71C2, second);
    const int count = Fill6(entries);
    After();
    return count;
}
static int __fastcall o6A71C0(void* world, void*, const float* first, const float* second, float radius, void* entries, u32 a,
                              u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    return c6A71C0(X, world, first, second, radius, entries, a, b, c, d, e, f, g);
}
static void* cA72220(void*, u32 handle) {
    Log(0xA72220, { handle });
    const u32 v = Next();
    After();
    if (!handle || v % 8 == 0) return nullptr;
    return R(8 + (handle & 3));
}
static void* __cdecl oA72220(u32 handle) { return cA72220(X, handle); }
static u8 c4E0460(void*, void* s) { Log(0x4E0460, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>(v & 1); }
static u8 __fastcall o4E0460(void* s, void*) { return c4E0460(X, s); }
static void* c426800(void*, void* s) { Log(0x426800, { U(s) }); const u32 v = Next(); After(); return (v & 3) ? R(12) : obj; }
static void* __fastcall o426800(void* s, void*) { return c426800(X, s); }
static void cAAE360(void*, void* s, u32 a, void* b, u32 c) { Log(0xAAE360, { U(s), a, U(b), c }); After(); }
static void __fastcall oAAE360(void* s, void*, u32 a, void* b, u32 c) { cAAE360(X, s, a, b, c); }

// ---- virtual stubs (same for both sides) ----------------------------------
static void __fastcall V10(void* s, void*, const void* a) { Log(0x1010, { U(s), U(a) }); After(); }
static void __fastcall VBC(void* s, void*) { Log(0x10BC, { U(s) }); After(); }
static void __fastcall M08(void* s, void*) { Log(0x1008, { U(s) }); After(); }
static u8 __fastcall M18(void* s, void*) { Log(0x1018, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>(v % 4 == 0); }
static u8 __fastcall M20(void* s, void*) { Log(0x1020, { U(s) }); const u32 v = Next(); After(); return static_cast<u8>(v % 4 != 0); }
static float __fastcall Real38(void* s, void*) { Log(0x1038, { U(s) }); const u32 v = GenFloat(); After(); return AsFloat(v); }
static float __fastcall Real24(void* s, void*) { Log(0x1024, { U(s) }); const u32 v = GenFloat(); After(); return AsFloat(v); }
static const float* __fastcall VEC(void* s, void*, const float* v) {
    Log(0x10EC, { U(s) });
    Vector(0x10ED, v);
    Fill4(speedResult, 4);
    After();
    return speedResult;
}

static const std::pair<u32, void*> originals[] = {
#define T(va) { 0x##va, reinterpret_cast<void*>(o##va) }
    T(401020), T(426800), T(4E0460), T(5171A0), T(534930), T(688F70), T(69A800), T(6A3960), T(6A4470), T(6A6FC0),
    T(6A71C0), T(89C390), T(89E930), T(8A09E0), T(8A13B0), T(8A4D00), T(8C60E0), T(959A20), T(9DFED0), T(9E14A0),
    T(9E6550), T(9E6580), T(9E86F0), T(A47C30), T(A4BCF0), T(A72220), T(AAE360),
#undef T
};
static std::vector<unsigned char*> code;
static unsigned char* Code(u32 va) {
    unsigned i = 0;
    for (const auto& b : ground_fixture::Bodies) { if (b.va == va) return code[i]; ++i; }
    return nullptr;
}
template <class T> static const T* G(u32 va) { return reinterpret_cast<const T*>(Global(va)); }

static Deps MakeDeps() {
    Deps d = {};
    d.table015F73B0 = typeTable;
    d.g01666880 = reinterpret_cast<u32*>(Global(0x1666880));
    d.g00D5A154 = nullptr;
    d.g00D50398 = G<float>(0xd50398); d.g011DC4E0 = G<float>(0x11dc4e0); d.g011DDE7C = G<float>(0x11dde7c);
    d.g00DECD60 = G<float>(0xdecd60);
    d.g015BFF22 = G<u8>(0x15bff22); d.g00F22034 = G<u8>(0xf22034); d.g00F36DF8 = G<u8>(0xf36df8);
    d.g0122F8BD = G<u8>(0x122f8bd); d.g0122F888 = G<float>(0x122f888); d.g0122E204 = G<float>(0x122e204);
    d.g0122E200 = G<float>(0x122e200); d.g00DAFA18 = G<float>(0xdafa18); d.g00EBE0D8 = G<float>(0xebe0d8);
    d.g00EBE344 = G<float>(0xebe344); d.g00EBE4C0 = G<float>(0xebe4c0); d.g00DCE034 = G<float>(0xdce034);
    d.g00EBDFA4 = G<float>(0xebdfa4); d.g00F22024 = G<float>(0xf22024); d.g00F22028 = G<float>(0xf22028);
    d.g00F2202C = G<float>(0xf2202c); d.g00F22030 = G<float>(0xf22030); d.g00F22284 = G<u32>(0xf22284);
    d.address01230160 = reinterpret_cast<u32*>(Global(0x1230160));
    d.g00EBDED4 = G<float>(0xebded4); d.g00EBE35C = G<float>(0xebe35c); d.g00EBE00C = G<float>(0xebe00c);
    d.g00F21EDC = G<u32>(0xf21edc); d.g0122F8C4 = G<u32>(0x122f8c4); d.g00DCEA38 = G<float>(0xdcea38);
    d.g00DCB2A4 = G<float>(0xdcb2a4); d.g00DCC5FC = G<float>(0xdcc5fc); d.g00D57060 = G<float>(0xd57060);
    d.g00F21EE0 = G<float>(0xf21ee0); d.g00F21ED4 = G<float>(0xf21ed4); d.g00D69824 = G<float>(0xd69824);
    d.g00F21ECC = G<float>(0xf21ecc); d.g00F21ED0 = G<float>(0xf21ed0); d.g00EBE65C = G<float>(0xebe65c);
    d.g00F21D2C = G<float>(0xf21d2c);
    d.address00425360 = reinterpret_cast<const void*>(0x425360);
    d.call009E14A0 = c9E14A0; d.call009DFED0 = c9DFED0; d.call00A4BCF0 = cA4BCF0; d.call005171A0 = c5171A0;
    d.call00959A20 = c959A20; d.call0089C390 = c89C390; d.call00688F70 = c688F70; d.call006A3960 = c6A3960;
    d.call006A4470 = c6A4470; d.call008A4D00 = c8A4D00; d.call008C60E0 = c8C60E0; d.call0089E930 = c89E930;
    d.call008A09E0 = c8A09E0; d.call009E6580 = c9E6580; d.call00401020 = c401020; d.call008A13B0 = c8A13B0;
    d.call0069A800 = c69A800; d.call009E86F0 = c9E86F0; d.call00A47C30 = cA47C30; d.call00534930 = c534930;
    d.call006A6FC0 = c6A6FC0; d.call006A71C0 = c6A71C0; d.call00A72220 = cA72220; d.call004E0460 = c4E0460;
    d.call00426800 = c426800; d.call00AAE360 = cAAE360; d.call009E6550 = c9E6550;
    return d;
}

// ---- execution and comparison ---------------------------------------------
static u32 vtable[128], vehicleTable[64], memberTable[8], askTable[16], partTable[32], providerTable[16];
static void Floats(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) W(at, i * 4, Pattern()); }
static void Fill(u32 s) {
    rngState = 0x9E3779B9u ^ (s * 2654435761u + 1); if (!rngState) rngState = 1;
    for (unsigned i = 0; i < 0x4000; ++i) arena[i] = static_cast<unsigned char>(i * 37 + s * 19 + (i >> 8));
    std::memset(arena + 0x4000, 0, ArenaSize - 0x4000);
    for (const auto& v : ground_fixture::Values) W(Global(v.va), 0, v.bits);
    trace.clear(); changes.clear(); callIndex = 0;
    for (unsigned i = 0; i < 16; ++i) returns[i] = Random();
    std::memset(vtable, 0, sizeof vtable);
    vtable[0xEC / 4] = U(VEC);
    vehicleTable[0x10 / 4] = U(V10); vehicleTable[0xBC / 4] = U(VBC);
    memberTable[8 / 4] = U(M08);
    askTable[0x18 / 4] = U(M18); askTable[0x20 / 4] = U(M20);
    partTable[0x38 / 4] = U(Real38);
    providerTable[0x24 / 4] = U(Real24);
    W(obj, 0, U(vtable));
    W(Global(0x1666880), 0, U(R(0)));
    mutationState = Random() | 1;
    genState = Random() | 1;
    mutate = Pick(3) == 0;
}
static void Perturb(std::initializer_list<u32> addresses) {
    if (Pick(4)) return;
    for (u32 va : addresses) if (Pick(4) == 0) W(Global(va), 0, Pattern());
}

static u32 NaNBits(u32 r) { return (r & 1) ? (0x7F800001u | (r & 0x80400000u)) : AnyFloat(r >> 1); }
static void SetupEffects() {
    W(obj, 0x2E, (Random() & 0xFFFF0000u) | Pick(8));
    for (unsigned i = 0; i < 8; ++i) typeTable[i] = R(8 + (i & 1));
    R(8)[0x8C] = static_cast<u8>(Pick(3) ? 1 : 0); R(9)[0x8C] = 0;
    W(Global(0xf22034), 0, Pick(3));
    W(Global(0x15bff22), 0, Pick(2));
    W(obj, 0x34, U(R(2)));
    const u32 vehicle = Pick(5) ? U(R(3)) : 0;
    W(obj, 0x7C4, vehicle);
    W(R(3), 0, U(vehicleTable));
    W(R(3), 8, Pick(8) ? Pick(16) : 0xFFFF);
    W(R(3), 4, U(R(10)));
    W(R(10), 0xC, U(R(11)));
    W(R(11), 8, Pattern());
    W(R(0), 0x26, Pick(3) ? 16 : Pick(16));
    W(R(0), 0x70, U(nodes));
    for (unsigned i = 0; i < 16; ++i) W(nodes, i * 8 + 4, Random() & (Pick(2) ? ~3u : ~0u));
    W(obj, 0x20, U(R(6)));
    W(obj, 0xBC0, U(memberTable));
    W(obj, 0xF4, Random());
    W(obj, 0x7C8, Pick(2) ? 1 : Pick(4));
    W(obj, 0x29C, Random());
    // Position and range so that the strength covers both clamps.
    float origin[3];
    for (unsigned k = 0; k < 3; ++k) {
        origin[k] = Real(100.0f);
        F(Global(0x11dc4e0 + k * 4), 0, origin[k]);
        F(R(6), 0x30 + k * 4, origin[k] + Real(40.0f));
    }
    F(Global(0x122e204), 0, 10.0f + Real(9.0f));
    F(Global(0x122f888), 0, 40.0f + Real(20.0f));
    F(Global(0x122e200), 0, Real(3.0f));
    F(Global(0x12301a4), 0, Pick(2) ? 0.0f : Real(2.0f));
    W(Global(0x12301a0), 0, Pick(2) ? 0 : Pick(32));
    for (u32 va = 0x1230160; va < 0x123019c; va += 4) W(Global(va), 0, Pattern());
    Perturb({ 0x122e204, 0x122f888, 0x122e200, 0x12301a4, 0x11dc4e0, 0xdafa18, 0xebe0d8, 0xebe344, 0xebe4c0, 0xdce034,
              0xebdfa4, 0xf22024, 0xf22028, 0xf2202c, 0xf22030, 0xf22284, 0xd50398 });
    if (Pick(8) == 0) Floats(R(6) + 0x30, 3);
    Watch(obj + 0x7C4, 4, [](u32) { return U(R(3)); });
    Watch(obj + 0x29C, 4, AnyBits);
    Watch(obj + 0x7C8, 4, [](u32 r) { return (r & 1) ? 1u : r; });
    Watch(obj + 0x20, 4, [](u32) { return U(R(6)); });
    Watch(R(3) + 8, 2, [](u32 r) { return (r & 1) ? 0xFFFFu : (r >> 1) % 16; });
    Watch(R(11) + 8, 4, AnyFloat);
    Watch(obj + 0xF4, 1, AnyBits);
    for (u32 va : { 0xf22024u, 0xf22028u, 0xf2202cu, 0xf22030u, 0xf22284u }) Watch(Global(va), 4, NaNBits);
}
static void SetupGround() {
    Floats(matrixArgument, 16);
    if (Pick(2)) for (unsigned i = 12; i < 16; ++i) F(matrixArgument, i * 4, Real(100.0f));
    W(obj, 0x29C, Random() & (Pick(10) ? ~0x20000000u : ~0u));
    W(Global(0xf36df8), 0, Pick(4) == 0);
    W(obj, 0x38, U(R(1)));
    W(R(1), 8, Pick(8) ? Pick(16) : 0xFFFF);
    W(R(1), 4, U(R(2)));
    W(R(2), 0, U(partTable));
    W(obj, 0x7C4, Pick(4) ? U(R(3)) : U(R(1)));
    W(obj, 0x26C, Random());
    F(obj, 0xB20, Real(4.0f));
    F(matrixArgument, 0x38, Real(4.0f));
    if (Pick(6) == 0) W(obj, 0xB20, Pattern());
    obj[0xD00] = static_cast<u8>(Pick(4) == 0);
    obj[0x298] = static_cast<u8>(Pick(4) ? Pick(256) : 0);
    W(obj, 0x20, U(R(6)));
    Floats(R(6) + 0x30, 3);
    W(obj, 0xAD8, Pattern());
    W(obj, 0xA90, U(R(4)));
    W(R(4), 0, U(askTable));
    W(R(4), 0x50, Random() & (Pick(5) ? ~0x40u : ~0u));
    W(Global(0xf21edc), 0, Pick(2));
    W(Global(0x122f8c4), 0, Pick(10) == 0);
    W(Global(0x122f8bd), 0, Pick(3) == 0);
    W(obj, 0xAC0, Pick(2) ? U(R(5)) : 0);
    W(obj, 0x6C, Pick(2) ? U(R(7)) : 0);
    R(7)[0xE] = static_cast<u8>(Pick(2));
    W(obj, 0x7C8, Pick(6) ? (Pick(4) ? Pick(4) : 4) : Random());
    obj[0x24] = static_cast<u8>(Random() | (Pick(3) ? 1 : 0));
    F(Global(0x11dde7c), 0, Real(1.0f));
    for (unsigned i = 8; i < 12; ++i) R(i)[0x24] = static_cast<u8>(Random() | (Pick(3) ? 1 : 0));
    W(R(13), 0, U(providerTable));
    Perturb({ 0xd50398, 0xd57060, 0xd69824, 0xdcb2a4, 0xdcc5fc, 0xdce034, 0xdcea38, 0xdecd60, 0xebded4, 0xebe00c, 0xebe35c,
              0xebe65c, 0xf21d2c, 0xf21ecc, 0xf21ed0, 0xf21ed4, 0xf21ee0, 0x11dde7c });
    if (Pick(8) == 0) for (unsigned i = 12; i < 16; ++i) W(matrixArgument, i * 4, NaNBits(Random()));
    Watch(obj + 0x26C, 4, AnyBits);
    Watch(obj + 0x298, 1, AnyBits);
    Watch(obj + 0xAD8, 4, AnyFloat);
    Watch(obj + 0x38, 4, [](u32) { return U(R(1)); });
    Watch(obj + 0x7C4, 4, [](u32 r) { return (r & 1) ? U(R(1)) : U(R(3)); });
    Watch(obj + 0xAC0, 4, [](u32 r) { return (r & 1) ? U(R(5)) : 0u; });
    Watch(obj + 0xD00, 1, [](u32 r) { return r & 1; });
    Watch(obj + 0x29C, 4, AnyBits);
    Watch(obj + 0x14C, 4, AnyBits);
    Watch(matrixArgument + 0x38, 4, AnyFloat);
    for (u32 va : { 0xd50398u, 0xd57060u, 0xd69824u, 0xdcea38u, 0xdecd60u, 0xebded4u, 0xebe65cu, 0xf21ed4u, 0xf21eccu, 0xf21ed0u })
        Watch(Global(va), 4, NaNBits);
}

struct Outcome {
    std::vector<unsigned char> memory;
    std::vector<u32> log;
    unsigned short status = 0;
    unsigned mxcsr = 0;
    bool operator==(const Outcome& o) const {
        return memory == o.memory && log == o.log && status == o.status && mxcsr == o.mxcsr;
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
static unsigned long long comparisons, failures, calls;
static std::vector<std::pair<std::string, unsigned long long>> counts;
static const char* running;
static unsigned runningScenario, runningSide;
static unsigned char* codeBase;
static LONG WINAPI Fault(EXCEPTION_POINTERS* info) {
    const auto at = static_cast<const unsigned char*>(info->ExceptionRecord->ExceptionAddress);
    std::printf("FAULT %s scenario=%u side=%s code=%08lx originalOffset=%d access=%08lx\n", running, runningScenario,
        runningSide ? "rebuilt" : "original", info->ExceptionRecord->ExceptionCode, static_cast<int>(at - codeBase),
        static_cast<unsigned long>(info->ExceptionRecord->ExceptionInformation[1]));
    std::fflush(stdout);
    ExitProcess(6);
}
static std::vector<u32> seen;
template <class Setup, class Original, class Rebuilt>
static void Run(const char* name, u32 va, unsigned scenarios, Setup setup, Original original, Rebuilt rebuilt) {
    counts.push_back({ name, 0 });
    const unsigned precisions[] = { 0, 0x200, 0x300 };
    for (unsigned s = 0; s < scenarios; ++s) {
        for (unsigned variant = 0; variant < 3; ++variant) {
            const unsigned e = (s % 48 + variant * 17) % 48, rc = e & 3, pc = (e >> 2) % 3, dz = (e >> 4) & 3;
            control = static_cast<unsigned short>(0x7F | precisions[pc] | (rc << 10));
            mxcsr = 0x1F80 | (rc << 13) | ((dz & 1) ? 0x40 : 0) | ((dz & 2) ? 0x8000 : 0);
            Outcome a, b;
            running = name; runningScenario = s; runningSide = 0; rebuiltSide = false;
            Fill(s); setup(); Begin(); original(Code(va)); End(a);
            runningSide = 1; rebuiltSide = true;
            Fill(s); setup(); Begin(); rebuilt(); End(b);
            ++comparisons; ++counts.back().second;
            calls += a.log.size();
            if (!(a == b) && ++failures < 12) {
                size_t i = 0; while (i < a.log.size() && i < b.log.size() && a.log[i] == b.log[i]) ++i;
                size_t m = 0; while (m < ArenaSize && a.memory[m] == b.memory[m]) ++m;
                std::printf("FAIL %s s=%u cw=%04x csr=%04x log=%zu/%zu at %zu (%08x/%08x, prev %08x %08x) mem@%zx %08x/%08x sw=%04x/%04x csr=%04x/%04x\n",
                    name, s, control, mxcsr, a.log.size(), b.log.size(), i, i < a.log.size() ? a.log[i] : 0,
                    i < b.log.size() ? b.log[i] : 0, i > 1 ? a.log[i - 2] : 0, i ? a.log[i - 1] : 0, m,
                    m < ArenaSize ? G32(&a.memory[m & ~3]) : 0, m < ArenaSize ? G32(&b.memory[m & ~3]) : 0, a.status, b.status,
                    a.mxcsr, b.mxcsr);
            }
        }
    }
}
static Deps deps;

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : ground_fixture::Bodies) {
        std::memcpy(memory + used, b.bytes, b.size);
        code.push_back(memory + used);
        used += (b.size + 31) & ~15u;
    }
    unsigned i = 0;
    for (const auto& b : ground_fixture::Bodies) {
        unsigned char* at = code[i++];
        for (const auto& p : ground_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = nullptr;
                for (const auto& t : originals)
                    if (t.first == p.target) target = t.second;
                if (!target) { std::printf("missing stub %08x\n", p.target); return 3; }
                const u32 displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : ground_fixture::Absolutes)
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

    Run("S51", 0x8a8340, 32768, SetupEffects,
        [](const void* c) { reinterpret_cast<void(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [] { CPed::UpdateEffectsSlot51(obj, deps); });
    Run("S58", 0x8a15e0, 65536, SetupGround,
        [](const void* c) { reinterpret_cast<void(__thiscall*)(void*, const void*)>(const_cast<void*>(c))(obj, matrixArgument); },
        [] { CPed::UpdateGroundSlot58(obj, reinterpret_cast<const float*>(matrixArgument), deps); });

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    std::printf("undefined bytes checked=%llu defects=%llu\n", undefinedChecks, undefinedDefects);
    if (failures || undefinedDefects) { std::printf("FAILED comparisons=%llu failures=%llu\n", comparisons, failures); return 1; }
    std::printf("PASS comparisons=%llu bodies=%u failures=0\n", comparisons, static_cast<unsigned>(counts.size()));
    std::printf("trace words=%llu\n", calls);
    return 0;
}
