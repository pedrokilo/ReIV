// Isolated comparison: copied original bodies (dependencies redirected) against the C++ reconstruction.
#include <Windows.h>
#include <cstdio>
#include <cstring>
#include "../../source/game/renderer/DrawLists/CDrawSpriteDC.h"
#include "../../build/drawsprite-fixture.h"

using namespace reiv::game;
typedef unsigned int u32;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 rng = 0x7654321;
static u32 Next() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }
static const u32 edges[] = {0, 1, 2, 0x3FFF, 0x4000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0xFFFFC000, 0x01FFC000,
    0x3F800000, 0x7F800000, 0xFF800000, 0x7FC00001, 0x7F800001, 0x00000001, 0x007FFFFF, 0x80000001};
static const u32 edgeCount = sizeof edges / sizeof edges[0];
static u32 Value() { return (Next() & 1) ? edges[Next() % edgeCount] : Next(); }

static unsigned char object[64];
static u32 sequence;
static u32 logData[24], logCount;
static void Log(u32 v) { if (logCount < 24) logData[logCount] = v; ++logCount; }
static u32 Rel32(const void* p) { u32 v; memcpy(&v, p, 4); return v; }

// Mocks. Each render call may rewrite the texture so that the reloads in Draw are observable.
static u32 textureAfter[3];
static void SetTexture(u32 v) { memcpy(object + 0x28, &v, 4); }
static void __cdecl Release(void* p) { Log(U(p)); Log(Rel32(object)); }
static void __cdecl Bind(u32 texture) { Log(1); Log(texture); SetTexture(textureAfter[0]); }
static void __cdecl Begin() { Log(2); SetTexture(textureAfter[1]); }
static void __cdecl Submit(const DrawSpriteVertex* a, const DrawSpriteVertex* b, const DrawSpriteVertex* c,
    const DrawSpriteVertex* d, const u32* color) {
    Log(3); Log(U(a) - U(object)); Log(U(b) - U(object)); Log(U(c) - U(object)); Log(U(d) - U(object));
    Log(U(color) - U(object)); Log(*color); Log(Rel32(object + 0x28)); SetTexture(textureAfter[2]);
}
static void __cdecl End() { Log(4); Log(Rel32(object + 0x28)); }

// Original bodies.
static unsigned char* page;
enum { kCtor = 0, kDtor = 256, kDraw = 384, kSize = 512, kSlot5 = 544, kStub = 576 };
static void Patch(unsigned char* body, u32 size, u32 original, u32 replacement, u32 expected) {
    u32 found = 0;
    for (u32 i = 0; i + 4 <= size; ++i) if (Rel32(body + i) == original) { memcpy(body + i, &replacement, 4); ++found; i += 3; }
    if (found != expected) { printf("Patch %08x expected %u found %u\n", original, expected, found); fflush(stdout); ExitProcess(4); }
}
// Redirects a CALL (E8) or tail JMP (E9).
static void Redirect(unsigned char* body, u32 offset, unsigned char opcode, u32 originalTarget, u32 originalVa, const void* target) {
    if (body[offset] != opcode || originalVa + offset + 5 + Rel32(body + offset + 1) != originalTarget) ExitProcess(5);
    u32 d = U(target) - U(body + offset + 5); memcpy(body + offset + 1, &d, 4);
}

static u32 comparisons, failures;
static void Check(bool same, const char* what, u32 n) {
    ++comparisons;
    if (!same && ++failures < 10) printf("Mismatch %s case %u\n", what, n);
}

