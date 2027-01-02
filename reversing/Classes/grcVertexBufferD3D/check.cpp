// Banco aislado de rage::grcVertexBufferD3D: cuerpos originales leídos del EXE contra source/. Direct3D,
// el asignador y las llamadas externas son stubs que anotan argumentos y un resumen de la memoria, y la
// modifican para ver orden y relecturas. Las entradas por registro (EAX, ESI, EDI) se adaptan con bytes
// de código máquina. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "rage/base/src/grcore/grcVertexBufferD3D.h"

using u32 = std::uint32_t;
using reiv::rage::grcVertexBufferD3D;
using reiv::rage::grcVertexBufferD3DDependencies;
using reiv::rage::grcVertexBufferD3DLockScope;
static unsigned char arena[0x600];
static unsigned char* const self = arena + 0x100;
static unsigned char* const nodes[2] = { arena + 0x140, arena + 0x180 };
static unsigned char* const decl = arena + 0x1C0;  // formato de vértice: byte 4 = paso
// cabeza, bytes, alineados, init, device, mutex
static u32* const globals = reinterpret_cast<u32*>(arena + 0x200);
static unsigned char* const flags8 = arena + 0x240;  // 8627, 8634, FC7E7B
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x300);
static u32* const block = reinterpret_cast<u32*>(arena + 0x310);
static u32* const slots = reinterpret_cast<u32*>(arena + 0x320);
static u32* const buffers = reinterpret_cast<u32*>(arena + 0x340);  // dos búferes falsos
static u32* const device = reinterpret_cast<u32*>(arena + 0x350);
// Sustituyen a las direcciones absolutas del original: source/ no puede pasar ninguna sin traducir.
static unsigned char* const queueAddress = arena + 0x380;
static unsigned char* const atexitAddress = arena + 0x390;
static unsigned char* const parentTable = arena + 0x3A0;
static unsigned char* const baseTable = arena + 0x3B0;
static unsigned char* const scopeTable = arena + 0x3C0;
static u32 slotsAddress, sleepPointer, threadPointer, waitPointer, releasePointer;
static void* classTable[8];
static void* allocatorTable[16];
static void* bufferTable[13];
static void* deviceTable[27];
static u32 state = 1;
static bool stubborn;  // el bloqueo no se libera: agota las 1000 esperas
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static u32 Get32(const void* at) { u32 v; std::memcpy(&v, at, 4); return v; }

static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0) {
    u32 hash = 2166136261u;
    for (u32 i = 0; i < sizeof arena; i += 4) hash = (hash ^ Get32(arena + i)) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, d, hash });
}
static u32 Node() { return Random() % 2 ? U(nodes[Random() % 2]) : 0; }
// Valor válido para el campo: los punteros siempre son nulos o apuntan a memoria propia.
static u32 Field(u32 offset) {
    const bool some = Random() % 2 != 0;
    switch (offset) {
    case 0x04: {
        const u32 count = Random() % 2 ? Random() % 0x300 : Random() & 0xFFFF;
        const u32 locked = some ? 0 : Random() % 4 ? 1 : Random() & 0xFF;
        const u32 dynamic = Random() % 2 ? 0 : Random() % 4 ? 1 : Random() & 0xFF;
        return count | locked << 16 | dynamic << 24;
    }
    case 0x0C: return Random() % 2 ? Random() % 0x40 : Random();
    case 0x10: return U(decl);
    case 0x18: return some ? Random() | 1 : 0;
    case 0x1C: return some ? U(buffers + Random() % 2) : 0;
    case 0x20: return some ? 0x1000 + Random() % 0x100 : 0;
    case 0x24: return some;
    case 0x28: return Random() % 64;
    case 0x2C: case 0x30: return Node();
    default: return Random();
    }
}
static void Disturb() {
    if (!(Random() % 2)) {
        const u32 offset = 4 * (1 + Random() % 12);
        Put32(self + offset, offset == 0x1C ? U(buffers + Random() % 2) : Field(offset));  // el COM nunca se anula a mitad
    }
    if (!(Random() % 8)) flags8[Random() % 2] = static_cast<unsigned char>(Random() % 2);
    if (!(Random() % 8)) globals[1 + Random() % 2] = Random();
    if (!(Random() % 8)) globals[5] = Random() % 2 ? 0x5000 + Random() % 16 : 0;
    if (!(Random() % 8)) decl[4] = static_cast<unsigned char>(Random());
}

