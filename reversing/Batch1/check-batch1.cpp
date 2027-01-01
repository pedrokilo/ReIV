// Banco aislado de la tanda 1: cuerpos completos originales contra las clases C++.
// Los externos son stubs deterministas que anotan sus argumentos y a veces cambian los
// objetos para que se vean las relecturas. Con -DBATCH1_HOOKED la reconstrucción se
// llama a través de su hook. Con --mutate se altera un byte de cada original y el banco
// debe ver la diferencia. No ejecuta el juego ni llama a sus funciones.
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>
#include "batch1-fixture.h"
#include "../../source/hooks/Replacements.h"
#include "../../source/hooks/ReplacementsBatch1.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;

#ifdef BATCH1_HOOKED
static void* BankMap(u32 va);
#include "../Hooks/hooked-copy.h"
#endif

// Toda la memoria sintética (objetos, globales e importaciones) en un solo bloque.
static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x200; }
static unsigned char* const globals = arena + 0x8000;
static unsigned char* const fake = arena + 0x9000;  // vtables, tablas TLS y asignadores

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static unsigned char* P(u32 v) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(v)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { const auto v = static_cast<std::uint16_t>(x); std::memcpy(static_cast<unsigned char*>(p) + o, &v, 2); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static const u32 globalAddresses[] = { 0x18a857c, 0x18a879c, 0x17237b0, 0xd4d234, 0xd4d23c, 0xd4d240, 0xd4d244, 0xd4d24c, 0xd4d250 };
static unsigned char* Global(u32 va) {
    for (unsigned i = 0; i < sizeof globalAddresses / 4; ++i)
        if (globalAddresses[i] == va) return globals + i * 16;
    return nullptr;
}

static std::vector<u32> trace;
static u32 current;  // función en prueba
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
}
// Cambios posteriores a una llamada: obligan a releer lo que el original relee.
static void After(u32 id);

// ---- vtables y asignadores (los mismos en ambos lados) --------------------
static void __fastcall Delete0(void* s, void*, u32 a) { Log(0xF0, { U(s), a }); After(0xF0); }
static void __fastcall Method1(void* s, void*) { Log(0xF1, { U(s) }); After(0xF1); }
static u32 __stdcall AddRefStub(void* s) { Log(0xF2, { U(s) }); return Random(); }
static void* __fastcall AllocStub(void* a, void*, u32 size, u32 alignment, u32 extra) {
    Log(0xA2, { U(a), size, alignment, extra });
    return R(40);
}
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(0xA3, { U(a), U(memory) }); After(0xA3); }
static void* __cdecl ArtAlloc(u32 size, u32 user, u32 a, u32 b, u32 c) {
    Log(0xB0, { size, user, a, b, c });
    return R(44);
}
static void __cdecl ArtFree(void* memory, u32 user, u32 a, u32 b, u32 c) { Log(0xB2, { U(memory), user, a, b, c }); After(0xB2); }

static void** VtableA() { return reinterpret_cast<void**>(fake); }
static void** VtableB() { return reinterpret_cast<void**>(fake + 0x40); }
static void** AllocatorTable() { return reinterpret_cast<void**>(fake + 0x80); }
static void** Slots() { return reinterpret_cast<void**>(fake + 0x100); }  // 4 entradas TLS
static unsigned char* Tls(unsigned i) { return fake + 0x200 + i * 0x40; }
static void* const* BankSlots(void*) { return Slots(); }

