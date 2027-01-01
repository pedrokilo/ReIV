// Isolated bank: complete original bodies of the second group of non-virtual
// routines (seven of CPed and CPlayerPed 0x009BFAF0) against CPed.cpp and
// CPlayerPed.cpp, bound through the production dependencies of
// source/hooks/ReplacementDepsPed.cpp. GTAIV.exe 1.0.7.0 is mapped into this
// process (never executed as a program); the original bodies run in place and only
// the entries of their callees are replaced by deterministic stubs. Synthetic
// objects and globals.
// Compared: the whole arena, the globals, the call trace, the
// defined return value (AL), access violations (code and address), x87 status and
// MXCSR, with varied MXCSR and x87 precision/rounding control.
// The only allowed differences, both explicit in the stubs:
//   - stack bytes the original never computes are not compared: the fourth
//     component of the vectors of 0x0089D270 and 0x009BFAF0; the input content of
//     callee outputs (0x00A58E60, virtual +0x10 of 0x0089D270, 0x008AB9C0); the
//     two buffers of 0x009E3540 when 0x008AB9C0 was not called;
//   - caller locals passed by pointer are compared by content, not by address.
//   check-routines.exe <GTAIV.exe>            rebuild called directly
//   check-routines.exe <GTAIV.exe> hooked     rebuild reached through its installed hook (Replace)
//   check-routines.exe <GTAIV.exe> <name>     only that routine, directly (mutations)
#include <windows.h>
#include <immintrin.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>
#include "../Hooks/hooked-copy.h"

using namespace reiv::hooks;
using reiv::game::CPed;
using reiv::game::CPlayerPed;
using u8 = std::uint8_t;
using u32 = std::uint32_t;

extern "C" unsigned long _tls_index;
__declspec(thread) unsigned char tlsPad[0x200];

static unsigned char* image;
static u32 delta;
static void* Address(u32 va) { return image + (va - 0x400000u); }
static void* BankMap(std::uint32_t va) { return Address(va); }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void B(void* p, unsigned o, u32 x) { static_cast<unsigned char*>(p)[o] = static_cast<unsigned char>(x); }

static bool Load(const char* path) {
    FILE* file = nullptr;
    if (fopen_s(&file, path, "rb") || !file) return false;
    std::vector<unsigned char> data;
    static unsigned char buffer[65536];
    for (std::size_t n; (n = std::fread(buffer, 1, sizeof buffer, file)) != 0;) data.insert(data.end(), buffer, buffer + n);
    std::fclose(file);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(data.data());
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(data.data() + dos->e_lfanew);
    if (nt->OptionalHeader.ImageBase != 0x400000u) return false;
    image = static_cast<unsigned char*>(VirtualAlloc(nullptr, nt->OptionalHeader.SizeOfImage,
                                                     MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!image) return false;
    delta = U(image) - 0x400000u;
    const auto* section = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section) {
        const u32 size = section->SizeOfRawData < section->Misc.VirtualSize || !section->Misc.VirtualSize
            ? section->SizeOfRawData : section->Misc.VirtualSize;
        std::memcpy(image + section->VirtualAddress, data.data() + section->PointerToRawData, size);
    }
    const auto& table = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    for (u32 at = 0; at + 8 <= table.Size;) {
        const auto* block = reinterpret_cast<const IMAGE_BASE_RELOCATION*>(image + table.VirtualAddress + at);
        if (!block->SizeOfBlock) break;
        const auto* entry = reinterpret_cast<const std::uint16_t*>(block + 1);
        for (u32 i = 0; i < (block->SizeOfBlock - 8) / 2; ++i)
            if ((entry[i] >> 12) == IMAGE_REL_BASED_HIGHLOW) {
                unsigned char* where = image + block->VirtualAddress + (entry[i] & 0xFFF);
                W(where, 0, G32(where) + delta);
            }
        at += block->SizeOfBlock;
    }
    return true;
}

