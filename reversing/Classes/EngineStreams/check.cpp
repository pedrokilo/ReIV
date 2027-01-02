// Banco aislado de la parte P6 (streams de fichero y delegado): cuerpos originales leídos del EXE
// contra las clases C++ sobre la misma memoria sintética. Son sustitutos el dispositivo (vtable falsa)
// y memcpy/memset del CRT. Compara EAX (solo AL en WriteAll, que devuelve bool), la traza de llamadas
// al dispositivo con los campos del stream en cada una y toda la memoria; en los originales comprueba
// además bytes desapilados y EBX/ESI/EDI. Con --mutate altera un byte de cada original.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/atl/atDelegate.h"
#include "rage/base/src/file/fiStream.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::rage::atDelegate;
using reiv::rage::fiStream;

static constexpr u32 kSize = 0x2000;
static unsigned char arena[kSize];
static unsigned char* At(u32 offset) { return arena + offset; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }

static unsigned char* const object = arena + 0x100;  // stream o delegado
static unsigned char* const devices = arena + 0x200;  // dos dispositivos, 0x10 cada uno
static unsigned char* const buffers = arena + 0x400;  // dos búferes, 0x200 cada uno
static unsigned char* const user = arena + 0x1000;
static void* table[14];

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return n ? Random() % n : 0; }

static std::vector<u32> trace;
static u32 running, capacity, calls;
static unsigned reads, writes, seeks, flushes, errors, partials;  // cobertura (originales y copia)

static void Record(u32 id, void* self, void* handle, u32 a, u32 b) {
    ++calls;
    trace.insert(trace.end(), { id, U(self), U(handle), a, b, G32(object), G32(object, 4), G32(object, 8),
                                G32(object, 0xC), G32(object, 0x10), G32(object, 0x14), G32(object, 0x18) });
}
// Cambia campos durante la llamada para fijar el orden de las relecturas, sin salir de la memoria.
static void Disturb(bool cursor) {
    if (Pick(6) == 0) W(object, 0, U(devices + 0x10 * Pick(2)));
    if (Pick(6) == 0) W(object, 4, Random());
    if (Pick(6) == 0) W(object, 8, U(buffers + 0x200 * Pick(2)));
    if (Pick(6) == 0) W(object, 0xC, Random());
    // Solo en Write/Flush: en Read un cursor por delante de la longitud haría copiar sin límite.
    if (cursor && Pick(8) == 0) W(object, 0x10, Pick(capacity + 1));
}
static std::int32_t Result(std::int32_t length) {
    if (calls > 64) return -1;  // corta un bucle que no avance
    switch (Pick(8)) {
    case 0: ++errors; return -1;
    case 1: ++errors; return static_cast<std::int32_t>(0x80000000u | Random());
    case 2: return 0;
    case 3: case 4: ++partials; return static_cast<std::int32_t>(Pick(static_cast<u32>(length) + 1));
    default: return length;
    }
}
static std::int32_t __fastcall DeviceRead(void* self, void*, void* handle, void* data, std::int32_t length) {
    ++reads;
    Record(0x14, self, handle, U(data), static_cast<u32>(length));
    const std::int32_t result = Result(length);
    for (std::int32_t i = 0; i < result; ++i) static_cast<u8*>(data)[i] = static_cast<u8>(Random());
    Disturb(false);
    return result;
}
static std::int32_t __fastcall DeviceWrite(void* self, void*, void* handle, void* data, std::int32_t length) {
    ++writes;
    Record(0x20, self, handle, U(data), static_cast<u32>(length));
    u32 sum = 2166136261u;
    for (std::int32_t i = 0; i < length && i < 0x400; ++i) sum = (sum ^ static_cast<u8*>(data)[i]) * 16777619u;
    trace.push_back(sum);
    const std::int32_t result = Result(length);
    if (running != 0x5B5080) Disturb(true);
    return result;
}
static std::int32_t __fastcall DeviceSeek(void* self, void*, void* handle, u32 offset, u32 whence) {
    ++seeks;
    Record(0x24, self, handle, offset, whence);
    Disturb(running != 0x5B5080);
    return static_cast<std::int32_t>(Random());
}
static std::int32_t __fastcall DeviceFlush(void* self, void*, void* handle) {
    ++flushes;
    Record(0x34, self, handle, 0, 0);
    Disturb(running != 0x5B5080);
    return Pick(5) ? static_cast<std::int32_t>(Pick(3)) : static_cast<std::int32_t>(0x80000000u | Random());
}

