// Isolated comparison: copied original bodies (dependencies redirected) against the C++ reconstruction.
#include <Windows.h>
#include <cstdio>
#include <cstring>
#include "../../source/game/renderer/DrawLists/CDrawRectDC.h"
#include "../../build/drawrect-fixture.h"

using namespace reiv::game;
typedef unsigned int u32;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 rng = 0x1234567;
static u32 Next() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }
static const u32 edges[] = {0, 1, 2, 0x3FFF, 0x4000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0xFFFFC000, 0x01FFC000,
    0x3F800000, 0x7F800000, 0xFF800000, 0x7FC00001, 0x7F800001, 0x00000001, 0x007FFFFF, 0x80000001};
static const u32 edgeCount = sizeof edges / sizeof edges[0];
static u32 Value() { return (Next() & 1) ? edges[Next() % edgeCount] : Next(); }

static unsigned char object[64], arena[64];
static u32 sequence, emptyLow, emptyHigh;
static u32 logData[16], logCount;
static void Log(u32 v) { if (logCount < 16) logData[logCount] = v; ++logCount; }
static u32 Rel32(const void* p) { u32 v; memcpy(&v, p, 4); return v; }

// Mocks.
static void __cdecl Release(void* p) { Log(U(p)); Log(Rel32(object)); }
static void __cdecl Submit(const DrawRectBounds* r, const u32* c) {
    Log(U(r) - U(object)); Log(U(c) - U(object)); Log(Rel32(object + 8)); Log(*c);
}
static u32 sizes[2], sizeCall, mutateHeader, swapTable;
static u32 tableA[3], tableB[3];
static int __fastcall SizeA(void* self, void*) {
    Log(0xA); Log(U(self) - U(object)); Log(Rel32(object + 4));
    const u32 n = sizeCall++;
    if (mutateHeader) { u32 v = Rel32(object + 4) ^ (0x5A5A5A5Au + n); memcpy(object + 4, &v, 4); }
    if (swapTable) { u32 v = U(tableB); memcpy(object, &v, 4); }
    return static_cast<int>(sizes[n & 1]);
}
static int __fastcall SizeB(void* self, void*) {
    Log(0xB); Log(U(self) - U(object));
    return static_cast<int>(sizes[sizeCall++ & 1]);
}
static u32 newOffset, newIndex;
static void __fastcall Reserve(void* self, void*, u32 size, u32 argument) {
    Log(U(self) - U(arena)); Log(size); Log(argument); Log(Rel32(arena + 0x1C));
    memcpy(arena + 0x14, &newIndex, 4);
    memcpy(arena + 0x1C, &newOffset, 4);
}

// Original bodies.
static unsigned char* page;
enum { kCtor = 0, kDtor = 256, kDraw = 384, kSize = 448, kSlot5 = 480, kStub = 512, kAdd = 640, kNew = 768 };
static void Patch(unsigned char* body, u32 size, u32 original, u32 replacement, u32 expected) {
    u32 found = 0;
    for (u32 i = 0; i + 4 <= size; ++i) if (Rel32(body + i) == original) { memcpy(body + i, &replacement, 4); ++found; i += 3; }
    if (found != expected) { printf("Patch %08x expected %u found %u\n", original, expected, found); fflush(stdout); ExitProcess(4); }
}
static void Call(unsigned char* body, u32 offset, u32 originalTarget, u32 originalVa, const void* target) {
    if (body[offset] != 0xE8 || originalVa + offset + 5 + Rel32(body + offset + 1) != originalTarget) ExitProcess(5);
    u32 d = U(target) - U(body + offset + 5); memcpy(body + offset + 1, &d, 4);
}

static u32 comparisons, failures;
static void Check(bool same, const char* what, u32 n) {
    ++comparisons;
    if (!same && ++failures < 10) printf("Mismatch %s case %u\n", what, n);
}

struct Snapshot {
    unsigned char object[64], arena[64]; u32 sequence, low, high, result, logCount, log[16];
    void Take(u32 r) {
        memcpy(object, ::object, 64); memcpy(arena, ::arena, 64); sequence = ::sequence; low = emptyLow; high = emptyHigh;
        result = r; logCount = ::logCount; memcpy(log, logData, sizeof log);
    }
    bool operator==(const Snapshot& o) const { return !memcmp(this, &o, sizeof *this); }
};
static void Fill() {
    for (u32 i = 0; i < 64; i += 4) { u32 v = Value(); memcpy(object + i, &v, 4); v = Value(); memcpy(arena + i, &v, 4); }
    logCount = 0; memset(logData, 0, sizeof logData); sizeCall = 0;
}

