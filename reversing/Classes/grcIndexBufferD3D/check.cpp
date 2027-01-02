// Banco aislado de rage::grcIndexBufferD3D: cuerpos originales leídos del EXE contra source/. Direct3D,
// el asignador y las llamadas externas son stubs que anotan argumentos y un resumen de la memoria, y la
// modifican para ver orden y relecturas. Las entradas por registro (ESI, EAX, EDI) se adaptan con bytes
// de código máquina. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/grcore/grcIndexBufferD3D.h"

using u32 = std::uint32_t;
using reiv::rage::grcIndexBufferD3D;
using reiv::rage::grcIndexBufferD3DDependencies;
static unsigned char arena[0x600];
static unsigned char* const self = arena + 0x100;
static unsigned char* const nodes[2] = { arena + 0x140, arena + 0x180 };
static u32* const globals = reinterpret_cast<u32*>(arena + 0x200);  // cabeza, bytes, alineados, init, device
static unsigned char* const flags8 = arena + 0x240;                 // 8627, 8634, FC7E7B
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x300);
static u32* const block = reinterpret_cast<u32*>(arena + 0x310);
static u32* const slots = reinterpret_cast<u32*>(arena + 0x320);
static u32* const buffers = reinterpret_cast<u32*>(arena + 0x340);  // dos búferes falsos
static u32* const device = reinterpret_cast<u32*>(arena + 0x350);
static u32 slotsAddress, sleepPointer;
// Sustituyen a 0x019AF3A8 y 0x00D49250 en el original: en el juego la imagen está reubicada y
// source/ no puede pasar la dirección sin traducir.
static unsigned char* const queueAddress = arena + 0x380;
static unsigned char* const atexitAddress = arena + 0x390;
static void* allocatorTable[4];
static void* bufferTable[13];
static void* deviceTable[28];
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static std::vector<u32> trace;
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }

static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0) {
    u32 hash = 2166136261u;
    for (unsigned char x : arena) hash = (hash ^ x) * 16777619u;
    trace.insert(trace.end(), { id, a, b, c, d, hash });
}
// Valor válido para el campo: los punteros siempre son nulos o apuntan a memoria propia.
static u32 Field(u32 offset) {
    const bool some = Random() % 2 != 0;
    switch (offset) {
    case 0x04: return Random() % 2 ? Random() % 0x3000 : Random();
    case 0x08: return some ? Random() : 0;
    case 0x0C: return some ? U(buffers + Random() % 2) : 0;
    case 0x10: return some ? 0x1000 + Random() % 0x100 : 0;
    case 0x14: return some;
    case 0x18: return Random() % 64;
    case 0x1C: case 0x20: return some ? U(nodes[Random() % 2]) : 0;
    default: return Random();
    }
}
static void Disturb() {
    if (!(Random() % 2)) { const u32 offset = 4 * (1 + Random() % 8); Put32(self + offset, offset == 0x0C ? U(buffers + Random() % 2) : Field(offset)); }  // el COM nunca se anula a mitad
    if (!(Random() % 8)) flags8[Random() % 2] = static_cast<unsigned char>(Random() % 2);
    if (!(Random() % 8)) globals[1 + Random() % 2] = Random();
}
static void __fastcall FreeStub(void* a, void*, void* memory) { Log(1, U(a), U(memory)); Disturb(); }
static u32 __stdcall LockStub(void* buffer, u32 offset, u32 size, u32* data, u32 flags) {
    Log(2, U(buffer), offset, size, flags);
    trace.push_back(*data);  // el original entrega la salida a cero
    if (Random() % 4) *data = 0x2000 + Random() % 0x100;
    Disturb();
    const u32 pick = Random() % 6;
    return pick < 3 ? 0 : pick < 5 ? 0x8876021Cu : Random() | 1;
}
static u32 __stdcall UnlockStub(void* buffer) { Log(3, U(buffer)); Disturb(); return Random(); }
static u32 __stdcall CreateStub(void* dev, u32 length, u32 usage, u32 format, u32 pool, u32* out, void* shared) {
    Log(4, U(dev), length, usage, format);
    Log(5, pool, U(out), U(shared));
    *out = Field(0x0C);
    Disturb();
    return Random();
}
static void __stdcall SleepStub(u32 ms) { Log(6, ms); Disturb(); }
static void __cdecl CopyStub(void* to, const void* from, u32 size) { Log(7, U(to), U(from), size); Disturb(); }
static void __stdcall InitStub() { Log(8); Disturb(); }
static void __cdecl AtexitStub(u32 function) { Log(9, function); Disturb(); }
static void __stdcall QueueStub(u32 queue, void* resource) { Log(10, queue, U(resource)); Disturb(); }
static void __stdcall ShadowStub(void* object) { Log(11, U(object)); Disturb(); }
static void __stdcall FreeShadowStub(void* object) { Log(12, U(object)); Disturb(); }

