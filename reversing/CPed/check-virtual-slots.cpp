// Isolated bank: complete original bodies of CPed vtable slots (also inherited by
// CPlayerPed) against CPed.cpp. External callees are deterministic stubs that log
// their arguments and, on request, change the objects so that re-reads are observed.
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "game/Peds/CPed.h"
#include "slot-fixture.h"

using reiv::game::CPed;
using Deps = reiv::game::PedSlotDependencies;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

// One arena holds every synthetic object and global, so snapshots cover all of them.
static unsigned char arena[0x6000];
static unsigned char* const obj = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2800 + i * 0x400; }
static unsigned char* const globals = arena + 0x5400;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 x) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void H(void* p, unsigned o, std::uint16_t x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 2); }

static const u32 globalAddresses[] = { 0x165d2e4, 0x1639450, 0x1666884, 0x1666880, 0xf36dfc, 0xd5a154, 0x10c7cd0,
    0x10d0170, 0x10e1984, 0xe3447c, 0xf0e4a0, 0xdecd60, 0x16b775c, 0x1706e98, 0xd529c4 };
static unsigned char* Global(u32 va) {
    for (unsigned i = 0; i < 15; ++i)
        if (globalAddresses[i] == va) return globals + i * 16;
    return nullptr;
}
static const void* typeStorage[8];
// Biased so that negative signed indices stay inside the array.
static const void** const typeTable = typeStorage + 4;

// ---- per-run state --------------------------------------------------------
static u32 seed, rngState, mutation, callIndex;
static std::vector<u32> trace;
static u32 Random() { rngState ^= rngState << 13; rngState ^= rngState >> 17; rngState ^= rngState << 5; return rngState; }
static u32 Pick(u32 n) { return Random() % n; }
template <class T, unsigned N> static T Any(const T (&values)[N]) { return values[Pick(N)]; }
static const u32 patterns[] = {
    0, 0x80000000, 0x3F800000, 0xBF800000, 0x40400000, 0x40800000, 0x40A00000, 0x41C80000, 0x41C80001, 0xC1C80000,
    0x7F800000, 0xFF800000, 0x7FC00001, 0xFFC12345, 0x7F800001, 0xFF800001, 1, 0x80000001, 0x007FFFFF, 0x00800000,
    0x7F7FFFFF, 0x3EAAAAAB
};
static u32 Pattern() { return Pick(4) ? Any(patterns) : Random(); }
static void Floats(unsigned char* at, unsigned count) { for (unsigned i = 0; i < count; ++i) W(at, i * 4, Pattern()); }
// Values returned by the stubs, fixed by the scenario and the call order.
static u32 returns[64];
static u32 Next() { return returns[callIndex++ & 63]; }
// Test-specific side effect of a stub, keyed by the callee VA or virtual offset.
static void (*onCall)(u32 id);
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
static void After(u32 id) { if (onCall) onCall(id); }
static bool InArena(const void* p) { return p >= arena && p < arena + sizeof arena; }
// Contents of a pointer argument; the address only when it is not a stack local.
static void LogVector(u32 id, const void* self, const void* vector, u32 extra) {
    Log(id, { U(self), InArena(vector) ? U(vector) : 0xFFFFFFFFu, G32(vector), G32(vector, 4), G32(vector, 8), extra });
}
static void LogMatrix(u32 id, const void* self, const void* matrix, u32 a, u32 b) {
    Log(id, { U(self), a, b });
    // The fourth component of each row is undefined stack residue in the original.
    for (unsigned i = 0; i < 16; ++i)
        if (i % 4 != 3) trace.push_back(G32(matrix, i * 4));
}

// ---- virtual stubs (same for both sides) ----------------------------------
#define VIRTUAL0(name, id) static u32 __fastcall name(void* s, void*) { Log(id, { U(s) }); const u32 v = Next(); After(id); return v; }
#define VIRTUAL1(name, id) static u32 __fastcall name(void* s, void*, u32 a) { Log(id, { U(s), a }); const u32 v = Next(); After(id); return v; }
VIRTUAL0(V4, 0x1004) VIRTUAL0(VC, 0x100C) VIRTUAL0(V28, 0x1028) VIRTUAL0(VA0, 0x10A0) VIRTUAL0(VA4, 0x10A4)
VIRTUAL0(VCC, 0x10CC) VIRTUAL0(VD0, 0x10D0) VIRTUAL0(VE0, 0x10E0) VIRTUAL0(V11C, 0x111C) VIRTUAL0(Member4, 0x2004)
VIRTUAL1(V38, 0x1038) VIRTUAL1(VB4, 0x10B4) VIRTUAL1(ModelC, 0x300C)
static u32 __fastcall VB8(void* s, void*, u32 a, u32 b, u32 c, u32 d) { Log(0x10B8, { U(s), a, b, c, d }); After(0x10B8); return Next(); }
static u32 __fastcall Set4(void* s, void*, const void* v, u32 a) { LogVector(0x4004, s, v, a); After(0x4004); return Next(); }

// ---- callees: context form (rebuild) and register form (original) ---------
#define X nullptr
static std::uint32_t c8A33F0(void*, void* s, u32 a, u32 b) { Log(0x8A33F0, { U(s), a, b }); return Next(); }
static u32 __fastcall o8A33F0(void* s, void*, u32 a, u32 b) { return c8A33F0(X, s, a, b); }
static u8 c9E7CF0(void*, void* s) { Log(0x9E7CF0, { U(s) }); After(0x9E7CF0); return static_cast<u8>(Next() & 1); }
static u8 __fastcall o9E7CF0(void* s, void*) { return c9E7CF0(X, s); }
static void c9E3110(void*, void* s, void* a, void* b) { Log(0x9E3110, { U(s), U(a), U(b) }); After(0x9E3110); }
static void __cdecl o9E3110(void* s, void* a, void* b) { c9E3110(X, s, a, b); }
static void c8DB8B0(void*, void* s, void* a, void* b) { Log(0x8DB8B0, { U(s), U(a), U(b) }); }
static void __cdecl o8DB8B0(void* s, void* a, void* b) { c8DB8B0(X, s, a, b); }

