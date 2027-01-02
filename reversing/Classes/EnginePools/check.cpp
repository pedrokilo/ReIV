// Banco aislado de CPool y ReferenceList: cuerpos originales leídos del EXE contra source/, sobre
// pools y listas sintéticos. Compara EAX y toda la memoria sintética. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "game/templates/CPool.h"
#include "game/templates/ReferenceList.h"

using u32 = std::uint32_t;
using reiv::CPool;
using reiv::ReferenceList;
using reiv::ReferenceNode;

static unsigned char arena[0x800];
static unsigned char* const self = arena + 0x80;          // pool u objeto con la lista
static unsigned char* const flags = arena + 0x140;        // margen para índices negativos
static unsigned char* const objects = arena + 0x400;
static ReferenceNode* const nodes = reinterpret_cast<ReferenceNode*>(arena + 0x200);
static ReferenceNode** const freeHead = reinterpret_cast<ReferenceNode**>(arena + 0x10);
static std::int32_t* const counter = reinterpret_cast<std::int32_t*>(arena + 0x14);
static const reiv::ReferenceListDependencies deps = { freeHead, counter };
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Put32(void* at, u32 v) { std::memcpy(at, &v, 4); }

struct Body { u32 va, size, at; };
static const Body bodies[] = { { 0x439CB0, 0x5D, 0 }, { 0x41F180, 0x41, 0x80 }, { 0x426700, 0x23, 0x100 },
    { 0x448300, 0x22, 0x140 }, { 0xC79660, 0x26, 0x180 }, { 0xB25790, 5, 0x1C0 }, { 0x96C730, 0x0D, 0x200 },
    { 0x9E6550, 0x2D, 0x240 }, { 0x9E6580, 0x48, 0x280 }, { 0x9E6480, 8, 0x300 }, { 0x9E6490, 8, 0x340 } };
static unsigned char* code;
static std::vector<unsigned char> image;
static unsigned char* Entry(u32 va) { for (const auto& b : bodies) if (b.va == va) return code + b.at; return nullptr; }

static const unsigned char* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
// call (E8) o jmp (E9) relativo hacia otro cuerpo copiado.
static bool Redirect(u32 va, u32 offset, u32 target) {
    unsigned char* const at = Entry(va) + offset;
    u32 relative; std::memcpy(&relative, at + 1, 4);
    if ((at[0] != 0xE8 && at[0] != 0xE9) || va + offset + 5 + relative != target) return false;
    Put32(at + 1, U(Entry(target)) - U(at) - 5);
    return true;
}
static bool PatchGlobal(u32 va, u32 offset, u32 address, const void* replacement) {
    u32 found; std::memcpy(&found, Entry(va) + offset, 4);
    if (found != address) return false;
    Put32(Entry(va) + offset, U(replacement));
    return true;
}
static bool Load() {
    std::memset(code, 0xCC, 0x1000);
    for (const auto& b : bodies) {
        const unsigned char* from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(code + b.at, from, b.size);
    }
    return Redirect(0x439CB0, 0x41, 0x41F180) && Redirect(0xC79660, 0x08, 0xB25790)
        && Redirect(0xB25790, 0, 0x96C730)
        && Redirect(0x9E6550, 0, 0x9E6480) && Redirect(0x9E6550, 0x25, 0x9E6490)
        && Redirect(0x9E6580, 0, 0x9E6480) && Redirect(0x9E6580, 0x20, 0x9E6490)
        && Redirect(0x9E6580, 0x40, 0x9E6490)
        && PatchGlobal(0x9E6550, 0x06, 0x1639550, freeHead) && PatchGlobal(0x9E6550, 0x12, 0x1639550, freeHead)
        && PatchGlobal(0x9E6580, 0x2E, 0x1639550, freeHead) && PatchGlobal(0x9E6580, 0x35, 0x1639550, freeHead)
        && PatchGlobal(0x9E6480, 2, 0x163955C, counter) && PatchGlobal(0x9E6490, 2, 0x163955C, counter);
}