// ---- externos: forma con contexto (reconstrucción) y forma nativa ---------
static void c58BB10(void*, void* array, u32 count) {
    Log(0x58BB10, { U(array), count });
    W(array, 0, U(R(30 + Pick(2))));
    W16(array, 4, count);
}
static void __fastcall o58BB10(void* a, void*, u32 count) { c58BB10(nullptr, a, count); }
static void c58C9C0(void*, void* node) { Log(0x58C9C0, { U(node) }); After(0x58C9C0); }
static void __fastcall o58C9C0(void* n, void*) { c58C9C0(nullptr, n); }
static void cD10D10(void*, void* d, const void* s, u32 n) { Log(0xD10D10, { U(d), U(s), n }); }
static void __cdecl oD10D10(void* d, const void* s, u32 n) { cD10D10(nullptr, d, s, n); }
static u32 c404CE0(void*, const void* a, const void* b) { Log(0x404CE0, { U(a), U(b) }); return (Random() & 1) ? 0 : Random() | 1; }
static u32 __cdecl o404CE0(const void* a, const void* b) { return c404CE0(nullptr, a, b); }
static void c5B1C10(void*, void* m) { Log(0x5B1C10, { U(m) }); }
static void __cdecl o5B1C10(void* m) { c5B1C10(nullptr, m); }
static void cB4D3B0(void*, void* r, u32 a) { Log(0xB4D3B0, { U(r), a }); }
static void __fastcall oB4D3B0(void* r, void*, u32 a) { cB4D3B0(nullptr, r, a); }
static void cB4E290(void*, void* r, const u32* a) { Log(0xB4E290, { U(r), a[0], a[1], a[2], a[3], a[4], a[5], a[6] }); }
static void __fastcall oB4E290(void* r, void*, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    const u32 v[7] = { a, b, c, d, e, f, g };
    cB4E290(nullptr, r, v);
}
static void __stdcall DeleteCs(void* cs) { Log(0xD234, { U(cs) }); After(0xD234); }
static void __stdcall EnterCs(void* cs) { Log(0xD240, { U(cs) }); After(0xD240); }
static void __stdcall LeaveCs(void* cs) { Log(0xD23C, { U(cs) }); }
static long __stdcall Increment(long* v) { Log(0xD24C, { U(v) }); return ++*v; }
static long __stdcall Decrement(long* v) { Log(0xD244, { U(v) }); return --*v; }
static int __stdcall SetEventStub(void* h) { Log(0xD250, { U(h) }); return 1; }

// Convenciones por registro del original.
static void c61DE90(void*, void* array, u32 count) { Log(0x61DE90, { U(array), count }); After(0x61DE90); }
static void c6709C0(void*, u32 count, void* array) { Log(0x6709C0, { count, U(array) }); After(0x6709C0); }
static void c50C890(void*, void* object, void* argument) { Log(0x50C890, { U(object), U(argument) }); After(0x50C890); }
static void c58CAB0(void*, void* node, u32 source, u32 first, u32 second) { Log(0x58CAB0, { U(node), source, first, second }); After(0x58CAB0); }
static void __cdecl r61DE90(u32 array, u32 count) { c61DE90(nullptr, P(array), count); }
static void __cdecl r6709C0(u32 count, u32 array) { c6709C0(nullptr, count, P(array)); }
static void __cdecl r50C890(u32 object, u32 argument) { c50C890(nullptr, P(object), P(argument)); }
static void __cdecl r58CAB0(u32 node, u32 a, u32 b, u32 c) { c58CAB0(nullptr, P(node), a, b, c); }
static __declspec(naked) void o61DE90() {
    __asm {
        mov eax, [esp+4]
        push eax
        push edi
        call r61DE90
        add esp, 8
        ret 4
    }
}
static __declspec(naked) void o6709C0() {
    __asm {
        mov ecx, [esp+4]
        push ecx
        push eax
        call r6709C0
        add esp, 8
        ret 4
    }
}
static __declspec(naked) void o50C890() {
    __asm {
        mov eax, [esp+4]
        push eax
        push esi
        call r50C890
        add esp, 8
        ret 4
    }
}
static __declspec(naked) void o58CAB0() {
    __asm {
        push dword ptr [esp+12]
        push dword ptr [esp+12]
        push dword ptr [esp+12]
        push edi
        call r58CAB0
        add esp, 16
        ret 12
    }
}

struct Stub { u32 va; void* code; };
static const Stub externals[] = {
    { 0x61de90, o61DE90 }, { 0x6709c0, o6709C0 }, { 0x50c890, o50C890 }, { 0x58cab0, o58CAB0 },
    { 0x58bb10, o58BB10 }, { 0x58c9c0, o58C9C0 }, { 0xd10d10, oD10D10 }, { 0x404ce0, o404CE0 },
    { 0x5b1c10, o5B1C10 }, { 0xb4d3b0, oB4D3B0 }, { 0xb4e290, oB4E290 },
};
static unsigned char* code;  // copias ejecutables de los cuerpos originales
static unsigned char* Entry(u32 va) {
    unsigned at = 0;
    for (const auto& b : batch1_fixture::Bodies) {
        if (b.va == va) return code + at;
        at += (b.size + 31) & ~15u;
    }
    return nullptr;
}
static void Put32(unsigned char* at, u32 v) { std::memcpy(at, &v, 4); }

