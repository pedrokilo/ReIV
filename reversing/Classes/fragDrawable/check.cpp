// Banco aislado de rage::fragDrawable: cuerpos originales leídos del EXE contra la clase C++ sobre la
// misma memoria sintética. datResource::GetFixup y FindOld son también los cuerpos originales; el resto
// de dependencias, el TLS, el asignador y el aviso 0x005A8CB0 son sustitutos que anotan cada llamada.
// Compara EAX, la traza y 16 KB; en los originales, bytes desapilados y EBX/ESI/EDI. Con --mutate
// altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/suite/src/fragment/fragDrawable.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::rage::fragDrawable;

static constexpr u32 kSize = 0x4000;
static unsigned char arena[kSize];
static unsigned char* At(u32 offset) { return arena + offset; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { const std::uint16_t v = static_cast<std::uint16_t>(x); std::memcpy(static_cast<u8*>(p) + o, &v, 2); }

static unsigned char* const object = arena + 0x100;
static unsigned char* const resource = arena + 0x240;
static unsigned char* const active = arena + 0x280;     // datResource del TLS (aviso de GetFixup)
static unsigned char* const map = arena + 0x400;
static unsigned char* const allocators = arena + 0x600;
static unsigned char* const tls = arena + 0x700;
static void* table[4];
static void* slots[1];
static void* const* BankSlots(void*) { return slots; }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static unsigned reports, frees;

// Cada sustituto anota sus argumentos y los campos que el constructor escribe, y altera uno.
static void Note(u32 id, u32 a, u32 b) {
    trace.insert(trace.end(), { id, a, b, G32(object), G32(object, 0xCC), G32(object, 0xE0), G32(object, 0xE8) });
}
static void Disturb() {
    static const u32 offsets[] = { 0, 0xCC, 0xE0, 0xE8 };
    if (Pick(3) == 0) W(object, offsets[Pick(4)], Pick(2) ? 0 : 0x20000000u + Pick(0x1000));
}
static void __cdecl Report(const void* data, u32 b, u32 c) {
    ++reports;
    Note(0x5A8CB0, U(data), b ^ c);
    Disturb();
}
static void __fastcall Release(void* self, void*, void* memory) { ++frees; Note(0xF4EE, U(self), U(memory)); }
static void __fastcall WrongSlot(void* self, void*, void* memory) { Note(0xBAD, U(self), U(memory)); }
static void __cdecl Destroy(void* self) {
    Note(0x552230, U(self), 0);
    if (Pick(2)) W(tls, 8, U(allocators + 0x20 * Pick(3)));  // el asignador se lee después
}
static void __cdecl Base(void* self, u32 argument) { Note(0x6361C0, U(self), argument); W(self, 0, Random()); Disturb(); }
static void __cdecl Pointer(void* field) { Note(0x5535D0, U(field), G32(field)); Disturb(); }
static void __fastcall Array(void* array, void*, const void* rsc, u32 flag) {
    Note(0x552FE0, U(array), U(rsc));
    trace.push_back(flag);
    Disturb();
}
static void __cdecl FieldD4(void* field) { Note(0x553350, U(field), G32(field)); Disturb(); }
static void __cdecl FieldE4(void* field) { Note(0x553660, U(field), G32(field)); Disturb(); }
// La clave es un local del llamador: se anota su contenido, no su dirección.
static u32 __cdecl Find(const void* root, const u32* key) {
    Note(0x553560, U(root), *key);
    return Random();
}
static u32 __fastcall LoadStub(void* self, void*, u32 a, u32 b, u32 c) {
    Note(0x635500, U(self), a);
    trace.insert(trace.end(), { b, c });
    return Random();
}

// Puentes de las dependencias con registros para el código original.
static __declspec(naked) void Destroy552230() { __asm {
    push edi
    call Destroy
    add esp, 4
    ret
} }
static __declspec(naked) void Base6361C0() { __asm {
    push dword ptr [esp + 4]
    push esi
    call Base
    add esp, 8
    ret 4
} }
static __declspec(naked) void Field553350() { __asm {
    push eax
    call FieldD4
    add esp, 4
    ret
} }
static __declspec(naked) void Field553660() { __asm {
    push eax
    call FieldE4
    add esp, 4
    ret
} }
static __declspec(naked) void Find553560() { __asm {
    push ecx
    push eax
    call Find
    add esp, 8
    ret
} }

static constexpr u32 kFirst = 0x43B470, kLast = 0x553000;
static unsigned char* code;
static u8* Entry(u32 va) { return code + (va - kFirst); }
struct Range { u32 va, size; };
static const Range ranges[] = { { 0x43B470, 0x42 }, { 0x43B540, 0x4F }, { 0x552200, 0x2C }, { 0x5524E0, 0x1A },
                                { 0x552E80, 0x05 }, { 0x552F20, 0x98 } };

static bool Redirect(u32 va, u8 opcode, const void* target) {
    u8* const at = Entry(va);
    if (*at != opcode) return false;
    W(at, 1, U(target) - U(at) - 5);
    return true;
}
static bool Load(const char* path) {
    FILE* file = nullptr;
    if (fopen_s(&file, path, "rb")) return false;
    std::vector<u8> image;
    u8 block[65536];
    for (std::size_t n; (n = std::fread(block, 1, sizeof block, file)) != 0;) image.insert(image.end(), block, block + n);
    std::fclose(file);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data());
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + dos->e_lfanew);
    const auto* section = IMAGE_FIRST_SECTION(nt);
    code = static_cast<u8*>(VirtualAlloc(nullptr, kLast - kFirst, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, kLast - kFirst);
    for (const auto& r : ranges) {
        bool found = false;
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const u32 start = nt->OptionalHeader.ImageBase + section[i].VirtualAddress;
            if (r.va < start || r.va >= start + section[i].SizeOfRawData) continue;
            std::memcpy(Entry(r.va), image.data() + section[i].PointerToRawData + (r.va - start), r.size);
            found = true;
        }
        if (!found) return false;
    }
    // Las llamadas a GetFixup y FindOld conservan su desplazamiento.
    if (!Redirect(0x43B581, 0xE8, &Report) || !Redirect(0x552203, 0xE8, &Destroy552230) ||
        !Redirect(0x5524F2, 0xE8, &Find553560) || !Redirect(0x552E80, 0xE9, &LoadStub) ||
        !Redirect(0x552F2B, 0xE8, &Base6361C0) || !Redirect(0x552F3D, 0xE8, &Pointer) ||
        !Redirect(0x552F4E, 0xE8, &Array) || !Redirect(0x552F59, 0xE8, &Field553350) ||
        !Redirect(0x552F7C, 0xE8, &Field553660))
        return false;
    // mov reg, fs:[0x2C]  ->  mov reg, &tabla sintética
    for (u32 va : { 0x43B566u, 0x552213u }) {
        u8* const at = Entry(va);
        if (at[0] != 0x64) return false;
        u8 opcode;
        unsigned length;
        if (at[1] == 0xA1) { opcode = 0xB8; length = 6; }
        else if (at[1] == 0x8B && (at[2] & 0xC7) == 0x05) { opcode = static_cast<u8>(0xB8 + ((at[2] >> 3) & 7)); length = 7; }
        else return false;
        if (G32(at, length - 4) != 0x2C) return false;
        std::memset(at, 0x90, length);
        at[0] = opcode;
        W(at, 1, U(slots));
    }
    return true;
}