// Asignador: ranura 3 liberar, ranura 15 "cargando recurso" (solo AL).
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(1, U(a), U(memory)); Disturb(); }
static u32 __fastcall Slot15Stub(void* a, void*) {
    Log(2, U(a));
    Disturb();
    return (Random() & 0xFFFFFF00u) | (Random() % 3 ? 0 : Random() % 2 ? 1 : 0x80);
}
static u32 __stdcall LockStub(void* buffer, u32 offset, u32 size, u32* data, u32 flags) {
    const bool inside = reinterpret_cast<unsigned char*>(data) >= arena && reinterpret_cast<unsigned char*>(data) < arena + sizeof arena;
    Log(3, U(buffer), offset, size, flags);
    Log(4, inside ? U(data) : 0xFFFFFFFFu, *data);  // la salida local se compara por contenido
    if (Random() % 4) *data = 0x2000 + Random() % 0x100;
    Disturb();
    const u32 pick = Random() % 6;
    return pick < 3 ? 0 : pick < 5 ? 0x8876021Cu : Random() | 1;
}
static u32 __stdcall UnlockStub(void* buffer) { Log(5, U(buffer)); Disturb(); return Random(); }
static u32 __stdcall CreateStub(void* dev, u32 length, u32 usage, u32 format, u32 pool, u32* out, void* shared) {
    Log(6, U(dev), length, usage, format);
    Log(7, pool, U(out), U(shared));
    *out = Field(0x1C);
    Disturb();
    return Random();
}
static void __stdcall SleepStub(u32 ms) {
    Log(8, ms);
    Disturb();
    if (stubborn) self[6] = 1;
    else if (!(Random() % 4)) self[6] = 0;
}
static u32 __stdcall ThreadIdStub() { Log(9); Disturb(); return Random(); }
static u32 __stdcall WaitStub(u32 handle, u32 ms) { Log(10, handle, ms); Disturb(); return Random(); }
static u32 __stdcall ReleaseStub(u32 handle) { Log(11, handle); Disturb(); return Random(); }
static void __cdecl CopyStub(void* to, const void* from, u32 size) { Log(12, U(to), U(from), size); Disturb(); }
static void __stdcall InitStub() { Log(13); Disturb(); }
static void __cdecl AtexitStub(u32 function) { Log(14, function); Disturb(); }
static void __stdcall QueueStub(u32 queue, void* resource) { Log(15, queue, U(resource)); Disturb(); }
static u32 __stdcall ShadowStub(void* resource, u32 queue) { Log(16, U(resource), queue); Disturb(); return Field(0x20); }
static void __stdcall FreeShadowStub(u32 queue, u32 pointer, u32 zero) { Log(17, queue, pointer, zero); Disturb(); }
static u32 __stdcall QueueAddressStub() { Log(18); Disturb(); return U(queueAddress); }
static void __stdcall ScopeCopyStub(const grcVertexBufferD3DLockScope* scope, const void* from, u32 size) {
    Log(19, scope->vtable, U(scope->buffer), U(scope->lockedBuffer), scope->wasLocked);
    Log(20, U(from), size);
    Disturb();
}
static u32 __cdecl AllocateStub(u32 size, u32 alignment) { Log(21, size, alignment); Disturb(); return Random(); }
static void __stdcall ParentStub(void* object, u32 count, u32 format, u32 dynamic) {
    Log(22, U(object), count, format, dynamic);
    Disturb();
}
static void __stdcall ResourceStub(void* object) {
    Log(23, U(object));
    Disturb();
    if (!(Random() % 2)) Put32(self + 0x18, Field(0x18));
}
template <unsigned N> static void __fastcall VirtualStub(void* object, void*) { Log(24, N, U(object)); Disturb(); }

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static void Sleep0(void*, u32 ms) { SleepStub(ms); }
static u32 ThreadId(void*) { return ThreadIdStub(); }
static void Wait(void*, u32 handle, u32 ms) { WaitStub(handle, ms); }
static void Release(void*, u32 handle) { ReleaseStub(handle); }
static void Copy(void*, void* to, const void* from, u32 size) { CopyStub(to, from, size); }
static void Init(void*) { InitStub(); }
static void Atexit(void*, u32 function) { AtexitStub(function); }
static void Queue(void*, u32 queue, void* resource) { QueueStub(queue, resource); }
static u32 Shadow(void*, void* resource, u32 queue) { return ShadowStub(resource, queue); }
static void FreeShadow(void*, u32 queue, u32 pointer, u32 zero) { FreeShadowStub(queue, pointer, zero); }
static u32 QueueAddress(void*) { return QueueAddressStub(); }
static void ScopeCopy(void*, const grcVertexBufferD3DLockScope* scope, const void* from, u32 size) { ScopeCopyStub(scope, from, size); }
static u32 Allocate(void*, u32 size, u32 alignment) { return AllocateStub(size, alignment); }
static void Parent(void*, void* object, u32 count, u32 format, u32 dynamic) { ParentStub(object, count, format, dynamic); }
static void Resource(void*, void* object) { ResourceStub(object); }
static grcVertexBufferD3DDependencies deps;