static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x4000);
    for (const auto& b : batch1_fixture::Bodies) std::memcpy(Entry(b.va), b.bytes, b.size);
    for (const auto& c : batch1_fixture::Calls) {
        unsigned char* const at = Entry(c.body) + c.offset;
        unsigned char* to = Entry(c.target);
        for (const auto& s : externals)
            if (s.va == c.target) to = static_cast<unsigned char*>(s.code);
        if (!to) return false;
        Put32(at + 1, U(to) - U(at) - 5);
    }
    // Solo se redirigen globales e importaciones; vtables y cadenas son valores.
    for (const auto& a : batch1_fixture::Absolute)
        if (unsigned char* g = Global(a.target)) Put32(Entry(a.body) + a.offset, U(g));
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
    for (const auto& t : batch1_fixture::ThreadSlotReads) {
        unsigned char* const at = Entry(t.body) + t.offset;
        const u8 mov = t.target == 6 ? 0xB8 : static_cast<u8>(0xB8 + ((at[2] >> 3) & 7));
        std::memset(at, 0x90, t.target);
        at[0] = mov;
        Put32(at + 1, U(Slots()));
    }
    return true;
}

// ---- dependencias de la reconstrucción ------------------------------------
static void* Constant(u32 va) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va)); }
#ifdef BATCH1_HOOKED
static void* BankMap(u32 va) {
    for (const auto& s : externals)
        if (s.va == va) {
            // Los enlaces reales usan thiscall/cdecl: los mismos stubs nativos.
            return s.code;
        }
    if (va == 0xE9E5B0) return Constant(va);
    if (unsigned char* g = Global(va)) return g;
    return Constant(va);
}
#endif

static const reiv::abi::ThreadSlots slotsFunction = BankSlots;
static reiv::rage::ptxTimeLineDependencies DepsTime() { return { nullptr, slotsFunction, reinterpret_cast<u32*>(Global(0x18a857c)), 0xEB89C4 }; }
static reiv::rage::rageShaderMaterialGroupDependencies DepsShader() { return { nullptr, slotsFunction, reinterpret_cast<u32*>(Global(0x18a879c)), 0xEBB980, c61DE90, c6709C0 }; }
static reiv::rage::crExpressionProcessorTypes::ExpressionFilterDependencies DepsFilter() { return { nullptr, slotsFunction, 0xD52950 }; }
static reiv::rage::crWeightSetDependencies DepsWeight() { return { nullptr, slotsFunction, 0xEB94E4, 0xD52950, c58BB10 }; }
static reiv::rage::crmtMotionTreeDependencies DepsTree() { return { nullptr, slotsFunction, 0xEB6C5C, 0xD52950, c50C890 }; }
static reiv::ART::AgentComponentsManagerDependencies DepsAgent() {
    return { nullptr, slotsFunction, 0xE16AF4, 0xE16AF8, 0xE16AFC, 0xE16B00, 0xE16B04, 0xE16B08, 0xE16B0C, 0xE16B10, 0xEBA5FC, 0xEBA5EC, cD10D10 };
}
static reiv::ART::AssetManagerDependencies DepsAsset() {
    return { nullptr, slotsFunction, 0xE16A90, 0xE16A94, 0xE16A98, 0xE16A9C, 0xEBA60C, 0xEBA5EC, cD10D10 };
}
static reiv::rage::crmtFrameBufferDynamicDependencies DepsFrame() {
    return { nullptr, slotsFunction, 0xEB6FA0, 0xD83F34, 0xEB94D4,
        reinterpret_cast<void(__stdcall* const*)(void*)>(Global(0xd4d234)),
        reinterpret_cast<void(__stdcall* const*)(void*)>(Global(0xd4d240)),
        reinterpret_cast<void(__stdcall* const*)(void*)>(Global(0xd4d23c)), c58C9C0, c58CAB0 };
}
static reiv::game::CMediaStreamReaderCallbackDependencies DepsMedia() {
    return { nullptr, slotsFunction, 0xDA8D3C, Constant(0xE9E5B0), reinterpret_cast<u32*>(Global(0x17237b0)),
        reinterpret_cast<long(__stdcall* const*)(long*)>(Global(0xd4d24c)),
        reinterpret_cast<long(__stdcall* const*)(long*)>(Global(0xd4d244)),
        reinterpret_cast<int(__stdcall* const*)(void*)>(Global(0xd4d250)), c404CE0, c5B1C10, cB4D3B0, cB4E290 };
}