static constexpr u32 kFirst = 0x5AC2D0, kLast = 0x5B5360;
static unsigned char* code;
static u8* Entry(u32 va) { return code + (va - kFirst); }
struct Range { u32 va, size; };
static const Range ranges[] = { { 0x5AC2D0, 0x42 }, { 0x5AF9F0, 0x56 }, { 0x5B5080, 0xFC }, { 0x5B5180, 0xB8 },
                                { 0x5B52F0, 0x64 } };
static void* __cdecl CrtCopy(void* a, const void* b, std::size_t n) { return std::memcpy(a, b, n); }
static void* __cdecl CrtSet(void* a, int c, std::size_t n) { return std::memset(a, c, n); }
struct External { u32 site, target; const void* replacement; };
static bool Redirect(const External& e) {
    u8* const at = Entry(e.site);
    if (*at != 0xE8 || e.site + 5 + G32(at, 1) != e.target) return false;
    W(at, 1, U(e.replacement) - U(at) - 5);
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
    auto Raw = [&](u32 va) -> const u8* {
        for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const u32 start = nt->OptionalHeader.ImageBase + section[i].VirtualAddress;
            if (va >= start && va < start + section[i].SizeOfRawData) return image.data() + section[i].PointerToRawData + (va - start);
        }
        return nullptr;
    };
    code = static_cast<u8*>(VirtualAlloc(nullptr, kLast - kFirst, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, kLast - kFirst);
    for (const auto& r : ranges) {
        if (!Raw(r.va)) return false;
        std::memcpy(Entry(r.va), Raw(r.va), r.size);
    }
    // Ningún cuerpo copiado puede tener direcciones absolutas: se comprueba contra .reloc.
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    const u8* at = Raw(nt->OptionalHeader.ImageBase + directory.VirtualAddress);
    if (!at) return false;
    for (const u8* const end = at + directory.Size; at < end && G32(at, 4); at += G32(at, 4))
        for (u32 i = 8; i < G32(at, 4); i += 2) {
            const u32 entry = at[i] | at[i + 1] << 8;
            if (entry >> 12 != IMAGE_REL_BASED_HIGHLOW) continue;
            const u32 va = nt->OptionalHeader.ImageBase + G32(at) + (entry & 0xFFF);
            for (const auto& r : ranges)
                if (va + 4 > r.va && va < r.va + r.size) return false;
        }
    // Las llamadas entre los 5 cuerpos conservan su desplazamiento; solo salen las del CRT.
    const void* const copy = reinterpret_cast<const void*>(&CrtCopy);
    const External externals[] = {
        { 0x5AFA0A, 0xD10D10, copy }, { 0x5AFA24, 0xD0FF80, reinterpret_cast<const void*>(&CrtSet) },
        { 0x5B50CF, 0xD10D10, copy }, { 0x5B5162, 0xD10D10, copy }, { 0x5B51EB, 0xD10D10, copy }, { 0x5B5224, 0xD10D10, copy } };
    for (const auto& e : externals)
        if (!Redirect(e)) return false;
    return true;
}

struct Case { u32 va; const char* name; unsigned arguments; u32 mask; };
static const Case cases[] = {
    { 0x5B5080, "Read", 2, 0xFFFFFFFF }, { 0x5B5180, "Write", 2, 0xFFFFFFFF }, { 0x5B52F0, "Flush", 0, 0xFFFFFFFF },
    { 0x5AC2D0, "WriteAll", 3, 0xFF }, { 0x5AF9F0, "Bind", 4, 0xFFFFFFFF },
};