#define THIS0U(va) \
    static u32 c##va(void*, void* s) { Log(0x##va, { U(s) }); const u32 v = Next(); After(0x##va); return v; } \
    static u32 __fastcall o##va(void* s, void*) { return c##va(X, s); }
#define THIS0V(va) \
    static void c##va(void*, void* s) { Log(0x##va, { U(s) }); After(0x##va); } \
    static void __fastcall o##va(void* s, void*) { c##va(X, s); }
#define THIS0B(va) \
    static u8 c##va(void*, void* s) { Log(0x##va, { U(s) }); const u32 v = Next(); After(0x##va); return static_cast<u8>(v & 1); } \
    static u8 __fastcall o##va(void* s, void*) { return c##va(X, s); }
#define THIS1V(va, T) \
    static void c##va(void*, void* s, T a) { Log(0x##va, { U(s), (u32)a }); After(0x##va); } \
    static void __fastcall o##va(void* s, void*, T a) { c##va(X, s, a); }
#define THIS1U(va, T) \
    static u32 c##va(void*, void* s, T a) { Log(0x##va, { U(s), (u32)a }); const u32 v = Next(); After(0x##va); return v; } \
    static u32 __fastcall o##va(void* s, void*, T a) { return c##va(X, s, a); }

THIS0U(9E6A80) THIS0V(AA7D70) THIS1V(AA7E00, u32) THIS0U(AA7DA0) THIS1U(89D8F0, u32) THIS1V(8A4730, u32)
THIS1V(A4A320, u32) THIS0U(A486E0) THIS0U(8A08A0) THIS1U(A41600, void*) THIS1V(89E0E0, void*) THIS1V(9E6580, void*)
THIS1V(69C760, u32) THIS1V(69AE50, u32) THIS1V(89C2C0, u32) THIS1V(A48770, u32) THIS0B(89C890) THIS0B(9C3090)
THIS0B(9C2680) THIS0V(952250) THIS0U(9DFF40) THIS1V(A66860, void*) THIS1V(9E6A10, void*) THIS1V(53BDA0, void*)
THIS1V(9EBE30, void*) THIS1V(CBA1F0, void*) THIS0U(9EA680) THIS1V(C79660, void*) THIS1V(A47AE0, u32)
THIS0V(A4AF20)

static void c686AD0(void*, void* s, u32 a, u32 b) { Log(0x686AD0, { U(s), a, b }); }
static void __fastcall o686AD0(void* s, void*, u32 a, u32 b) { c686AD0(X, s, a, b); }
static u32 c8A6910(void*, void* s, u32 a, u32 b, u32 c) { Log(0x8A6910, { U(s), a, b, c }); return Next(); }
static u32 __fastcall o8A6910(void* s, void*, u32 a, u32 b, u32 c) { return c8A6910(X, s, a, b, c); }
static void* cA4C560(void*, void* s, u32 a) { Log(0xA4C560, { U(s), a }); const u32 v = Next(); After(0xA4C560); return (v & 3) ? R(v & 1) : nullptr; }
static void* __fastcall oA4C560(void* s, void*, u32 a) { return cA4C560(X, s, a); }
static u32 cA40220(void*, void* s, void* a, std::int32_t b) { Log(0xA40220, { U(s), U(a), static_cast<u32>(b) }); return Next(); }
static u32 __fastcall oA40220(void* s, void*, void* a, std::int32_t b) { return cA40220(X, s, a, b); }
static u32 c7D6880(void*, void* s, void* out, const void* in) { Log(0x7D6880, { U(s), U(out), U(in) }); After(0x7D6880); return Next(); }
static u32 __fastcall o7D6880(void* s, void*, void* out, const void* in) { return c7D6880(X, s, out, in); }
static u32 c9E8390(void*, void* s, void* out) { Log(0x9E8390, { U(s), U(out) }); return Next(); }
static u32 __fastcall o9E8390(void* s, void*, void* out) { return c9E8390(X, s, out); }
static float c9E8490(void*, void* s, void* out) { Log(0x9E8490, { U(s), U(out) }); return *reinterpret_cast<const float*>(R(6)); }
static float __fastcall o9E8490(void* s, void*, void* out) { return c9E8490(X, s, out); }
static void c98AA80(void*, u32 value, u32* result) { Log(0x98AA80, { value, *result }); const u32 v = Next(); if (v & 1) *result = v; }
static void __cdecl o98AA80(u32 value, u32* result) { c98AA80(X, value, result); }
static void c5171A0(void*, void* s, const void* m) { Log(0x5171A0, { U(s), U(m) }); After(0x5171A0); }
static void __fastcall o5171A0(void* s, void*, const void* m) { c5171A0(X, s, m); }
static void c5D35A0(void*, void* s, const void* m) { Log(0x5D35A0, { U(s), U(m) }); After(0x5D35A0); }
static void __fastcall o5D35A0(void* s, void*, const void* m) { c5D35A0(X, s, m); }
static void c699F90(void*, void* s, u32 a, u32 b, u32 c) { Log(0x699F90, { U(s), a, b, c }); }
static void __fastcall o699F90(void* s, void*, u32 a, u32 b, u32 c) { c699F90(X, s, a, b, c); }
static void c69A240(void*, void* s, u32 a, u32 b) { Log(0x69A240, { U(s), a, b }); }
static void __fastcall o69A240(void* s, void*, u32 a, u32 b) { c69A240(X, s, a, b); }
static void c9E7140(void*, void* s, u32* a, std::int32_t* n, std::int32_t limit, u32 extra) {
    Log(0x9E7140, { U(s), U(a), U(n), static_cast<u32>(limit), extra }); After(0x9E7140);
}
static void __fastcall o9E7140(void* s, void*, u32* a, std::int32_t* n, std::int32_t limit, u32 extra) { c9E7140(X, s, a, n, limit, extra); }
static void cA48A40(void*, void* s, u32 a, u32 b) { Log(0xA48A40, { U(s), a, b }); After(0xA48A40); }
static void __fastcall oA48A40(void* s, void*, u32 a, u32 b) { cA48A40(X, s, a, b); }
static u32 cA4B8D0(void*, u32 a, u32 b) { Log(0xA4B8D0, { a, b }); return Next(); }
static u32 __cdecl oA4B8D0(u32 a, u32 b) { return cA4B8D0(X, a, b); }
static const void* c4D9100(void*, void* s, u32 a) { Log(0x4D9100, { U(s), a }); After(0x4D9100); return R(5); }
static const void* __fastcall o4D9100(void* s, void*, u32 a) { return c4D9100(X, s, a); }
static u8 c444370(void*) { Log(0x444370, {}); return static_cast<u8>(Next() & 1); }
static u8 __cdecl o444370() { return c444370(X); }
static void c9E8280(void*, void* s, void* out) { Log(0x9E8280, { U(s), U(out) }); W(out, 0, Next()); }
static void __fastcall o9E8280(void* s, void*, void* out) { c9E8280(X, s, out); }
static void* c59A640(void*, void* s, u32 a) { Log(0x59A640, { U(s), a }); const u32 v = Next(); After(0x59A640); return (v & 1) ? R(5) : nullptr; }
static void* __fastcall o59A640(void* s, void*, u32 a) { return c59A640(X, s, a); }
static u8 c89BA00(void*, void* m, float value) {
    u32 bits; std::memcpy(&bits, &value, 4);
    LogMatrix(0x89BA00, nullptr, m, bits, 0);
    const u32 v = Next();
    if (v & 2) W(m, 0, v);
    return static_cast<u8>(v & 1);
}
static u8 __fastcall o89BA00(void* m, void*, float value) { return c89BA00(X, m, value); }
static u32 c9EAF60(void*, void* s, void* m, u32 a, u32 b) { LogMatrix(0x9EAF60, s, m, a, b); const u32 v = Next(); After(0x9EAF60); return v; }
static u32 __fastcall o9EAF60(void* s, void*, void* m, u32 a, u32 b) { return c9EAF60(X, s, m, a, b); }
static void c89E6B0(void*, void* m) { LogMatrix(0x89E6B0, nullptr, m, 0, 0); }
static void __fastcall o89E6B0(void* m, void*) { c89E6B0(X, m); }
static void* c9E7080(void*, void* s) {
    Log(0x9E7080, { U(s) });
    const u32 v = Next();
    After(0x9E7080);
    // Scenarios decide whether the first lookup fails; later ones must succeed
    // because the original dereferences them.
    if (callIndex == 1 && (returns[63] & 1)) return nullptr;
    return R((v & 1) ? 3 : 4);
}
static void* __fastcall o9E7080(void* s, void*) { return c9E7080(X, s); }
static u32 c8AAC50(void*, void* s) { Log(0x8AAC50, { U(s) }); return Next(); }
static u32 cA476B0(void*, void* s) { Log(0xA476B0, { U(s) }); return Next(); }
static const void* c9E6AF0(void*, void* s) { Log(0x9E6AF0, { U(s) }); return R(1); }
static const void* c9E6B00(void*, void* s) { Log(0x9E6B00, { U(s) }); return R(2); }