// ---- synthetic world -----------------------------------------------------
constexpr unsigned RegionSize = 0x2000, Regions = 24;
__declspec(align(16)) static unsigned char arena[RegionSize * Regions];
static unsigned char* const obj = arena;
static unsigned char* R(unsigned i) { return arena + RegionSize * (i + 1); } // 0..22
static void* vtables[8][80];
struct Range { u32 va, dwords; };
static const Range globals[] = { { 0xDCB2AC, 1 }, { 0xD50398, 1 }, { 0xDCD0EC, 1 }, { 0xDCB2A8, 1 }, { 0x16394E4, 1 },
    { 0x108A340, 4 }, { 0xF36DB0, 4 }, { 0x15F73B0, 8 }, { 0xEBE008, 1 }, { 0xF27A40, 1 }, { 0x18A82AC, 1 }, { 0xE998B0, 1 },
    { 0x11DDE84, 1 }, { 0x11DDE74, 1 }, { 0xD50960, 1 }, { 0xD5A154, 1 }, { 0xDECD60, 1 } };

static u32 rng, stubRng;
static bool stubsMutate, buffersWritten;
static std::vector<u32> trace;
static u32 Step(u32& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static u32 Random() { return Step(rng); }
static u32 Pick(u32 n) { return Random() % n; }
static u32 Draw(u32 n) { return Step(stubRng) % n; }
static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 1, 0x807FFFFF, 0x00800000, 0x7F7FFFFF,
    0x7F800000, 0xFF800000, 0x7F800001, 0xFFA12345, 0x7FC00000, 0xFFC54321, 0x41200000, 0xC1200000 };
static u32 SmallFloat(u32 r) {
    const float f = (static_cast<int>(r % 4001) - 2000) * 0.0625f;
    u32 bits;
    std::memcpy(&bits, &f, 4);
    return bits;
}
static u32 ValueOf(u32& s) {
    switch (Step(s) % 4) {
    case 0: return special[Step(s) % 16];
    case 1: return Step(s);
    default: return SmallFloat(Step(s));
    }
}
static u32 Value() { return ValueOf(rng); }
static u32 PtrOrNull(unsigned region) { return Pick(4) ? U(R(region)) : 0; }

// Random writes made by the callees, so that re-reads of the caller are observed.
static void Change() {
    if (!stubsMutate || (Step(stubRng) & 1)) return;
    const u32 r = Step(stubRng), v = Step(stubRng);
    switch (r % 11) {
    case 0: W(obj, 0x7A8, v); break;
    case 1: W(obj, 0xA90, U(R(8 + (v & 1)))); break;
    case 2: W(obj, 0x224, U(R(4 + (v & 1)))); break;
    case 3: W(obj, 0x264, v); break;
    case 4: W(obj, 0x26C, v); break;
    case 5: W(obj, 0x20, U(R(v & 1))); break;
    case 6: W(obj, 0x38, (v & 1) ? G32(obj, 0x7C4) : (v & 2) ? 0 : v); break;
    case 7: W(obj, 0xB90, v % 5); W(obj, 0xBA8, v & 1 ? 0x47 : v); break;
    case 8: W(Address(0x11DDE74), 0, v); W(Address(0x11DDE84), 0, v * 7); break;
    case 9: W(Address(0xEBE008), 0, ValueOf(stubRng)); W(Address(0xDECD60), 0, ValueOf(stubRng)); break;
    case 10: W(obj, 0x2A0, v); break;
    }
}

static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    for (u32 v : values) trace.push_back(v);
    Change();
}
static u32 Boolean() { const u32 r = Step(stubRng); return (r & 0xFFFFFF00u) | (r >> 29 & 1); }
static u32 Word() { return Step(stubRng); }

#define THIS0(va, result) static u32 __fastcall S##va(u32 ecx, u32) { Log(0x##va, { ecx }); return result; }
#define THIS1(va, result) static u32 __fastcall S##va(u32 ecx, u32, u32 a) { Log(0x##va, { ecx, a }); return result; }
#define THIS2(va, result) static u32 __fastcall S##va(u32 ecx, u32, u32 a, u32 b) { Log(0x##va, { ecx, a, b }); return result; }
#define C0(va, result) static u32 __cdecl S##va() { Log(0x##va, {}); return result; }
#define C1(va, result) static u32 __cdecl S##va(u32 a) { Log(0x##va, { a }); return result; }
#define C2(va, result) static u32 __cdecl S##va(u32 a, u32 b) { Log(0x##va, { a, b }); return result; }
#define C3(va, result) static u32 __cdecl S##va(u32 a, u32 b, u32 c) { Log(0x##va, { a, b, c }); return result; }