static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static void Sleep0(void*, u32 ms) { SleepStub(ms); }
static void Copy(void*, void* to, const void* from, u32 size) { CopyStub(to, from, size); }
static void Init(void*) { InitStub(); }
static void Atexit(void*, u32 function) { AtexitStub(function); }
static void Queue(void*, u32 queue, void* resource) { QueueStub(queue, resource); }
static void Shadow(void*, void* object) { ShadowStub(object); }
static void FreeShadow(void*, void* object) { FreeShadowStub(object); }
static grcIndexBufferD3DDependencies deps;

// Dos bloques contiguos del EXE: la clase (llamadas internas relativas intactas) y el padre.
static constexpr u32 kClass = 0x64F030, kClassSize = 0x4CB, kParent = 0x646030, kParentSize = 0x4B;
static unsigned char* code;
static std::vector<unsigned char> image;
static unsigned char* Entry(u32 va) { return va >= kClass ? code + (va - kClass) : code + 0x600 + (va - kParent); }

static const unsigned char* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
static bool PatchCall(u32 va, u32 target, const void* replacement) {
    unsigned char* const call = Entry(va);
    u32 relative; std::memcpy(&relative, call + 1, 4);
    if (call[0] != 0xE8 || va + 5 + relative != target) return false;
    Put32(call + 1, U(replacement) - U(call) - 5);
    return true;
}
// Sustituye cada aparición de una dirección absoluta dentro de los dos bloques.
static bool PatchGlobal(u32 address, const void* replacement, unsigned expected) {
    unsigned found = 0;
    for (u32 i = 0; i + 4 <= 0x700; ++i) {
        u32 v; std::memcpy(&v, code + i, 4);
        if (v == address) { Put32(code + i, U(replacement)); ++found; i += 3; }
    }
    if (found != expected) std::printf("%08X: %u apariciones\n", address, found);
    return found == expected;
}
// mov reg, fs:[0x2C] -> mov reg, [slotsAddress]; nop
static unsigned PatchTls() {
    unsigned found = 0;
    for (u32 i = 0; i + 7 <= 0x700; ++i) {
        unsigned char* const p = code + i;
        u32 v;
        if (p[0] != 0x64) continue;
        if (p[1] == 0xA1 && (std::memcpy(&v, p + 2, 4), v == 0x2C)) {
            p[0] = 0xA1; Put32(p + 1, U(&slotsAddress)); p[5] = 0x90; ++found;
        } else if (p[1] == 0x8B && (p[2] == 0x0D || p[2] == 0x15) && (std::memcpy(&v, p + 3, 4), v == 0x2C)) {
            p[0] = 0x8B; p[1] = p[2]; Put32(p + 2, U(&slotsAddress)); p[6] = 0x90; ++found;
        }
    }
    return found;
}
static void Bytes(unsigned char* at, std::initializer_list<unsigned char> b) { for (unsigned char x : b) *at++ = x; }
static void Relative(unsigned char* at, unsigned char op, const void* target) { *at = op; Put32(at + 1, U(target) - U(at) - 5); }
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    const unsigned char* a = FromImage(kClass);
    const unsigned char* b = FromImage(kParent);
    if (!a || !b) return false;
    std::memcpy(Entry(kClass), a, kClassSize);
    std::memcpy(Entry(kParent), b, kParentSize);
    // 0x0064F0E0 (ESI) y 0x0064F120 (EDI) no se reconstruyen: su entrada salta al stub.
    unsigned char* const shadow = code + 0x800;  // push esi; call; ret
    Bytes(shadow, { 0x56 }); Relative(shadow + 1, 0xE8, reinterpret_cast<void*>(ShadowStub)); shadow[6] = 0xC3;
    unsigned char* const freeShadow = code + 0x820;  // push edi; call; ret
    Bytes(freeShadow, { 0x57 }); Relative(freeShadow + 1, 0xE8, reinterpret_cast<void*>(FreeShadowStub)); freeShadow[6] = 0xC3;
    unsigned char* const queue = code + 0x840;  // push edi; push eax; call; ret
    Bytes(queue, { 0x57, 0x50 }); Relative(queue + 2, 0xE8, reinterpret_cast<void*>(QueueStub)); queue[7] = 0xC3;
    Relative(Entry(0x64F0E0), 0xE9, shadow);
    Relative(Entry(0x64F120), 0xE9, freeShadow);
    return PatchTls() == 5
        && PatchCall(0x64F257, 0x6242D0, reinterpret_cast<void*>(InitStub))
        && PatchCall(0x64F261, 0xD0CA92, reinterpret_cast<void*>(AtexitStub))
        && PatchCall(0x64F271, 0x6237D0, queue)
        && PatchCall(0x64F44A, 0x6242D0, reinterpret_cast<void*>(InitStub))
        && PatchCall(0x64F454, 0xD0CA92, reinterpret_cast<void*>(AtexitStub))
        && PatchCall(0x64F465, 0x6237D0, queue)
        && PatchCall(0x64F3EC, 0xD10D10, reinterpret_cast<void*>(CopyStub))
        && PatchCall(0x64F4E5, 0xD10D10, reinterpret_cast<void*>(CopyStub))
        && PatchGlobal(0x18A8738, globals, 4)
        && PatchGlobal(0x18A8730, globals + 1, 3)
        && PatchGlobal(0x18A8734, globals + 2, 3)
        && PatchGlobal(0x1A4FBC4, globals + 3, 8)
        && PatchGlobal(0x188AB48, globals + 4, 1)
        && PatchGlobal(0x18A8627, flags8, 1)
        && PatchGlobal(0x18A8634, flags8 + 1, 2)
        && PatchGlobal(0xFC7E7B, flags8 + 2, 1)
        && PatchGlobal(0xD4D268, &sleepPointer, 1)
        && PatchGlobal(0x19AF3A8, queueAddress, 4)
        && PatchGlobal(0xD49250, atexitAddress, 4);
}