#ifdef ENGINESTREAMS_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va)); }
#endif
// Llama a una entrada con ECX, EDI y hasta cuatro argumentos; devuelve EAX.
static u32 popped, preserved, ecxOut, edxOut;
static u32 Invoke(const void* target, u32 ecxValue, u32 ediValue, const u32* arguments, unsigned count) {
    u32 result, before, after, b, s, d, c, x;
    __asm {
        push ebx
        push esi
        push edi
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov before, esp
        mov ecx, count
        mov edx, arguments
    next:
        test ecx, ecx
        jz done
        push dword ptr [edx + ecx * 4 - 4]
        dec ecx
        jmp next
    done:
        mov edi, ediValue
        mov ecx, ecxValue
        mov eax, target
        call eax
        mov after, esp
        mov esp, before
        mov result, eax
        mov c, ecx
        mov x, edx
        mov b, ebx
        mov s, esi
        mov d, edi
        pop edi
        pop esi
        pop ebx
    }
    ecxOut = c;
    edxOut = x;
    popped = count * 4 - (before - after);
    preserved = b == 0x11111111 && s == 0x22222222 && d == ediValue;
    return result;
}

struct Input { u32 self, edi, arguments[4]; };

// Tamaños alrededor de los bordes: lo disponible, el hueco y la capacidad.
static u32 AroundEdges(u32 cursor, u32 length) {
    const u32 edges[] = { 0, capacity, length - cursor, capacity - cursor };
    if (Pick(3) == 0) return Pick(3 * capacity + 4);
    const u32 value = edges[Pick(4)] + Pick(3) - 1;
    return value > 0x200 ? 0 : value;
}

static void Setup(u32 va, u32 seed, Input& in) {
    state = seed * 2654435761u ^ va;
    if (!state) state = 1;
    for (u32 at = 0; at < kSize; at += 4) W(arena, at, Random());
    table[5] = reinterpret_cast<void*>(&DeviceRead);
    table[8] = reinterpret_cast<void*>(&DeviceWrite);
    table[9] = reinterpret_cast<void*>(&DeviceSeek);
    table[13] = reinterpret_cast<void*>(&DeviceFlush);
    W(devices, 0, U(table));
    W(devices, 0x10, U(table));

    capacity = Pick(12) ? Pick(64) + 1 : 0;
    u32 cursor = 0, length = 0;
    switch (Pick(5)) {
    case 0: break;                                                             // vacío
    case 1: cursor = capacity ? Pick(capacity) + 1 : 0; break;                 // escritura pendiente
    case 2: cursor = capacity; break;                                          // lleno
    case 3: length = Pick(capacity + 1); cursor = Pick(length + 1); break;     // lectura
    default: length = capacity; cursor = Pick(2) ? length : Pick(length + 1); break;
    }
    W(object, 0, U(devices));
    W(object, 8, U(buffers));
    W(object, 0xC, Pick(8) ? Pick(0x10000) : Random());
    W(object, 0x10, cursor);
    W(object, 0x14, length);
    W(object, 0x18, capacity);
    in.self = U(object);
    in.edi = 0x33333333;
    std::memset(in.arguments, 0, sizeof in.arguments);
    if (va == 0x5B5080 || va == 0x5B5180) {
        in.arguments[0] = U(user + Pick(4));
        in.arguments[1] = AroundEdges(cursor, length);
    }
    if (va == 0x5AC2D0) {
        in.self = 0xCCCCCCCC;
        in.edi = Pick(6) ? Pick(0x100) : Pick(2) ? 0 : 0x80000000u | Random();
        in.arguments[0] = U(devices);
        in.arguments[1] = Random();
        in.arguments[2] = U(user);
    }
    if (va == 0x5AF9F0) {
        in.arguments[0] = Pick(3) ? U(At(0x1800 + Pick(0x40) * 4)) : 0;  // objeto
        in.arguments[1] = Random();                                     // función libre
        in.arguments[2] = U(user + Pick(0x40));                         // puntero a miembro
        in.arguments[3] = Pick(4) ? Pick(9) : Pick(24);                 // su tamaño
    }
}