THIS0(A58E00, Draw(4) == 0 ? 0 : Draw(2) ? Draw(100000) : Word())
static u32 __fastcall SA58E60(u32 ecx, u32, u32* list) { Log(0xA58E60, { ecx }); *list = Draw(5) ? U(R(10)) : 0; return Word(); }
static void __fastcall S8A0540(u32 ecx, u32, u32 entry, u32 length, u32 index) { Log(0x8A0540, { ecx, entry, length, index }); }
THIS0(9E86F0, U(R(6)))
static void __fastcall SA47C30(u32 ecx, u32, const u32* v) { Log(0xA47C30, { ecx, v[0], v[1], v[2] }); }
THIS0(89E1F0, Boolean())
THIS0(89E250, Draw(5) - 1)
C2(9E3000, Draw(3) == 0 ? 0xFFFFFFFF : Draw(8))
C2(9E3020, Word())
THIS2(8A57E0, Word())
static void __fastcall S8AB9C0(u32 ecx, u32, u32* first, u32* second) {
    Log(0x8AB9C0, { ecx });
    buffersWritten = true;
    for (unsigned i = 0; i < 4; ++i) { first[i] = Word(); second[i] = Word(); }
}
THIS1(8A5780, Word())
C1(9E30F0, (Word() & 0xFFFFFF00u) | Draw(4))
static void __cdecl S9E3540(u32 ped, u32 zero, u32 index, u32 mapped, u32 argument, const u32* first, const u32* second) {
    Log(0x9E3540, { ped, zero, index, mapped, argument });
    if (buffersWritten)
        for (unsigned i = 0; i < 4; ++i) { trace.push_back(first[i]); trace.push_back(second[i]); }
}
THIS0(8A5700, Boolean())
C2(A4B8D0, Word())
THIS1(89E980, U(R(12 + Draw(2))))
THIS1(89D1B0, Word())
THIS0(89F9C0, Word())
C1(A28660, Draw(6))
THIS1(426850, Draw(2) ? 0 : Word())
static void __cdecl S987730(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) { Log(0x987730, { a, b, c, d, e, f }); }
THIS2(9EBFF0, Draw(4) ? U(R(14)) : 0)
THIS2(426910, Boolean())
THIS0(89C780, Boolean())
THIS1(A4DBC0, Word())
THIS0(444410, Boolean())
C0(445FD0, Boolean())
C1(80E600, Boolean())
static u32 __cdecl S812700(u32 a, u32 b, u32 c, u32 d, u32 e) { Log(0x812700, { a, b, c, d, e }); return Word(); }
C3(810DC0, Word())
C3(80E720, Word())
static void __cdecl S7E6DF0(u32 text, u32 wide) { Log(0x7E6DF0, { text, wide }); }
C3(811200, Word())
C2(80E620, Word())
static void __cdecl S81CA00(const u32* position, u32 radius, u32 a, u32* count, u32 limit, u32* entries, u32 b, u32 c, u32 d, u32 e, u32 f) {
    Log(0x81CA00, { position[0], position[1], position[2], radius, a, limit, b, c, d, e, f });
    *count = Draw(7);
    for (unsigned i = 0; i < 6; ++i) entries[i] = U(R(16 + Draw(6)));
}
C1(A26FC0, Draw(4) ? U(R(22)) : 0)

// Virtual entries.
static u32 __fastcall VGetOwner(u32 ecx, u32) { Log(0x10A0, { ecx }); return Draw(3) ? U(R(7)) : 0; }   // obj +0xA0
static u32 __fastcall VGetData(u32 ecx, u32) { Log(0x10E0, { ecx }); return U(R(11)); }                   // owner +0xE0
static u32 __fastcall VNotify(u32 ecx, u32) { Log(0x10D0, { ecx }); return Word(); }                      // obj +0xD0
static void __fastcall VRead(u32 ecx, u32, u32* vector, u32 step) {                                      // member +0x10
    Log(0x2010, { ecx, step });
    for (unsigned i = 0; i < 4; ++i) vector[i] = ValueOf(stubRng);
}
static u32 __fastcall VSettle(u32 ecx, u32) {                                                            // member +0x04
    Log(0x2004, { ecx });
    if (Draw(2)) { W(R(8), 4, ValueOf(stubRng)); W(R(9), 8, ValueOf(stubRng)); }
    return Word();
}
static float __fastcall VScale(u32 ecx, u32) {                                                           // source +0x24
    Log(0x3024, { ecx });
    const u32 bits = ValueOf(stubRng);
    return reinterpret_cast<const float&>(bits);
}
static u32 __fastcall VKind(u32 ecx, u32) { Log(0x400C, { ecx }); return Draw(2) ? 0x390 : Draw(0x400); } // entry +0x0C