// Dos bloques del EXE: la clase (llamadas internas relativas intactas) y el padre.
static constexpr u32 kClass = 0x64F5B0, kClassSize = 0x86E, kParent = 0x63C740, kParentSize = 0x203;
static constexpr u32 kParentAt = 0xA00, kScan = kParentAt + kParentSize, kStubs = 0xE00;
static unsigned char* code;
static std::vector<unsigned char> image;
static unsigned char* Entry(u32 va) { return va >= kClass ? code + (va - kClass) : code + kParentAt + (va - kParent); }

static const unsigned char* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
static bool PatchCalls(std::initializer_list<u32> sites, u32 target, const void* replacement) {
    for (u32 va : sites) {
        unsigned char* const call = Entry(va);
        const u32 relative = Get32(call + 1);
        if (call[0] != 0xE8 || va + 5 + relative != target) { std::printf("sitio %08X\n", va); return false; }
        Put32(call + 1, U(replacement) - U(call) - 5);
    }
    return true;
}
// Sustituye cada aparición de una dirección absoluta dentro de los dos bloques.
static bool PatchGlobal(u32 address, const void* replacement, unsigned expected) {
    unsigned found = 0;
    for (u32 i = 0; i + 4 <= kScan; ++i)
        if (Get32(code + i) == address) { Put32(code + i, U(replacement)); ++found; i += 3; }
    if (found != expected) std::printf("%08X: %u apariciones\n", address, found);
    return found == expected;
}
// mov reg, fs:[0x2C] -> mov reg, [slotsAddress]; nop
static unsigned PatchTls() {
    unsigned found = 0;
    for (u32 i = 0; i + 7 <= kScan; ++i) {
        unsigned char* const p = code + i;
        if (p[0] != 0x64) continue;
        if (p[1] == 0xA1 && Get32(p + 2) == 0x2C) {
            p[0] = 0xA1; Put32(p + 1, U(&slotsAddress)); p[5] = 0x90; ++found;
        } else if (p[1] == 0x8B && (p[2] == 0x0D || p[2] == 0x15) && Get32(p + 3) == 0x2C) {
            p[0] = 0x8B; p[1] = p[2]; Put32(p + 2, U(&slotsAddress)); p[6] = 0x90; ++found;
        }
    }
    return found;
}
// Adaptador: prólogo en bytes, call al stub y epílogo.
static unsigned char* Adapter(u32 at, std::initializer_list<unsigned char> before, const void* stub,
    std::initializer_list<unsigned char> after) {
    unsigned char* const start = code + kStubs + at;
    unsigned char* p = start;
    for (unsigned char x : before) *p++ = x;
    *p = 0xE8; Put32(p + 1, U(stub) - U(p) - 5); p += 5;
    for (unsigned char x : after) *p++ = x;
    return start;
}
template <class T> static void* Raw(T function) { return reinterpret_cast<void*>(function); }
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    const unsigned char* a = FromImage(kClass);
    const unsigned char* b = FromImage(kParent);
    if (!a || !b) return false;
    std::memcpy(Entry(kClass), a, kClassSize);
    std::memcpy(Entry(kParent), b, kParentSize);
    // 0x0063C770: this en ESI, 3 en pila, ret 0xC.
    const auto parent = Adapter(0x00, { 0xFF, 0x74, 0x24, 0x0C, 0xFF, 0x74, 0x24, 0x0C, 0xFF, 0x74, 0x24, 0x0C, 0x56 }, Raw(ParentStub), { 0xC2, 0x0C, 0x00 });
    const auto resource = Adapter(0x20, { 0x57 }, Raw(ResourceStub), { 0x8B, 0xC7, 0xC3 });      // EDI
    const auto scope = Adapter(0x30, { 0xFF, 0x74, 0x24, 0x08, 0xFF, 0x74, 0x24, 0x08, 0x50 }, Raw(ScopeCopyStub), { 0xC2, 0x08, 0x00 });
    const auto queue = Adapter(0x50, { 0x57, 0x50 }, Raw(QueueStub), { 0xC3 });                   // EAX, EDI
    const auto shadow = Adapter(0x60, { 0xFF, 0x74, 0x24, 0x04, 0x50 }, Raw(ShadowStub), { 0xC2, 0x04, 0x00 });
    const auto freeShadow = Adapter(0x70, { 0xFF, 0x74, 0x24, 0x04, 0x52, 0x56 }, Raw(FreeShadowStub), { 0xC2, 0x04, 0x00 });
    return PatchTls() == 16
        && PatchCalls({ 0x64F5EE }, 0x63C770, parent)
        && PatchCalls({ 0x64F640 }, 0x5A89E0, Raw(AllocateStub))
        && PatchCalls({ 0x64F6AD }, 0x63C860, resource)
        && PatchCalls({ 0x64F72D, 0x64FC81 }, 0x640D40, scope)
        && PatchCalls({ 0x64F7D4, 0x64F920, 0x64F969, 0x64FD6D }, 0x6242D0, Raw(InitStub))
        && PatchCalls({ 0x64F7DE, 0x64F92A, 0x64F973, 0x64FD77 }, 0xD0CA92, Raw(AtexitStub))
        && PatchCalls({ 0x64F7EE, 0x64F858, 0x64FD88 }, 0x6237D0, queue)
        && PatchCalls({ 0x64F825 }, 0x63C900, Entry(0x63C900))
        && PatchCalls({ 0x64F850 }, 0x623F10, Raw(QueueAddressStub))
        && PatchCalls({ 0x64F93A }, 0x625F60, shadow)
        && PatchCalls({ 0x64F9A3 }, 0x626680, freeShadow)
        && PatchCalls({ 0x64FCDE, 0x64FE08 }, 0xD10D10, Raw(CopyStub))
        && PatchGlobal(0xEBB4F0, classTable, 3)
        && PatchGlobal(0xEBB2D0, parentTable, 3)
        && PatchGlobal(0xD52950, baseTable, 1)
        && PatchGlobal(0xEB7F18, scopeTable, 2)
        && PatchGlobal(0x19AF3A8, queueAddress, 4)
        && PatchGlobal(0xD49250, atexitAddress, 4)
        && PatchGlobal(0x1896C6C, globals, 7)
        && PatchGlobal(0x18A873C, globals + 1, 3)
        && PatchGlobal(0x18A8740, globals + 2, 3)
        && PatchGlobal(0x1A4FBC4, globals + 3, 8)
        && PatchGlobal(0x188AB48, globals + 4, 1)
        && PatchGlobal(0x188ABD0, globals + 5, 3)
        && PatchGlobal(0x18A8627, flags8, 1)
        && PatchGlobal(0x18A8634, flags8 + 1, 2)
        && PatchGlobal(0xFC7E7B, flags8 + 2, 1)
        && PatchGlobal(0xD4D268, &sleepPointer, 2)
        && PatchGlobal(0xD4D200, &threadPointer, 9)
        && PatchGlobal(0xD4D31C, &waitPointer, 1)
        && PatchGlobal(0xD4D280, &releasePointer, 1);
}