#ifdef FRAGDRAWABLE_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    switch (va) {
    case 0x552230: return code(&Destroy552230);
    case 0x6361C0: return code(&Base6361C0);
    case 0x5535D0: return code(&Pointer);
    case 0x552FE0: return code(&Array);
    case 0x553350: return code(&Field553350);
    case 0x553660: return code(&Field553660);
    case 0x553560: return code(&Find553560);
    case 0x635500: return code(&LoadStub);
    case 0x5A8CB0: return code(&Report);
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
#endif
// Llama a un original con ECX, EAX, EDI y hasta tres argumentos; devuelve EAX.
static u32 popped, preserved;
static u32 Invoke(const void* target, u32 ecxValue, u32 eaxValue, u32 ediValue, const u32 (&argument)[3]) {
    const u32 a = argument[0], b0 = argument[1], c = argument[2];
    u32 result, before, after, b, s, d;
    __asm {
        push ebx
        push esi
        push edi
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov before, esp
        push c
        push b0
        push a
        mov edx, target
        mov ecx, ecxValue
        mov eax, eaxValue
        mov edi, ediValue
        call edx
        mov after, esp
        mov esp, before
        mov result, eax
        mov b, ebx
        mov s, esi
        mov d, edi
        pop edi
        pop esi
        pop ebx
    }
    popped = 12 - (before - after);
    preserved = b == 0x11111111 && s == 0x22222222 && d == ediValue;
    return result;
}