struct Stub { u32 va; void* code; };
static const Stub stubs[] = {
#define S(va) { 0x##va, reinterpret_cast<void*>(&S##va) }
    S(A58E00), S(A58E60), S(8A0540), S(9E86F0), S(A47C30), S(89E1F0), S(89E250), S(9E3000), S(9E3020), S(8A57E0), S(8AB9C0),
    S(8A5780), S(9E30F0), S(9E3540), S(8A5700), S(A4B8D0), S(89E980), S(89D1B0), S(89F9C0), S(A28660), S(426850), S(987730),
    S(9EBFF0), S(426910), S(89C780), S(A4DBC0), S(444410), S(445FD0), S(80E600), S(812700), S(810DC0), S(80E720), S(7E6DF0),
    S(811200), S(80E620), S(81CA00), S(A26FC0),
#undef S
};

struct Patched { unsigned char* at; unsigned char saved[5]; };
static std::vector<Patched> patched;
static void Patch(u32 va) {
    const Stub* stub = nullptr;
    for (const auto& s : stubs)
        if (s.va == va) stub = &s;
    if (!stub) { std::printf("missing stub %08x\n", va); std::exit(3); }
    Patched p;
    p.at = static_cast<unsigned char*>(Address(va));
    std::memcpy(p.saved, p.at, 5);
    p.at[0] = 0xE9;
    W(p.at, 1, U(stub->code) - (U(p.at) + 5));
    patched.push_back(p);
}
static void Unpatch() {
    for (const auto& p : patched) std::memcpy(p.at, p.saved, 5);
    patched.clear();
}

// ---- setup ----------------------------------------------------------------
static void World() {
    for (unsigned i = 0; i < sizeof arena; i += 4) W(arena, i, Value());
    for (const Range& g : globals)
        for (u32 i = 0; i < g.dwords; ++i) W(Address(g.va), i * 4, Value());

    W(obj, 0, U(vtables[0]));
    W(obj, 0x20, U(R(Pick(2))));
    W(obj, 0x38, Pick(3) == 0 ? 0 : Value());
    if (Pick(3) == 0) W(obj, 0x38, G32(obj, 0x7C4));
    W(obj, 0x6C, PtrOrNull(2));
    B(R(2), 0xE, Pick(3) == 0);
    W(obj, 0x78, U(R(3)));
    W(obj, 0x100, PtrOrNull(11));
    W(obj, 0x21C, U(R(3)));
    if (Pick(3)) W(R(3), 0x12C, 2);
    W(obj, 0x224, U(R(4 + Pick(2))));
    for (unsigned list : { 4u, 5u })
        for (unsigned i = 0; i < 5; ++i) W(R(list), 0x44 + i * 4, Pick(3) ? 0 : U(R(13)));
    W(R(13), 0, U(vtables[4]));
    W(R(6), 0, U(vtables[3]));
    W(R(7), 0, U(vtables[1]));
    W(R(8), 0, U(vtables[2]));
    W(R(9), 0, U(vtables[2]));
    W(obj, 0xA90, U(R(8 + Pick(2))));
    W(obj, 0xB40, Pick(3) ? U(R(14)) : 0);
    W(R(14), 0x20, U(R(15)));
    W(R(10), 0x24, Pick(6));
    W(R(10), 0x20, U(R(11)));
    for (unsigned i = 0; i < 6; ++i) {
        W(R(11), i * 4, Pick(4) ? U(R(16 + i)) : 0);
        if (Pick(3)) B(R(16 + i), 0, 0x16);
    }
    for (unsigned i = 16; i < 22; ++i) {
        B(R(i), 0x1108, Pick(4));
        const u32 kind = Pick(6);
        W(R(i), 0x28, (Random() & ~(0x1Fu << 10)) | (kind << 10));
        W(R(i), 0x20, U(R(Pick(2) ? 15 : 1)));
    }
    // 0x008AC9D0 and the branch scalars.
    if (Pick(2)) W(obj, 0xE58, 0xFFFFFFFF);
    if (Pick(2)) W(obj, 0xE5C, 0xFFFFFFFF);
    W(obj, 0x264, Random());
    W(obj, 0x26C, Random());
    B(obj, 0x1E2, Random());
    B(obj, 0x2A2, Random() & 0xFE);
    if (Pick(6) == 0) B(obj, 0x2A2, 1);
    W(obj, 0xA84, Pick(4));
    B(obj, 0x211, Pick(6) == 0);
    B(obj, 0x218, Pick(2));
    B(obj, 0x219, Pick(2));
    W(obj, 0x228, PtrOrNull(3));
    if (Pick(2)) W(obj, 0xBA8, 0x47);
    W(obj, 0xB90, Pick(5));
    if (Pick(8) == 0) W(obj, 0xB90, Random());
    const u32 model = Pick(8);
    std::memcpy(obj + 0x2E, &model, 2);
    for (u32 i = 0; i < 8; ++i) W(Address(0x15F73B0), i * 4, U(R(3)));
    B(Address(0xF27A40), 0, Pick(6) != 0);
    // Pool of 0x00446970: the object sits at a random index.
    const u32 stride = 0x10 + Pick(0x200), index = Pick(0x100);
    W(Address(0x18A82AC), 0, U(R(22)));
    W(R(22), 0, U(obj) - index * stride);
    W(R(22), 4, U(R(23 - 1)) + 0x100);
    W(R(22), 0xC, stride);
}