static const std::pair<u32, void*> originals[] = {
#define T(va) { 0x##va, reinterpret_cast<void*>(o##va) }
    T(8A33F0), T(9E7CF0), T(9E3110), T(8DB8B0), T(9E6A80), T(AA7D70), T(AA7E00), T(AA7DA0), T(89D8F0), T(8A4730),
    T(A4A320), T(686AD0), T(8A6910), T(A486E0), T(8A08A0), T(A4C560), T(A40220), T(A41600), T(7D6880), T(9E8390),
    T(9E8490), T(98AA80), T(89E0E0), T(9E6580), T(5171A0), T(9E7080), T(69C760), T(5D35A0), T(69AE50), T(699F90),
    T(69A240), T(9E7140), T(A48A40), T(89C2C0), T(A48770), T(89C890), T(A4B8D0), T(4D9100), T(444370), T(A66860),
    T(9C3090), T(9C2680), T(952250), T(9DFF40), T(9E8280), T(9E6A10), T(53BDA0), T(9EBE30), T(59A640), T(CBA1F0),
    T(C79660), T(9EA680), T(89BA00), T(9EAF60), T(A47AE0),
    { 0x89E6B0, reinterpret_cast<void*>(o89E6B0) },
#undef T
};
static void* Target(u32 va) {
    for (const auto& t : originals)
        if (t.first == va) return t.second;
    return nullptr;
}

