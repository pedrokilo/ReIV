// Banco aislado de la parte 3 de la base del motor (cadenas y contenedores): cuerpos originales
// leídos del EXE contra source/. Los cuerpos se copian conservando su posición relativa, así las
// llamadas internas quedan como están. Las convenciones de registro se invocan con una pasarela en
// código máquina. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/atl/atHashTable.h"
#include "rage/base/src/atl/atNamedTable.h"
#include "rage/base/src/atl/atRegionTable.h"
#include "rage/base/src/atl/atStringArray.h"
#include "rage/base/src/atl/atStringBuffer.h"
#include "rage/base/src/atl/atStringMap.h"
#include "rage/base/src/atl/cString.h"

using u32 = std::uint32_t;
using namespace reiv::rage;

alignas(16) static unsigned char arena[0x8000];
// Disposición: 0x0 objeto, 0x100 globales, 0x180 asignador y TLS, 0x200 listas y registros,
// 0x800 cadenas, 0x1000 montón.
static unsigned char* const self = arena;
static u32* const globals = reinterpret_cast<u32*>(arena + 0x100);  // entradas, capacidad, inicial, número
static u32* const allocator = reinterpret_cast<u32*>(arena + 0x180);
static u32* const block = reinterpret_cast<u32*>(arena + 0x190);
static u32* const slots = reinterpret_cast<u32*>(arena + 0x1A0);
static u32* const words = reinterpret_cast<u32*>(arena + 0x200);
static char* const text = reinterpret_cast<char*>(arena + 0x800);
static u32 slotsAddress, heap, failAllocation, state = 1;
static void* allocatorTable[4];
static std::vector<u32> trace;

static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }
static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0) {
    u32 hash = 2166136261u;
    for (u32 i = 0; i < sizeof arena; i += 4) { u32 v; std::memcpy(&v, arena + i, 4); hash = (hash ^ v) * 16777619u; }
    trace.insert(trace.end(), { id, a, b, c, hash });
}

static void* __fastcall AllocateStub(void*, void*, u32 size, u32 alignment, u32 extra) {
    Log(1, size, alignment, extra);
    if (failAllocation) return nullptr;
    const u32 at = heap;
    heap += (size + 31) & ~15u;
    if (heap > sizeof arena) RaiseException(1, 0, 0, nullptr);
    std::memset(arena + at, 0xCD, size);
    return arena + at;
}
static void __fastcall FreeStub(void*, void*, void* memory) { Log(2, U(memory)); }
static void* __cdecl CopyStub(void* to, const void* from, std::size_t size) { return std::memcpy(to, from, size); }
static void* __cdecl CreateStub(const void* item) {
    Log(3, U(item));
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(Random()));
}
// La clave es un local del llamador: se anota por contenido.
static void __stdcall InsertStub(const u32* key, void* map, const u32* value) {
    const char* const chars = reinterpret_cast<const char*>(static_cast<std::uintptr_t>(key[0]));
    Log(4, U(map), *value, key[1]);
    trace.push_back(key[0]);
    if (chars) for (const char* c = chars; *c; ++c) trace.push_back(static_cast<unsigned char>(*c));
}
static void* const* Slots(void*) { return reinterpret_cast<void* const*>(slots); }
static void* Create(void*, const void* item) { return CreateStub(item); }
static void Insert(void*, void* map, void* key, const u32* value) { InsertStub(static_cast<u32*>(key), map, value); }

struct Body { u32 va, size, mutationAt; unsigned char mutationXor; };
static const Body bodies[] = {
    { 0x43B470, 0x42, 0x34, 1 }, { 0x450180, 0x9A, 0x57, 1 }, { 0x450440, 0x69, 0x03, 1 },
    { 0x51F940, 0x46, 0x34, 1 }, { 0x51FEF0, 0x106, 0x86, 1 }, { 0x520000, 0x4C, 0x16, 1 },
    { 0x5A7660, 0x65, 0x26, 1 }, { 0x5A7720, 0x7F, 0x50, 3 }, { 0x5ADF50, 0xA0, 0x15, 1 },
    { 0x5AFFD0, 0x99, 0x34, 0x10 }, { 0x5B35B0, 0x101, 0x06, 1 }, { 0x5B3BD0, 0x85, 0x73, 4 },
    { 0x5B4BE0, 0xB6, 0x12, 1 }, { 0x5B4CA0, 0x36, 0x15, 1 }, { 0x5C9C90, 0x80, 0x6D, 3 },
};
static const u32 imageSize = 0xA00000;
static unsigned char* code;
static std::vector<unsigned char> image;
static unsigned char* Entry(u32 va) { return code + (va - 0x400000); }

