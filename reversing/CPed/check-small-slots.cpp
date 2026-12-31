// Isolated bank: complete original bodies of the small CPed vtable slots and of
// slot 34 against CPed.cpp. External callees are deterministic stubs that log
// their arguments and, on request, change the objects so that re-reads are observed.
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>
#include "game/Peds/CPed.h"
#include "small-fixture.h"

using reiv::game::CPed;
using Deps = reiv::game::PedSlotDependencies;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

// One arena holds every synthetic object and global, so snapshots cover all of them.
static unsigned char arena[0x4000];
static unsigned char* const obj = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x200; }
static unsigned char* const globals = arena + 0x3800;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }

static const u32 globalAddresses[] = { 0x12308b0, 0xf21f10, 0xf21f20, 0x10d0170, 0x10e1984, 0xe3447c, 0xf0e4a0,
    0x18a82ac, 0x18a839c, 0x18a8c60, 0x10c7cd0, 0x11dde7c, 0x11dde8c };
static unsigned char* Global(u32 va) {
    // 0x18A8C60..6C are four consecutive dwords of one block.
    const u32 base = (va >= 0x18a8c60 && va <= 0x18a8c6c) ? 0x18a8c60 : va;
    for (unsigned i = 0; i < sizeof globalAddresses / 4; ++i)
        if (globalAddresses[i] == base) return globals + i * 16 + (va - base);
    return nullptr;
}

static u32 rngState, mutation, returns[16], callIndex;
static u32 Random() { rngState ^= rngState << 13; rngState ^= rngState >> 17; rngState ^= rngState << 5; return rngState; }
static u32 Pick(u32 n) { return Random() % n; }
static u32 Pattern() {
    static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 1, 0x807FFFFF, 0x00800000, 0x7F7FFFFF,
        0x7F800000, 0xFF800000, 0x7F800001, 0xFFA12345, 0x7FC00000, 0xFFC54321 };
    return Pick(2) ? special[Pick(14)] : Random();
}
static std::vector<u32> trace;
static void (*onCall)(u32);
static u32 Next() { return returns[callIndex++ & 15]; }
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
static void After(u32 id) { if (onCall) onCall(id); }

// ---- virtual stubs (same for both sides) ----------------------------------
#define VIRTUAL0(name, id) static u32 __fastcall name(void* s, void*) { Log(id, { U(s) }); const u32 v = Next(); After(id); return v; }
// The boolean slots are tested through AL only: keep the upper bytes non-zero.
#define VIRTUALB(name, id) static u32 __fastcall name(void* s, void*) { Log(id, { U(s) }); const u32 v = Next(); After(id); \
    return (v & 3) ? (v & 0xFFFFFF00u) | 0x100u : v | 1u; }
VIRTUALB(V24, 0x1024) VIRTUALB(V28, 0x1028) VIRTUALB(V2C, 0x102C)
VIRTUAL0(VE0, 0x10E0)
// Both calls of a run agree on presence: the original dereferences the second result.
static bool present;
static u32 __fastcall VA0(void* s, void*) { Log(0x10A0, { U(s) }); After(0x10A0); return present ? U(R(1 + (callIndex++ & 1))) : 0; }
static unsigned char extendedReturn[10];
static void __cdecl PrepareFC(void* s) {
    Log(0x10FC, { U(s) });
    After(0x10FC);
}
static __declspec(naked) void VFC() {
    __asm {
        push ecx
        call PrepareFC
        add esp, 4
        fld tbyte ptr extendedReturn
        ret
    }
}