struct Routine {
    const char* owner; const char* name; u32 va; int result; unsigned arguments;
    std::vector<u32> callees;
    void (*tune)(u32& a);
};

static const reiv::game::PedRoutineDependencies* deps;
static const reiv::game::PlayerPedScanDependencies* scanDeps;

static const std::vector<Routine>& Routines() {
    static const std::vector<Routine> all = {
        { "CPed", "UpdateFloatD38", 0x8A0720, 0, 0, { 0xA58E00, 0xA58E60, 0x8A0540 }, nullptr },
        { "CPed", "ApplyScaledVectorA90", 0x89D270, 0, 1, { 0x9E86F0, 0xA47C30 },
          [](u32& a) { a = Value(); if (Pick(2)) B(obj, 0x1E2, Random() & 0xF1); } },
        { "CPed", "SetState264", 0x8AC9D0, 1, 1,
          { 0x89E1F0, 0x89E250, 0x9E3000, 0x9E3020, 0x8A57E0, 0x8AB9C0, 0x8A5780, 0x9E30F0, 0x9E3540, 0x8A5700 },
          [](u32& a) { a = Pick(3) ? Random() : 0xFFFFFFFF; } },
        { "CPed", "CopyMatrix", 0x8A4D00, 1, 2, { 0xA4B8D0, 0x89E980 }, nullptr },
        { "CPed", "UpdateStateB90", 0x8A08A0, 0, 0, { 0x89D1B0, 0x89F9C0, 0xA28660, 0x426850, 0x987730 },
          [](u32&) { if (Pick(2)) W(obj, 0x6C, 0); } },
        { "CPed", "UpdateVectorBE0", 0x89FE30, 0, 0, { 0x9EBFF0, 0x426910, 0x89C780, 0xA4DBC0 }, nullptr },
        { "CPed", "UpdateHandle7A8", 0x446970, 0, 0,
          { 0x444410, 0x445FD0, 0x80E600, 0x812700, 0x810DC0, 0x80E720, 0x7E6DF0, 0x811200, 0x80E620 },
          [](u32&) { if (Pick(2)) B(obj, 0x26C, Random() & 0xFB); } },
        { "CPlayerPed", "ScanNearbyEntries", 0x9BFAF0, 0, 0, { 0x81CA00, 0xA26FC0 }, nullptr },
    };
    return all;
}

// ---- execution and comparison ----------------------------------------------
struct Outcome {
    u32 result, code, fault, status, mxcsr;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
};
static u32 faultAddress;
static int Filter(EXCEPTION_POINTERS* info) {
    faultAddress = info->ExceptionRecord->NumberParameters > 1 ? static_cast<u32>(info->ExceptionRecord->ExceptionInformation[1]) : 0;
    return info->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH;
}
static u32 Guarded(u32 (*call)(const void*, u32, u32), const void* target, u32 a, u32 b, u32* code) {
    __try { return call(target, a, b); }
    __except (Filter(GetExceptionInformation())) { *code = GetExceptionCode(); return 0; }
}
__declspec(align(16)) static unsigned char cleanState[512], afterState[512], runState[512];