static u32 Ours(u32 va, const Input& in) {
    void* const self = reinterpret_cast<void*>(in.self);
    const u32* const a = in.arguments;
    switch (va) {
    case 0x5B5080: return static_cast<u32>(fiStream::Read(self, reinterpret_cast<void*>(a[0]), static_cast<std::int32_t>(a[1])));
    case 0x5B5180: return static_cast<u32>(fiStream::Write(self, reinterpret_cast<const void*>(a[0]), static_cast<std::int32_t>(a[1])));
    case 0x5B52F0: return static_cast<u32>(fiStream::Flush(self));
    case 0x5AC2D0: return fiStream::WriteAll(reinterpret_cast<void*>(a[0]), reinterpret_cast<void*>(a[1]),
                                             reinterpret_cast<const void*>(a[2]), static_cast<std::int32_t>(in.edi));
    default: return U(atDelegate::Bind(self, reinterpret_cast<void*>(a[0]), a[1], reinterpret_cast<const void*>(a[2]), a[3]));
    }
}

static unsigned failed, succeeded;  // retornos -1/false frente al resto en los originales
struct Outcome { u32 eax, ecx, edx; std::vector<u32> trace; std::vector<u8> memory; };
static Outcome Run(const Case& c, u32 seed, bool original) {
    Input in;
    Setup(c.va, seed, in);
    running = c.va;
    calls = 0;
    trace.clear();
    Outcome out;
    const void* entry = original ? Entry(c.va) : nullptr;
#ifdef ENGINESTREAMS_HOOKED
    if (!original) entry = reiv::hooks::HookedByVa(c.va);
#endif
    out.eax = entry ? Invoke(entry, in.self, in.edi, in.arguments, c.arguments) : Ours(c.va, in);
    // Sin objeto, Bind deja ECX = this y EDX = función: se compara a través del hook.
    out.ecx = out.edx = 0;
#ifdef ENGINESTREAMS_HOOKED
    if (c.va == 0x5AF9F0 && !in.arguments[0]) { out.ecx = ecxOut; out.edx = edxOut; }
#endif
    out.eax &= c.mask;
    out.trace = trace;
    out.memory.assign(arena, arena + kSize);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool verbose) {
    const Outcome a = Run(c, seed, true);
    const bool convention = popped == c.arguments * 4 && preserved;
    const Outcome b = Run(c, seed, false);
#ifdef ENGINESTREAMS_HOOKED
    const bool replaced = popped == c.arguments * 4 && preserved;
#else
    const bool replaced = true;
#endif
    if (a.eax == 0xFFFFFFFF || (c.va == 0x5AC2D0 && !a.eax)) ++failed; else ++succeeded;
    if (convention && replaced && a.ecx == b.ecx && a.edx == b.edx && a.eax == b.eax && a.trace == b.trace && a.memory == b.memory) return true;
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
    { 0x5B5080, 0x3E, 0x01, "Read: jle -> jg" },
    { 0x5B5080, 0x82, 0x02, "Read: jl -> jle (lectura directa)" },
    { 0x5B5080, 0xD8, 0x01, "Read: cmovg -> cmovle" },
    { 0x5B5180, 0x28, 0x02, "Write: jl -> jle (escritura directa)" },
    { 0x5B5180, 0x61, 0x02, "Write: jl -> jle (llena el bufer)" },
    { 0x5B5180, 0xB3, 0x02, "Write: retorno" },
    { 0x5B52F0, 0x1D, 0x01, "Flush: whence" },
    { 0x5B52F0, 0x1E, 0x28, "Flush: add -> sub en la posicion" },
    { 0x5AC2D0, 0x2A, 0x02, "WriteAll: jl -> jle (error)" },
    { 0x5AC2D0, 0x30, 0x02, "WriteAll: jl -> jle (bucle)" },
    { 0x5AF9F0, 0x24, 0x0F, "Bind: relleno hasta 7" },
    { 0x5AF9F0, 0x4A, 0x01, "Bind: objeto nulo" },
};

int main(int count, char** arguments) {
    constexpr u32 seeds = 100000;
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
        std::printf("%u/%u funciones iguales, %u semillas cada una; leer %u, escribir %u (parciales %u, errores %u), posicionar %u, vaciar %u, retornos de fallo %u / resto %u\n",
                    total - failures, total, seeds, reads / 2, writes / 2, partials / 2, errors / 2, seeks / 2, flushes / 2, failed, succeeded);
    }
    return failures ? 1 : 0;
}