static u32 Ours(u32 va, const u32* a) {
    using namespace reiv;
    using Filter = rage::crExpressionProcessorTypes::ExpressionFilter;
    switch (va) {
    case 0x56f960: return rage::ptxTimeLine::GetGlobal18A857C(DepsTime());
    case 0x56f970: return U(rage::ptxTimeLine::ScalarDeletingDestructor(self, a[0], DepsTime()));
    case 0x585360: rage::ptxTimeLine::Destruct(self, DepsTime()); return 0;
    case 0x6707a0: return rage::rageShaderMaterialGroup::GetGlobal18A879C(DepsShader());
    case 0x670920: return U(rage::rageShaderMaterialGroup::ScalarDeletingDestructor(self, a[0], DepsShader()));
    case 0x670950: rage::rageShaderMaterialGroup::Destruct(self, DepsShader()); return 0;
    case 0x50ecc0: return U(Filter::ScalarDeletingDestructor(self, a[0], DepsFilter()));
    case 0x50ecf0: return Filter::Slot3(self, static_cast<u8>(a[0]), static_cast<std::uint16_t>(a[1]));
    case 0x50ed70: return Filter::Slot4(self);
    case 0x59a8e0: return U(rage::crWeightSet::Construct(self, DepsWeight()));
    case 0x59a910: return U(rage::crWeightSet::ScalarDeletingDestructor(self, a[0], DepsWeight()));
    case 0x59a940: return U(rage::crWeightSet::Construct(self, P(a[0]), DepsWeight()));
    case 0x59a980: rage::crWeightSet::Destruct(self, DepsWeight()); return 0;
    case 0x59aa00: rage::crWeightSet::Reset(self, P(a[0]), DepsWeight()); return 0;
    case 0x50cb40: return U(rage::crmtMotionTree::Construct(self, DepsTree()));
    case 0x50cb70: return U(rage::crmtMotionTree::ScalarDeletingDestructor(self, a[0], DepsTree()));
    case 0x50cbb0: rage::crmtMotionTree::Destruct(self, DepsTree()); return 0;
    case 0x50cc10: rage::crmtMotionTree::Reset(self, DepsTree()); return 0;
    case 0x5d7090: return U(ART::AgentComponentsManager::ScalarDeletingDestructor(self, a[0], DepsAgent()));
    case 0x5d70f0: return ART::AgentComponentsManager::Slot1(self, a[0], a[1], P(a[2]), a[3], DepsAgent());
    case 0x5d7160: return ART::AgentComponentsManager::Slot2(self, a[0], DepsAgent());
    case 0x5d7b90: return U(ART::AssetManager::ScalarDeletingDestructor(self, a[0], DepsAsset()));
    case 0x5d7bc0: ART::AssetManager::Destruct(self, DepsAsset()); return 0;
    case 0x5d7c40: return ART::AssetManager::Slot1(self, a[0], a[1], P(a[2]), a[3], DepsAsset());
    case 0x5d7cb0: return ART::AssetManager::Slot2(self, a[0], a[1], DepsAsset());
    case 0x513ee0: return U(rage::crmtFrameBufferDynamic::ScalarDeletingDestructor(self, a[0], DepsFrame()));
    case 0x514030: rage::crmtFrameBufferDynamic::Destroy(self, DepsFrame()); return 0;
    case 0x5140a0: return U(rage::crmtFrameBufferDynamic::Slot1(self, DepsFrame()));
    case 0x514130: rage::crmtFrameBufferDynamic::Slot2(self, P(a[0]), DepsFrame()); return 0;
    case 0xb4e2f0: return U(game::CMediaStreamReaderCallback::Construct(self, DepsMedia()));
    case 0xb4d280: game::CMediaStreamReaderCallback::Destruct(self, DepsMedia()); return 0;
    case 0xb4d290: return game::CMediaStreamReaderCallback::QueryInterface(self, P(a[0]), reinterpret_cast<void**>(P(a[1])), DepsMedia());
    case 0xb4d2e0: return game::CMediaStreamReaderCallback::AddRef(self, DepsMedia());
    case 0xb4dc30: return game::CMediaStreamReaderCallback::Release(self, DepsMedia());
    case 0xb4dc70: return game::CMediaStreamReaderCallback::OnStatus(self, a[0], static_cast<std::int32_t>(a[1]), a[2], P(a[3]), P(a[4]), DepsMedia());
    case 0xb4e310: {
        const u32 first[7] = { a[0], a[1], a[2], a[3], a[4], a[5], a[6] };
        return game::CMediaStreamReaderCallback::OnSample(self, first, P(a[7]), DepsMedia());
    }
    }
    std::abort();
}

