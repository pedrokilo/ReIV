// Banco aislado de la parte 5 de la base del motor (flujo de bits): cuerpos originales leídos del EXE
// contra source/. Los cuerpos se copian conservando su posición relativa, así las llamadas internas
// quedan como están; se comprueba que la tabla de reubicación no tiene entradas dentro de ellos (no
// usan direcciones absolutas). Toda la memoria de datos está en una página entre dos sin acceso, así
// que también se comparan los fallos por leer o escribir fuera. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "rage/base/src/data/datBitStream.h"

using u32 = std::uint32_t;
using i32 = std::int32_t;
using u8 = std::uint8_t;
using reiv::rage::datBitStream;

static const u32 page = 0x1000;
static u8* arena;  // +0x00 objeto, +0x80 salida, +0x100 en adelante datos; tras +0x1000, sin acceso.
static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }

struct Body { u32 va, size; };
static const Body bodies[] = { { 0x441C30, 0x47 }, { 0x441D00, 0x69 }, { 0x5B8CE0, 0x69 }, { 0x5B8D50, 0x96 } };
enum { kWrite, kRead, kExtract, kCopy };
static const u32 imageSize = 0x200000, imageBase = 0x441000;
static u8* code;
static std::vector<u8> image;
static u8* Entry(u32 va) { return code + (va - imageBase); }

static const u8* FromImage(u32 va) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + va - start;
    }
    return nullptr;
}
// Cuenta las entradas de reubicación del EXE que solapan algún cuerpo.
static bool Relocations(u32& total, u32& inside) {
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
    const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    total = inside = 0;
    if (!dir.Size) return true;
    const u8* at = FromImage(nt->OptionalHeader.ImageBase + dir.VirtualAddress);
    if (!at) return false;
    for (u32 done = 0; done + 8 <= dir.Size;) {
        u32 header[2];
        std::memcpy(header, at + done, 8);
        if (header[1] < 8) break;
        for (u32 i = 8; i < header[1]; i += 2) {
            std::uint16_t e;
            std::memcpy(&e, at + done + i, 2);
            if (!(e >> 12)) continue;
            const u32 va = nt->OptionalHeader.ImageBase + header[0] + (e & 0xFFF);
            ++total;
            for (const auto& b : bodies) if (va + 4 > b.va && va < b.va + b.size) ++inside;
        }
        done += header[1];
    }
    return true;
}
static bool Load() {
    std::memset(code, 0xCC, imageSize);
    for (const auto& b : bodies) {
        const u8* const from = FromImage(b.va);
        if (!from) return false;
        std::memcpy(Entry(b.va), from, b.size);
    }
    FlushInstructionCache(GetCurrentProcess(), code, imageSize);
    return true;
}