static u32 AnySize() {
    switch (Pick(4)) {
    case 0: return 0;
    case 1: return Random();
    default: return 0x100u << Pick(6);
    }
}

struct Input { u32 argument[3]; u32 eax; };

static void Setup(u32 va, u32 seed, Input& in) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) W(arena, at, Random());
    const u32 first = Pick(5);
    W16(map, 0, first);
    W16(map, 2, Pick(3));
    for (u32 i = 0; i < 8; ++i) {
        u8* const region = map + 4 + i * 12;
        W(region, 0, Pick(8) ? 0x20000000u + Pick(4) * 0x400 : 0xFFFFFF00u + Pick(0x100));
        W(region, 4, Random());
        W(region, 8, AnySize());
    }
    for (unsigned i = 0; i < 3; ++i) W(allocators + 0x20 * i, 0, U(table));
    table[2] = reinterpret_cast<void*>(&WrongSlot);
    table[3] = reinterpret_cast<void*>(&Release);
    slots[0] = tls;
    W(tls, 8, U(allocators));
    W(resource, 0, U(map));
    W(tls, 4, U(active));
    *(active + 0x0C) = Pick(3) ? 0 : static_cast<u8>(Pick(255) + 1);
    for (u32 offset : { 0xCCu, 0xE0u, 0xE8u }) {
        const u8* const region = map + 4 + Pick(8) * 12;
        const u32 start = G32(region), size = G32(region, 8);
        const u32 values[] = { 0, 0, start - 1, start, start + (size ? Pick(size) : 0), start + size - 1, start + size, Random() };
        W(object, offset, values[Pick(8)]);
    }
    for (auto& argument : in.argument) argument = Random();
    if (va == 0x552200) in.argument[0] = Pick(2) ? Pick(4) : Random();
    in.eax = Random();
}

struct Case { u32 va; const char* name; unsigned popped; };
static const Case cases[] = {
    { 0x552200, "DeletingDestructor", 4 }, { 0x5524E0, "FindByName", 4 },
    { 0x552E80, "Load", 12 }, { 0x552F20, "ResourceConstructor", 0 },
};

static reiv::rage::fragDrawableDependencies Deps() {
    return { { nullptr, BankSlots, Report, reinterpret_cast<const void*>(0xE9EC6Cu) }, nullptr,
             [](void*, void* self) { Destroy(self); },
             [](void*, void* self, u32 argument) { Base(self, argument); },
             Pointer, Array,
             [](void*, void* field) { FieldD4(field); },
             [](void*, void* field) { FieldE4(field); },
             [](void*, const void* root, const u32* key) { return Find(root, key); },
             LoadStub, 0xEB813C };
}
static u32 Ours(u32 va, const Input& in) {
    const auto deps = Deps();
    switch (va) {
    case 0x552200: return U(fragDrawable::DeletingDestructor(object, in.argument[0], deps));
    case 0x5524E0: return fragDrawable::FindByName(object, in.argument[0], deps);
    case 0x552E80: return fragDrawable::Load(object, in.argument[0], in.argument[1], in.argument[2], deps);
    default: return U(fragDrawable::ResourceConstructor(object, in.eax, resource, deps));
    }
}