static Deps MakeDeps() {
    Deps d = {};
    d.table015F73B0 = typeTable;
    d.g0165D2E4 = reinterpret_cast<u32*>(Global(0x165d2e4));
    d.g01639450 = reinterpret_cast<u32*>(Global(0x1639450));
    d.g01666884 = reinterpret_cast<u32*>(Global(0x1666884));
    d.g01666880 = reinterpret_cast<u32*>(Global(0x1666880));
    d.g00F36DFC = reinterpret_cast<u32*>(Global(0xf36dfc));
    d.g00D5A154 = reinterpret_cast<float*>(Global(0xd5a154));
    d.g010C7CD0 = Global(0x10c7cd0);
    d.g010D0170 = reinterpret_cast<u32*>(Global(0x10d0170));
    d.g010E1984 = reinterpret_cast<u32*>(Global(0x10e1984));
    d.g00E3447C = reinterpret_cast<u32*>(Global(0xe3447c));
    d.g00F0E4A0 = reinterpret_cast<u32*>(Global(0xf0e4a0));
    d.g00DECD60 = reinterpret_cast<float*>(Global(0xdecd60));
    d.g016B775C = reinterpret_cast<u32*>(Global(0x16b775c));
    d.g01706E98 = reinterpret_cast<u32*>(Global(0x1706e98));
    d.g00D529C4 = reinterpret_cast<float*>(Global(0xd529c4));
    d.call00A4AF20 = cA4AF20; d.call009E7080 = c9E7080; d.call008AAC50 = c8AAC50; d.call00A476B0 = cA476B0;
    d.call009E6AF0 = c9E6AF0; d.call009E6B00 = c9E6B00; d.call008A33F0 = c8A33F0; d.call009E7CF0 = c9E7CF0;
    d.call009E3110 = c9E3110; d.call008DB8B0 = c8DB8B0; d.call009E6A80 = c9E6A80; d.call00AA7D70 = cAA7D70;
    d.call00AA7E00 = cAA7E00; d.call00AA7DA0 = cAA7DA0; d.call0089D8F0 = c89D8F0; d.call008A4730 = c8A4730;
    d.call00A4A320 = cA4A320; d.call00686AD0 = c686AD0; d.call008A6910 = c8A6910; d.call00A486E0 = cA486E0;
    d.call008A08A0 = c8A08A0; d.call00A4C560 = cA4C560; d.call00A40220 = cA40220; d.call00A41600 = cA41600;
    d.call007D6880 = c7D6880; d.call009E8390 = c9E8390; d.call009E8490 = c9E8490; d.call0098AA80 = c98AA80;
    d.call0089E0E0 = c89E0E0; d.call009E6580 = c9E6580; d.call005171A0 = c5171A0; d.call0069C760 = c69C760;
    d.call005D35A0 = c5D35A0; d.call0069AE50 = c69AE50; d.call00699F90 = c699F90; d.call0069A240 = c69A240;
    d.call009E7140 = c9E7140; d.call00A48A40 = cA48A40; d.call0089C2C0 = c89C2C0; d.call00A48770 = cA48770;
    d.call0089C890 = c89C890; d.call00A4B8D0 = cA4B8D0; d.call004D9100 = c4D9100; d.call00444370 = c444370;
    d.call00A66860 = cA66860; d.call009C3090 = c9C3090; d.call009C2680 = c9C2680; d.call00952250 = c952250;
    d.call009DFF40 = c9DFF40; d.call009E8280 = c9E8280; d.call009E6A10 = c9E6A10; d.call0053BDA0 = c53BDA0;
    d.call009EBE30 = c9EBE30; d.call0059A640 = c59A640; d.call00CBA1F0 = cCBA1F0; d.call009EA680 = c9EA680;
    d.call00C79660 = cC79660; d.call0089BA00 = c89BA00; d.call0089E6B0 = c89E6B0; d.call009EAF60 = c9EAF60;
    d.call00A47AE0 = cA47AE0;
    return d;
}

// ---- execution and comparison ---------------------------------------------
static u32 vtable[128], otherTable[128], memberTable[4], modelTable[4];

static void Fill(u32 s) {
    seed = s; rngState = 0x9E3779B9u ^ (s * 2654435761u + 1); if (!rngState) rngState = 1;
    for (unsigned i = 0; i < sizeof arena; ++i) arena[i] = static_cast<unsigned char>(i * 37 + s * 19 + (i >> 8));
    trace.clear(); callIndex = 0; mutation = 0; onCall = nullptr;
    for (unsigned i = 0; i < 64; ++i) returns[i] = Random();
    for (unsigned i = 0; i < 8; ++i) typeStorage[i] = nullptr;
    for (unsigned i = 0; i < 128; ++i) vtable[i] = otherTable[i] = 0;
    const std::pair<unsigned, void*> entries[] = { { 0x4, V4 }, { 0xC, VC }, { 0x28, V28 }, { 0x38, V38 }, { 0xA0, VA0 },
        { 0xA4, VA4 }, { 0xB4, VB4 }, { 0xB8, VB8 }, { 0xCC, VCC }, { 0xD0, VD0 }, { 0xE0, VE0 }, { 0x11C, V11C } };
    for (const auto& e : entries) vtable[e.first / 4] = otherTable[e.first / 4] = U(e.second);
    memberTable[1] = U(reinterpret_cast<void*>(Member4));
    modelTable[3] = U(reinterpret_cast<void*>(ModelC));
    W(obj, 0, U(vtable));
    for (unsigned i = 0; i < 9; ++i) W(R(i), 0, U(otherTable));
    mutation = Random();
}

struct Result {
    std::vector<unsigned char> memory;
    std::vector<u32> log;
    u32 value = 0;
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
    r.memory.assign(arena, arena + sizeof arena); r.log = trace;
}
// Raw ST0 capture: storing through a float return type would hide narrowing.
static void OriginalSt0(const void* fn, void* self, void* argument, unsigned char* st0) {
    __asm { push argument
            mov ecx, self
            call fn
            mov eax, st0
            fstp tbyte ptr [eax] }
}
static void RebuiltSt0(void* self, void* argument, const Deps* d, unsigned char* st0) {
    float (*fn)(void*, void*, const Deps&) = CPed::TransformAndHeightSlot23;
    __asm { push d
            push argument
            push self
            call fn
            add esp, 12
            mov eax, st0
            fstp tbyte ptr [eax] }
}

static std::vector<const unsigned char*> code;
static const void* Code(const char* name) {
    unsigned i = 0;
    for (const auto& b : slot_fixture::Bodies) { if (!std::strcmp(b.name, name)) return code[i]; ++i; }
    return nullptr;
}
static unsigned long long comparisons, failures;
static std::vector<std::pair<std::string, unsigned long long>> counts;

static const char* running;
static unsigned runningScenario, runningSide;
static unsigned char* codeBase;
// A fault means a fixture or reconstruction error: report where and stop.
static LONG WINAPI Fault(EXCEPTION_POINTERS* info) {
    const auto at = static_cast<const unsigned char*>(info->ExceptionRecord->ExceptionAddress);
    std::printf("FAULT %s scenario=%u side=%s code=%08lx eip=%p originalOffset=%d data=%p arena=%p\n", running, runningScenario,
        runningSide ? "rebuilt" : "original", info->ExceptionRecord->ExceptionCode, at, static_cast<int>(at - codeBase),
        reinterpret_cast<void*>(info->ExceptionRecord->ExceptionInformation[1]), static_cast<void*>(arena));
    std::fflush(stdout);
    ExitProcess(6);
}