#ifdef VERTEXBUFFER_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    const auto word = [](std::uint32_t v) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(v)); };
    switch (va) {
    case 0xEBB4F0: return classTable;
    case 0xEBB2D0: return parentTable;
    case 0xD52950: return baseTable;
    case 0xEB7F18: return scopeTable;
    case 0x19AF3A8: return queueAddress;
    case 0xD49250: return atexitAddress;
    case 0x1896C6C: return globals;
    case 0x18A873C: return globals + 1;
    case 0x18A8740: return globals + 2;
    case 0x1A4FBC4: return globals + 3;
    case 0x188AB48: return globals + 4;
    case 0x188ABD0: return globals + 5;
    case 0x18A8627: return flags8;
    case 0x18A8634: return flags8 + 1;
    case 0xFC7E7B: return flags8 + 2;
    case 0xD4D268: return &sleepPointer;
    case 0xD4D200: return &threadPointer;
    case 0xD4D31C: return &waitPointer;
    case 0xD4D280: return &releasePointer;
    case 0xD10D10: return code(&CopyStub);
    case 0x6242D0: return code(&InitStub);
    case 0xD0CA92: return code(&AtexitStub);
    case 0x623F10: return code(&QueueAddressStub);
    case 0x5A89E0: return code(&AllocateStub);
    case 0x63C770: return ::code + kStubs;
    case 0x63C860: return ::code + kStubs + 0x20;
    case 0x640D40: return ::code + kStubs + 0x30;
    case 0x6237D0: return ::code + kStubs + 0x50;
    case 0x625F60: return ::code + kStubs + 0x60;
    case 0x626680: return ::code + kStubs + 0x70;
    default: return word(va);
    }
}
#endif
#ifdef VERTEXBUFFER_HOOKED
// Entrada por registro: solo el registro que usa la original lleva this; los demás, valores ajenos.
static u32 EnterHooked(u32 va, const void* entry) {
    const u32 junk = 0x11111111, object = U(self);
    const bool esi = va == 0x64F900 || va == 0x63C900, edi = va == 0x64F950;
    const u32 inEsi = esi ? object : junk, inEdi = edi ? object : junk, inEax = esi || edi ? junk : object;
    u32 result;
    __asm {
        push esi
        push edi
        mov edx, entry
        mov esi, inEsi
        mov edi, inEdi
        mov eax, inEax
        mov ecx, 0x22222222
        call edx
        mov result, eax
        pop edi
        pop esi
    }
    return result;
}
#endif
enum Kind { Full, Low, None };
struct Body { u32 va; Kind result; };
static const Body bodies[] = { { 0x64F5B0, Low }, { 0x64F5E0, Full }, { 0x64F670, Full }, { 0x64F6A0, Full },
    { 0x64F760, None }, { 0x64F830, None }, { 0x64F870, None }, { 0x64F900, None }, { 0x64F950, None },
    { 0x64F9D0, Low }, { 0x64FAC0, Low }, { 0x64FB70, Low }, { 0x64FC00, Low }, { 0x64FD30, Low },
    { 0x64FDA0, Low }, { 0x64FDC0, None }, { 0x63C740, Full }, { 0x63C900, None } };
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(const Body& body, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, Random());
    for (u32 offset = 0; offset <= 0x30; offset += 4) Put32(self + offset, Field(offset));
    if ((body.va == 0x63C740 || body.va == 0x63C900) && Random() % 2) Put32(self + 0x10, 0);
    for (auto* node : nodes) { Put32(node, U(classTable)); Put32(node + 0x2C, 0); }
    if (Random() % 2) Put32(nodes[0] + 0x2C, U(nodes[1]));
    stubborn = !(Random() % 64);
    slotsAddress = U(slots);
    sleepPointer = U(Raw(SleepStub));
    threadPointer = U(Raw(ThreadIdStub));
    waitPointer = U(Raw(WaitStub));
    releasePointer = U(Raw(ReleaseStub));
    allocatorTable[3] = Raw(FreeStub);
    allocatorTable[15] = Raw(Slot15Stub);
    bufferTable[11] = Raw(LockStub);
    bufferTable[12] = Raw(UnlockStub);
    deviceTable[26] = Raw(CreateStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    buffers[0] = buffers[1] = U(bufferTable);
    device[0] = U(deviceTable); globals[4] = U(device);
    globals[0] = body.va == 0x64F5B0 ? Node() : Random() % 2 ? U(self) : Node();
    globals[3] = Random() % 4;
    globals[5] = Random() % 2 ? 0x5000 + Random() % 16 : 0;
    flags8[0] = static_cast<unsigned char>(!(Random() % 4));
    flags8[1] = static_cast<unsigned char>(!(Random() % 4));
    flags8[2] = Random() % 2 ? 0x78 : static_cast<unsigned char>(Random());
    const u32 a = Random(), b = Random(), c = Random() % 2 ? 0 : Random();
    trace.clear();
    u32 eax = 0;
    unsigned char* entry = Entry(body.va);
#ifdef VERTEXBUFFER_HOOKED
    reiv::hooks::ThreadSlotsBinding = Slots;
    if (!original) entry = static_cast<unsigned char*>(reiv::hooks::HookedByVa(body.va));
    original = true;  // desde aquí ambas entran con la ABI nativa
    const bool hooked = entry != Entry(body.va);
#endif
    // push esi; push edi; mov esi,ecx; mov edi,ecx; mov eax,ecx; call destino; pop edi; pop esi; ret
    const auto registers = reinterpret_cast<u32(__fastcall*)(void*)>(
        Adapter(0x90, { 0x56, 0x57, 0x8B, 0xF1, 0x8B, 0xF9, 0x8B, 0xC1 }, entry, { 0x5F, 0x5E, 0xC3 }));
    // fastcall(ECX=formato, EDX=dinámico, this, número): mov eax,edx; push número; push this; call; ret 8
    const auto construct = reinterpret_cast<u32(__fastcall*)(u32, u32, void*, u32)>(
        Adapter(0xB0, { 0x8B, 0xC2, 0xFF, 0x74, 0x24, 0x08, 0xFF, 0x74, 0x24, 0x08 }, entry, { 0xC2, 0x08, 0x00 }));
    const auto cdecl0 = reinterpret_cast<u32(__cdecl*)()>(entry);
    const auto thiscall0 = reinterpret_cast<u32(__fastcall*)(void*)>(entry);
    const auto thiscall1 = reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(entry);
#ifdef VERTEXBUFFER_HOOKED
    const bool byRegister = body.va == 0x64F6A0 || body.va == 0x64F760 || body.va == 0x64F870 || body.va == 0x64F900
        || body.va == 0x64F950 || body.va == 0x64FDC0 || body.va == 0x63C900;
    if (hooked && byRegister) {
        eax = EnterHooked(body.va, entry);
        if (body.result == None) eax = 0;
        return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
    }
#endif
    switch (body.va) {
    case 0x64F5B0: eax = original ? cdecl0() : grcVertexBufferD3D::RestoreAll(deps); break;
    case 0x64F5E0:
        eax = original ? construct(b, c, self, a) : U(grcVertexBufferD3D::Constructor(self, a, b, c, deps));
        break;
    case 0x64F670:
        eax = original ? thiscall1(self, nullptr, a) : U(grcVertexBufferD3D::DeletingDestructor(self, a, deps));
        break;
    case 0x64F6A0:
        eax = original ? registers(self) : U(grcVertexBufferD3D::ResourceConstructor(self, deps));
        break;
    case 0x64F760:
        if (original) registers(self); else grcVertexBufferD3D::Destructor(self, deps);
        break;
    case 0x64F830:
        if (original) thiscall0(self); else grcVertexBufferD3D::ReleaseBuffer(self, deps);
        break;
    case 0x64F870:
        if (original) registers(self); else grcVertexBufferD3D::Create(self, deps);
        break;
    case 0x64F900:
        if (original) registers(self); else grcVertexBufferD3D::CreateShadow(self, deps);
        break;
    case 0x64F950:
        if (original) registers(self); else grcVertexBufferD3D::FreeShadow(self, deps);
        break;
    case 0x64F9D0: eax = original ? thiscall0(self) : grcVertexBufferD3D::Lock(self, deps); break;
    case 0x64FAC0: eax = original ? thiscall0(self) : grcVertexBufferD3D::LockReadOnly(self, deps); break;
    case 0x64FB70: eax = original ? thiscall0(self) : grcVertexBufferD3D::LockNoWait(self, deps); break;
    case 0x64FC00: eax = original ? thiscall0(self) : grcVertexBufferD3D::Unlock(self, deps); break;
    case 0x64FD30: eax = original ? thiscall0(self) : grcVertexBufferD3D::Release(self, deps); break;
    case 0x64FDA0: eax = original ? thiscall0(self) : grcVertexBufferD3D::Restore(self, deps); break;
    case 0x64FDC0:
        if (original) registers(self); else grcVertexBufferD3D::Upload(self, deps);
        break;
    case 0x63C740:
        eax = original ? thiscall1(self, nullptr, a) : U(grcVertexBufferD3D::ParentDeletingDestructor(self, a, deps));
        break;
    default:
        if (original) registers(self); else grcVertexBufferD3D::ParentDestructor(self, deps);
    }
    if (body.result == None) eax = 0;
    if (body.result == Low) eax &= 0xFF;
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(const Body& body, u32 seed) {
    const Result a = Run(body, seed, true), b = Run(body, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    FILE* file = nullptr;
    if (fopen_s(&file, argv[1], "rb") || !file) return 2;
    std::fseek(file, 0, SEEK_END);
    image.resize(std::ftell(file));
    std::fseek(file, 0, SEEK_SET);
    const bool read = std::fread(image.data(), 1, image.size(), file) == image.size();
    std::fclose(file);
    classTable[0] = Raw(VirtualStub<0>); classTable[1] = Raw(VirtualStub<1>); classTable[2] = Raw(VirtualStub<2>);
    classTable[3] = Raw(VirtualStub<3>); classTable[4] = Raw(VirtualStub<4>); classTable[5] = Raw(VirtualStub<5>);
    classTable[6] = Raw(VirtualStub<6>); classTable[7] = Raw(VirtualStub<7>);
    deps = { nullptr, U(classTable), U(parentTable), U(baseTable), U(scopeTable), U(queueAddress), U(atexitAddress),
        globals, globals + 1, globals + 2, flags8, flags8 + 1, flags8 + 2, globals + 3,
        reinterpret_cast<void* const*>(globals + 4), globals + 5, Slots, Sleep0, ThreadId, Wait, Release, Copy, Init,
        Atexit, Queue, Shadow, FreeShadow, QueueAddress, ScopeCopy, Allocate, Parent, Resource };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 20000;
    const unsigned count = static_cast<unsigned>(sizeof bodies / sizeof bodies[0]);
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        // Un byte por función: {índice en bodies, dirección mutada, xor}.
        struct Mutation { unsigned body; u32 va; unsigned char mask; };
        const Mutation mutations[] = {
            { 0, 0x64F5C4, 0x04 },   // ranura 6 -> 7
            { 1, 0x64F63E, 0x01 },   // alineación
            { 2, 0x64F67E, 0x01 },   // bit de borrado
            { 3, 0x64F710, 0x08 },   // ranura 3 -> 1
            { 4, 0x64F7A9, 0x01 },   // modo 0x78
            { 5, 0x64F84D, 0x01 },   // jne -> je
            { 6, 0x64F881, 0x01 },   // uso D3DUSAGE_DYNAMIC
            { 7, 0x64F904, 0x01 },   // búfer dinámico
            { 8, 0x64F989, 0x01 },   // espera infinita
            { 9, 0x64FA6D, 0x01 },   // banderas de bloqueo
            { 10, 0x64FB28, 0x01 },  // banderas de solo lectura
            { 11, 0x64FBB5, 0x01 },  // bandera DISCARD
            { 12, 0x64FCA4, 0x01 },  // bit de solo lectura
            { 13, 0x64FD40, 0x01 },  // pool comprobado
            { 14, 0x64FDB8, 0x01 },  // valor devuelto
            { 15, 0x64FDF8, 0x01 },  // jne -> je
            { 16, 0x63C74C, 0x01 },  // bit de borrado
            { 17, 0x63C90B, 0x01 },  // je -> jne
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            *Entry(m.va) ^= m.mask;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(bodies[m.body], s);
            if (seen) ++detected; else std::printf("no detectada %06X\n", m.va);
        }
        std::printf("mutaciones detectadas: %u/%u\n", detected, count);
        return detected == count ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s) {
            if (!Same(b, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
        }
    std::printf("%u funciones x %u semillas sin diferencias\n", count, seeds);
    return 0;
}