int main() {
    page = static_cast<unsigned char*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!page) return 2;
    memset(page, 0xCC, 4096);
    memcpy(page + kCtor, FixtureConstruct, sizeof FixtureConstruct);
    memcpy(page + kDtor, FixtureDestructor, sizeof FixtureDestructor);
    memcpy(page + kDraw, FixtureDraw, sizeof FixtureDraw);
    memcpy(page + kSize, FixtureGetSize, sizeof FixtureGetSize);
    memcpy(page + kSlot5, FixtureSlot5, sizeof FixtureSlot5);
    memcpy(page + kStub, FixtureReturnFalse, sizeof FixtureReturnFalse);
    memcpy(page + kAdd, FixtureAdd, sizeof FixtureAdd);
    memcpy(page + kNew, FixtureNew, sizeof FixtureNew);
    Patch(page + kCtor, sizeof FixtureConstruct, 0x00EBE030, U(&emptyLow), 1);
    Patch(page + kCtor, sizeof FixtureConstruct, 0x00EBE02C, U(&emptyHigh), 1);
    Patch(page + kCtor, sizeof FixtureConstruct, 0x00F1023C, U(&sequence), 2);
    Call(page + kDtor, 0x11, 0x005B1C10, 0x007BF810, reinterpret_cast<const void*>(&Release));
    Call(page + kDraw, 0x08, 0x00853210, 0x007BF4A0, reinterpret_cast<const void*>(&Submit));
    Call(page + kNew, 0x1B, 0x007BDD50, 0x007BDD80, reinterpret_cast<const void*>(&Reserve));
    Patch(page + kNew, sizeof FixtureNew, 0x010FAF88, U(arena), 3);
    Patch(page + kNew, sizeof FixtureNew, 0x010FAF90, U(arena) + 0x08, 1);
    Patch(page + kNew, sizeof FixtureNew, 0x010FAF9C, U(arena) + 0x14, 2);
    Patch(page + kNew, sizeof FixtureNew, 0x010FAFA4, U(arena) + 0x1C, 4);
    FlushInstructionCache(GetCurrentProcess(), page, 4096);

    typedef void*(__thiscall* Ctor)(void*, const void*, u32);
    typedef void*(__thiscall* Dtor)(void*, u32);
    typedef void(__thiscall* Method)(void*);
    typedef u32(__thiscall* Query)(void*);
    typedef void*(__cdecl* New)(u32, u32);

    DrawRectDependencies deps = {0x00D50380, 0x00D55AB8, &sequence, reinterpret_cast<const float*>(&emptyLow),
        reinterpret_cast<const float*>(&emptyHigh), Release, Submit};
    DrawCommandDependencies commands = {arena, reinterpret_cast<void(__thiscall*)(void*, u32, u32)>(&Reserve)};
    CDrawRectDC* const self = reinterpret_cast<CDrawRectDC*>(object);
    static unsigned char savedObject[64], savedArena[64];
    Snapshot original, rebuilt;
    u32 perMethod[8] = {};

    // Constructor: external rectangle and every dword-aligned alias inside the 64-byte buffer (offsets 0..48).
    for (u32 n = 0; n < 200000; ++n) {
        Fill();
        u32 external[4] = {Value(), Value(), Value(), Value()}, externalCopy[4];
        memcpy(externalCopy, external, 16);
        const u32 alias = n % 14;
        const void* rect = alias == 13 ? static_cast<const void*>(external) : object + alias * 4;
        const u32 color = Value(), start = Value(), low = (n & 2) ? 0x49742400u : Value(), high = (n & 2) ? 0xC9742400u : Value();
        memcpy(savedObject, object, 64);
        sequence = start; emptyLow = low; emptyHigh = high;
        original.Take(U(reinterpret_cast<Ctor>(page + kCtor)(object, rect, color)) - U(object));
        memcpy(object, savedObject, 64); sequence = start;
        rebuilt.Take(U(self->Construct(static_cast<const DrawRectBounds*>(rect), color, deps)) - U(object));
        Check(original == rebuilt && !memcmp(external, externalCopy, 16), "Construct", n); ++perMethod[0];
    }
    // Deleting destructor.
    for (u32 n = 0; n < 8192; ++n) {
        Fill(); const u32 flags = n < 512 ? n : Value(); memcpy(savedObject, object, 64);
        original.Take(U(reinterpret_cast<Dtor>(page + kDtor)(object, flags)) - U(object));
        memcpy(object, savedObject, 64); logCount = 0; memset(logData, 0, sizeof logData);
        rebuilt.Take(U(self->DeletingDestructor(flags, deps)) - U(object));
        Check(original == rebuilt, "DeletingDestructor", n); ++perMethod[1];
    }
    // Draw.
    for (u32 n = 0; n < 4096; ++n) {
        Fill(); memcpy(savedObject, object, 64);
        reinterpret_cast<Method>(page + kDraw)(object); original.Take(0);
        memcpy(object, savedObject, 64); logCount = 0; memset(logData, 0, sizeof logData);
        self->Draw(deps); rebuilt.Take(0);
        Check(original == rebuilt, "Draw", n); ++perMethod[2];
    }
    // Constant slots.
    for (u32 n = 0; n < 256; ++n) {
        Fill(); memcpy(savedObject, object, 64);
        Check(reinterpret_cast<Query>(page + kSize)(object) == static_cast<u32>(CDrawRectDC::GetSize()) && !memcmp(object, savedObject, 64), "GetSize", n); ++perMethod[3];
        Check(reinterpret_cast<Query>(page + kSlot5)(object) == static_cast<u32>(CDrawRectDC::GetSlot5Value()) && !memcmp(object, savedObject, 64), "GetSlot5Value", n); ++perMethod[4];
        const bool stub = reinterpret_cast<bool(__thiscall*)(void*)>(page + kStub)(object);
        Check(stub == CBaseDC::ReturnFalse() && !memcmp(object, savedObject, 64), "ReturnFalse", n); ++perMethod[5];
    }
    // Add: fake vtables; the callee may rewrite the header and swap the vtable between the two calls.
    tableA[2] = U(reinterpret_cast<const void*>(&SizeA)); tableB[2] = U(reinterpret_cast<const void*>(&SizeB));
    for (u32 n = 0; n < 100000; ++n) {
        Fill();
        const u32 bounded = n / 8 % 96;
        sizes[0] = (n & 1) ? Value() : bounded;
        sizes[1] = (n % 3 == 0) ? Value() : sizes[0];
        mutateHeader = (n >> 1) & 1; swapTable = (n >> 2) & 1;
        const u32 table = U(tableA); memcpy(object, &table, 4); memcpy(savedObject, object, 64);
        reinterpret_cast<Method>(page + kAdd)(object); original.Take(0);
        memcpy(object, savedObject, 64); logCount = 0; memset(logData, 0, sizeof logData); sizeCall = 0;
        self->Add(); rebuilt.Take(0);
        Check(original == rebuilt, "Add", n); ++perMethod[6];
    }
    // operator new: both buffers, around the 0x180000 limit and with wrapping sizes.
    for (u32 n = 0; n < 100000; ++n) {
        Fill();
        const u32 size = n < 4096 ? n / 64 : ((n & 1) ? Value() : n % 256);
        const u32 argument = Value();
        newIndex = n & 1 ? 1 : 0;
        newOffset = (n % 3 == 0) ? Value() : 0x180000u - (n % 160);
        memcpy(savedArena, arena, 64);
        original.Take(U(reinterpret_cast<New>(page + kNew)(size, argument)));
        memcpy(arena, savedArena, 64); logCount = 0; memset(logData, 0, sizeof logData);
        rebuilt.Take(U(CBaseDC::OperatorNew(size, argument, commands)));
        Check(original == rebuilt, "OperatorNew", n); ++perMethod[7];
    }
    printf("{\"passed\":%s,\"comparisons\":%u,\"failures\":%u,\"per_method\":[%u,%u,%u,%u,%u,%u,%u,%u]}\n",
        failures ? "false" : "true", comparisons, failures, perMethod[0], perMethod[1], perMethod[2], perMethod[3], perMethod[4],
        perMethod[5], perMethod[6], perMethod[7]);
    return failures ? 1 : 0;
}