// ---- callees: context form (rebuild) and register form (original) ---------
#define X nullptr
static u32 Bits(const float& f) { u32 x; std::memcpy(&x, &f, 4); return x; }
static void c8AC1E0(void*, void* s) { Log(0x8AC1E0, { U(s) }); After(0x8AC1E0); }
static void __fastcall o8AC1E0(void* s, void*) { c8AC1E0(X, s); }
static void c448300(void*, void* pool, void* s) { Log(0x448300, { U(pool), U(s) }); }
static void __fastcall o448300(void* pool, void*, void* s) { c448300(X, pool, s); }
static u32 c8AAA80(void*, void* s, u32 a, u32 b, u32 c) { Log(0x8AAA80, { U(s), a, b, c }); return Next(); }
static u32 __fastcall o8AAA80(void* s, void*, u32 a, u32 b, u32 c) { return c8AAA80(X, s, a, b, c); }
static u8 c7955D0(void*) { Log(0x7955D0, {}); const u32 v = Next(); After(0x7955D0); return static_cast<u8>((v & 3) == 0); }
static u8 __cdecl o7955D0() { return c7955D0(X); }
static void c9EFB80(void*, void* target, void* s, float amount) { Log(0x9EFB80, { U(target), U(s), Bits(amount) }); }
static void __fastcall o9EFB80(void* target, void*, void* s, float amount) { c9EFB80(X, target, s, amount); }
static void* c439CB0(void*, void* pool) { Log(0x439CB0, { U(pool) }); const u32 v = Next(); After(0x439CB0); return (v & 3) ? R(v & 1) : nullptr; }
static void* __fastcall o439CB0(void* pool, void*) { return c439CB0(X, pool); }
static u32 c496EB0(void*, void* target, void* s, u32 a, u32 b, u32 c, u32 d, u32 e) {
    Log(0x496EB0, { U(target), U(s), a, b, c, d, e });
    const u32 v = Next();
    After(0x496EB0);
    return v;
}
static u32 __fastcall o496EB0(void* target, void*, void* s, u32 a, u32 b, u32 c, u32 d, u32 e) {
    return c496EB0(X, target, s, a, b, c, d, e);
}
static void c49F330(void*, void* target, u32 a) { Log(0x49F330, { U(target), a }); After(0x49F330); }
static void __fastcall o49F330(void* target, void*, u32 a) { c49F330(X, target, a); }
static void cA47930(void*, void* s, float f) { Log(0xA47930, { U(s), Bits(f) }); After(0xA47930); }
static void __fastcall oA47930(void* s, void*, float f) { cA47930(X, s, f); }
static void cA47950(void*, void* s, float f, u32 a) { Log(0xA47950, { U(s), Bits(f), a }); After(0xA47950); }
static void __fastcall oA47950(void* s, void*, float f, u32 a) { cA47950(X, s, f, a); }
static void cA47970(void*, void* s, float f) { Log(0xA47970, { U(s), Bits(f) }); After(0xA47970); }
static void __fastcall oA47970(void* s, void*, float f) { cA47970(X, s, f); }
static u32 c89E5A0(void*, void* s, float f) { Log(0x89E5A0, { U(s), Bits(f) }); return Next(); }
static u32 __fastcall o89E5A0(void* s, void*, float f) { return c89E5A0(X, s, f); }
static u8 c444370(void*) { Log(0x444370, {}); return static_cast<u8>((Next() & 7) == 0); }
static u8 __cdecl o444370() { return c444370(X); }
static void c9C31D0(void*, void* target) { Log(0x9C31D0, { U(target) }); After(0x9C31D0); }
static void __fastcall o9C31D0(void* target, void*) { c9C31D0(X, target); }

static const std::pair<u32, void*> originals[] = {
#define T(va) { 0x##va, reinterpret_cast<void*>(o##va) }
    T(8AC1E0), T(448300), T(8AAA80), T(7955D0), T(9EFB80), T(439CB0), T(496EB0), T(49F330), T(A47930), T(A47950),
    T(A47970), T(89E5A0), T(444370), T(9C31D0),
#undef T
};
static void* Target(u32 va) {
    for (const auto& t : originals)
        if (t.first == va) return t.second;
    return nullptr;
}