enum Kind { Full, Low, None };
struct Body { u32 va; Kind result; };
static const Body bodies[] = { { 0x64F030, Full }, { 0x64F060, None }, { 0x64F210, None }, { 0x64F2F0, Full },
    { 0x64F380, Full }, { 0x64F390, Full }, { 0x64F3A0, None }, { 0x64F410, Low }, { 0x64F480, Low },
    { 0x64F4A0, None }, { 0x646030, Full } };
#ifdef INDEXBUFFER_HOOKED
#include "../../../source/hooks/ReplacementsBatch8.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x18A8738) return globals;
    if (va == 0x18A8730) return globals + 1;
    if (va == 0x18A8734) return globals + 2;
    if (va == 0x1A4FBC4) return globals + 3;
    if (va == 0x188AB48) return globals + 4;
    if (va == 0x18A8627) return flags8;
    if (va == 0x18A8634) return flags8 + 1;
    if (va == 0xFC7E7B) return flags8 + 2;
    if (va == 0xD4D268) return &sleepPointer;
    if (va == 0x19AF3A8) return queueAddress;
    if (va == 0xD49250) return atexitAddress;
    if (va == 0xD10D10) return reinterpret_cast<void*>(&CopyStub);
    if (va == 0x6242D0) return reinterpret_cast<void*>(&InitStub);
    if (va == 0xD0CA92) return reinterpret_cast<void*>(&AtexitStub);
    if (va == 0x6237D0) return code + 0x840;
    if (va == 0x64F0E0) return code + 0x800;
    if (va == 0x64F120) return code + 0x820;
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static Result Run(const Body& body, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, Random());
    for (u32 offset = 0; offset <= 0x20; offset += 4) Put32(self + offset, Field(offset));
    slotsAddress = U(slots);
    sleepPointer = U(reinterpret_cast<void*>(SleepStub));
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    bufferTable[11] = reinterpret_cast<void*>(LockStub);
    bufferTable[12] = reinterpret_cast<void*>(UnlockStub);
    deviceTable[27] = reinterpret_cast<void*>(CreateStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    buffers[0] = buffers[1] = U(bufferTable);
    device[0] = U(deviceTable); globals[4] = U(device);
    globals[0] = Random() % 2 ? U(self) : U(nodes[Random() % 2]);
    globals[3] = Random() % 4;
    flags8[0] = static_cast<unsigned char>(Random() % 2);
    flags8[1] = static_cast<unsigned char>(Random() % 2);
    flags8[2] = Random() % 2 ? 0x78 : static_cast<unsigned char>(Random());
    const u32 argument = Random();
    trace.clear();
    u32 eax = 0;
    void* entry = original ? static_cast<void*>(Entry(body.va)) : nullptr;
#ifdef INDEXBUFFER_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        entry = reiv::hooks::HookedByVa(body.va);
    }