struct Outcome { u32 eax; std::vector<u32> trace; std::vector<u8> memory; };
static Outcome Run(const Case& c, u32 seed, bool original) {
    Input in;
    Setup(c.va, seed, in);
    trace.clear();
    Outcome out;
    const void* entry = original ? Entry(c.va) : nullptr;
#ifdef FRAGDRAWABLE_HOOKED
    reiv::hooks::ThreadSlotsBinding = BankSlots;
    if (!original) entry = reiv::hooks::HookedByVa(c.va);
#endif
    if (entry) out.eax = Invoke(entry, U(object), in.eax, c.va == 0x552F20 ? U(resource) : 0x33333333u, in.argument);
    else out.eax = Ours(c.va, in);
    out.trace = trace;
    out.memory.assign(arena, arena + kSize);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const bool convention = popped == c.popped && preserved;
    const Outcome b = Run(c, seed, false);
#ifdef FRAGDRAWABLE_HOOKED
    if (popped != c.popped || !preserved) return false;
#endif
    if (convention && a.eax == b.eax && a.trace == b.trace && a.memory == b.memory) return true;
    if (verbose)
        std::printf("FAIL %s semilla %u eax %08X/%08X traza %u/%u desapila %u conserva %u\n", c.name, seed, a.eax, b.eax,
                    static_cast<unsigned>(a.trace.size()), static_cast<unsigned>(b.trace.size()), popped, preserved);
    return false;
}
static unsigned crashes;
static bool Guarded(const Case& c, u32 seed, bool verbose) {
    __try {
        return Matches(c, seed, verbose);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        if (verbose) std::printf("FAIL %s semilla %u: excepción\n", c.name, seed);
        return false;
    }
}

struct Mutation { u32 va, at; u8 mask; const char* name; };
static const Mutation mutations[] = {
    { 0x552200, 0x0C, 0x02, "DeletingDestructor: bit de liberacion" },
    { 0x552200, 0x22, 0x04, "DeletingDestructor: ranura del asignador" },
    { 0x5524E0, 0x0A, 0x04, "FindByName: desplazamiento de la raiz" },
    { 0x552E80, 0x00, 0x01, "Load: jmp -> call" },
    { 0x552F20, 0x19, 0x04, "ResourceConstructor: vtable" },
    { 0x552F20, 0x26, 0x02, "ResourceConstructor: segundo argumento de la coleccion" },
    { 0x552F20, 0x40, 0x04, "ResourceConstructor: campo +0xE0" },
    { 0x552F20, 0x81, 0x01, "ResourceConstructor: condicion de +0xCC" },
    { 0x552F20, 0x92, 0x01, "ResourceConstructor: retorno" },
};

int main(int count, char** arguments) {
    constexpr u32 seeds = 20000;
    const bool mutate = count > 2 && std::strcmp(arguments[2], "--mutate") == 0;
    if (count < 2 || !Load(arguments[1])) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0;
    if (mutate) {
        for (const auto& m : mutations) {
            const Case* c = cases;
            while (c->va != m.va) ++c;
            u8* const at = Entry(m.va) + m.at;
            *at ^= m.mask;
            u32 seed = 1;
            while (seed <= seeds && Guarded(*c, seed, false)) ++seed;
            *at ^= m.mask;
            if (seed > seeds) { std::printf("FAIL mutación sin detectar: %s\n", m.name); ++failures; }
        }
        const unsigned total = static_cast<unsigned>(sizeof mutations / sizeof *mutations);
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    } else {
        const unsigned total = static_cast<unsigned>(sizeof cases / sizeof *cases);
        for (const auto& c : cases)
            for (u32 seed = 1; seed <= seeds; ++seed)
                if (!Guarded(c, seed, true)) { ++failures; break; }
        std::printf("%u/%u funciones iguales, %u semillas cada una; avisos %u, liberaciones %u\n",
                    total - failures, total, seeds, reports / 2, frees / 2);
    }
    return failures ? 1 : 0;
}