static Deps MakeDeps() {
    Deps d = {};
    d.g012308B0 = reinterpret_cast<u32*>(Global(0x12308b0));
    d.address00F21F10 = Global(0xf21f10);
    d.address00F21F20 = Global(0xf21f20);
    d.g010D0170 = reinterpret_cast<u32*>(Global(0x10d0170));
    d.g010E1984 = reinterpret_cast<u32*>(Global(0x10e1984));
    d.g00E3447C = reinterpret_cast<u32*>(Global(0xe3447c));
    d.g00F0E4A0 = reinterpret_cast<u32*>(Global(0xf0e4a0));
    d.g018A82AC = reinterpret_cast<void**>(Global(0x18a82ac));
    d.g018A839C = reinterpret_cast<void**>(Global(0x18a839c));
    d.g018A8C60 = reinterpret_cast<u32*>(Global(0x18a8c60));
    d.g010C7CD0 = Global(0x10c7cd0);
    d.g011DDE7C = reinterpret_cast<float*>(Global(0x11dde7c));
    d.g011DDE8C = reinterpret_cast<float*>(Global(0x11dde8c));
    d.call008AC1E0 = c8AC1E0; d.call00448300 = c448300; d.call008AAA80 = c8AAA80; d.call007955D0 = c7955D0;
    d.call009EFB80 = c9EFB80; d.call00439CB0 = c439CB0; d.call00496EB0 = c496EB0; d.call0049F330 = c49F330;
    d.call00A47930 = cA47930; d.call00A47950 = cA47950; d.call00A47970 = cA47970; d.call0089E5A0 = c89E5A0;
    d.call00444370 = c444370; d.call009C31D0 = c9C31D0;
    return d;
}

// ---- execution and comparison ---------------------------------------------
static u32 vtable[128];