static const unsigned char* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
static void Jump(unsigned char* at, const void* target) { at[0] = 0xE9; Put32(at + 1, U(target) - U(at) - 5); }
static bool Load() {
    std::memset(code, 0xCC, imageSize);
    unsigned tls = 0, global = 0;
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        unsigned char* const to = Entry(b.va);
        std::memcpy(to, from, b.size);
        for (u32 i = 0; i + 4 <= b.size; ++i) {
            u32 value;
            std::memcpy(&value, to + i, 4);
            // fs:[0x2C] -> [slotsAddress]: el prefijo pasa a nop.
            const bool eax = i >= 2 && to[i - 2] == 0x64 && to[i - 1] == 0xA1;
            const bool other = i >= 3 && to[i - 3] == 0x64 && to[i - 2] == 0x8B && (to[i - 1] & 0xC7) == 0x05;
            if (value == 0x2C && (eax || other)) { to[i - (eax ? 2 : 3)] = 0x90; Put32(to + i, U(&slotsAddress)); ++tls; }
            for (u32 g = 0; g < 4; ++g)
                if (value == 0x1983328 + 4 * g) { Put32(to + i, U(globals + g)); ++global; }
        }
    }
    Jump(Entry(0xD10D10), reinterpret_cast<void*>(CopyStub));
    Jump(Entry(0x5C9D10), reinterpret_cast<void*>(CreateStub));
    // pop edx; push ecx; push eax; push edx; jmp InsertStub
    const unsigned char adapter[] = { 0x5A, 0x51, 0x50, 0x52 };
    std::memcpy(Entry(0x4503C0), adapter, 4);
    Jump(Entry(0x4503C0) + 4, reinterpret_cast<void*>(InsertStub));
    // Pasarela cdecl(Call*): carga EAX, ECX, EDX, ESI y apila los argumentos.
    const unsigned char invoke[] = { 0x55, 0x8B, 0xEC, 0x53, 0x56, 0x57, 0x8B, 0x5D, 0x08, 0x8B, 0x7B, 0x14,
        0x85, 0xFF, 0x74, 0x07, 0x4F, 0xFF, 0x74, 0xBB, 0x18, 0xEB, 0xF5, 0x8B, 0x43, 0x04, 0x8B, 0x4B, 0x08,
        0x8B, 0x53, 0x0C, 0x8B, 0x73, 0x10, 0xFF, 0x13, 0x8D, 0x65, 0xF4, 0x5F, 0x5E, 0x5B, 0x5D, 0xC3 };
    std::memcpy(code, invoke, sizeof invoke);
    return tls == 11 && global == 12;
}
#ifdef ENGINECONTAINERS_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x4503C0) return Entry(0x4503C0);
    if (va == 0x5C9D10) return reinterpret_cast<void*>(&CreateStub);
    if (va == 0x1983328) return globals + 0;
    if (va == 0x198332C) return globals + 1;
    if (va == 0x1983330) return globals + 2;
    if (va == 0x1983334) return globals + 3;
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
#ifdef ENGINECONTAINERS_HOOKED
static void* const* Slots(void*);
#endif
struct Call { const void* entry; u32 eax, ecx, edx, esi, count, args[3]; };
#ifdef ENGINECONTAINERS_HOOKED
// En el banco con hooks "original" y "nuestra" pasan por la misma pasarela, que comprueba además
// los bytes desapilados y EBX/EDI.
static bool hookedRun;
static u32 Original(u32 va, u32 eaxValue, u32 ecxValue, u32 edxValue, u32 esiValue, u32 count, u32 a = 0, u32 b = 0, u32 c = 0) {
    const void* target = Entry(va);
    if (hookedRun) {
        reiv::hooks::ThreadSlotsBinding = Slots;
        target = reiv::hooks::HookedByVa(va);
    }
    const u32 args[3] = { a, b, c };
    u32 result, before, after, ebxOut, ediOut;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, count
        test ecx, ecx
        jz loaded
    next:
        push dword ptr args[ecx*4-4]
        dec ecx
        jnz next
    loaded:
        mov eax, eaxValue
        mov ecx, ecxValue
        mov edx, edxValue
        mov esi, esiValue
        mov ebx, 0x11111111
        mov edi, 0x33333333
        call target
        mov result, eax
        mov after, esp
        mov ebxOut, ebx
        mov ediOut, edi
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    trace.insert(trace.end(), { after - (before - count * 4), ebxOut, ediOut });
    return result;
}
#else
static u32 Original(u32 va, u32 eax, u32 ecx, u32 edx, u32 esi, u32 count, u32 a = 0, u32 b = 0, u32 c = 0) {
    const Call call = { Entry(va), eax, ecx, edx, esi, count, { a, b, c } };
    return reinterpret_cast<u32(__cdecl*)(const Call*)>(code)(&call);
}

