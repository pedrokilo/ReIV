// Isolated bank: complete original bodies of 26 non-virtual CPed methods and of
// CPlayerPed 0x009BFCC0/0x009BFD20 against CPed.cpp/CPlayerPed.cpp, bound through
// the production dependencies of source/hooks/ReplacementDepsPed.cpp.
// GTAIV.exe 1.0.7.0 is mapped into this process (never executed as a program); the
// original bodies run in place and only the entries of their callees are replaced
// by deterministic stubs, which log their arguments and change the objects so that
// re-reads are observed. Synthetic objects and globals.
// Compared: the whole arena and the globals, the call trace, the defined return
// value (AL or EAX), access violations (code and address), x87 status and MXCSR
// under varied MXCSR settings. Nothing is ignored or normalized.
//   check-methods.exe <GTAIV.exe>            rebuild called directly
//   check-methods.exe <GTAIV.exe> hooked     rebuild reached through its installed
//                                            hook (Replace, and Shadow where allowed)
//   check-methods.exe <GTAIV.exe> <name>     only that method, directly (mutations)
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
constexpr unsigned RegionSize = 0x1000, Regions = 17;
__declspec(align(16)) static unsigned char arena[RegionSize * Regions];
static unsigned char* const obj = arena;
static unsigned char* R(unsigned i) { return arena + RegionSize * (i + 1); } // 0..15
static void* vtables[16][64];
static const u32 globals[] = { 0x11DDE74, 0xDCEA38, 0xD8F340, 0xEBE034, 0x17237B0, 0x1666880 };