// ---- casos ----------------------------------------------------------------
enum Convention { This, Std, Esi };
enum Returns { Void, Byte, Word };
struct Case {
    u32 va; const char* owner; const char* name; unsigned arguments; Returns returns; Convention convention;
    unsigned mutationAt; u8 mutationXor;
};
static const Case cases[] = {
    { 0x56f960, "ptxTimeLine", "GetGlobal18A857C", 0, Word, This, 1, 0x04 },
    { 0x56f970, "ptxTimeLine", "ScalarDeletingDestructor", 1, Word, This, 0x0C, 0x03 },
    { 0x585360, "ptxTimeLine", "Destruct", 0, Void, This, 0x5B, 0x01 },
    { 0x6707a0, "rageShaderMaterialGroup", "GetGlobal18A879C", 0, Word, This, 1, 0x04 },
    { 0x670920, "rageShaderMaterialGroup", "ScalarDeletingDestructor", 1, Word, This, 0x0C, 0x03 },
    { 0x670950, "rageShaderMaterialGroup", "Destruct", 0, Void, This, 0x1F, 0x02 },
    { 0x50ecc0, "ExpressionFilter", "ScalarDeletingDestructor", 1, Word, This, 0x0A, 0x04 },
    { 0x50ecf0, "ExpressionFilter", "Slot3", 3, Byte, This, 0x53, 0x01 },
    { 0x50ed70, "ExpressionFilter", "Slot4", 0, Word, This, 0x3D, 0x01 },
    { 0x59a8e0, "crWeightSet", "Construct", 0, Word, This, 0x22, 0x04 },
    { 0x59a910, "crWeightSet", "ScalarDeletingDestructor", 1, Word, This, 0x0C, 0x03 },
    { 0x59a940, "crWeightSet", "ConstructFrom", 1, Word, This, 0x15, 0x0C },
    { 0x59a980, "crWeightSet", "Destruct", 0, Void, Esi, 0x0C, 0x02 },
    { 0x59aa00, "crWeightSet", "Reset", 1, Void, This, 0x0C, 0x04 },
    { 0x50cb40, "crmtMotionTree", "Construct", 0, Word, This, 0x21, 0x04 },
    { 0x50cb70, "crmtMotionTree", "ScalarDeletingDestructor", 1, Word, This, 0x12, 0x03 },
    { 0x50cbb0, "crmtMotionTree", "Destruct", 0, Void, This, 0x10, 0x01 },
    { 0x50cc10, "crmtMotionTree", "Reset", 0, Void, This, 0x6D, 0x04 },
    { 0x5d7090, "AgentComponentsManager", "ScalarDeletingDestructor", 1, Word, This, 0x21, 0x01 },
    { 0x5d70f0, "AgentComponentsManager", "Slot1", 4, Byte, This, 0x04, 0x01 },
    { 0x5d7160, "AgentComponentsManager", "Slot2", 2, Byte, This, 0x41, 0x04 },
    { 0x5d7b90, "AssetManager", "ScalarDeletingDestructor", 1, Word, This, 0x0C, 0x03 },
    { 0x5d7bc0, "AssetManager", "Destruct", 0, Void, This, 0x11, 0x01 },
    { 0x5d7c40, "AssetManager", "Slot1", 4, Byte, This, 0x11, 0x01 },
    { 0x5d7cb0, "AssetManager", "Slot2", 2, Byte, This, 0x11, 0x01 },
    { 0x513ee0, "crmtFrameBufferDynamic", "ScalarDeletingDestructor", 1, Word, This, 0x1C, 0x03 },
    { 0x514030, "crmtFrameBufferDynamic", "Destroy", 0, Void, Esi, 0x28, 0x01 },
    { 0x5140a0, "crmtFrameBufferDynamic", "Slot1", 0, Word, This, 0x39, 0x30 },
    { 0x514130, "crmtFrameBufferDynamic", "Slot2", 1, Void, This, 0x3C, 0x04 },
    { 0xb4e2f0, "CMediaStreamReaderCallback", "Construct", 0, Word, This, 0x0F, 0x04 },
    { 0xb4d280, "CMediaStreamReaderCallback", "Destruct", 0, Void, This, 0x02, 0x01 },
    { 0xb4d290, "CMediaStreamReaderCallback", "QueryInterface", 2, Word, Std, 0x3A, 0x01 },
    { 0xb4d2e0, "CMediaStreamReaderCallback", "AddRef", 0, Word, Std, 0x06, 0x04 },
    { 0xb4dc30, "CMediaStreamReaderCallback", "Release", 0, Word, Std, 0x08, 0x04 },
    { 0xb4dc70, "CMediaStreamReaderCallback", "OnStatus", 5, Word, Std, 0x5E, 0x01 },
    { 0xb4e310, "CMediaStreamReaderCallback", "OnSample", 8, Word, Std, 0x30, 0x04 },
};