#endif
// Cadena aleatoria en la ranura n (64 bytes): vacía, corta o larga, con mayúsculas y bytes altos.
static char* Text(unsigned n) {
    static const char alphabet[] = "aAbBzZ@[_09\x80\xC1\xFF";
    char* const at = text + 64 * n;
    const u32 length = Random() % 4 == 0 ? Random() % 2 : Random() % 4 ? Random() % 6 : Random() % 60;
    for (u32 i = 0; i < 64; ++i) at[i] = i < length ? alphabet[Random() % (sizeof alphabet - 1)] : 0;
    return at;
}
static void* NewBlock(u32 size) { const u32 at = heap; heap += (size + 31) & ~15u; return arena + at; }
// Mapa ya creado con algunos nodos en sus cubos.
static void BuildMap() {
    const u32 size = Random() % 3 ? 11 : 29, nodes = Random() % 9;
    u32* const buckets = static_cast<u32*>(NewBlock(size * 4));
    std::memset(buckets, 0, size * 4);
    for (u32 i = 0; i < nodes; ++i) {
        u32* const node = static_cast<u32*>(NewBlock(12));
        node[0] = U(Text(i)); node[1] = Random();
        const u32 at = cString::Hash(Text(i)) % size;  // Text cambia la cadena: recalcular abajo.
        node[2] = buckets[at]; buckets[at] = U(node);
        node[0] = U(text + 64 * i);
    }
    Put32(self, U(buckets));
    const u32 count = Random() % 2 ? size - 1 : nodes;
    Put32(self + 4, size | count << 16);
    self[0xB] = Random() % 4 != 0;
}

struct Result { u32 eax; std::vector<u32> trace; std::vector<unsigned char> memory; };
static unsigned branches[4];
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, Random());
    slotsAddress = U(slots);
    allocatorTable[2] = reinterpret_cast<void*>(AllocateStub);
    allocatorTable[3] = reinterpret_cast<void*>(FreeStub);
    allocator[0] = U(allocatorTable); block[2] = U(allocator); slots[0] = U(block);
    heap = 0x1000; failAllocation = 0;
    trace.clear();
    u32 eax = 0;
#ifdef ENGINECONTAINERS_HOOKED
    hookedRun = !original;
    const bool viaEntry = true;
#else
    const bool viaEntry = original;