static const Routine* current;
static Outcome Run(u32 seed, const Routine& m, u32 (*call)(const void*, u32, u32), const void* target) {
    rng = seed * 2654435761u + 1;
    World();
    u32 a = Value(), b = Value();
    if (m.va == 0x8A4D00) {
        // Output buffer, sometimes overlapping the source matrix.
        a = Pick(4) ? U(R(21)) : U(R(Pick(2))) + 4 * Pick(4);
        if (Pick(3) == 0) a = U(R(12)) + 4 * Pick(4);
    }
    if (m.tune) m.tune(a);
    stubRng = Random() | 1;
    stubsMutate = Pick(3) != 0;
    buffersWritten = false;
    trace.clear();
    const u32 mxcsr = 0x1F80u | (Pick(4) << 13) | (Pick(2) ? 0x8040u : 0u);
    const std::uint16_t control = static_cast<std::uint16_t>(0x007F | (Pick(2) ? 0x200 : Pick(2) ? 0x300 : 0) | (Pick(4) << 10));
    std::memcpy(runState, cleanState, sizeof runState);
    std::memcpy(runState, &control, 2);
    std::memcpy(runState + 24, &mxcsr, 4);
    Outcome out = {};
    faultAddress = 0;
    _fxrstor(runState);
    out.result = Guarded(call, target, a, b, &out.code);
    _fxsave(afterState);
    _fxrstor(cleanState);
    _mm_setcsr(0x1F80);
    out.status = G32(afterState, 2) & 0xFFFF;
    out.mxcsr = G32(afterState, 24);
    out.fault = out.code ? faultAddress : 0;
    if (m.result == 1) out.result &= 0xFF;
    else out.result = 0;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    for (const Range& g : globals) {
        const auto* p = static_cast<unsigned char*>(Address(g.va));
        out.memory.insert(out.memory.end(), p, p + g.dwords * 4);
    }
    return out;
}

static u32 CallRebuilt(const void*, u32 a, u32 b) {
    void* const pointer = reinterpret_cast<void*>(static_cast<std::uintptr_t>(a));
    switch (current->va) {
    case 0x8A0720: CPed::UpdateFloatD38(obj, *deps); return 0;
    case 0x89D270: CPed::ApplyScaledVectorA90(obj, reinterpret_cast<const float&>(a), *deps); return 0;
    case 0x8AC9D0: return CPed::SetState264(obj, a, *deps);
    case 0x8A4D00: return CPed::CopyMatrix(obj, pointer, b, *deps);
    case 0x8A08A0: CPed::UpdateStateB90(obj, *deps); return 0;
    case 0x89FE30: CPed::UpdateVectorBE0(obj, *deps); return 0;
    case 0x446970: CPed::UpdateHandle7A8(obj, *deps); return 0;
    case 0x9BFAF0: CPlayerPed::ScanNearbyEntries(obj, *scanDeps); return 0;
    }
    return 0;
}
static u32 CallNative(const void* target, u32 a, u32 b) {
    switch (current->arguments) {
    case 0: return reinterpret_cast<u32(__fastcall*)(void*, void*)>(const_cast<void*>(target))(obj, nullptr);
    case 1: return reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(const_cast<void*>(target))(obj, nullptr, a);
    default: return reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32)>(const_cast<void*>(target))(obj, nullptr, a, b);
    }
}

static unsigned long long comparisons, failures, faults, calls;
static void Compare(const Routine& m, u32 seed, const Outcome& o, const Outcome& r, const char* mode) {
    ++comparisons;
    const bool same = o.result == r.result && o.code == r.code && o.fault == r.fault && o.status == r.status &&
        o.mxcsr == r.mxcsr && o.trace == r.trace && o.memory == r.memory;
    if (same || ++failures > 20) return;
    std::printf("FAIL %s %s.%s seed=%u result=%x/%x code=%x/%x sw=%x/%x mxcsr=%x/%x trace=%u/%u memory=%d\n", mode, m.owner, m.name,
        seed, o.result, r.result, o.code, r.code, o.status, r.status, o.mxcsr, r.mxcsr,
        static_cast<unsigned>(o.trace.size()), static_cast<unsigned>(r.trace.size()), o.memory != r.memory);
    for (std::size_t i = 0; i < o.trace.size() && i < r.trace.size(); ++i)
        if (o.trace[i] != r.trace[i]) { std::printf("  trace[%u] %x/%x\n", static_cast<unsigned>(i), o.trace[i], r.trace[i]); break; }
    for (std::size_t i = 0; i < o.memory.size(); ++i)
        if (o.memory[i] != r.memory[i]) { std::printf("  memory[%x] %02x/%02x\n", static_cast<unsigned>(i), o.memory[i], r.memory[i]); break; }
}