// Llama al original (thiscall o cdecl según los argumentos) y comprueba ESP, EBX, ESI, EDI y EBP.
static u32 abiErrors;
static u32 Invoke(const void* target, u32 self, u32 popped, u32 count, const u32* args) {
    u32 result = 0, ebxOut = 0, esiOut = 0, ediOut = 0, ebpIn = 0, ebpOut = 0, before = 0, after = 0;
    __asm {
        push ebx
        push esi
        push edi
        mov ebpIn, ebp
        mov before, esp
        mov ecx, count
        mov edx, args
    next:
        push dword ptr [edx+ecx*4-4]
        dec ecx
        jnz next
        mov ecx, self
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov edi, 0x33333333
        call target
        mov result, eax
        mov ebxOut, ebx
        mov esiOut, esi
        mov ediOut, edi
        mov ebpOut, ebp
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    if (ebxOut != 0x11111111 || esiOut != 0x22222222 || ediOut != 0x33333333 || ebpOut != ebpIn
        || after != before - (count * 4 - popped)) ++abiErrors;
    return result;
}

#ifdef ENGINEBITSTREAM_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va)); }
#endif
// Con original == false: la entrada con hook del sitio, o nullptr si el banco llama a la clase.
static const void* Hooked(u32 va) {
#ifdef ENGINEBITSTREAM_HOOKED
    return reiv::hooks::HookedByVa(va);
#else
    (void)va;
    return nullptr;
#endif
}
struct Case { int which; u32 value; i32 numBits, bitOffset; u32 data, out; };
static u32 faultAddress;
static int Filter(const EXCEPTION_POINTERS* e) {
    faultAddress = e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION
        ? static_cast<u32>(e->ExceptionRecord->ExceptionInformation[1]) : e->ExceptionRecord->ExceptionCode;
    return EXCEPTION_EXECUTE_HANDLER;
}
// Devuelve el retorno observable (AL en las bool, nada en las void) o marca el fallo.
static u32 Run(const Case& c, bool original, bool& faulted) {
    faulted = false;
    faultAddress = 0;
    u8* const data = arena + c.data;
    u32* const out = reinterpret_cast<u32*>(arena + c.out);
    static const u32 vas[] = { 0x441C30, 0x441D00, 0x5B8CE0, 0x5B8D50 };
    const void* const entry = original ? Entry(vas[c.which]) : Hooked(vas[c.which]);
    __try {
        switch (c.which) {
        case kWrite: {
            if (!entry) return datBitStream::Write(arena, c.value, c.numBits);
            const u32 args[] = { c.value, static_cast<u32>(c.numBits) };
            return Invoke(entry, U(arena), 8, 2, args) & 0xFF;
        }
        case kRead: {
            if (!entry) return datBitStream::Read(arena, out, c.numBits);
            const u32 args[] = { U(out), static_cast<u32>(c.numBits) };
            return Invoke(entry, U(arena), 8, 2, args) & 0xFF;
        }
        case kExtract: {
            if (!entry) { datBitStream::ExtractBits(data, out, c.numBits, c.bitOffset); return 0; }
            const u32 args[] = { U(data), U(out), static_cast<u32>(c.numBits), static_cast<u32>(c.bitOffset) };
            Invoke(entry, 0, 0, 4, args);
            return 0;
        }
        default: {
            if (!entry) { datBitStream::CopyBitsIn(data, c.value, c.numBits, c.bitOffset); return 0; }
            const u32 args[] = { U(data), c.value, static_cast<u32>(c.numBits), static_cast<u32>(c.bitOffset) };
            Invoke(entry, 0, 0, 4, args);
            return 0;
        }
        }
    } __except (Filter(GetExceptionInformation())) { faulted = true; }
    return 0;
}

static u8 before_[page], afterOriginal[page];
static unsigned long long cases, faults;
static unsigned successes[2], failures[2];
// Compara sobre el contenido actual de la página.
static bool Same(const Case& c) {
    std::memcpy(before_, arena, page);
    bool fa, fb;
    const u32 ra = Run(c, true, fa);
    const u32 addressA = faultAddress;
    std::memcpy(afterOriginal, arena, page);
    std::memcpy(arena, before_, page);
    const u32 rb = Run(c, false, fb);
    const u32 addressB = faultAddress;
    ++cases;
    faults += fa;
    if (c.which <= kRead && !fa) ++(ra ? successes : failures)[c.which];
    return ra == rb && fa == fb && addressA == addressB && !std::memcmp(afterOriginal, arena, page) && !abiErrors;
}
static void Fill() {
    for (u32 i = 0; i < page; i += 4) { const u32 v = Random(); std::memcpy(arena + i, &v, 4); }
}
static void Put(u32 at, u32 v) { std::memcpy(arena + at, &v, 4); }
static u32 Value(u32 n) {
    switch (n) {
    case 0: return 0;
    case 1: return 0xFFFFFFFFu;
    case 2: return 0xAAAAAAAAu;
    case 3: return 0x55555555u;
    case 4: return 1;
    case 5: return 0x80000000u;
    default: return Random();
    }
}
// Objeto con datos, límites y contadores alrededor de cursor + numBits.
static void Object(u32 data, i32 bit, i32 numBits, int which) {
    const u32 cursor = Random() % 8 == 0 ? 0x7FFFFFFFu - Random() % 40 : Random() % 200;
    const u32 end = cursor + static_cast<u32>(numBits);
    const u32 flags = (Random() & ~1u) | (Random() % 4 == 0 ? 1u : 0u);
    const u32 limit = Random() % 3 == 0 ? end + Random() % 3 - 1 : Random() % 4 ? end + Random() % 100 : Random() % 260;
    const u32 other = Random() % 2 ? end + Random() % 5 - 2 : Random() % 300;
    Put(0, U(arena + data));
    Put(4, static_cast<u32>(bit) - cursor);  // el bit real es inicial + cursor, con vuelta
    Put(8, which == kRead && !(flags & 1) ? other : limit);
    Put(0xC, cursor);
    Put(0x10, which == kRead && !(flags & 1) ? limit : other);
    Put(0x14, Random() % 2 ? end + Random() % 5 - 2 : Random() % 300);
    Put(0x18, flags);
}
static bool Report(const Case& c, const char* kind) {
    std::printf("diferencia (%s) en funcion %d: valor %08X bits %d desplazamiento %d datos %X salida %X abi %u\n",
        kind, c.which, c.value, c.numBits, c.bitOffset, c.data, c.out, abiErrors);
    return false;
}

// Exhaustivo: anchos 1-32, desplazamientos 0-7, varios valores y posiciones, incluidos los finales de
// página (lectura y escritura fuera).
static bool Exhaustive(int which) {
    state = 0x9E3779B9u + which;
    for (i32 numBits = 1; numBits <= 32; ++numBits)
        for (i32 shift = 0; shift < 8; ++shift) {
            for (u32 v = 0; v < 70; ++v) {
                Fill();
                const i32 bit = shift + 8 * static_cast<i32>(Random() % 16);
                Case c = { which, Value(v), numBits, bit, 0x200, 0x80 };
                if (which <= kRead) Object(c.data, bit, numBits, which);
                if (!Same(c)) return Report(c, "exhaustivo");
            }
            // El búfer termina en la página sin acceso: desde 8 bytes antes hasta 1 después.
            for (i32 back = -1; back <= 8; ++back) {
                Fill();
                const i32 bit = shift + 8 * static_cast<i32>(Random() % 4);
                Case c = { which, Random(), numBits, bit, page - static_cast<u32>(back + (bit >> 3)), 0x80 };
                if (which <= kRead) Object(c.data, bit, numBits, which);
                if (!Same(c)) return Report(c, "borde");
            }
        }
    return true;
}
// Aleatorio, con anchos fuera de rango, desplazamientos negativos y salida solapada con el objeto o
// los datos.
static bool Fuzz(int which, u32 rounds) {
    for (u32 seed = 1; seed <= rounds; ++seed) {
        state = seed * 2654435761u + which | 1;
        Fill();
        const u32 kind = Random() % 16;
        const i32 numBits = kind == 0 ? static_cast<i32>(Random() % 100) - 40 : kind == 1 ? 0 : 1 + static_cast<i32>(Random() % 32);
        const i32 bit = static_cast<i32>(Random() % 600) - (Random() % 4 ? 0 : 300);
        const u32 data = Random() % 8 == 0 ? page - Random() % 90 : 0x200 + Random() % 64;
        static const u32 aliases[] = { 4, 8, 0xC, 0x10, 0x14, 0x18, 0x200, 0x204 };
        const u32 out = Random() % 4 ? 0x80 : Random() % 16 == 0 ? page - Random() % 8 : aliases[Random() % 8];
        Case c = { which, Random(), numBits, bit, data, out };
        if (which <= kRead) {
            // Una lectura negativa o enorme que pase el límite se sale de la página: fallo en ambos.
            Object(c.data, bit, numBits, which);
        }
        if (!Same(c)) return Report(c, "aleatorio");
    }
    return true;
}
static bool All(int which, u32 rounds) { return Exhaustive(which) && Fuzz(which, rounds); }

struct Mutation { int which; u32 at; u8 from, mask; };
static const Mutation mutations[] = {
    { kWrite, 0x08, 0x01, 3 },    // bandera de solo lectura
    { kWrite, 0x19, 0x7F, 2 },    // JG -> JGE en el límite
    { kWrite, 0x3B, 0x7E, 1 },    // bits escritos: JLE -> JG
    { kWrite, 0x41, 0x01, 1 },    // retorno
    { kRead, 0x08, 0x01, 3 },     // bandera
    { kRead, 0x0E, 0x08, 0x18 },  // límite de solo lectura
    { kRead, 0x22, 0x7F, 2 },     // JG -> JGE
    { kRead, 0x4D, 0x14, 4 },     // campo de bits leídos
    { kRead, 0x61, 0x00, 1 },     // valor al desbordar
    { kExtract, 0x12, 0x07, 1 },  // máscara del desplazamiento
    { kExtract, 0x24, 0x08, 1 },  // umbral de un byte
    { kExtract, 0x2B, 0xF7, 1 },  // número de vueltas
    { kExtract, 0x3B, 0x08, 1 },  // acumulación
    { kExtract, 0x59, 0xF8, 8 },  // redondeo a byte
    { kCopy, 0x13, 0x20, 1 },     // alineación del valor
    { kCopy, 0x35, 0x03, 1 },     // byte inicial
    { kCopy, 0x4F, 0x08, 1 },     // bits del primer byte
    { kCopy, 0x64, 0x7D, 2 },     // JGE -> JG
    { kCopy, 0x6D, 0x03, 7 },     // número de vueltas (de menos; de más solo escribe con máscara 0)
    { kCopy, 0x88, 0x08, 1 },     // avance del valor
};

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    FILE* file = nullptr;
    if (fopen_s(&file, argv[1], "rb") || !file) return 2;
    std::fseek(file, 0, SEEK_END);
    image.resize(std::ftell(file));
    std::fseek(file, 0, SEEK_SET);
    const bool read = std::fread(image.data(), 1, image.size(), file) == image.size();
    std::fclose(file);
    code = static_cast<u8*>(VirtualAlloc(nullptr, imageSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    u8* const region = static_cast<u8*>(VirtualAlloc(nullptr, 3 * page, MEM_RESERVE, PAGE_NOACCESS));
    arena = region ? static_cast<u8*>(VirtualAlloc(region + page, page, MEM_COMMIT, PAGE_READWRITE)) : nullptr;
    u32 total, inside;
    if (!read || !code || !arena || !Load() || !Relocations(total, inside) || inside) return 2;
    const u32 rounds = 300000;
    // Primero las hojas, que usan las otras dos.
    static const int order[] = { kCopy, kExtract, kWrite, kRead };
    if (argc > 2 && !std::strcmp(argv[2], "--mutate")) {
        const u32 count = sizeof mutations / sizeof mutations[0];
        u32 detected = 0;
        for (const auto& m : mutations) {
            Load();
            u8* const at = Entry(bodies[m.which].va) + m.at;
            if (*at != m.from) { std::printf("byte inesperado en %06X+%X: %02X\n", bodies[m.which].va, m.at, *at); return 1; }
            *at ^= m.mask;
            FlushInstructionCache(GetCurrentProcess(), at, 1);
            bool seen = false;
            for (u32 v = 0; v < 3000 && !seen; ++v) {
                state = v * 2654435761u | 1;
                Fill();
                const i32 numBits = 1 + static_cast<i32>(Random() % 32), bit = static_cast<i32>(Random() % 100);
                Case c = { m.which, Random(), numBits, bit, 0x200, 0x80 };
                if (m.which <= kRead) Object(c.data, bit, numBits, m.which);
                abiErrors = 0;
                seen = !Same(c);
            }
            if (seen) ++detected; else std::printf("no detectada %06X+%X\n", bodies[m.which].va, m.at);
        }
        std::printf("mutaciones detectadas: %u/%u\n", detected, count);
        return detected == count ? 0 : 1;
    }
    for (int which : order)
        if (!All(which, rounds)) return 1;
    for (unsigned n : successes) if (!n) { std::printf("rama sin cubrir\n"); return 1; }
    for (unsigned n : failures) if (!n) { std::printf("rama sin cubrir\n"); return 1; }
    if (!faults) { std::printf("sin casos de fallo de acceso\n"); return 1; }
    std::printf("4 funciones, %llu casos sin diferencias (%llu con fallo de acceso identico); "
        "reubicaciones dentro de los cuerpos: %u de %u\n", cases, faults, inside, total);
    return 0;
}