static void After(u32 id) {
    if (Pick(4)) return;
    switch (current) {
    case 0x585360: case 0x56f970:
        if (id == 0xF0) W(self, 0x10, U(R(Pick(2) ? 20 : 21)));
        if (id == 0xA3 && !Pick(2)) { W16(self, 0x16, 1); W(self, 0x10, U(R(22))); }
        break;
    case 0x670950: case 0x670920:
        if (id == 0x6709C0) { W16(self, 0x0A, Pick(3)); W(self, 4, U(R(23))); }
        if (id == 0x61DE90) W(self, 0x0C, U(R(24)));
        break;
    case 0x50cc10: case 0x50cb70: case 0x50cbb0:
        if (id == 0xF1) W(self, 8, U(R(2)));
        if (id == 0x50C890 || id == 0xF0) W(self, 0x0C, Pick(2) ? U(R(3)) : 0);
        break;
    case 0x59a980: case 0x59a910:
        if (id == 0xA3) { W(self, 4, Pick(2) ? U(R(25)) : 0); W(self, 0x0C, U(R(26))); if (!Pick(3)) W16(self, 0x12, 1); }
        break;
    case 0x5d7bc0: case 0x5d7b90:
        if (id == 0xF0) W(self, 0x24, U(R(27)));
        if (id == 0xB2) { W(self, 0x18, U(R(28))); W(self, 0x14, U(R(2))); }
        break;
    case 0x5140a0:
        if (id == 0x58CAB0) W(self, 8, U(R(29)));
        if (id == 0xD240) W(self, 4, Pick(2) ? 0 : U(R(10)));
        break;
    }
}

// Cadena de nodos enlazados en +0x14.
static u32 Chain(unsigned first, unsigned count) {
    for (unsigned i = 0; i < count; ++i) W(R(first + i), 0x14, i + 1 < count ? U(R(first + i + 1)) : 0);
    return count ? U(R(first)) : 0;
}