int main(int count, char** argument) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (count < 2 || !Load(argument[1])) { std::puts("usage: check-routines.exe <GTAIV.exe 1.0.7.0> [hooked]"); return 2; }
    const bool hooked = count > 2 && !std::strcmp(argument[2], "hooked");
    Map = TestMap;
    Sites();
    static const auto routineDeps = MakePedRoutineDependencies();
    static const auto playerDeps = MakeScanDependencies();
    deps = &routineDeps;
    scanDeps = &playerDeps;
    vtables[0][0xA0 / 4] = reinterpret_cast<void*>(&VGetOwner);
    vtables[0][0xD0 / 4] = reinterpret_cast<void*>(&VNotify);
    vtables[1][0xE0 / 4] = reinterpret_cast<void*>(&VGetData);
    vtables[2][0x04 / 4] = reinterpret_cast<void*>(&VSettle);
    vtables[2][0x10 / 4] = reinterpret_cast<void*>(&VRead);
    vtables[3][0x24 / 4] = reinterpret_cast<void*>(&VScale);
    vtables[4][0x0C / 4] = reinterpret_cast<void*>(&VKind);
    // 0x00446970 passes an address inside the first TLS block to stubs that only log it.
    _fxsave(cleanState);
    std::memset(cleanState + 2, 0, 2);

    constexpr unsigned Cases = 8192;
    const char* const only = count > 2 && !hooked ? argument[2] : nullptr;
    for (const Routine& m : Routines()) {
        if (only && std::strcmp(only, m.name)) continue;
        current = &m;
        void* const at = Address(m.va);
        for (u32 va : m.callees) Patch(va);
        unsigned long long faulting = 0;
        std::vector<unsigned> reached(m.callees.size(), 0);
        Site* site = nullptr;
        if (hooked) {
            for (Site* candidate : Sites())
                if (!std::strcmp(candidate->owner, m.owner) && !std::strcmp(candidate->name, m.name)) site = candidate;
            if (!site || site->va != m.va || site->shadow) { std::printf("FAIL site %s.%s\n", m.owner, m.name); return 1; }
            site->requested = Mode::Replace;
        }
        // One case at a time: the original, then the rebuild (through the hook
        // installed and removed around it in hooked mode).
        for (u32 s = 0; s < Cases; ++s) {
            const Outcome original = Run(s, m, CallNative, at);
            faulting += original.code != 0;
            calls += original.trace.size() != 0;
            for (std::size_t c = 0; c < m.callees.size(); ++c)
                for (u32 v : original.trace) if (v == m.callees[c]) { ++reached[c]; break; }
            if (!hooked) {
                Compare(m, s, original, Run(s, m, CallRebuilt, nullptr), "direct");
                continue;
            }
            if (const char* reason = Install(*site, at, delta)) { std::printf("FAIL install %s: %s\n", m.name, reason); return 1; }
            Compare(m, s, original, Run(s, m, CallNative, at), "replace");
            if (!Remove(*site)) { std::printf("FAIL remove %s\n", m.name); return 1; }
        }
        faults += faulting;
        Unpatch();
        // Every callee must be reached by some case, or a branch was never exercised.
        for (std::size_t c = 0; c < reached.size(); ++c)
            if (!reached[c]) { std::printf("FAIL unreached %s.%s %08x\n", m.owner, m.name, m.callees[c]); ++failures; }
            else std::printf("  reached %08x in %u cases\n", m.callees[c], reached[c]);
        std::printf("body %s.%s va=0x%06x cases=%u faulting=%llu\n", m.owner, m.name, m.va, Cases, faulting);
    }
    if (hooked) ListUsed();
    std::printf("cases with calls=%llu faulting=%llu\n", calls, faults);
    if (failures) { std::printf("FAILED comparisons=%llu failures=%llu\n", comparisons, failures); return 1; }
    std::printf("PASS comparisons=%llu bodies=%u failures=0\n", comparisons, static_cast<unsigned>(Routines().size()));
    return 0;
}