template <class Setup, class Original, class Rebuilt>
static void Run(const char* name, unsigned scenarios, Setup setup, Original original, Rebuilt rebuilt) {
    counts.push_back({ name, 0 });
    const unsigned precisions[] = { 0, 0x200, 0x300 };
    for (unsigned s = 0; s < scenarios; ++s) {
        const unsigned env = s % 48, rounding = env & 3, precision = (env >> 2) % 3, denorm = (env >> 4) & 3;
        control = static_cast<unsigned short>(0x7F | precisions[precision] | (rounding << 10));
        mxcsr = 0x1F80 | (rounding << 13) | ((denorm & 1) ? 0x40 : 0) | ((denorm & 2) ? 0x8000 : 0);
        // Every data scenario runs under three environments spread over the 48.
        for (unsigned variant = 0; variant < 3; ++variant) {
            const unsigned e = (env + variant * 17) % 48, rc = e & 3, pc = (e >> 2) % 3, dz = (e >> 4) & 3;
            control = static_cast<unsigned short>(0x7F | precisions[pc] | (rc << 10));
            mxcsr = 0x1F80 | (rc << 13) | ((dz & 1) ? 0x40 : 0) | ((dz & 2) ? 0x8000 : 0);
            Result a, b;
            running = name; runningScenario = s; runningSide = 0;
            Fill(s); setup(); Begin(); original(Code(name), a); End(a);
            runningSide = 1;
            Fill(s); setup(); Begin(); rebuilt(b); End(b);
            ++comparisons; ++counts.back().second;
            if (!(a == b) && ++failures < 20)
                std::printf("FAIL %s scenario=%u cw=%04x mxcsr=%04x value=%08x/%08x mem=%d log=%d st0=%d sw=%04x/%04x csr=%04x/%04x\n", name, s, control, mxcsr,
                    a.value, b.value, a.memory != b.memory, a.log != b.log, std::memcmp(a.extended, b.extended, 10) != 0, a.status, b.status, a.mxcsr, b.mxcsr);
        }
    }
}

using This0 = u32(__thiscall*)(void*);
using This1 = u32(__thiscall*)(void*, u32);
static Deps deps;

// Slots whose only input is the object: result is the full EAX.
template <class Setup>
static void Run0(const char* name, unsigned scenarios, Setup setup, u32 (*fn)(void*, const Deps&)) {
    Run(name, scenarios, setup, [](const void* c, Result& r) { r.value = reinterpret_cast<This0>(const_cast<void*>(c))(obj); },
        [fn](Result& r) { r.value = fn(obj, deps); });
}