static void Setup(const Case& c, u32 seed, u32* a) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    VtableA()[0] = reinterpret_cast<void*>(&Delete0);
    VtableA()[1] = reinterpret_cast<void*>(&Method1);
    VtableB()[0] = reinterpret_cast<void*>(&Delete0);
    VtableB()[1] = reinterpret_cast<void*>(&AddRefStub);
    AllocatorTable()[2] = reinterpret_cast<void*>(&AllocStub);
    AllocatorTable()[3] = reinterpret_cast<void*>(&FreeStub);
    for (unsigned i = 0; i < 4; ++i) {
        Slots()[i] = Tls(i);
        std::memset(Tls(i), 0, 0x40);
        W(Tls(i), 8, U(R(50 + i)));
        W(R(50 + i), 0, U(AllocatorTable()));
    }
    const struct { u32 va; void* f; } imports[] = { { 0xd4d234, DeleteCs }, { 0xd4d240, EnterCs }, { 0xd4d23c, LeaveCs },
        { 0xd4d244, Decrement }, { 0xd4d24c, Increment }, { 0xd4d250, SetEventStub } };
    for (const auto& i : imports) W(Global(i.va), 0, U(i.f));
    W(Global(0x17237b0), 0, Pick(4));
    for (unsigned i = 0; i < 48; ++i) W(R(i), 0, U(VtableA()));
    for (unsigned i = 0; i < 8; ++i) a[i] = Random();
    const u32 owner = c.va;
    if (c.arguments == 1 && std::strcmp(c.name, "ScalarDeletingDestructor") == 0) a[0] = (Random() & ~1u) | Pick(2);

    if (owner == 0x585360 || owner == 0x56f970) {
        const u32 count = Pick(5);
        W16(self, 0x14, count);
        W16(self, 0x16, Pick(2));
        W(self, 0x10, count || Pick(2) ? U(R(20)) : 0);
        for (unsigned j = 20; j <= 22; ++j)
            for (unsigned i = 0; i < 5; ++i) W(R(j), i * 4, Pick(3) ? U(R(2 + i)) : 0);
    } else if (owner == 0x670950 || owner == 0x670920) {
        W16(self, 0x0A, Pick(3));
        W16(self, 0x12, Pick(3));
    } else if (owner == 0x50ecf0 || owner == 0x50ed70) {
        static const u8 values[] = { 0, 1, 1, 2, 0x80, 0xFF };
        for (unsigned j = 3; j <= 5; ++j)
            for (unsigned at : { 0u, 2u, 0x0Au, 0x0Bu }) R(j)[at] = values[Pick(6)];
        unsigned char* const list = R(1);
        W(self, 0x0C, Pick(6) ? U(list) : 0);
        W(list, 0, U(R(3)));
        const u32 counts[] = { 0, 1, 0x80000000u, 0xFFFFFFFBu };
        W(list, 4, counts[Pick(4)]);
        // El número es a la vez la segunda entrada: solo Slot3 puede recorrer más de
        // una, con una tercera entrada que siempre hace salir.
        if (owner == 0x50ecf0 && !Pick(3)) {
            W(list, 4, U(R(4)));
            W(list, 8, U(R(5)));
            R(5)[0] = R(5)[2] = 1;
            R(5)[0x0A] = R(5)[0x0B] = 1;
            a[0] = (a[0] & ~0xFFu) | 5;
            a[1] &= ~0xFFFFu;
        } else {
            static const u8 kinds[] = { 0, 1, 2, 5, 6, 7 };
            a[0] = (a[0] & ~0xFFu) | kinds[Pick(6)];
            if (Pick(2)) a[1] &= ~0xFFFFu;
        }
    } else if (owner >= 0x59a8e0 && owner <= 0x59aa00) {
        W(self, 4, Pick(2) ? U(R(1)) : 0);
        W(self, 0x0C, Pick(2) ? U(R(2)) : 0);
        W16(self, 0x10, Pick(10));
        W16(self, 0x12, Pick(2));
        W16(R(3), 0x14, Pick(12));
        a[0] = owner == 0x59a910 ? a[0] & ~0xFFu | Pick(2) : U(R(3));
    } else if (owner >= 0x50cb40 && owner <= 0x50cc10) {
        W(self, 8, Pick(4) ? U(R(1)) : 0);
        for (unsigned j = 1; j <= 2; ++j) {
            W16(R(j), 4, Pick(4));
            W(R(j), 0x18, Pick(2) ? U(R(6)) : 0);
        }
        W(self, 0x0C, Pick(3) ? U(R(3)) : 0);
        W(self, 0x10, Pick(3) ? U(R(4)) : 0);
    } else if (owner >= 0x5d7090 && owner <= 0x5d7cb0) {
        unsigned char* const table = R(11);
        W(self, 8, U(R(8)));
        W(R(8), 4, U(R(9)));
        W(R(9), 4, U(table));
        W(table, 0, U(ArtAlloc));
        W(table, 8, U(ArtFree));
        W(self, 0x10, U(R(12)));
        W(self, 0x14, U(R(13)));
        W(self, 0x24, U(R(14)));
        const u32 index = Pick(4);
        a[0] = owner == 0x5d7090 || owner == 0x5d7b90 ? (a[0] & ~1u) | Pick(2) : index;
        if (Pick(2)) W(R(12), index * 8, 0);
        if (Pick(2)) W(R(13), index * 28 + 0x14, 0);
        a[1] = 2 + Pick(4);
        a[2] = U(R(15));
        a[3] = Pick(0x100);
    } else if (owner >= 0x513ee0 && owner <= 0x514130) {
        const u32 free = Pick(3), used = Pick(4);
        W(self, 4, Chain(10, free));
        W(self, 8, Chain(16, used));
        W(self, 0x0C, Pick(2) ? Random() | 1 : 0);
        a[0] = owner == 0x513ee0 ? (a[0] & ~1u) | Pick(2) : U(R(16 + Pick(5)));
        W(R(29), 0x14, 0);
        W(R(40), 0x14, 0);
    } else if (owner >= 0xb4d280) {
        W(self, 0, U(VtableB()));
        const u32 references[] = { 1, 2, 0, Random() };
        W(self, 8, references[Pick(4)]);
        if (owner == 0xb4d290) { a[0] = U(R(16)); a[1] = U(R(17)); }
        if (owner == 0xb4dc70) {
            const u32 status[] = { 1, 4, 13, 0, 2, 5, Random() };
            a[0] = status[Pick(7)];
            if (!Pick(4)) a[1] = 0;
            a[4] = U(R(18));
        }
        if (owner == 0xb4e310) {
            a[7] = U(R(19));
            // Sin dato previo en +8 del bloque TLS: se rellena desde el lector.
            if (Pick(2)) for (unsigned i = 0; i < 4; ++i) W(Tls(i), 8, 0);
        }
    }
}