static u32 rng, stubRng, callIndex;
static bool stubsMutate;
static std::vector<u32> trace;
static u32 Step(u32& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static u32 Random() { return Step(rng); }
static u32 Pick(u32 n) { return Random() % n; }
static const u32 special[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 1, 0x807FFFFF, 0x00800000, 0x7F7FFFFF,
    0x7F800000, 0xFF800000, 0x7F800001, 0xFFA12345, 0x7FC00000, 0xFFC54321, 0x41200000, 0xC1200000 };
static u32 Value() { return Pick(3) ? special[Pick(16)] : Random(); }
static u32 PtrOrNull(unsigned region) { return Pick(4) ? U(R(region)) : 0; }

static void Change() {
    if (!stubsMutate || (Step(stubRng) & 1)) return;
    const u32 r = Step(stubRng), v = Step(stubRng);
    switch (r % 12) {
    case 0: W(obj, 0xB40, (v & 3) ? U(R(9)) : ((v & 4) ? U(R(14)) : 0)); break;
    case 1: W(obj, 0x7C4, (v & 1) ? U(R(7)) : U(R(14))); break;
    case 2: W(obj, 0x26C, v); break;
    case 3: W(obj, 0x264, v); break;
    case 4: W(obj, 0xE58, (v & 1) ? 0xFFFFFFFF : v); W(obj, 0xE5C, (v & 2) ? 0xFFFFFFFF : v >> 3); break;
    case 5: W(obj, 0x20, (v & 1) ? U(R(0)) : U(R(1))); break;
    case 6: W(obj, 0x29C, v); break;
    case 7: W(obj, 0xD70, (v & 1) ? U(R(11)) : 0); W(obj, 0xD74, (v & 2) ? U(R(12)) : 0); break;
    case 8: W(obj, 0xD34, v); W(obj, 0xD80, v); W(obj, 0xE50, v); break;
    case 9: W(obj, 0x224, (v & 1) ? U(R(4)) : U(R(15))); break;
    case 10: W(obj, 0xAB0, v); W(obj, 0xA70, v); break;
    case 11: W(R(5), 0x60 + 0x3D4, v % 5 - 2); break;
    }
}

static u32 Called(u32 id, std::initializer_list<u32> values, bool boolean = false) {
    trace.push_back(id);
    for (u32 v : values) trace.push_back(v);
    ++callIndex;
    Change();
    const u32 r = Step(stubRng);
    return boolean ? (r & 0xFFFFFF00u) | (r >> 29 & 1) : r;
}

#define THIS0(name, id, b) static u32 __fastcall name(u32 ecx, u32) { return Called(id, { ecx }, b); }
#define THIS1(name, id, b) static u32 __fastcall name(u32 ecx, u32, u32 a) { return Called(id, { ecx, a }, b); }
#define THIS2(name, id, b) static u32 __fastcall name(u32 ecx, u32, u32 a, u32 c) { return Called(id, { ecx, a, c }, b); }
#define THIS3(name, id, b) static u32 __fastcall name(u32 ecx, u32, u32 a, u32 c, u32 d) { return Called(id, { ecx, a, c, d }, b); }
THIS2(S686AD0, 0x686AD0, false)  THIS1(S9C5D60, 0x9C5D60, true)   THIS1(S9E6580, 0x9E6580, false)
THIS3(S8A6910, 0x8A6910, false)  THIS1(SC68930, 0xC68930, false)  THIS1(S9C5B00, 0x9C5B00, false)
THIS1(S9C5760, 0x9C5760, false)  THIS2(S8A57E0, 0x8A57E0, false)  THIS0(S8A5700, 0x8A5700, true)
THIS0(SA476B0, 0xA476B0, false)  THIS2(SABCFD0, 0xABCFD0, false)  THIS2(S426910, 0x426910, true)
THIS0(S9C3090, 0x9C3090, true)   THIS1(S5171A0, 0x5171A0, false)  THIS2(S6A3960, 0x6A3960, false)
THIS1(SA66C40, 0xA66C40, true)   THIS3(S9BF0D0, 0x9BF0D0, false)
static u32 __fastcall S89E250(u32 ecx, u32) { Called(0x89E250, { ecx }); return Step(stubRng) % 5 - 1; }
static u32 __cdecl S9E3000(u32 a, u32 b) { Called(0x9E3000, { a, b }); return Step(stubRng) % 4; }
static void __cdecl S89BD00(u32 a, u32 b) { Called(0x89BD00, { a, b }); }
static void __cdecl S9E3980(u32 a, u32 b, u32 c, u32 d) { Called(0x9E3980, { a, b, c, d }); }
static void __cdecl S9E30A0(u32 a, u32 b, u32 c) { Called(0x9E30A0, { a, b, c }); }
static void __cdecl S9E3540(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) { Called(0x9E3540, { a, b, c, d, e, f, g }); }
static u32 __cdecl S8788D0(u32 a) { Called(0x8788D0, { a }); return U(R(6)); }

// Virtual entries: offsets 0x0C (float or no argument), 0x10, 0x18, 0x60.
THIS1(VApply, 0x100C, false)  THIS1(VAttach, 0x1010, false)  THIS0(VQuery18, 0x1018, true)  THIS0(VQuery60, 0x1060, true)
static u32 __fastcall VTask(u32 ecx, u32) { const u32 r = Called(0x200C, { ecx }); return (r & 3) ? 0xDA : r >> 8; }

struct Stub { u32 va; void* code; };
static const Stub stubs[] = {
#define S(va) { 0x##va, reinterpret_cast<void*>(&S##va) }
    S(686AD0), S(9C5D60), S(9E6580), S(8A6910), { 0xC68930, reinterpret_cast<void*>(&SC68930) }, S(9C5B00), S(9C5760),
    S(8A57E0), S(8A5700), { 0xA476B0, reinterpret_cast<void*>(&SA476B0) }, { 0xABCFD0, reinterpret_cast<void*>(&SABCFD0) },
    S(426910), S(9C3090), S(5171A0), S(6A3960), { 0xA66C40, reinterpret_cast<void*>(&SA66C40) }, S(9BF0D0), S(89E250),
    S(9E3000), S(89BD00), S(9E3980), S(9E30A0), S(9E3540), S(8788D0),
#undef S
};

struct Patched { unsigned char* at; unsigned char saved[5]; };
static std::vector<Patched> patched;
static void Patch(std::initializer_list<u32> callees) {
    for (u32 va : callees) {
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
}
static void Unpatch() {
    for (const auto& p : patched) std::memcpy(p.at, p.saved, 5);
    patched.clear();
}

// ---- setup ----------------------------------------------------------------
static void World() {
    for (unsigned i = 0; i < sizeof arena; i += 4) W(arena, i, Value());
    for (u32 va : globals) W(Address(va), 0, Value());
    W(Address(0x17237B0), 0, _tls_index);
    W(Address(0x1666880), 0, U(R(13)));
    if (Pick(2)) W(Address(0xEBE034), 0, 0x3F800000);
    for (unsigned i = 0; i < sizeof tlsPad; ++i) tlsPad[i] = static_cast<unsigned char>(Random());

    W(obj, 0, U(vtables[0]));
    W(obj, 0x20, U(R(Pick(2))));
    for (unsigned i : { 0u, 1u }) W(R(i), 0x28, Value());
    W(obj, 0x6C, PtrOrNull(2));
    W(R(2), 0, U(vtables[2]));
    B(R(2), 0xE, Pick(3) == 0);
    W(obj, 0x1BC, PtrOrNull(3));
    if (Pick(2)) W(R(3), 0x28, 0x80 | (Random() & 0xFFFFFC3F));
    W(obj, 0x224, U(R(Pick(2) ? 4 : 15)));
    for (unsigned list : { 4u, 15u })
        for (unsigned i = 0; i < 5; ++i) W(R(list), 0x44 + i * 4, Pick(3) ? 0 : U(R(11 + Pick(2))));
    W(R(11), 8, PtrOrNull(12));
    W(R(12), 8, 0);
    W(R(11), 0, U(vtables[11]));
    W(R(12), 0, U(vtables[11]));
    W(obj, 0x228, PtrOrNull(5));
    W(R(5), 0x60 + 0x3D4, Pick(5) - 2);
    W(R(6), 0x228, PtrOrNull(5));
    for (unsigned i : { 7u, 14u }) {
        W(R(i), 0, U(vtables[7]));
        if (Pick(2)) W(R(i), 8, 0xFFFF0000 | (Random() & 0xFFFF));
        if (Pick(3) == 0) B(R(i), 8, 0xFF), B(R(i), 9, 0xFF);
    }
    W(obj, 0x7C4, U(R(Pick(2) ? 7 : 14)));
    if (Pick(3) == 0) W(obj, 0x7C4, 0);
    W(obj, 0x38, Pick(3) == 0 ? 0 : Pick(2) ? G32(obj, 0x7C4) : U(R(8)));
    W(obj, 0xA90, U(R(8)));
    W(R(8), 0, U(vtables[8]));
    W(obj, 0xB40, Pick(5) ? U(R(Pick(2) ? 9 : 14)) : 0);
    for (unsigned i : { 9u, 14u }) W(R(i), 0xFA0, Pick(2) ? U(obj) : Random());
    W(obj, 0xD30, PtrOrNull(10));
    for (unsigned i = 0; i < 4; ++i) W(obj, 0xD68 + i * 4, PtrOrNull(11));
    W(obj, 0xD78, PtrOrNull(13));
    if (Pick(2)) W(obj, 0xD34, 0);
    // Scalars that steer the branches.
    W(obj, 0x26C, Random());
    W(obj, 0x264, Random());
    if (Pick(2)) B(obj, 0x210, 0);
    if (Pick(2)) W(obj, 0x224 + 0, G32(obj, 0x224));
    if (Pick(2)) W(obj, 0xA84, Pick(4));
    B(obj, 0x1E2, Random());
    W(obj, 0x7C8, Pick(3) == 0 ? Value() : Pick(9));
    if (Pick(2)) W(obj, 0x7C8, 6);
    if (Pick(2)) W(obj, 0x7CC, G32(Address(0x11DDE74)) - 996 - Pick(10));
    if (Pick(2)) W(obj, 0xE58, 0xFFFFFFFF);
    if (Pick(2)) W(obj, 0xE5C, 0xFFFFFFFF);
    B(obj, 0xA70, Pick(5));
}

struct Method {
    const char* owner; const char* name; u32 va; int result; unsigned arguments; bool shadow;
    std::vector<u32> callees;
    u32 (*rebuilt)(u32 a, u32 b);
    void (*tune)();
};

static const reiv::game::PedMethodDependencies* deps;
static const reiv::game::PlayerPedInfoFlagDependencies* flagDeps;
static const float& AsFloat(const u32& bits) { return reinterpret_cast<const float&>(bits); }
#define VOID_(expr) [](u32 a, u32 b) -> u32 { (void)a; (void)b; expr; return 0; }
#define VALUE_(expr) [](u32 a, u32 b) -> u32 { (void)a; (void)b; return expr; }

static const std::vector<Method>& Methods() {
    static const std::vector<Method> all = {
        { "CPed", "GetByteA71", 0x89C0F0, 1, 0, true, {}, VALUE_(CPed::GetByteA71(obj)) },
        { "CPed", "SetByteA71", 0x89C0E0, 0, 1, true, {}, VOID_(CPed::SetByteA71(obj, static_cast<u8>(a))) },
        { "CPed", "SetFieldBB0To1B6", 0x89CE20, 0, 0, true, {}, VOID_(CPed::SetFieldBB0To1B6(obj)) },
        { "CPed", "GetBlock60Of228", 0x4389D0, 2, 0, true, {}, VALUE_(CPed::GetBlock60Of228(obj)) },
        { "CPed", "SetFloatAB0", 0x89D0F0, 0, 1, true, {}, VOID_(CPed::SetFloatAB0(obj, AsFloat(a))) },
        { "CPed", "SetFloatAB4", 0x89D110, 0, 1, true, {}, VOID_(CPed::SetFloatAB4(obj, AsFloat(a))) },
        { "CPed", "GetFieldB40IfFlag26C", 0x426AB0, 2, 0, true, {}, VALUE_(CPed::GetFieldB40IfFlag26C(obj)) },
        { "CPed", "SetState7C8", 0x89C390, 0, 2, true, {}, VOID_(CPed::SetState7C8(obj, a, *deps)) },
        { "CPed", "AttachMember7C0", 0x89C350, 0, 1, false, { 0x686AD0 }, VOID_(CPed::AttachMember7C0(obj, R(10), *deps)) },
        { "CPed", "AttachMember7C4", 0x89C370, 0, 1, false, { 0x686AD0 }, VOID_(CPed::AttachMember7C4(obj, R(10), *deps)) },
        { "CPed", "QueryObjectB40", 0x89DFB0, 1, 0, false, { 0x9C5D60 }, VALUE_(CPed::QueryObjectB40(obj, *deps)) },
        { "CPed", "SetTimedFloatA74", 0x89D040, 0, 1, true, {}, VOID_(CPed::SetTimedFloatA74(obj, AsFloat(a), *deps)) },
        { "CPed", "ReleaseListD68", 0x89E070, 0, 0, false, { 0x9E6580 }, VOID_(CPed::ReleaseListD68(obj, *deps)) },
        { "CPed", "ExpireState7C8", 0x8AACD0, 0, 0, false, { 0x8A6910 }, VOID_(CPed::ExpireState7C8(obj, *deps)) },
        { "CPed", "TestState210", 0x444410, 2, 0, true, {}, VALUE_(CPed::TestState210(obj)),
          [] { if (Pick(2)) W(obj, 0x224, 0); } },
        { "CPed", "CompareIndex264", 0x8A5700, 1, 0, false, { 0x89E250, 0x9E3000 }, VALUE_(CPed::CompareIndex264(obj, *deps)) },
        { "CPed", "TestFlags26C", 0x426A30, 2, 0, true, {}, VALUE_(CPed::TestFlags26C(obj)) },
        { "CPed", "ReleaseObjectD78", 0x89DC70, 0, 0, false, { 0xC68930 }, VOID_(CPed::ReleaseObjectD78(obj, *deps)) },
        { "CPed", "ReleaseSlotD30", 0x89C980, 0, 0, false, { 0x89BD00, 0x9E6580 }, VOID_(CPed::ReleaseSlotD30(obj, *deps)) },
        { "CPed", "DetachObjectB40", 0x89D8F0, 0, 1, false, { 0x9C5B00, 0x9C5760, 0x9E6580 },
          VOID_(CPed::DetachObjectB40(obj, a, *deps)) },
        { "CPed", "SetThresholdFlags214", 0x89E5A0, 0, 1, true, {}, VOID_(CPed::SetThresholdFlags214(obj, AsFloat(a), *deps)) },
        { "CPed", "ReleaseState264", 0x8AA480, 0, 1, false, { 0x8A5700, 0x9E3980, 0x9E30A0, 0x9E3540, 0x8A57E0 },
          VOID_(CPed::ReleaseState264(obj, static_cast<u8>(a), *deps)) },
        { "CPed", "DispatchTask38", 0x8AAC50, 2, 0, false, { 0xA476B0, 0xABCFD0, 0x8A6910 }, VALUE_(CPed::DispatchTask38(obj, *deps)),
          [] { if (Pick(2)) { if (!G32(obj, 0x7C4)) W(obj, 0x7C4, U(R(7))); W(obj, 0x38, G32(obj, 0x7C4)); } } },
        { "CPed", "UpdateMember7C4", 0x89C2C0, 0, 1, false, { 0x5171A0, 0x6A3960 },
          VOID_(CPed::UpdateMember7C4(obj, static_cast<u8>(a), *deps)) },
        { "CPed", "TestAvailability", 0x8A33F0, 1, 2, false, { 0x8788D0, 0xA66C40 },
          VALUE_(CPed::TestAvailability(obj, static_cast<u8>(a), static_cast<u8>(b), *deps)) },
        { "CPed", "ApplyHeadingAB0", 0x8A28B0, 0, 0, false, { 0x9C3090, 0x426910 }, VOID_(CPed::ApplyHeadingAB0(obj, *deps)),
          [] { if (Pick(2)) { W(obj, 0x7C8, Pick(5) - 1); B(obj, 0x26C, Random() & 0xFE);
                              W(R(0), 0x28, 0x41200000); W(R(1), 0x28, 0x41200000); } } },
        { "CPlayerPed", "SetInfoFlag200", 0x9BFCC0, 0, 1, false, { 0x9BF0D0 },
          VOID_(CPlayerPed::SetInfoFlag200(obj, static_cast<u8>(a), *flagDeps)) },
        { "CPlayerPed", "SetInfoFlag400", 0x9BFD20, 0, 1, false, { 0x9BF0D0 },
          VOID_(CPlayerPed::SetInfoFlag400(obj, static_cast<u8>(a), *flagDeps)) },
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
__declspec(align(16)) static unsigned char cleanState[512], afterState[512];

static Outcome Run(u32 seed, const Method& m, u32 (*call)(const void*, u32, u32), const void* target) {
    rng = seed * 2654435761u + 1;
    World();
    if (m.tune) m.tune();
    u32 a = Value(), b = Value();
    if (Pick(2)) a &= 0xFFFFFF00u;
    if (Pick(2)) b &= 0xFFFFFF00u;
    if (m.va == 0x89C350 || m.va == 0x89C370) a = U(R(10));
    stubRng = Random() | 1;
    stubsMutate = Pick(3) != 0;
    callIndex = 0;
    trace.clear();
    const u32 mxcsr = 0x1F80u | (Pick(4) << 13) | (Pick(2) ? 0x8040u : 0u);
    std::memcpy(cleanState + 24, &mxcsr, 4);
    Outcome out = {};
    faultAddress = 0;
    _fxrstor(cleanState);
    out.result = Guarded(call, target, a, b, &out.code);
    _fxsave(afterState);
    _mm_setcsr(0x1F80);
    out.status = G32(afterState, 2) & 0xFFFF;
    out.mxcsr = G32(afterState, 24);
    out.fault = out.code ? faultAddress : 0;
    if (m.result == 1) out.result &= 0xFF;
    if (m.result == 0) out.result = 0;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    for (u32 va : globals) {
        const auto* p = static_cast<unsigned char*>(Address(va));
        out.memory.insert(out.memory.end(), p, p + 4);
    }
    out.memory.insert(out.memory.end(), tlsPad, tlsPad + sizeof tlsPad);
    return out;
}

static const Method* current;
static u32 CallRebuilt(const void*, u32 a, u32 b) { return current->rebuilt(a, b); }
static u32 CallNative(const void* target, u32 a, u32 b) {
    switch (current->arguments) {
    case 0: return reinterpret_cast<u32(__fastcall*)(void*, void*)>(const_cast<void*>(target))(obj, nullptr);
    case 1: return reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(const_cast<void*>(target))(obj, nullptr, a);
    default: return reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32)>(const_cast<void*>(target))(obj, nullptr, a, b);
    }
}

static unsigned long long comparisons, failures, faults, calls;
static void Compare(const Method& m, u32 seed, const Outcome& o, const Outcome& r, const char* mode) {
    ++comparisons;
    const bool same = o.result == r.result && o.code == r.code && o.fault == r.fault && o.status == r.status &&
        o.mxcsr == r.mxcsr && o.trace == r.trace && o.memory == r.memory;
    if (same || ++failures > 20) return;
    std::printf("FAIL %s %s.%s seed=%u result=%x/%x code=%x/%x sw=%x/%x mxcsr=%x/%x trace=%u/%u memory=%d\n", mode, m.owner, m.name,
        seed, o.result, r.result, o.code, r.code, o.status, r.status, o.mxcsr, r.mxcsr,
        static_cast<unsigned>(o.trace.size()), static_cast<unsigned>(r.trace.size()), o.memory != r.memory);
}

int main(int count, char** argument) {
    if (count < 2 || !Load(argument[1])) { std::puts("usage: check-methods.exe <GTAIV.exe 1.0.7.0> [hooked]"); return 2; }
    const bool hooked = count > 2 && !std::strcmp(argument[2], "hooked");
    Map = TestMap;
    Sites();
    static const auto methodDeps = MakePedMethodDependencies();
    static const auto infoDeps = MakeInfoFlagDependencies();
    deps = &methodDeps;
    flagDeps = &infoDeps;
    for (unsigned t = 0; t < 16; ++t)
        for (unsigned i = 0; i < 64; ++i) vtables[t][i] = nullptr;
    vtables[0][0x0C / 4] = reinterpret_cast<void*>(&VApply);
    vtables[2][0x60 / 4] = reinterpret_cast<void*>(&VQuery60);
    vtables[7][0x10 / 4] = reinterpret_cast<void*>(&VAttach);
    vtables[8][0x18 / 4] = reinterpret_cast<void*>(&VQuery18);
    vtables[11][0x0C / 4] = reinterpret_cast<void*>(&VTask);
    auto* const block = reinterpret_cast<unsigned char* const*>(static_cast<std::uintptr_t>(__readfsdword(0x2C)))[_tls_index];
    if (block + 0x70 < tlsPad || block + 0x74 > tlsPad + sizeof tlsPad) { std::puts("TLS layout"); return 4; }
    _fxsave(cleanState);
    std::memset(cleanState + 2, 0, 2);

    constexpr unsigned Cases = 8192;
    const char* const only = count > 2 && !hooked ? argument[2] : nullptr;
    for (const Method& m : Methods()) {
        if (only && std::strcmp(only, m.name)) continue;
        current = &m;
        void* const at = Address(m.va);
        Patch({});
        for (u32 va : m.callees) Patch({ va });
        std::vector<Outcome> original;
        original.reserve(Cases);
        for (u32 s = 0; s < Cases; ++s) {
            original.push_back(Run(s, m, CallNative, at));
            faults += original.back().code != 0;
            calls += original.back().trace.size() != 0;
        }
        if (!hooked) {
            for (u32 s = 0; s < Cases; ++s) Compare(m, s, original[s], Run(s, m, CallRebuilt, nullptr), "direct");
        } else {
            Site* site = nullptr;
            for (Site* candidate : Sites())
                if (!std::strcmp(candidate->owner, m.owner) && !std::strcmp(candidate->name, m.name)) site = candidate;
            if (!site || site->va != m.va || site->shadow != m.shadow) { std::printf("FAIL site %s.%s\n", m.owner, m.name); return 1; }
            for (Mode mode : { Mode::Replace, Mode::Shadow }) {
                if (mode == Mode::Shadow && !m.shadow) continue;
                site->requested = mode;
                site->comparisons = site->mismatches = 0;
                if (const char* reason = Install(*site, at, delta)) { std::printf("FAIL install %s: %s\n", m.name, reason); return 1; }
                for (u32 s = 0; s < Cases; ++s)
                    Compare(m, s, original[s], Run(s, m, CallNative, at), mode == Mode::Replace ? "replace" : "shadow");
                if (mode == Mode::Shadow && (site->comparisons != static_cast<long>(Cases) || site->mismatches)) {
                    std::printf("FAIL shadow counters %s %ld %ld\n", m.name, site->comparisons, site->mismatches);
                    ++failures;
                }
                if (!Remove(*site)) { std::printf("FAIL remove %s\n", m.name); return 1; }
            }
        }
        Unpatch();
        std::printf("body %s.%s va=0x%06x cases=%u\n", m.owner, m.name, m.va, Cases);
    }
    if (hooked) ListUsed();
    std::printf("cases with calls=%llu faulting=%llu\n", calls, faults);
    if (failures) { std::printf("FAILED comparisons=%llu failures=%llu\n", comparisons, failures); return 1; }
    std::printf("PASS comparisons=%llu bodies=%u failures=0\n", comparisons, static_cast<unsigned>(Methods().size()));
    return 0;
}