static void Fill(u32 s) {
    rngState = 0x9E3779B9u ^ (s * 2654435761u + 1); if (!rngState) rngState = 1;
    for (unsigned i = 0; i < sizeof arena; ++i) arena[i] = static_cast<unsigned char>(i * 37 + s * 19 + (i >> 8));
    trace.clear(); callIndex = 0; onCall = nullptr;
    for (unsigned i = 0; i < 16; ++i) returns[i] = Random();
    std::memset(vtable, 0, sizeof vtable);
    const std::pair<unsigned, void*> entries[] = { { 0x24, V24 }, { 0x28, V28 }, { 0x2C, V2C }, { 0xA0, VA0 },
        { 0xE0, VE0 }, { 0xFC, VFC } };
    for (const auto& e : entries) vtable[e.first / 4] = U(e.second);
    W(obj, 0, U(vtable));
    W(R(1), 0, U(vtable));
    W(R(2), 0, U(vtable));
    // Random 80-bit result for virtual +0xFC: mostly near the single range.
    for (unsigned i = 0; i < 8; ++i) extendedReturn[i] = static_cast<unsigned char>(Random());
    extendedReturn[7] |= 0x80;
    static const std::uint16_t exponents[] = { 0x3FFF, 0x3F81, 0x3F80, 0x3F6A, 0x407E, 0x407F, 0x0000, 0x7FFF };
    std::uint16_t exponent = Pick(2) ? exponents[Pick(8)] : static_cast<std::uint16_t>(0x3FFF - 140 + Pick(280));
    if (exponent == 0) std::memset(extendedReturn, 0, 8);
    if (exponent == 0x7FFF) extendedReturn[7] |= Pick(2) ? 0xC0 : 0x80;
    if (Pick(2)) exponent |= 0x8000;
    std::memcpy(extendedReturn + 8, &exponent, 2);
    mutation = Random();
    present = Pick(3) != 0;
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
static void OriginalSt0(const void* fn, void* self, unsigned char* st0) {
    __asm { mov ecx, self
            call fn
            mov eax, st0
            fstp tbyte ptr [eax] }
}
static void RebuiltSt0(const void* self, unsigned char* st0) {
    float (*fn)(const void*) = CPed::GetField1F0;
    __asm { push self
            call fn
            add esp, 4
            mov eax, st0
            fstp tbyte ptr [eax] }
}

static std::vector<const unsigned char*> code;
static const void* Code(const char* name) {
    unsigned i = 0;
    for (const auto& b : small_fixture::Bodies) { if (!std::strcmp(b.name, name)) return code[i]; ++i; }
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
    std::printf("FAULT %s scenario=%u side=%s code=%08lx originalOffset=%d\n", running, runningScenario,
        runningSide ? "rebuilt" : "original", info->ExceptionRecord->ExceptionCode, static_cast<int>(at - codeBase));
    std::fflush(stdout);
    ExitProcess(6);
}

template <class Setup, class Original, class Rebuilt>
static void Run(const char* name, unsigned scenarios, Setup setup, Original original, Rebuilt rebuilt) {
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

static Deps deps;
static u32 args[5];
static float floatArgument;
template <class T> static T As(const void* c) { return reinterpret_cast<T>(const_cast<void*>(c)); }
static void Arguments() {
    for (auto& a : args) a = Pick(3) ? Random() : Pick(4);
    const u32 bits = Pattern();
    std::memcpy(&floatArgument, &bits, 4);
}

int main() {
    auto memory = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!memory) return 2;
    unsigned used = 0;
    for (const auto& b : small_fixture::Bodies) {
        unsigned char* at = memory + used;
        std::memcpy(at, b.bytes, b.size);
        for (const auto& p : small_fixture::Calls)
            if (!std::strcmp(p.name, b.name)) {
                void* target = Target(p.target);
                if (!target) { std::printf("missing stub %08x\n", p.target); return 3; }
                const u32 displacement = U(target) - U(at + p.offset + 4);
                std::memcpy(at + p.offset, &displacement, 4);
            }
        for (const auto& p : small_fixture::Globals)
            if (!std::strcmp(p.name, b.name)) {
                const u32 address = U(Global(p.target));
                if (!address) return 3;
                std::memcpy(at + p.offset, &address, 4);
            }
        code.push_back(at);
        used += (b.size + 31) & ~15u;
    }
    if (used > 0x4000) return 5;
    DWORD previous;
    if (!VirtualProtect(memory, 0x4000, PAGE_EXECUTE_READ, &previous)) return 4;
    FlushInstructionCache(GetCurrentProcess(), memory, 0x4000);
    deps = MakeDeps();
    codeBase = memory;
    SetUnhandledExceptionFilter(Fault);

    Run("S0", 2048, [] {
            Arguments();
            W(Global(0x18a82ac), 0, U(R(2)));
            onCall = [](u32 id) { if (id == 0x8AC1E0 && (mutation & 1)) W(Global(0x18a82ac), 0, U(R(3))); };
        },
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*, u32)>(c)(obj, args[0]); },
        [](Result& r) { r.value = U(CPed::DeletingSlot0(obj, args[0], deps)); });
    Run("S14", 1024, [] { Arguments(); },
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*, u32)>(c)(obj, args[0]); },
        [](Result& r) { r.value = CPed::ForwardSlot14(obj, args[0], deps); });

    Run("S34", 65536, [] {
            const u32 kinds[] = { 0, 3, 6, 2, 7, 15 };
            if (Pick(3)) W(obj, 0x28, (Random() & ~0x3C0u) | (kinds[Pick(6)] << 6));
            u32 flags = Random() & 0xFF;
            if (Pick(2)) flags &= ~0x84u;
            if (Pick(3)) flags |= 1;
            obj[0xF4] = static_cast<u8>(flags);
            for (unsigned i = 0; i < 4; ++i) W(Global(0x18a8c60 + i * 4), 0, Pattern());
            W(Global(0x11dde7c), 0, Pattern()); W(Global(0x11dde8c), 0, Pattern());
            *Global(0x10c7cd0) = static_cast<u8>(Pick(2) ? 0 : Random());
            W(obj, 0x100, Pick(6) ? U(R(2)) : 0);
            W(obj, 0x78, Pick(6) ? U(R(3)) : 0);
            // Virtual +0xE0 returns a source pointer or null.
            for (unsigned i = 0; i < 16; ++i)
                if (returns[i] % 5 == 0) returns[i] = 0;
            onCall = [](u32 id) {
                if (id == 0x7955D0 && (mutation & 1)) W(obj, 0x100, (mutation & 2) ? U(R(4)) : 0);
                if (id == 0x10A0 && (mutation & 4)) W(obj, 0x78, U(R(5)));
                if (id == 0x1024 && (mutation & 8)) obj[0xF4] ^= 1;
                if (id == 0x102C && (mutation & 16)) W(obj, 0x78, U(R(6)));
                if (id == 0x1028 && (mutation & 32)) *Global(0x10c7cd0) ^= 1;
            };
        },
        [](const void* c, Result&) { As<void(__thiscall*)(void*)>(c)(obj); },
        [](Result&) { CPed::ResetBlockE0Slot34(obj, deps); });

    Run("S47", 8192, [] {
            Arguments();
            W(Global(0x18a839c), 0, U(R(2)));
            onCall = [](u32 id) {
                if (id == 0x496EB0 && (mutation & 1)) W(obj, 0x6C, mutation);
                if (id == 0x49F330 && (mutation & 2)) W(obj, 0x6C, mutation >> 2);
            };
        },
        [](const void* c, Result& r) {
            r.value = As<u32(__thiscall*)(void*, u32, u32, u32, u32, u32)>(c)(obj, args[0], args[1], args[2], args[3], args[4]); },
        [](Result& r) { r.value = CPed::CreateObject6CSlot47(obj, args[0], args[1], args[2], args[3], args[4], deps); });

    Run("S48", 256, [] {},
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*)>(c)(obj); },
        [](Result& r) { r.value = CPed::ReturnOneSlot48(); });

    Run("S60", 4096, [] { Arguments(); },
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*, u32)>(c)(obj, Bits(floatArgument)); },
        [](Result& r) { r.value = CPed::ForwardFloatSlot60(obj, floatArgument, deps); });
    Run("S61", 4096, [] { Arguments(); },
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*, u32, u32)>(c)(obj, Bits(floatArgument), args[0]); },
        [](Result& r) { r.value = CPed::ForwardFloatSlot61(obj, floatArgument, args[0], deps); });
    Run("S62", 16384, [] { Arguments(); },
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*, u32)>(c)(obj, Bits(floatArgument)); },
        [](Result& r) { r.value = CPed::ForwardFloatSlot62(obj, floatArgument, deps); });

    Run("S63", 4096, [] { W(obj, 0x1F0, Pattern()); },
        [](const void* c, Result& r) { OriginalSt0(c, obj, r.extended); },
        [](Result& r) { RebuiltSt0(obj, r.extended); });

    Run("S73", 16384, [] {
            W(Global(0x10d0170), 0, Pick(6) ? 0 : 1);
            W(Global(0x10e1984), 0, 5); W(Global(0xe3447c), 0, Pick(6) ? 5 : 6);
            W(Global(0xf0e4a0), 0, Pick(6) ? 0 : 0x12);
            W(obj, 0x224, U(R(2)));
            // Null, a real member, and the pointer whose +0x60 wraps to zero.
            const u32 members[] = { 0, U(R(3)), U(R(4)), 0xFFFFFFA0 };
            W(obj, 0x228, members[Pick(4)]);
            onCall = [](u32 id) {
                if (id == 0x9C31D0 && (mutation & 1)) W(obj, 0x228, (mutation & 2) ? 0 : U(R(5)));
            };
        },
        [](const void* c, Result&) { As<void(__thiscall*)(void*)>(c)(obj); },
        [](Result&) { CPed::UpdateMembersSlot73(obj, deps); });

    Run("S75", 256, [] { W(Global(0x12308b0), 0, Random()); },
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*)>(c)(obj); },
        [](Result& r) { r.value = CPed::GetGlobalSlot75(deps); });
    Run("S76", 256, [] {},
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*)>(c)(obj); },
        [](Result& r) { r.value = U(CPed::GetAddressSlot76(deps)); });
    Run("S77", 256, [] {},
        [](const void* c, Result& r) { r.value = As<u32(__thiscall*)(void*)>(c)(obj); },
        [](Result& r) { r.value = U(CPed::GetAddressSlot77(deps)); });

    for (const auto& c : counts) std::printf("body %s cases=%llu\n", c.first.c_str(), c.second);
    std::printf("%s comparisons=%llu bodies=%u failures=%llu\n", failures ? "FAIL" : "PASS", comparisons, static_cast<unsigned>(counts.size()), failures);
    return failures ? 1 : 0;
}