struct Snapshot {
    unsigned char object[64]; u32 sequence, result, logCount, log[24];
    void Take(u32 r) {
        memcpy(object, ::object, 64); sequence = ::sequence; result = r; logCount = ::logCount; memcpy(log, logData, sizeof log);
    }
    bool operator==(const Snapshot& o) const { return !memcmp(this, &o, sizeof *this); }
};
static void ClearLog() { logCount = 0; memset(logData, 0, sizeof logData); }
static void Fill() {
    for (u32 i = 0; i < 64; i += 4) { u32 v = Value(); memcpy(object + i, &v, 4); }
    ClearLog();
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
    Patch(page + kCtor, sizeof FixtureConstruct, 0x00F1023C, U(&sequence), 2);
    Redirect(page + kDtor, 0x11, 0xE8, 0x005B1C10, 0x007BF810, reinterpret_cast<const void*>(&Release));
    Redirect(page + kDraw, 0x07, 0xE8, 0x00627FB0, 0x007BF270, reinterpret_cast<const void*>(&Bind));
    Redirect(page + kDraw, 0x15, 0xE8, 0x00852540, 0x007BF270, reinterpret_cast<const void*>(&Begin));
    Redirect(page + kDraw, 0x2E, 0xE8, 0x00852590, 0x007BF270, reinterpret_cast<const void*>(&Submit));
    Redirect(page + kDraw, 0x3D, 0xE9, 0x00852570, 0x007BF270, reinterpret_cast<const void*>(&End));
    FlushInstructionCache(GetCurrentProcess(), page, 4096);

    typedef void*(__thiscall* Ctor)(void*, const void*, const void*, const void*, const void*, u32, u32);
    typedef void*(__thiscall* Dtor)(void*, u32);
    typedef void(__thiscall* Method)(void*);
    typedef u32(__thiscall* Query)(void*);

    DrawSpriteDependencies deps = {0x00D50380, 0x00D55A64, &sequence, Release, Bind, Begin, Submit, End};
    CDrawSpriteDC* const self = reinterpret_cast<CDrawSpriteDC*>(object);
    static unsigned char savedObject[64];
    Snapshot original, rebuilt;
    u32 perMethod[6] = {};

    // Constructor: each of the four sources is external or any dword-aligned alias inside the buffer (offsets 0..56).
    for (u32 n = 0; n < 200000; ++n) {
        Fill();
        u32 external[8], externalCopy[8];
        for (u32 i = 0; i < 8; ++i) external[i] = Value();
        memcpy(externalCopy, external, sizeof external);
        const DrawSpriteVertex* sources[4];
        for (u32 i = 0; i < 4; ++i) {
            const u32 alias = Next() % 30;
            sources[i] = reinterpret_cast<const DrawSpriteVertex*>(alias < 15 ? static_cast<const void*>(object + alias * 4)
                : static_cast<const void*>(external + i * 2));
        }
        const u32 color = Value(), texture = Value(), start = Value();
        memcpy(savedObject, object, 64);
        sequence = start;
        original.Take(U(reinterpret_cast<Ctor>(page + kCtor)(object, sources[0], sources[1], sources[2], sources[3], color, texture)) - U(object));
        memcpy(object, savedObject, 64); sequence = start;
        rebuilt.Take(U(self->Construct(sources[0], sources[1], sources[2], sources[3], color, texture, deps)) - U(object));
        Check(original == rebuilt && !memcmp(external, externalCopy, sizeof external), "Construct", n); ++perMethod[0];
    }
    // Deleting destructor.
    for (u32 n = 0; n < 8192; ++n) {
        Fill(); const u32 flags = n < 512 ? n : Value(); memcpy(savedObject, object, 64);
        original.Take(U(reinterpret_cast<Dtor>(page + kDtor)(object, flags)) - U(object));
        memcpy(object, savedObject, 64); ClearLog();
        rebuilt.Take(U(self->DeletingDestructor(flags, deps)) - U(object));
        Check(original == rebuilt, "DeletingDestructor", n); ++perMethod[1];
    }
    // Draw: every zero/non-zero combination of the texture before and after each external call.
    u32 paths[16] = {};
    for (u32 n = 0; n < 65536; ++n) {
        Fill();
        SetTexture((n & 1) ? (Value() | 1) : 0);
        for (u32 i = 0; i < 3; ++i) textureAfter[i] = (n & (2u << i)) ? (Value() | 1) : 0;
        memcpy(savedObject, object, 64);
        reinterpret_cast<Method>(page + kDraw)(object); original.Take(0);
        memcpy(object, savedObject, 64); ClearLog();
        self->Draw(deps); rebuilt.Take(0);
        Check(original == rebuilt, "Draw", n); ++perMethod[2]; ++paths[n & 15];
    }
    for (u32 i = 0; i < 16; ++i) if (!paths[i]) return 3;
    // Constant slots.
    for (u32 n = 0; n < 256; ++n) {
        Fill(); memcpy(savedObject, object, 64);
        Check(reinterpret_cast<Query>(page + kSize)(object) == static_cast<u32>(CDrawSpriteDC::GetSize()) && !memcmp(object, savedObject, 64), "GetSize", n); ++perMethod[3];
        Check(reinterpret_cast<Query>(page + kSlot5)(object) == static_cast<u32>(CDrawSpriteDC::GetSlot5Value()) && !memcmp(object, savedObject, 64), "GetSlot5Value", n); ++perMethod[4];
        const bool stub = reinterpret_cast<bool(__thiscall*)(void*)>(page + kStub)(object);
        Check(stub == CBaseDC::ReturnFalse() && !memcmp(object, savedObject, 64), "ReturnFalse", n); ++perMethod[5];
    }
    printf("{\"passed\":%s,\"comparisons\":%u,\"failures\":%u,\"per_method\":[%u,%u,%u,%u,%u,%u]}\n",
        failures ? "false" : "true", comparisons, failures, perMethod[0], perMethod[1], perMethod[2], perMethod[3], perMethod[4], perMethod[5]);
    return failures ? 1 : 0;
}