#ifdef ENGINEPOOLS_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x1639550) return freeHead;
    if (va == 0x163955C) return counter;
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Coverage { unsigned full, wrapped, hit, miss, found, absent, exhausted; };
static Coverage coverage;

struct Result { u32 eax; std::vector<unsigned char> memory; };
static Result Run(u32 va, u32 seed, bool original) {
    state = seed * 2654435761u | 1;
    for (u32 i = 0; i < sizeof arena; i += 4) Put32(arena + i, Random());
    void* entry = original ? Entry(va) : nullptr;
#ifdef ENGINEPOOLS_HOOKED
    if (!original) entry = reiv::hooks::HookedByVa(va);
#endif
    u32 eax = 0;
    using T0 = u32(__fastcall*)(void*);
    using T1 = u32(__fastcall*)(void*, void*, u32);
    using T2 = u32(__fastcall*)(void*, void*, u32, u32);
    if (va >= 0x9E0000 && va < 0x9F0000) {
        // Lista de 0..6 nodos y 0..3 libres; pocos valores para que haya repetidos.
        const u32 used = Random() % 7, spare = Random() % 4;
        ReferenceNode* head = nullptr;
        for (u32 i = 0; i < used; ++i) { nodes[i] = { head, 1 + Random() % 5 }; head = &nodes[i]; }
        Put32(self + 0x30, U(head));
        *freeHead = nullptr;
        for (u32 i = 0; i < spare; ++i) { nodes[8 + i] = { *freeHead, Random() }; *freeHead = &nodes[8 + i]; }
        *counter = static_cast<std::int32_t>(Random());
        const u32 value = 1 + Random() % 6;
        switch (va) {
        case 0x9E6550:
            eax = entry ? reinterpret_cast<T1>(entry)(self, nullptr, value) : U(ReferenceList::Add(self, value, deps));
            if (original && !eax) ++coverage.exhausted;
            break;
        case 0x9E6580:
            eax = entry ? reinterpret_cast<T1>(entry)(self, nullptr, value) : U(ReferenceList::Remove(self, value, deps));
            if (original) ++(eax ? coverage.found : coverage.absent);
            break;
        case 0x9E6480:
            if (entry) reinterpret_cast<void(__cdecl*)()>(entry)(); else ReferenceList::Enter009E6480(deps);
            break;
        default:
            if (entry) reinterpret_cast<void(__cdecl*)()>(entry)(); else ReferenceList::Leave009E6490(deps);
        }
    } else {
        CPool* const pool = reinterpret_cast<CPool*>(self);
        const std::int32_t count = 1 + static_cast<std::int32_t>(Random() % 32);
        const std::int32_t size = 1 + static_cast<std::int32_t>(Random() % 16);
        pool->m_pObjects = objects; pool->m_pFlags = flags; pool->m_nCount = count; pool->m_nEntrySize = size;
        pool->m_nTop = static_cast<std::int32_t>(Random() % (count + 1)) - 1;  // -1..count-1
        // Lleno, vacío, o mezcla con huecos; a veces un solo hueco.
        const u32 mode = Random() % 4, hole = Random() % count;
        for (std::int32_t i = 0; i < count; ++i) {
            const bool free = mode == 0 ? false : mode == 1 ? true : mode == 2 ? u32(i) == hole : Random() % 2 != 0;
            const u32 generation = Random() % 3 ? Random() % 128 : (Random() % 2 ? 127 : Random() % 2);
            flags[i] = static_cast<unsigned char>((free ? 0x80 : 0) | generation);
        }
        const std::int32_t slot = static_cast<std::int32_t>(Random() % (count + 8)) - 4;
        const void* const object = objects + slot * size + (Random() % 3 ? 0 : Random() % size);
        switch (va) {
        case 0x439CB0: {
            const std::int32_t top = pool->m_nTop;
            eax = entry ? reinterpret_cast<T0>(entry)(self) : U(pool->New());
            if (original) { if (!eax) ++coverage.full; else if (pool->m_nTop <= top) ++coverage.wrapped; }
            break;
        }
        case 0x41F180: {
            const u32 at = Random() % count, generation = Random() % 2 ? Random() : Random() % 3 + 126 * (Random() % 2);
            eax = entry ? reinterpret_cast<T2>(entry)(self, nullptr, at, generation)
                           : pool->Sub0041F180(at, generation);
            break;
        }
        case 0x426700: {
            const u32 low = Random() % 2 ? flags[slot] : Random() & 0xFF;
            const u32 handle = (static_cast<u32>(slot) << 8) | low;
            eax = entry ? reinterpret_cast<T1>(entry)(self, nullptr, handle) : U(pool->GetAt(handle));
            if (original) ++(eax ? coverage.hit : coverage.miss);
            break;
        }
        default:
            if (entry) eax = reinterpret_cast<T1>(entry)(self, nullptr, U(object));
            else eax = va == 0x448300 ? pool->Delete00448300(object) : va == 0xC79660 ? pool->Delete00C79660(object)
                : va == 0xB25790 ? pool->Thunk00B25790(object) : pool->GetIndex(object);
        }
    }
    return { eax, std::vector<unsigned char>(arena, arena + sizeof arena) };
}
static bool Same(u32 va, u32 seed) {
    const Result a = Run(va, seed, true), b = Run(va, seed, false);
    return a.eax == b.eax && a.memory == b.memory;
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
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!read || !code || !Load()) return 2;
    const u32 seeds = 100000;
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        struct Mutation { u32 va, offset; unsigned char mask; };
        const Mutation mutations[] = {
            { 0x439CB0, 0x2D, 1 },     // máscara que ocupa el hueco
            { 0x41F180, 0x0C, 3 },     // umbral de la generación
            { 0x426700, 0x0C, 1 },     // desplazamiento del identificador
            { 0x448300, 0x10, 1 },     // bit de libre
            { 0xC79660, 0x17, 1 },     // decremento de m_nUsed
            { 0xB25790, 0x00, 0 },     // thunk sustituido (ver abajo)
            { 0x96C730, 0x04, 0x28 },  // sub -> add
            { 0x9E6550, 0x24, 4 },     // desplazamiento del valor
            { 0x9E6580, 0x15, 4 },     // desplazamiento comparado
            { 0x9E6480, 0x06, 3 },     // incremento
            { 0x9E6490, 0x06, 3 },     // decremento
        };
        unsigned detected = 0;
        for (const auto& m : mutations) {
            Load();
            if (m.va == 0xB25790) {
                const unsigned char zero[] = { 0x33, 0xC0, 0xC2, 4, 0 };  // xor eax,eax; ret 4
                std::memcpy(Entry(m.va), zero, sizeof zero);
            } else Entry(m.va)[m.offset] ^= m.mask;
            bool seen = false;
            for (u32 s = 1; s <= seeds && !seen; ++s) seen = !Same(m.va, s);
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", m.va, m.offset);
        }
        std::printf("mutaciones detectadas: %u/11\n", detected);
        return detected == 11 ? 0 : 1;
    }
    for (const auto& b : bodies)
        for (u32 s = 1; s <= seeds; ++s)
            if (!Same(b.va, s)) { std::printf("diferencia en %06X, semilla %u\n", b.va, s); return 1; }
    const Coverage& c = coverage;
    if (!c.full || !c.wrapped || !c.hit || !c.miss || !c.found || !c.absent || !c.exhausted) {
        std::printf("casos sin cubrir\n"); return 1; }
    std::printf("11 funciones x %u semillas sin diferencias (lleno %u, vuelta %u, handle %u/%u, quitar %u/%u, sin nodos %u)\n",
        seeds, c.full, c.wrapped, c.hit, c.miss, c.found, c.absent, c.exhausted);
    return 0;
}