#endif
    // Adaptador: push esi; mov esi,ecx; mov eax,edx; call destino; pop esi; ret
    unsigned char* const thunk = code + 0x860;
    Bytes(thunk, { 0x56, 0x8B, 0xF1, 0x8B, 0xC2 }); Relative(thunk + 5, 0xE8, static_cast<unsigned char*>(entry));
    Bytes(thunk + 10, { 0x5E, 0xC3 });
    const auto registers = reinterpret_cast<u32(__fastcall*)(void*, u32)>(thunk);
    const auto thiscall0 = reinterpret_cast<u32(__fastcall*)(void*)>(static_cast<unsigned char*>(entry));
    const auto thiscall1 = reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(static_cast<unsigned char*>(entry));
    switch (body.va) {
    case 0x64F030:
        eax = entry ? thiscall1(self, nullptr, argument) : U(grcIndexBufferD3D::DeletingDestructor(self, argument, deps));
        break;
    case 0x64F060:
        if (entry) registers(nullptr, U(self)); else grcIndexBufferD3D::Create(self, deps);
        break;
    case 0x64F210:
        if (entry) registers(self, 0); else grcIndexBufferD3D::Destructor(self, deps);
        break;
    case 0x64F2F0:
        eax = entry ? registers(self, argument) : U(grcIndexBufferD3D::Lock(self, argument, deps));
        break;
    case 0x64F380:
        eax = entry ? thiscall0(self) : U(grcIndexBufferD3D::LockReadOnly(self, deps));
        break;
    case 0x64F390:
        eax = entry ? thiscall0(self) : U(grcIndexBufferD3D::LockWrite(self, deps));
        break;
    case 0x64F3A0:
        if (entry) thiscall0(self); else grcIndexBufferD3D::Unlock(self, deps);
        break;
    case 0x64F410:
        eax = entry ? thiscall0(self) : static_cast<u32>(grcIndexBufferD3D::Release(self, deps));
        break;
    case 0x64F480:
        eax = entry ? thiscall0(self) : static_cast<u32>(grcIndexBufferD3D::Restore(self, deps));
        break;
    case 0x64F4A0:
        if (entry) registers(nullptr, U(self)); else grcIndexBufferD3D::Upload(self, deps);
        break;
    default:
        eax = entry ? thiscall1(self, nullptr, argument)
                       : U(grcIndexBufferD3D::ParentDeletingDestructor(self, argument, deps));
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
    deps = { nullptr, 0xEBB4D4, 0xEBB320, 0xD52950, U(queueAddress), U(atexitAddress), globals, globals + 1, globals + 2, flags8, flags8 + 1,
        flags8 + 2, globals + 3, reinterpret_cast<void* const*>(globals + 4), Slots, Sleep0, Copy, Init, Atexit,
        Queue, Shadow, FreeShadow };
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 20000;
    const unsigned count = static_cast<unsigned>(sizeof bodies / sizeof bodies[0]);
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        // Un byte por función: {índice en bodies, dirección mutada}.
        struct Mutation { unsigned body; u32 va; };
        const Mutation mutations[] = {
            { 0, 0x64F03C },   // bit de borrado
            { 1, 0x64F0CB },   // máscara de página
            { 2, 0x64F22B },   // modo 0x78
            { 3, 0x64F30E },   // bandera DONOTWAIT
            { 4, 0x64F382 },   // bandera de solo lectura
            { 5, 0x64F392 },   // xor eax,eax -> xor eax,ecx
            { 6, 0x64F3B5 },   // bit comprobado
            { 7, 0x64F430 },   // redondeo
            { 8, 0x64F498 },   // valor devuelto
            { 9, 0x64F4E2 },   // tamaño copiado
            { 10, 0x646034 },  // desplazamiento de los datos
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            if (m.va == 0x646034) *Entry(0x646035) ^= 0x0C; else *Entry(m.va) ^= 0x01;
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