// Llama a una entrada con la ABI nativa; devuelve EAX y el desplazamiento de ESP.
static u32 Invoke(void* entry, Convention convention, unsigned count, const u32* a, u32* stack) {
    u32 arguments[9], total = count, result, before, after;
    for (unsigned i = 0; i < count; ++i) arguments[i] = a[i];
    if (convention == Std) {
        for (unsigned i = count; i > 0; --i) arguments[i] = arguments[i - 1];
        arguments[0] = U(self);
        ++total;
    }
    const u32 object = U(self);
    u32* const values = arguments;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, total
        mov ebx, values
    next:
        test ecx, ecx
        jz ready
        dec ecx
        push dword ptr [ebx + ecx*4]
        jmp next
    ready:
        mov ecx, object
        mov esi, object
        mov edi, 0x11223344
        mov eax, entry
        call eax
        mov result, eax
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    *stack = after - before;
    return result;
}

struct Outcome {
    u32 result, stack;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
    bool operator==(const Outcome& o) const { return result == o.result && stack == o.stack && trace == o.trace && memory == o.memory; }
};

static Outcome Run(const Case& c, u32 seed, bool original) {
    u32 a[8];
    Setup(c, seed, a);
    trace.clear();
    current = c.va;
    Outcome out;
    out.stack = 0;
    u32 result = 0;
    if (original) {
        result = Invoke(Entry(c.va), c.convention, c.arguments, a, &out.stack);
    } else {
#ifdef BATCH1_HOOKED
        const reiv::hooks::Site* site = nullptr;
        for (const auto* s : reiv::hooks::Sites())
            if (s->va == c.va) site = s;
        if (!site->blocked) {
            static void* entries[64];
            const unsigned index = static_cast<unsigned>(&c - cases);
            if (!entries[index]) entries[index] = reiv::hooks::HookedCopy(c.owner, c.name);
            result = Invoke(entries[index], c.convention, c.arguments, a, &out.stack);
        } else
#endif
        {
            result = Ours(c.va, a);
        }
    }
    out.result = c.returns == Void ? 0 : c.returns == Byte ? result & 0xFF : result;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Same(const Case& c, u32 seed, const Outcome& x, const Outcome& y, bool report) {
    // El desplazamiento de pila solo se compara cuando ambos lados son código nativo.
    Outcome a = x, b = y;
    if (b.stack == 0) a.stack = 0;
    if (a == b) return true;
    if (report) {
        std::printf("FAIL %s.%s seed=%u result %08x/%08x trace %u/%u\n", c.owner, c.name, seed, a.result, b.result,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()));
        for (unsigned i = 0; i < a.memory.size(); ++i)
            if (a.memory[i] != b.memory[i]) { std::printf("  memoria +%x %02x/%02x\n", i, a.memory[i], b.memory[i]); break; }
    }
    return false;
}

static bool Matches(const Case& c, u32 seed) { return Same(c, seed, Run(c, seed, true), Run(c, seed, false), false); }
static unsigned crashes;  // mutaciones vistas por excepción y no por comparación
static bool Guarded(const Case& c, u32 seed) {
    __try {
        return Matches(c, seed);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        std::printf("excepción %s.%s\n", c.owner, c.name);
        return false;
    }
}

int main(int count, char** arguments) {
    const bool mutate = count > 1 && std::strcmp(arguments[1], "--mutate") == 0;
    if (!Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
#ifdef BATCH1_HOOKED
    reiv::hooks::Map = reiv::hooks::TestMap;
    reiv::hooks::ThreadSlotsBinding = BankSlots;
#endif
    constexpr u32 Samples = 4000;
    unsigned failures = 0, pairs = 0;
    for (const auto& c : cases) {
        if (mutate) {
            unsigned char* const at = Entry(c.va) + c.mutationAt;
            *at ^= c.mutationXor;
            FlushInstructionCache(GetCurrentProcess(), at, 1);
            u32 seed = 1;
            while (seed <= 200 && Guarded(c, seed)) ++seed;
            *at ^= c.mutationXor;
            if (seed > 200) { std::printf("FAIL mutación no detectada: %s.%s\n", c.owner, c.name); ++failures; }
            continue;
        }
        for (u32 seed = 1; seed <= Samples; ++seed, ++pairs)
            if (!Same(c, seed, Run(c, seed, true), Run(c, seed, false), failures < 12)) {
                ++failures;
                break;
            }
    }
#ifdef BATCH1_HOOKED
    reiv::hooks::ListUsed();
#endif
    const auto total = static_cast<unsigned>(sizeof cases / sizeof cases[0]);
    if (failures) { std::printf("FAILED functions=%u failures=%u\n", total, failures); return 1; }
    if (mutate) std::printf("PASS mutations detected=%u/%u\n", total, total);
    else std::printf("PASS functions=%u pairs=%u failures=0\n", total, pairs);
    return 0;
}