static u32 argument;
static unsigned char* output;

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x8000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : slot_fixture::Bodies) {
        unsigned char* at = memory + used;
        std::memcpy(at, b.bytes, b.size);
        for (const auto& p : slot_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = Target(p.target);
                if (!target) { std::printf("missing stub %08x\n", p.target); return 3; }
                const u32 displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : slot_fixture::Globals)
            if (!std::strcmp(p.name, b.name)) {
                const u32 address = p.target == 0x15f73b0 ? U(typeTable) : U(Global(p.target));
                if (!address) return 3;
                std::memcpy(at + p.offset, &address, 4);
            }
        code.push_back(at);
        used += (b.size + 31) & ~15u;
    }
    if (used > 0x8000) return 5;
    DWORD previous;
    if (!VirtualProtect(memory, 0x8000, PAGE_EXECUTE_READ, &previous)) return 4;
    FlushInstructionCache(GetCurrentProcess(), memory, 0x8000);
    deps = MakeDeps();
    codeBase = memory;
    SetUnhandledExceptionFilter(Fault);
    const auto none = [] {};

    Run0("S13", 256, none, CPed::ForwardSlot13);
    Run("S16", 1024, [] {
            W(obj, 0x21C, U(R(0)));
            onCall = [](u32 id) {
                if (id == 0x9E7CF0 && (mutation & 1)) W(obj, 0x21C, U(R(1)));
                if (id == 0x9E3110 && (mutation & 2)) W(obj, 0x21C, U(R(2)));
            };
        },
        [](const void* c, Result& r) { r.value = reinterpret_cast<This0>(const_cast<void*>(c))(obj) & 0xFF; },
        [](Result& r) { r.value = CPed::RunDrawableCallsSlot16(obj, deps); });
    Run0("S17", 256, none, CPed::ForwardSlot17);
    Run0("S32", 1024, [] {
            W(obj, 0x224, U(R(0)));
            onCall = [](u32 id) {
                if (id == 0xAA7D70 && (mutation & 1)) W(obj, 0x224, U(R(1)));
                if (id == 0xAA7E00 && (mutation & 2)) W(obj, 0x224, U(R(2)));
            };
        }, CPed::RefreshObject224Slot32);
    Run0("S38", 256, none, CPed::ForwardSlot38);
    Run("S69", 4096, [] {
            H(obj, 0x1E2, static_cast<std::uint16_t>(Pick(4) ? (Random() & 0xFFF0) | Pick(16) : Random()));
            const u32 values[] = { 0, 0x10, 0x100, 0xFFFFFFEF, 0xFFFFFFFF, 1 };
            argument = Pick(3) ? Any(values) : Random();
            W(obj, 0x7C0, U(R(0)));
            onCall = [](u32 id) {
                if (id == 0x8A4730 && (mutation & 1)) W(obj, 0xD60, 5);
                if (id == 0xA4A320 && (mutation & 2)) W(obj, 0x7C0, U(R(1)));
            };
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*, u32)>(const_cast<void*>(c))(obj, argument); },
        [](Result&) { CPed::ResetAndForwardSlot69(obj, argument, deps); });
    Run0("S44", 1024, [] {
            const u32 values[] = { 0, U(R(0)), U(R(1)) };
            W(obj, 0x38, Any(values)); W(obj, 0x7C4, Any(values));
        }, CPed::DispatchRelatedSlot44);
    Run0("S72", 256, none, CPed::ForwardSlot72);
    const auto handleSetup = [] {
        const u32 values[] = { 0xFFFFFFFF, 0xFFFFFFFE, 0x80000000, 0, 1, 7, 0x7FFFFFFF };
        W(obj, 0x48, Pick(3) ? Any(values) : Random());
        H(obj, 0x44, static_cast<std::uint16_t>(Random()));
        W(Global(0x165d2e4), 0, U(R(3)));
        onCall = [](u32 id) { if (id == 0xA41600 && (mutation & 1)) { W(obj, 0xB0, 7); W(obj, 0x48, 9); } };
    };
    Run0("S7", 2048, handleSetup, CPed::LookupIndex48Slot7);
    Run0("S8", 2048, handleSetup, CPed::ReleaseIndex48Slot8);

    // Slots 20, 23 and 21: source from virtual +0xA0 or from +0x38.
    const auto matrixSetup = [] {
        returns[0] = Pick(2) ? U(R(0)) : 0;
        W(obj, 0x38, Pick(2) ? U(R(1)) : 0);
        for (unsigned i = 0; i < 2; ++i) {
            W(R(i), 4, U(R(2 + i))); W(R(2 + i), 0xC, U(R(4 + i) + 0x80));
            Floats(R(4 + i) + 0x80, 16);
        }
        for (unsigned i = 0; i < 2; ++i) for (unsigned row = 0x10; row <= 0x40; row += 0x10) Floats(R(i) + row, 4);
        Floats(R(6), 1);
        unsigned char* outputs[] = { R(7), R(0) + 0x10, R(0) + 0x34, R(4) + 0xB0, R(1) + 0x20 };
        output = Any(outputs);
        onCall = [](u32 id) { if (id == 0x7D6880 && (mutation & 1)) { W(R(4), 0x88, mutation); W(R(5), 0x88, mutation * 3); } };
    };
    Run("S20", 2048, matrixSetup,
        [](const void* c, Result& r) { r.value = reinterpret_cast<This1>(const_cast<void*>(c))(obj, U(output)); },
        [](Result& r) { r.value = CPed::TransformSlot20(obj, output, deps); });
    Run("S23", 2048, matrixSetup,
        [](const void* c, Result& r) { OriginalSt0(c, obj, output, r.extended); },
        [](Result& r) { RebuiltSt0(obj, output, &deps, r.extended); });
    Run("S21", 65536, matrixSetup,
        [](const void* c, Result& r) { r.value = reinterpret_cast<This1>(const_cast<void*>(c))(obj, U(output)); },
        [](Result& r) { r.value = U(CPed::TransformPointSlot21(obj, output, deps)); });

    Run("S15", 1024, [] { argument = Random(); },
        [](const void* c, Result& r) { r.value = reinterpret_cast<This1>(const_cast<void*>(c))(obj, argument); },
        [](Result& r) { r.value = CPed::FilterArgumentSlot15(obj, argument, deps); });
    Run("S68", 2048, [] {
            W(obj, 0x1BC, Pick(4) ? U(R(0)) : 0);
            const u32 flags[] = { 0xC0, 0x40, 0x80, 0x3C0, 0, 0xFFFFFC00 | 0xC0 };
            for (unsigned i = 0; i < 2; ++i) W(R(i), 0x28, Any(flags));
            onCall = [](u32 id) { if (id == 0x89E0E0 && (mutation & 1)) W(obj, 0x1BC, (mutation & 2) ? 0 : U(R(1))); };
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Result&) { CPed::DetachObject1BCSlot68(obj, deps); });

    Run("S43", 16384, [] {
            W(obj, 0x38, Pick(8) ? U(R(0)) : 0);
            W(obj, 0x20, U(R(2)));
            const u32 kinds[] = { 0, 2, 3, 4, 12, 13, 14, 0xFFFFFFFF, 0x80000000, 1 };
            returns[0] = Any(kinds); returns[1] = Any(kinds);
            returns[63] = Pick(4) == 0;
            for (unsigned i = 3; i < 5; ++i) W(R(i), 0x18, Pick(3) ? U(R(5)) : 0);
            const u32 flags = Random();
            W(obj, 0x24, Pick(2) ? (flags & ~0x1Fu) | Pick(8) : flags);
            // Virtual +0xA4 is reached after a variable number of calls.
            const bool zero = Pick(3) == 0;
            for (unsigned i = 2; i < 40; ++i) if (zero) returns[i] = 0;
            W(Global(0x1666884), 0, U(R(6)));
            onCall = [](u32 id) {
                if (id == 0x1004 && (mutation & 1) && callIndex == 1) W(obj, 0x38, U(R(1)));
                if (id == 0x5171A0 && (mutation & 2)) W(obj, 0x38, U(R(7)));
                if (id == 0x9E7080 && (mutation & 4)) W(obj, 0x38, U(R((mutation >> 3) & 1 ? 8 : 7)));
                if (id == 0x5D35A0 && (mutation & 16)) W(obj, 0x24, mutation >> 5);
                if (id == 0x9E7080 && (mutation & 32) && (callIndex & 1)) { W(R(3), 0x18, U(R(8))); W(R(4), 0x18, U(R(8))); }
            };
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Result&) { CPed::NotifyObject38Slot43(obj, deps); });

    // Slot 46: array and count may alias the object.
    static std::uint32_t* array; static std::int32_t* number; static std::int32_t limit; static u32 extra;
    Run("S46", 32768, [] {
            const u32 where = Pick(6);
            array = reinterpret_cast<std::uint32_t*>(where < 3 ? R(0) + 0x100 : where == 3 ? obj + 0xD68 - 8 : where == 4 ? obj + 0xD68 + 4 : obj + 0xB40 - 8);
            number = reinterpret_cast<std::int32_t*>(Pick(4) ? R(1) : reinterpret_cast<unsigned char*>(array + Pick(4)));
            // A count stored over the object pointer would not be a pointer.
            if (reinterpret_cast<unsigned char*>(number) == obj + 0xB40) number = reinterpret_cast<std::int32_t*>(R(1));
            limit = static_cast<std::int32_t>(Pick(10)) - 1;
            for (unsigned i = 0; i < 8; ++i) W(array, i * 4, U(R(Pick(5))));
            W(obj, 0xB40, Pick(5) ? U(R(2)) : 0);
            obj[0x26C] = static_cast<unsigned char>(Random());
            for (unsigned i = 0; i < 4; ++i) W(obj, 0xD68 + i * 4, Pick(3) ? U(R(Pick(5))) : 0);
            *number = static_cast<std::int32_t>(Pick(6));
            extra = Random();
            onCall = [](u32 id) { if (id == 0x9E7140 && (mutation & 1)) *number = static_cast<std::int32_t>((mutation >> 1) % 5); };
        },
        [](const void* c, Result&) {
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*, std::int32_t*, std::int32_t, u32)>(const_cast<void*>(c))(obj, array, number, limit, extra); },
        [](Result&) { CPed::CollectRelatedSlot46(obj, array, number, limit, extra, deps); });

    static u32 first, second;
    Run("S57", 16384, [] {
            W(Global(0xf36dfc), 0, Pick(2) ? 1 + Pick(8) : 0);
            second = Pick(4) ? G32(Global(0xf36dfc)) - 1 : Pick(8);
            W(obj, 0x7C0, U(R(0)));
            first = Pick(4) ? U(R(0)) : U(R(1));
            W(obj, 0x7C4, Pick(5) ? U(R(2)) : 0);
            const std::uint16_t indices[] = { 0, 1, 5, 99, 100, 101, 0xFFFF, 0x8000, 0xFFFE };
            H(R(2), 8, indices[Pick(9)]);
            W(Global(0x1666880), 0, U(R(3)));
            H(R(3), 0x26, static_cast<std::uint16_t>(Pick(2) ? 100 : Pick(3)));
            W(R(3), 0x70, U(R(4)));
            for (unsigned i = 0; i < 128; ++i) R(4)[i * 8 + 4] = static_cast<unsigned char>(Pick(2) ? Random() : 0);
            onCall = [](u32 id) { if (id == 0xA48A40 && (mutation & 1)) W(obj, 0x7C4, (mutation & 2) ? 0 : U(R(5))); };
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*, u32, u32)>(const_cast<void*>(c))(obj, first, second); },
        [](Result&) { CPed::CheckObject7C4Slot57(obj, first, second, deps); });

    Run("S45", 65536, [] {
            const u32 values[] = { 0, 1, 0x100, 0xFFFFFF00, 0xFF };
            argument = Any(values);
            W(obj, 0x38, Pick(3) ? U(R(1)) : 0);
            W(obj, 0x7C4, Pick(8) ? U(R(Pick(3) ? 2 : 1)) : 0);
            W(obj, 0x20, U(R(0)));
            Floats(R(0) + 0x30, 3); Floats(R(1) + 0x40, 3); Floats(R(2) + 0x40, 3);
            W(Global(0xd5a154), 0, Pick(4) ? 0x41C80000 : Pattern());
            obj[0x219] = static_cast<unsigned char>(Pick(2));
            onCall = [](u32 id) {
                if (id == 0xA48770 && (mutation & 1)) W(obj, 0x38, U(R(2)));
                if (id == 0x89C2C0 && (mutation & 2)) obj[0x219] ^= 1;
            };
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*, u32)>(const_cast<void*>(c))(obj, argument); },
        [](Result&) { CPed::CheckDistance7C4Slot45(obj, argument, deps); });

    Run0("S54", 32768, [] {
            returns[1] = Pick(3) ? U(R(3)) : 0;   // first +0xA0 (returns[0] is 0089C890)
            returns[2] = U(R(Pick(2) ? 3 : 8));    // second +0xA0
            returns[3] = U(R(4));                  // +0xE0
            W(obj, 0x100, U(R(7)));
            W(R(4), 4, Random()); W(R(7), 4, Random());
            W(obj, 0x80, U(memberTable));
            // Slot 1 of the embedded member is the vector sink.
            memberTable[1] = U(reinterpret_cast<void*>(Set4));
            W(obj, 0x20, U(R(6)));
            for (unsigned row = 0; row < 0x40; row += 0x10) Floats(R(6) + row, 4);
            Floats(R(5) + 0x34, 2);
            onCall = [](u32 id) {
                if (id == 0x89C890 && (mutation & 1)) W(obj, 0x20, U(R(6) + 4));
                if (id == 0x4D9100 && (mutation & 2)) W(obj, 0x20, U(R(6) + 8));
            };
        }, CPed::UpdateMember80Slot54);

    Run0("S33", 65536, [] {
            W(Global(0x10c7cd0), 0, Pick(2));
            returns[1] = U(R(0)); // +0xD0 result when 00444370 is the first call
            W(Global(0x10d0170), 0, Pick(6) ? 0 : 1);
            W(Global(0x10e1984), 0, 5); W(Global(0xe3447c), 0, Pick(6) ? 5 : 6);
            W(Global(0xf0e4a0), 0, Pick(6) ? 0 : 0x12);
            const std::int16_t index = static_cast<std::int16_t>(static_cast<int>(Pick(8)) - 4);
            H(obj, 0x2E, static_cast<std::uint16_t>(index));
            for (unsigned i = 0; i < 8; ++i) typeStorage[i] = Pick(4) ? R(1) : nullptr;
            R(1)[0x8C] = static_cast<unsigned char>(Pick(2) ? Random() : 0);
            obj[0x219] = static_cast<unsigned char>(Pick(2));
            W(obj, 0xEA8, U(R(2))); W(R(2), 0x58, U(R(3))); W(R(3), 0, U(modelTable));
            W(obj, 0x224, U(R(4)));
            W(obj, 0xBF0, Random());
            Floats(obj + 0xC08, 1);
            W(Global(0xdecd60), 0, Pick(3) ? 0 : Pattern());
            if (Pick(3) == 0) W(obj, 0xC08, G32(Global(0xdecd60)));
            W(obj, 0x28, Pick(3) ? Random() & ~0x800000u : Random() | 0x800000u);
            obj[0xF4] = static_cast<unsigned char>(Random());
            memberTable[1] = U(reinterpret_cast<void*>(Member4));
            W(obj, 0xBC0, U(memberTable));
            if (Pick(3) == 0) for (unsigned i = 3; i < 20; ++i) returns[i] = 0;
            onCall = [](u32 id) {
                if (id == 0x9C3090 && (mutation & 1)) W(obj, 0x224, U(R(5)));
                if (id == 0x9C2680 && (mutation & 2)) W(obj, 0xBF0, mutation >> 3);
                if (id == 0x952250 && (mutation & 4)) obj[0xF4] ^= 2;
            };
        }, CPed::PreUpdateSlot33);

    Run("S18", 4096, [] {
            const auto child = [](unsigned i) { return Pick(3) ? U(R(i)) : 0u; };
            W(obj, 0x100, child(0)); W(obj, 0x78, child(1)); W(obj, 0xD4, Pick(3)); W(obj, 0xD0, child(2));
            argument = U(R(6));
            onCall = [](u32 id) {
                if (id == 0x9E6A10 && (mutation & 1)) W(obj, 0x100, U(R(3)));
                if (id == 0x53BDA0 && (mutation & 2)) W(obj, 0x78, U(R(4)));
                if (id == 0x9EBE30 && (mutation & 4)) W(obj, 0xD0, U(R(7)));
            };
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*, u32)>(const_cast<void*>(c))(obj, argument); },
        [](Result&) { CPed::CollectFromMembersSlot18(obj, P(argument), deps); });

    // Slot 6: a chain of up to three nodes, each owning an item of an intrusive list.
    Run("S6", 8192, [] {
            const auto node = [](unsigned i) { return R(0) + i * 0x40; };
            const auto item = [](unsigned i) { return R(1) + i * 0x40; };
            const auto head = [](unsigned i) { return R(2) + i * 0x40; };
            const u32 kind = Pick(5) ? 0 : 0x40;
            W(obj, 0x28, (Random() & ~0x3C0u) | (Pick(8) ? kind : Random() & 0x3C0u));
            const unsigned length = Pick(4);
            W(obj, 0x70, length ? U(node(0)) : 0);
            for (unsigned i = 0; i < 6; ++i) {
                W(item(i), 4, Pick(2) ? U(item(Pick(6))) : 0);
                W(item(i), 8, Pick(2) ? U(item(Pick(6))) : 0);
            }
            for (unsigned i = 0; i < length; ++i) {
                W(node(i), 0, U(head(i)));
                W(node(i), 4, U(item(i)));
                W(head(i), 0, Pick(2) ? U(item(i)) : U(item(5)));
                W(node(i), 0x10, i + 1 < length ? U(node(i + 1)) : 0);
                W(node(i), 0xC, i ? U(node(i - 1)) : (Pick(3) ? 0 : U(node(5))));
            }
            if (Pick(3) == 0) W(obj, 0x70, length ? U(node(Pick(length))) : 0);
            W(Global(0x16b775c), 0, U(R(3))); W(Global(0x1706e98), 0, U(R(4)));
        },
        [](const void* c, Result&) { reinterpret_cast<void(__thiscall*)(void*)>(const_cast<void*>(c))(obj); },
        [](Result&) { CPed::ReleaseList70Slot6(obj, deps); });

    static const unsigned char* matrix; static u32 skip;
    Run("S1", 8192, [] {
            unsigned char* sources[] = { R(0), obj, obj - 0x10, R(1) + 4 };
            unsigned char* at = sources[Pick(4)];
            // Spare the vtable pointer when the matrix aliases the object.
            for (unsigned i = 0; i < 16; ++i)
                if (at + i * 4 != obj && at + i * 4 != obj + 0x20) W(at, i * 4, Pattern());
            matrix = at;
            const u32 skips[] = { 0, 0, 1, 0x100, 0xFF };
            skip = Any(skips);
            argument = Random();
            W(obj, 0x20, Pick(3) ? U(R(2)) : 0);
            W(Global(0xd529c4), 0, Pick(3) ? 0x3CA3D70A : Pattern());
            onCall = [](u32 id) { if (id == 0x9EAF60 && (mutation & 1)) W(obj, 0x20, (mutation & 2) ? 0 : U(R(3))); };
        },
        [](const void* c, Result& r) {
            r.value = reinterpret_cast<u32(__thiscall*)(void*, const void*, u32, u32)>(const_cast<void*>(c))(obj, matrix, skip, argument); },
        [](Result& r) { r.value = CPed::SetMatrixSlot1(obj, matrix, static_cast<u8>(skip), argument, deps); });

    Run0("S64", 16384, [] {
            returns[63] = Pick(4) == 0;
            // Either entry may come back from a later lookup: both are null or neither.
            const bool present = Pick(4) != 0;
            for (unsigned i = 3; i < 5; ++i) W(R(i), 0x18, present ? U(R(5 + (i & 1))) : 0);
            const u32 states[] = { 0, 1, 2, 3, 0x100, 0xFFFFFFFF };
            W(R(5), 0x18, Any(states)); W(R(6), 0x18, Any(states));
            W(obj, 0x118, Random());
            W(obj, 0x6C, Pick(3) ? U(R(7)) : 0);
            R(7)[0xE] = static_cast<unsigned char>(Pick(2) ? Random() : 0);
            onCall = [](u32 id) {
                if (id == 0x9E7080 && (mutation & 1) && (callIndex & 1) && G32(R(3), 0x18)) W(R(3), 0x18, (mutation & 2) ? U(R(6)) : U(R(5)));
                if (id == 0xA47AE0 && (mutation & 4)) W(obj, 0, U(otherTable));
            };
        }, CPed::UpdateFlags118Slot64);

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    std::printf("%s comparisons=%llu bodies=%u failures=%llu\n", failures ? "FAIL" : "PASS", comparisons, static_cast<unsigned>(counts.size()), failures);
    return failures ? 1 : 0;
}