#endif
    const cStringDependencies strings = { nullptr, Slots };
    const atStringBufferDependencies buffers = { nullptr, Slots };
    const atStringMapDependencies maps = { nullptr, Slots, Insert };
    const atHashTableDependencies tables = { nullptr, Slots, globals, globals + 1, globals + 2, globals + 3 };
    const atStringArrayDependencies arrays = { nullptr, Slots, Create };
    switch (va) {
    case 0x43B470: {
        const u32 a = Random() % 4, b = Random() % 4;
        Put32(self, a | b << 16);
        for (u32 i = 0; i < a + b; ++i) {
            Put32(self + 4 + 12 * i, Random() % 8 ? Random() % 200 : 0xFFFFFFF0u);
            Put32(self + 12 + 12 * i, Random() % 60);
        }
        const u32 address = Random() % 8 ? Random() % 260 : 0xFFFFFFF0u + Random() % 32;
        eax = viaEntry ? Original(va, 0, U(self), 0, 0, 1, address)
                       : static_cast<u32>(atRegionTable::IndexOf(self, address));
        break;
    }
    case 0x450180: {
        const char* const value = Random() % 6 ? Text(0) : nullptr;
        const u32 v = Random();
        if (viaEntry) Original(va, 0, 0, U(value), 0, 2, U(self), v);
        else atStringMap::InsertLowercase(value, self, v, maps);
        break;
    }
    case 0x450440:
        eax = viaEntry ? Original(va, 0, 0, 0, U(self), 0) : atStringMap::Create(self, maps);
        break;
    case 0x51F940: {
        const char* const value = Random() % 6 ? Text(0) : nullptr;
        eax = viaEntry ? Original(va, 0, 0, 0, 0, 1, U(value)) : U(cString::Duplicate(value, strings));
        break;
    }
    case 0x51FEF0: {
        BuildMap();
        const std::uint16_t size = Random() % 2 ? 59 : 29;
        if (viaEntry) Original(va, 0, 0, 0, 0, 2, U(self), size);
        else atStringMap::Rehash(self, size, maps);
        break;
    }
    case 0x520000: {
        words[0] = Random() % 6 ? U(Text(0)) : 0; words[1] = Random();
        const u32 next = Random();
        failAllocation = Random() % 8 == 0;
        eax = viaEntry ? Original(va, 0, 0, 0, 0, 3, U(words), U(words + 1), next)
            : U(atStringMap::NewNode(reinterpret_cast<const char* const*>(words), words + 1,
                reinterpret_cast<void*>(static_cast<std::uintptr_t>(next)), maps));
        break;
    }
    case 0x5A7660: {
        const int size = static_cast<int>(Random() % 40) - 2;
        // Con tamaño negativo el original pide 0xFFFFFFFF bytes; el asignador falso devuelve nulo.
        failAllocation = size < 0;
        if (viaEntry) Original(va, 0, 0, 0, static_cast<u32>(size), 0);
        else atHashTable::Allocate(size, tables);
        break;
    }
    case 0x5A7720: {
        static const u32 primes[] = { 2, 3, 5, 11, 29 };
        const u32 size = primes[Random() % 5];
        globals[2] = size;
        if (Random() % 4 == 0) {
            globals[1] = 0;
        } else {
            u32* const entries = static_cast<u32*>(NewBlock(size * 8));
            const u32 used = Random() % 4 == 0 ? size : Random() % size;
            for (u32 i = 0; i < size; ++i) entries[2 * i] = Random() % 2;
            // Siempre queda un hueco salvo con la tabla llena, que no sondea.
            for (u32 i = 0, filled = 0; filled < used && used < size; ++i)
                if (entries[2 * (i % size)] <= 1 && Random() % 2) { entries[2 * (i % size)] = 2 + Random() % 40; ++filled; }
            globals[0] = U(entries); globals[1] = size; globals[3] = used;
        }
        u32 key = Random() % 3 ? 2 + Random() % 40 : Random() | 2;
        // Con 2 y 3 entradas el sondeo puede no visitar el hueco: se deja la tabla vacía.
        if (size < 5 && globals[1] && globals[3] != size) {
            u32* const entries = reinterpret_cast<u32*>(static_cast<std::uintptr_t>(globals[0]));
            for (u32 i = 0; i < size; ++i) entries[2 * i] = Random() % 2;
            globals[3] = 0;
        }
        const u32 value = Random();
        eax = viaEntry ? Original(va, 0, 0, 0, 0, 2, key, value) & 0xFF
                       : static_cast<u32>(atHashTable::Insert(key, value, tables));
        ++branches[eax & 1];
        break;
    }
    case 0x5ADF50: {
        if (Random() % 4) BuildMap(); else { Put32(self + 4, 0); }
        words[0] = U(Text(20)); words[1] = Random();
        eax = viaEntry ? Original(va, U(self), 0, 0, 0, 2, U(words), U(words + 1))
            : U(atStringMap::Insert(self, reinterpret_cast<const char* const*>(words), words + 1, maps));
        break;
    }
    case 0x5AFFD0: {
        const u32 length = Random() % 40, capacity = length + 1 + Random() % 20;
        const bool empty = Random() % 4 == 0;
        Put32(self, empty ? 0 : U(NewBlock(capacity)));
        Put32(self + 4, empty ? 0 : length | capacity << 16);
        const char* const value = Text(0);
        const int add = static_cast<int>(std::strlen(value));
        eax = viaEntry ? Original(va, 0, U(self), 0, 0, 2, U(value), static_cast<u32>(add))
                       : U(atStringBuffer::Append(self, value, add, buffers));
        break;
    }
    case 0x5B35B0:
    case 0x5B3BD0: {
        const u32 count = Random() % 9;
        u32 order[9];
        for (u32 i = 0; i < count; ++i) order[i] = U(Text(i));
        const bool sorted = Random() % 2 != 0;
        if (sorted || va == 0x5B3BD0)
            for (u32 i = 1; i < count; ++i)
                for (u32 j = i; j && std::strcmp(reinterpret_cast<char*>(static_cast<std::uintptr_t>(order[j])),
                         reinterpret_cast<char*>(static_cast<std::uintptr_t>(order[j - 1]))) < 0; --j) {
                    const u32 t = order[j]; order[j] = order[j - 1]; order[j - 1] = t;
                }
        for (u32 i = 0; i < count; ++i) words[3 * i] = order[i];
        self[4] = static_cast<unsigned char>((Random() & ~2u) | (sorted ? 2 : 0));
        Put32(self + 8, U(words)); Put32(self + 0xC, count);
        const char* name = count && Random() % 2 ? reinterpret_cast<char*>(static_cast<std::uintptr_t>(order[Random() % count]))
                                                 : Text(20);
        if (va == 0x5B35B0) {
            eax = viaEntry ? Original(va, 0, U(self), 0, 0, 1, U(name)) : U(atNamedTable::Find(self, name));
            ++branches[2 + (eax != 0)];
        } else {
            words[100] = U(name);
            eax = viaEntry ? Original(va, U(words + 3 * count), 0, 0, 0, 3, U(words), U(words + 100), 0)
                : U(atNamedTable::LowerBound(words, words + 3 * count, reinterpret_cast<const char* const*>(words + 100)));
        }
        break;
    }
    case 0x5B4BE0: {
        static const u32 primes[] = { 0, 11, 29, 59, 107, 191, 331, 563, 953, 1609, 2729, 4621, 7841, 13297, 22571,
            38351, 65167, 65535 };
        const std::uint16_t value = static_cast<std::uint16_t>(Random() % 2 ? primes[Random() % 18] + Random() % 3 - 1 : Random());
        eax = viaEntry ? Original(va, 0, 0, 0, 0, 1, value) & 0xFFFF : atStringMap::PrimeSize(value);
        break;
    }
    case 0x5B4CA0: {
        const char* const value = Text(0);
        eax = viaEntry ? Original(va, 0, 0, 0, 0, 1, U(value)) : cString::Hash(value);
        break;
    }
    default: {
        const u32 count = Random() % 7;
        for (u32 i = 0; i < count; ++i) words[i] = Random() | 1;
        words[count] = 0;
        const u32 used = Random() % 3;
        Put32(self + 0x18, used);
        if (viaEntry) eax = Original(va, 0, 0, 0, U(self), 1, U(words));
        else eax = atStringArray::Fill(self, reinterpret_cast<const void* const*>(words), arrays);
        // Con used > 0 y lista vacía no se escribe nada; con lista no vacía el array necesita sitio.
        break;
    }
    }
    return { eax, trace, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
// Una excepción (solo esperable con mutaciones) cuenta como diferencia.
static bool Equal(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.trace == b.trace && a.memory == b.memory;
}
static bool Same(u32 va, u32 seed) {
    __try { return Equal(va, seed); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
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
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, imageSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 4000, total = sizeof bodies / sizeof bodies[0];
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        u32 detected = 0;
        for (const auto& b : bodies) {
            Load();
            Entry(b.va)[b.mutationAt] ^= b.mutationXor;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(b.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", b.va, b.mutationAt);
        }
        std::printf("mutaciones detectadas: %u/%u\n", detected, total);
        return detected == total ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    for (unsigned n : branches) if (!n) { std::printf("rama sin cubrir\n"); return 1; }
    std::printf("%u funciones x %u semillas sin diferencias\n", total, seeds);
    return 0;
}
