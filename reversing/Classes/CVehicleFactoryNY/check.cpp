// Banco aislado de CVehicleFactoryNY: los cuerpos originales leídos del EXE (bloque 0x00443D30..0x00443FAF,
// reubicado) contra source/. Las llamadas externas son stubs que anotan argumentos y un resumen de la
// memoria, y la modifican para ver orden y relecturas. Con --mutate altera un byte de un original por vez
// y exige que se detecte. No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "game/Vehicles/CVehicleFactoryNY.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using reiv::game::CVehicleFactoryNY;

static constexpr u32 kSize = 0x4000;
alignas(16) static u8 arena[kSize];
static u8* const factory = arena + 0x100;
static u8* const vehicle = arena + 0x200;                                   // 0x1400 bytes
static u32* const globals = reinterpret_cast<u32*>(arena + 0x1800);         // 0x0108E010, 16 palabras
static u32* const one = reinterpret_cast<u32*>(arena + 0x1880);
static char* const bmx = reinterpret_cast<char*>(arena + 0x1890);
static u8* const flag = arena + 0x18A0;
static void** const modelTable = reinterpret_cast<void**>(arena + 0x1900);  // 8 entradas
static u8* const modelInfos = arena + 0x1A00;                               // 4 de 0x80
static u8* const matrices = arena + 0x1C00;                                 // 2 de 0x40
static u8* const text = arena + 0x1D00;                                     // nombre de la ranura 5
static u32* const outputs = reinterpret_cast<u32*>(arena + 0x1D40);
static void** const vehicleTables = reinterpret_cast<void**>(arena + 0x2000);  // 2 de 0x40 entradas
static void** const factoryTables = reinterpret_cast<void**>(arena + 0x2200);  // 2 de 8
static void** const allocators = reinterpret_cast<void**>(arena + 0x2240);     // 2 objetos de 1 palabra
static void** const allocatorTables = reinterpret_cast<void**>(arena + 0x2250);  // 2 de 4
static void** const tlsBlocks = reinterpret_cast<void**>(arena + 0x2280);       // 2 de 4
static void** const tlsTable = reinterpret_cast<void**>(arena + 0x22C0);

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 v) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(v)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const u8*>(p) + o, 4); return x; }
static void Put32(void* p, unsigned o, u32 x) { std::memcpy(static_cast<u8*>(p) + o, &x, 4); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

static std::vector<u32> trace;
static u32 hits[32];  // cobertura
static u32 MemoryHash() {
    u32 h = 2166136261u;
    for (u32 i = 0; i < kSize; i += 4) h = (h ^ G32(arena, i)) * 16777619u;
    return h;
}
static void Log(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0) {
    ++hits[id];
    trace.insert(trace.end(), { id, a, b, c, d, e, MemoryHash() });
}
static u32 VehicleKind() { const u32 r = Pick(10); return r < 8 ? r : (r == 8 ? 0xFFFFFFFFu : Random()); }
// Cambia campos durante las llamadas, siempre con punteros válidos.
static void Disturb() {
    if (!Pick(4)) vehicle[0xF6B] = static_cast<u8>(Random());
    if (!Pick(4)) vehicle[0x63] = static_cast<u8>(Random());
    if (!Pick(4)) Put32(vehicle, 0, U(vehicleTables + 0x40 * Pick(2)));
    if (!Pick(4)) Put32(vehicle, 0x20, U(matrices + 0x40 * Pick(2)));
    if (!Pick(4)) Put32(vehicle, 0x1354, VehicleKind());
    if (!Pick(4)) Put32(factory, 0, U(factoryTables + 8 * Pick(2)));
    if (!Pick(4)) *flag = static_cast<u8>(Pick(3));
    if (!Pick(4)) *one = Random();
    if (!Pick(4)) tlsTable[0] = tlsBlocks + 4 * Pick(2);
    if (!Pick(4)) globals[Pick(16)] = Random();
}

static void __fastcall Destruct973BE0(void* self) { Log(1, U(self)); Disturb(); }
static void* __fastcall Create973AF0(void* self, void*, u32 type, u32 createdBy) {
    Log(2, U(self), type, createdBy);
    Disturb();
    return Pick(6) ? vehicle : nullptr;
}
static u32 Flag() { return Pick(3) ? (Random() | 1) & 0xFF : 0; }
static u8 __cdecl Query462F90() { Log(3); Disturb(); return static_cast<u8>(Flag()); }
static u8 __fastcall Call443FB0(void* o, void*, void* v, u32 a, u32 b, u32 c) {
    Log(4, U(o), U(v), a, b, c);
    Disturb();
    return static_cast<u8>(Flag());
}
static float __fastcall Value833900(void* o) {
    Log(5, U(o));
    Disturb();
    // Cero de ambos signos, NaN silencioso, denormal y valores corrientes.
    static const u32 values[] = { 0, 0x80000000u, 0, 0x7FC00000u, 1, 0x3F800000u, 0xBF800000u, 0x7F800000u };
    float f;
    std::memcpy(&f, &values[Pick(8)], 4);
    return f;
}
static u8 __fastcall Call9E6BD0(void* v, void*, u32 a) { Log(6, U(v), a); Disturb(); return static_cast<u8>(Flag()); }
static u32 __fastcall Parse973990(void* self, void*, const char* name, u32* a, u32* b) {
    Log(7, U(self), U(name), U(a), U(b));
    Disturb();
    return Random();
}
#define VEHICLE(n) \
    static void __fastcall Set##n(void* v, void*, void* m, u32 a, u32 b) { Log(8 + n, U(v), U(m), a, b); Disturb(); } \
    static void __fastcall Model##n(void* v, void*, u32 m) { Log(10 + n, U(v), m); Disturb(); } \
    static void __fastcall Init##n(void* v) { Log(12 + n, U(v)); Disturb(); } \
    static void __fastcall Destroy##n(void* self, void*, void* v) { Log(14 + n, U(self), U(v)); Disturb(); } \
    static void __fastcall Free##n(void* allocator, void*, void* m) { Log(16 + n, U(allocator), U(m)); Disturb(); }
VEHICLE(0)
VEHICLE(1)

static reiv::game::CVehicleFactoryNYDependencies deps;
static void* const* Slots(void*) { return tlsTable; }
static u32 tlsAddress;

static constexpr u32 kFirst = 0x443D30, kLength = 0x443FB0 - 0x443D30;
static u8* code;
static u8* Entry(u32 va) { return code + (va - kFirst); }
static std::vector<u8> image;
static const IMAGE_NT_HEADERS32* Headers() {
    return reinterpret_cast<const IMAGE_NT_HEADERS32*>(image.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.data())->e_lfanew);
}
static const u8* Raw(u32 va) {
    const auto* nt = Headers();
    const auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) {
        const u32 start = nt->OptionalHeader.ImageBase + s->VirtualAddress;
        if (va >= start && va < start + s->SizeOfRawData) return image.data() + s->PointerToRawData + (va - start);
    }
    return nullptr;
}
static bool Call(u32 at, u32 target, const void* replacement) {
    u8* const p = Entry(at);
    if (*p != 0xE8 || at + 5 + G32(p, 1) != target) return false;
    Put32(p, 1, U(replacement) - U(p) - 5);
    return true;
}
struct Absolute { u32 address; const void* replacement; };
static bool Load(const char* path) {
    FILE* file = nullptr;
    if (fopen_s(&file, path, "rb")) return false;
    u8 block[65536];
    for (std::size_t n; (n = std::fread(block, 1, sizeof block, file)) != 0;) image.insert(image.end(), block, block + n);
    std::fclose(file);
    code = static_cast<u8*>(VirtualAlloc(nullptr, kLength, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code || !Raw(kFirst)) return false;
    std::memcpy(code, Raw(kFirst), kLength);

    // Cada dirección absoluta del bloque, según .reloc, debe tener sustituto (o apuntar dentro del bloque).
    const Absolute absolutes[] = {
        { 0xE9ED50, P(0x00E9ED50) }, { 0x15F73B0, modelTable }, { 0xE93650, one }, { 0x18A82FD, flag },
        { 0x18EDB70, deps.object018EDB70 }, { 0x11DC4B0, deps.object011DC4B0 }, { 0x108E010, globals },
        { 0xE93F30, bmx } };
    const auto* nt = Headers();
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    const u8* at = Raw(nt->OptionalHeader.ImageBase + directory.VirtualAddress);
    if (!at) return false;
    unsigned found = 0;
    for (const u8* const end = at + directory.Size; at < end && G32(at, 4); at += G32(at, 4))
        for (u32 i = 8; i < G32(at, 4); i += 2) {
            const u32 entry = at[i] | at[i + 1] << 8;
            if (entry >> 12 != IMAGE_REL_BASED_HIGHLOW) continue;
            const u32 va = nt->OptionalHeader.ImageBase + G32(at) + (entry & 0xFFF);
            if (va + 4 <= kFirst || va >= kFirst + kLength) continue;
            const u32 value = G32(Entry(va));
            ++found;
            if (value >= kFirst && value < kFirst + kLength) { Put32(Entry(va), 0, U(Entry(value))); continue; }
            bool known = false;
            for (const auto& a : absolutes)
                if (value == a.address) { Put32(Entry(va), 0, U(a.replacement)); known = true; }
            if (!known) { std::printf("direccion sin sustituto %08X en %08X\n", value, va); return false; }
        }
    if (found < 20) return false;
    // mov eax, fs:[0x2C]  ->  mov eax, [tlsAddress]; nop
    static const u8 tlsRead[] = { 0x64, 0xA1, 0x2C, 0, 0, 0 };
    u8* const tls = Entry(0x443D45);
    if (std::memcmp(tls, tlsRead, 6)) return false;
    tls[0] = 0xA1; Put32(tls, 1, U(&tlsAddress)); tls[5] = 0x90;
#define F(x) reinterpret_cast<const void*>(&x)
    return Call(0x443D39, 0x973BE0, F(Destruct973BE0)) && Call(0x443D84, 0x973AF0, F(Create973AF0))
        && Call(0x443E1E, 0x462F90, F(Query462F90)) && Call(0x443E71, 0x443FB0, F(Call443FB0))
        && Call(0x443E87, 0x443FB0, F(Call443FB0)) && Call(0x443E9D, 0x443FB0, F(Call443FB0))
        && Call(0x443EB3, 0x443FB0, F(Call443FB0)) && Call(0x443EC9, 0x443FB0, F(Call443FB0))
        && Call(0x443EDF, 0x443FB0, F(Call443FB0)) && Call(0x443EFF, 0x833900, F(Value833900))
        && Call(0x443F1A, 0x9E6BD0, F(Call9E6BD0)) && Call(0x443FA4, 0x973990, F(Parse973990));
#undef F
}

// Llama a una entrada thiscall con hasta cuatro argumentos; mide pila, registros conservados y x87.
static u32 popped, preserved;
static u32 Invoke(const void* target, u32 ecxValue, const u32* arguments, u32 count) {
    u32 result, before, after, b, s, d;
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
        mov ecx, ecxValue
        mov edi, 0x33333333
        call target
        mov result, eax
        mov b, ebx
        mov s, esi
        mov d, edi
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    popped = count * 4 - (before - after);
    preserved = (b == 0x11111111) && (s == 0x22222222) && (d == 0x33333333);
    return result;
}

static void* __fastcall OwnDestructor(void* self, void*, u32 flags) {
    return CVehicleFactoryNY::ScalarDeletingDestructor(self, flags, deps);
}
static void* __fastcall OwnCreate(void* self, void*, u32 model, u32 createdBy, void* matrix, u32 network) {
    return CVehicleFactoryNY::CreateVehicle(self, model, createdBy, matrix, network, deps);
}
static u32 __fastcall OwnSlot3(void*, void*, u32 unused) { return CVehicleFactoryNY::Slot3(unused, deps); }
static u32 __fastcall OwnSlot4(void*, void*, u32 index) { return CVehicleFactoryNY::Slot4(index, deps); }
static u32 __fastcall OwnSlot5(void* self, void*, const char* name, u32* a, u32* b) {
    return CVehicleFactoryNY::Slot5(self, name, a, b, deps);
}

struct Function { u32 va, count; const void* own; const char* name; };
static const Function functions[] = {
    { 0x443D30, 1, reinterpret_cast<const void*>(&OwnDestructor), "ScalarDeletingDestructor" },
    { 0x443D60, 4, reinterpret_cast<const void*>(&OwnCreate), "CreateVehicle" },
    { 0x443F50, 1, reinterpret_cast<const void*>(&OwnSlot3), "Slot3" },
    { 0x443F60, 1, reinterpret_cast<const void*>(&OwnSlot4), "Slot4" },
    { 0x443F70, 3, reinterpret_cast<const void*>(&OwnSlot5), "Slot5" },
};

// Prepara memoria y argumentos a partir de la semilla.
static void Setup(unsigned which, u32 seed, u32* arguments) {
    state = seed * 2654435761u + which + 1;
    if (!state) state = 1;
    for (unsigned i = 0; i < 8; ++i) Random();
    for (u32 i = 0; i < kSize; i += 4) Put32(arena, i, Random());
    for (unsigned t = 0; t < 2; ++t) {
        vehicleTables[0x40 * t + 1] = t ? static_cast<void*>(Set1) : static_cast<void*>(Set0);
        vehicleTables[0x40 * t + 0x0E] = t ? static_cast<void*>(Model1) : static_cast<void*>(Model0);
        vehicleTables[0x40 * t + 0x36] = t ? static_cast<void*>(Init1) : static_cast<void*>(Init0);
        factoryTables[8 * t + 2] = t ? static_cast<void*>(Destroy1) : static_cast<void*>(Destroy0);
        allocatorTables[4 * t + 3] = t ? static_cast<void*>(Free1) : static_cast<void*>(Free0);
        allocators[t] = allocatorTables + 4 * t;
        tlsBlocks[4 * t + 2] = allocators + t;
    }
    tlsTable[0] = tlsBlocks + 4 * Pick(2);
    Put32(factory, 0, U(factoryTables + 8 * Pick(2)));
    Put32(vehicle, 0, U(vehicleTables + 0x40 * Pick(2)));
    Put32(vehicle, 0x20, U(matrices + 0x40 * Pick(2)));
    Put32(vehicle, 0x1354, VehicleKind());
    for (unsigned i = 0; i < 8; ++i) modelTable[i] = Pick(6) ? modelInfos + 0x80 * Pick(4) : nullptr;
    *flag = static_cast<u8>(Pick(3));
    std::memcpy(bmx, "bmx", 4);

    static const char* const names[] = { "bmx", "bm", "bmxx", "BMX", "b", "", "car", "bike", "amx" };
    const char* const chosen = names[Pick(9)];
    std::memcpy(text, chosen, std::strlen(chosen) + 1);

    switch (which) {
    case 0: arguments[0] = Random(); break;
    case 1:
        arguments[0] = Pick(8);
        arguments[1] = Pick(3) ? Pick(5) : (Pick(2) ? 2 : Random());
        arguments[2] = Pick(2) ? 0 : U(matrices + 0x40 * Pick(2));
        arguments[3] = Pick(4) ? Random() : Random() & 0xFFFFFF00u;
        break;
    case 2: arguments[0] = Random(); break;
    case 3: arguments[0] = Pick(16); break;
    default:
        arguments[0] = U(text);
        arguments[1] = U(Pick(8) ? outputs + Pick(4) : reinterpret_cast<u32*>(text));
        arguments[2] = U(Pick(4) ? outputs + Pick(4) : static_cast<u32*>(P(arguments[1])));
        break;
    }
}

#ifdef VEHICLEFACTORY_HOOKED
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
#include "../../../source/hooks/ReplacementsBatch1.h"
// Las dependencias de los hooks resuelven hacia los sustitutos y globales de este banco.
static void* BankMap(std::uint32_t va) {
    const auto code = [](auto* f) { return reinterpret_cast<void*>(f); };
    switch (va) {
    case 0x973BE0: return code(&Destruct973BE0);
    case 0x973AF0: return code(&Create973AF0);
    case 0x462F90: return code(&Query462F90);
    case 0x443FB0: return code(&Call443FB0);
    case 0x833900: return code(&Value833900);
    case 0x9E6BD0: return code(&Call9E6BD0);
    case 0x973990: return code(&Parse973990);
    case 0x108E010: return globals;
    case 0x15F73B0: return modelTable;
    case 0xE93650: return one;
    case 0xE93F30: return bmx;
    case 0x18A82FD: return flag;
    case 0x11DC4B0: return deps.object011DC4B0;
    case 0x18EDB70: return deps.object018EDB70;
    default: return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
    }
}
#endif
struct Observation { u32 result, popped, preserved, x87Tags, x87Top; std::vector<u32> trace; std::vector<u8> memory; };
static Observation Run(unsigned which, u32 seed, bool original) {
    u32 arguments[4] = {};
    Setup(which, seed, arguments);
    trace.clear();
    const Function& f = functions[which];
    __declspec(align(4)) u32 environment[7];
    __asm fninit
    Observation o;
    const void* entry = original ? static_cast<const void*>(Entry(f.va)) : f.own;
#ifdef VEHICLEFACTORY_HOOKED
    reiv::hooks::ThreadSlotsBinding = Slots;
    if (!original) entry = reiv::hooks::HookedByVa(f.va);
    __asm fninit
#endif
    o.result = Invoke(entry, U(factory), arguments, f.count);
    __asm fnstenv environment
    o.popped = popped;
    o.preserved = preserved;
    o.x87Tags = environment[2] & 0xFFFF;
    o.x87Top = environment[1] >> 11 & 7;
    o.trace = trace;
    o.memory.assign(arena, arena + kSize);
    return o;
}
static bool Same(const Observation& a, const Observation& b) {
    return a.result == b.result && a.popped == b.popped && a.preserved == b.preserved && a.x87Tags == b.x87Tags &&
           a.x87Top == b.x87Top && a.trace == b.trace && a.memory == b.memory;
}
static void Pair(unsigned which, u32 seed, bool* same) {
    const Observation a = Run(which, seed, true);
    const Observation b = Run(which, seed, false);
    *same = Same(a, b) && a.preserved == 1 && b.preserved == 1;
}
static bool Guarded(unsigned which, u32 seed, bool* same) {
    __try {
        Pair(which, seed, same);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
// Primera semilla que difiere, o `count` si ninguna.
static u32 Compare(unsigned which, u32 count) {
    for (u32 seed = 0; seed < count; ++seed) {
        bool same = false;
        if (!Guarded(which, seed, &same) || !same) return seed;
    }
    return count;
}

struct Mutation { unsigned function; u32 va; u8 from, to; };
static const Mutation mutations[] = {
    { 0, 0x443D42, 0x01, 0x02 },  // bit de flags que libera
    { 0, 0x443D54, 0x0C, 0x08 },  // ranura del asignador
    { 1, 0x443D7E, 0x6C, 0x68 },  // campo del modelo
    { 1, 0x443D9F, 0x20, 0x10 },  // bit de +0xF6B
    { 1, 0x443DCA, 0x04, 0x0C },  // desplazamiento en la matriz
    { 1, 0x443DAD, 0x04, 0x38 },  // ranura virtual con matriz
    { 1, 0x443E31, 0x02, 0x03 },  // createdBy que marca flags
    { 1, 0x443E44, 0x08, 0x09 },  // flags
    { 1, 0x443E4B, 0x0A, 0x0B },  // flags con el global
    { 1, 0x443E54, 0x05, 0x04 },  // límite del switch
    { 1, 0x443EEA, 0x02, 0x01 },  // createdBy que no destruye
    { 1, 0x443EF2, 0x08, 0x04 },  // ranura de destrucción (índice 1: sin entrada en la tabla)
    { 1, 0x443F11, 0x15, 0x10 },  // salto si el valor no es cero
    { 1, 0x443F25, 0x63, 0x62 },  // byte que se pone a cero
    { 2, 0x443F51, 0, 0 },  // dirección del global: se le suma 4
    { 3, 0x443F66, 0x85, 0x45 },  // escala del índice
    { 4, 0x443F81, 0x04, 0x03 },  // bytes comparados
    { 4, 0x443F95, 0x06, 0x07 },  // primer valor escrito
    { 4, 0x443F9B, 0x01, 0x02 },  // segundo valor escrito
};
static unsigned Mutate() {
    unsigned detected = 0, total = 0;
    for (const auto& m : mutations) {
        u8* const at = Entry(m.va);
        const u8 saved = *at;
        if (m.function == 2) *at = static_cast<u8>(saved + 4);  // lee la segunda palabra
        else {
            if (saved != m.from) { std::printf("mutacion mal situada en %08X (%02X)\n", m.va, saved); return 0; }
            *at = m.to;
        }
        FlushInstructionCache(GetCurrentProcess(), at, 1);
        ++total;
        if (Compare(m.function, 20000) < 20000) ++detected;
        else std::printf("sin detectar: %08X\n", m.va);
        *at = saved;
        FlushInstructionCache(GetCurrentProcess(), at, 1);
    }
    std::printf("mutaciones: %u/%u detectadas\n", detected, total);
    return detected == total ? 1u : 0u;
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    deps.memory.context = nullptr;
    deps.memory.threadSlots = Slots;
    deps.vtable00E9ED50 = 0x00E9ED50;
    deps.global0108E010 = globals;
    deps.modelInfos015F73B0 = modelTable;
    deps.constant00E93650 = one;
    deps.constant00E93F30 = bmx;
    deps.global018A82FD = flag;
    deps.object011DC4B0 = arena + 0x2300;
    deps.object018EDB70 = arena + 0x2340;
    deps.destruct00973BE0 = Destruct973BE0;
    deps.create00973AF0 = Create973AF0;
    deps.query00462F90 = Query462F90;
    deps.call00443FB0 = Call443FB0;
    deps.value00833900 = Value833900;
    deps.call009E6BD0 = Call9E6BD0;
    deps.parse00973990 = Parse973990;
    tlsAddress = U(tlsTable);
    if (!Load(argv[1])) { std::printf("no se pudo preparar el EXE\n"); return 3; }
    FlushInstructionCache(GetCurrentProcess(), code, kLength);
    if (argc > 2) return Mutate() ? 0 : 1;

    constexpr u32 kSeeds = 100000;
    for (unsigned i = 0; i < 5; ++i) {
        const u32 seed = Compare(i, kSeeds);
        if (seed != kSeeds) { std::printf("DIFERENCIA en %s, semilla %u\n", functions[i].name, seed); return 1; }
    }
    // Cada stub debe haberse alcanzado.
    for (unsigned id = 1; id <= 17; ++id)
        if (!hits[id]) { std::printf("stub %u sin cobertura\n", id); return 4; }
    std::printf("5 funciones, %u semillas cada una sin diferencias\n", kSeeds);
    return 0;
}
