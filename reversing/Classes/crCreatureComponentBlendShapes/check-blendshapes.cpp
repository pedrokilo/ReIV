// Banco aislado de rage::crCreatureComponentBlendShapes: 20 cuerpos originales contra la clase C++
// sobre la misma memoria sintética. Compara EAX, bytes desapilados, traza de llamadas y 64 KB.
// Los locales del llamante que reciben las externas se comparan por contenido. EAX no se compara
// donde la original no lo calcula: Slot4..Slot7 con field_10 == 0 e Initialize con la tabla vacía
// (dirección de un local). Con --mutate altera un byte de cada original y exige ver la diferencia.
// No ejecuta el juego.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "blendshapes-fixture.h"
#include "rage/base/src/creature/crCreatureComponentBlendShapes.h"

using u32 = std::uint32_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;
namespace types = reiv::rage::crCreatureComponentBlendShapesTypes;
using Class = types::crCreatureComponentBlendShapes;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* const source = arena + 0x1100;                                  // origen de copia
static unsigned char* Entries() { return arena + 0x2000; }                            // entradas (con margen antes)
static unsigned char* SourceEntries() { return arena + 0x2800; }
static unsigned char* Model(unsigned i) { return arena + 0x3000 + i * 0x400; }        // 2 modelos
static unsigned char* Block(unsigned i) { return arena + 0x4000 + i * 0x400; }        // reservas
static unsigned char* const frame = arena + 0x8000;
static unsigned char* Dof(unsigned i) { return arena + 0x8100 + i * 0x20; }           // 16 dofs
static unsigned char* const tables = arena + 0x9000;
static unsigned char* const resource = arena + 0x9800;
static unsigned char* const vtableSelf = tables + 0x100;
static unsigned char* const vtableBase = tables + 0x140;

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 x) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static u16 G16(const void* p, unsigned o = 0) { u16 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 2); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W16(void* p, unsigned o, u32 x) { const u16 v = static_cast<u16>(x); std::memcpy(static_cast<unsigned char*>(p) + o, &v, 2); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }
// Ceros, signos, NaN silencioso y señalizador, infinitos, denormales y valores cercanos al umbral.
static u32 Value() {
    static const u32 values[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0x3F800001, 0x3F810000,
        0x3C23D70A, 0x40000000, 0x7FC00000, 0x7FA00001, 0xFFA00002, 0x7F800000, 0xFF800000, 1, 0x80000001, 0x42C80000, 0x42C90000 };
    return Pick(4) ? values[Pick(sizeof values / sizeof *values)] : Random();
}

static std::vector<u32> trace;
static unsigned blocks;
static bool allocationsMayFail;

static void Record(u32 tag, std::initializer_list<u32> values) {
    trace.push_back(tag);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x30; o += 4) trace.push_back(G32(self, o));
}
// Una llamada puede cambiar el objeto o sus datos: se ve qué se relee y qué no.
static void Disturb() {
    if (Pick(3)) return;
    switch (Pick(6)) {
    case 0: W(self, 0x14, U(Model(Pick(2)))); break;
    case 1: W(self, 0x1C, Pick(3)); break;
    case 2: W(self, 0x20, Value()); break;
    case 3: W(Entries(), Pick(12) * 0x14 + 4 + 4 * Pick(4), Value()); break;
    case 4: W(self, 0x18, Random()); break;
    default: W16(Model(Pick(2)), 8, Pick(4)); break;
    }
}

static u32 __fastcall Slot1Stub(void* object, void*, u32 argument) {
    Record(0x101, { U(object), argument });
    W(object, 8, argument);
    return Random();
}
static void* __fastcall AllocateStub(void* allocator, void*, u32 size, u32 alignment, u32 extra) {
    Record(0x102, { U(allocator), size, alignment, extra });
    // Solo puede fallar la reserva del objeto: sin entradas la original no admite el fallo.
    if (allocationsMayFail && !blocks && !Pick(5)) return nullptr;
    return Block(blocks++);
}
static u32 __fastcall FreeStub(void* allocator, void*, void* memory) {
    Record(0x103, { U(allocator), U(memory) });
    return Random();
}
// Métodos del frame que usa Slot6: crear dof y descartarlo.
static unsigned dofs;
static void* __fastcall NewDofStub(void* object, void*, u32 argument) {
    Record(0x104, { U(object), argument });
    if (!Pick(4)) W16(self, 0x10, Pick(9));
    return Dof(dofs++ % 16);
}
static void __fastcall DropDofStub(void* object, void*, void* dof) { Record(0x105, { U(object), U(dof) }); }

static u32 __fastcall Ext43B4C0(void* map, void*, const void* address) {
    Record(0x43B4C0, { U(map), U(address) });
    return Pick(3) ? Pick(4) : 0xFFFFFFFFu;
}
static u32 __fastcall Ext43B540(void* object, void*, u32 value) {
    Record(0x43B540, { U(object), value });
    return Random();
}
static void __stdcall Ext635C50(u32 a, u32 b) { Record(0x635C50, { a, b }); Disturb(); }
static void __stdcall Ext635B80(u32 a, u32 b) { Record(0x635B80, { a, b }); Disturb(); }
static void __cdecl Ext6461B0(void* object, float value) {
    u32 bits; std::memcpy(&bits, &value, 4);
    Record(0x6461B0, { U(object), bits });
    Disturb();
}
static void __cdecl Ext659830(void* mesh) { Record(0x659830, { U(mesh) }); Disturb(); }
static void __cdecl Ext6597B0(void* mesh) { Record(0x6597B0, { U(mesh) }); Disturb(); }
static void __cdecl Ext6597F0(void* mesh) { Record(0x6597F0, { U(mesh) }); Disturb(); }
static void __cdecl Ext659880(void* mesh) { Record(0x659880, { U(mesh) }); Disturb(); }
static void __cdecl Ext44EF60(types::BucketIterator* it) {
    Record(0x44EF60, { it->bucket, U(it->node), U(it->map) });
    const u16 count = G16(it->map, 4);
    for (it->bucket = 0; it->bucket < count; ++it->bucket) {
        const u32 node = G32(P(G32(it->map)), it->bucket * 4);
        if (node) { it->node = P(node); break; }
    }
}
static void* __cdecl Ext58D7C0(void* object, u16 id, u32 type) {
    Record(0x58D7C0, { U(object), id, type });
    if (!Pick(5)) W16(self, 0x10, Pick(9));
    return Pick(4) ? Dof(Pick(16)) : nullptr;
}
static bool __cdecl Ext58D6C0(void* object, void* dof) {
    Record(0x58D6C0, { U(object), U(dof), G32(dof, 4) });
    if (!Pick(4)) W16(self, 0x10, Pick(9));
    return Pick(2) != 0;
}
static u32 __cdecl Ext58E020(void* object) { Record(0x58E020, { U(object) }); return Random(); }

// Adaptadores de los registros de las originales (solo en el banco).
static __declspec(naked) void Thunk6461B0() {
    __asm {
        push dword ptr [esp + 4]
        push esi
        call Ext6461B0
        add esp, 8
        ret 4
    }
}
#define EDI_THUNK(va) static __declspec(naked) void Thunk##va() { __asm { push edi } __asm { call Ext##va } __asm { add esp, 4 } __asm { ret } }
EDI_THUNK(659830)
EDI_THUNK(6597B0)
EDI_THUNK(6597F0)
EDI_THUNK(659880)
static __declspec(naked) void Thunk44EF60() {
    __asm {
        push eax
        push eax
        call Ext44EF60
        add esp, 4
        pop eax
        ret
    }
}
static __declspec(naked) void Thunk58D7C0() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call Ext58D7C0
        add esp, 12
        ret 4
    }
}
static __declspec(naked) void Thunk58D6C0() {
    __asm {
        push dword ptr [esp + 4]
        push edi
        call Ext58D6C0
        add esp, 8
        ret 4
    }
}
static __declspec(naked) void Thunk58E020() {
    __asm {
        push edx
        call Ext58E020
        add esp, 4
        ret
    }
}

static unsigned char tlsBlock[16];
static void* slots[4];
static void* const* BankSlots(void*) { return slots; }
static u32 constantOne = 0x3F800000, constantSign = 0x80000000, constantThreshold = 0x3C23D70A;

// Registro con el que la original recibe un argumento.
enum Kind { ThisCall, Cdecl, EsiThis, EaxThis, EdiThis, EsiThisEcx, EaxCount, EdiArray };
struct Case { u32 va; const char* name; const u8* bytes; unsigned size, arguments; Kind kind; unsigned mutationAt; u8 mutationXor; };
#define BODY(va) blendshapes_fixture::B##va, sizeof blendshapes_fixture::B##va
static const Case cases[] = {
    { 0x59AB10, "DefaultConstruct", BODY(59AB10), 0, EsiThis, 0x0A, 0x01 },
    { 0x59ABC0, "ScalarDeletingDestructor", BODY(59ABC0), 1, ThisCall, 0x34, 0x02 },
    { 0x59AC20, "Construct", BODY(59AC20), 3, ThisCall, 0x0D, 0x01 },
    { 0x59ACF0, "ResourceConstruct", BODY(59ACF0), 1, EaxThis, 0x23, 0x04 },
    { 0x59ADA0, "Create", BODY(59ADA0), 0, Cdecl, 0x15, 0x01 },
    { 0x59ADD0, "PlacementConstruct", BODY(59ADD0), 2, Cdecl, 0x0B, 0x04 },
    { 0x59ADF0, "Clone", BODY(59ADF0), 0, ThisCall, 0x18, 0x01 },
    { 0x59AE20, "CopyConstruct", BODY(59AE20), 1, EsiThis, 0x0D, 0x0C },
    { 0x59AEC0, "Slot10", BODY(59AEC0), 0, ThisCall, 0x01, 0x01 },
    { 0x59AED0, "Initialize", BODY(59AED0), 2, EsiThisEcx, 0x152, 0x01 },
    { 0x59B030, "Release", BODY(59B030), 0, ThisCall, 0x15, 0x04 },
    { 0x59B080, "Slot3", BODY(59B080), 1, ThisCall, 0x1E, 0x01 },
    { 0x59B3A0, "Slot4", BODY(59B3A0), 2, ThisCall, 0x2C, 0x10 },
    { 0x59B3F0, "Slot5", BODY(59B3F0), 2, ThisCall, 0x2F, 0x01 },
    { 0x59B440, "Slot6", BODY(59B440), 2, ThisCall, 0x3C, 0x01 },
    { 0x59B4D0, "Slot7", BODY(59B4D0), 2, ThisCall, 0x2E, 0x01 },
    { 0x59B520, "Slot8", BODY(59B520), 0, ThisCall, 0x16, 0x04 },
    { 0x59B550, "AllocateEntries", BODY(59B550), 0, EaxCount, 0x16, 0x01 },
    { 0x59B5B0, "CopyEntries", BODY(59B5B0), 1, EdiArray, 0x63, 0x04 },
    { 0x59B970, "BaseResourceConstruct", BODY(59B970), 0, EdiThis, 0x16, 0x04 },
};
static const unsigned count = sizeof cases / sizeof *cases;

static unsigned char* code;
static unsigned char* Entry(unsigned index) { return code + 0x400 * index; }
static bool Load() {
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x400 * count, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x400 * count);
    const struct { u32 va; const void* target; } externals[] = {
        { 0x43B4C0, reinterpret_cast<void*>(&Ext43B4C0) }, { 0x43B540, reinterpret_cast<void*>(&Ext43B540) },
        { 0x635C50, reinterpret_cast<void*>(&Ext635C50) }, { 0x635B80, reinterpret_cast<void*>(&Ext635B80) },
        { 0x6461B0, Thunk6461B0 }, { 0x659830, Thunk659830 }, { 0x6597B0, Thunk6597B0 }, { 0x6597F0, Thunk6597F0 },
        { 0x659880, Thunk659880 }, { 0x44EF60, Thunk44EF60 }, { 0x58D7C0, Thunk58D7C0 }, { 0x58D6C0, Thunk58D6C0 },
        { 0x58E020, Thunk58E020 } };
    unsigned calls = 0, internals = 0, tls = 0, constants = 0, vtables = 0;
    for (unsigned n = 0; n < count; ++n) {
        const Case& c = cases[n];
        unsigned char* const body = Entry(n);
        std::memcpy(body, c.bytes, c.size);
        for (unsigned i = 0; i + 4 <= c.size; ++i) {
            const u32 word = G32(c.bytes, i);
            if (i + 5 <= c.size && (c.bytes[i] == 0xE8 || c.bytes[i] == 0xE9)) {
                const u32 target = c.va + i + 5 + G32(c.bytes, i + 1);
                for (const auto& e : externals)
                    if (e.va == target) { W(body, i + 1, U(e.target) - U(body + i) - 5); ++calls; }
                for (unsigned m = 0; m < count; ++m)
                    if (cases[m].va == target) { W(body, i + 1, U(Entry(m)) - U(body + i) - 5); ++internals; }
            }
            if (word == 0xEB951C) { W(body, i, U(vtableSelf)); ++vtables; }
            if (word == 0xEB94EC) { W(body, i, U(vtableBase)); ++vtables; }
            if (word == 0xE93650) { W(body, i, U(&constantOne)); ++constants; }
            if (word == 0xEBDED0) { W(body, i, U(&constantSign)); ++constants; }
            if (word == 0xE6CA78) { W(body, i, U(&constantThreshold)); ++constants; }
            // mov reg, fs:[0x2C]  ->  mov reg, &tabla de ranuras sintética.
            if (c.bytes[i] == 0x64 && c.bytes[i + 1] == 0xA1 && G32(c.bytes, i + 2) == 0x2C) {
                body[i] = 0xB8; W(body, i + 1, U(slots)); body[i + 5] = 0x90; ++tls;
            } else if (i + 7 <= c.size && c.bytes[i] == 0x64 && c.bytes[i + 1] == 0x8B && (c.bytes[i + 2] & 0xC7) == 0x05
                       && G32(c.bytes, i + 3) == 0x2C) {
                body[i] = static_cast<u8>(0xB8 + ((c.bytes[i + 2] >> 3) & 7)); W(body, i + 1, U(slots));
                body[i + 5] = body[i + 6] = 0x90; ++tls;
            }
        }
    }
    if (calls != 28 || internals != 9 || tls != 13 || constants != 6 || vtables != 8) {
        std::printf("parches calls=%u internals=%u tls=%u constants=%u vtables=%u\n", calls, internals, tls, constants, vtables);
        return false;
    }
    return true;
}

static void Setup(const Case& c, u32 seed, u32* a) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    void** const allocatorTable = reinterpret_cast<void**>(tables);
    allocatorTable[2] = reinterpret_cast<void*>(&AllocateStub);
    allocatorTable[3] = reinterpret_cast<void*>(&FreeStub);
    reinterpret_cast<void**>(vtableSelf)[1] = reinterpret_cast<void*>(&Slot1Stub);
    void** const frameTable = reinterpret_cast<void**>(tables + 0x200);
    frameTable[1] = reinterpret_cast<void*>(&NewDofStub);
    frameTable[2] = reinterpret_cast<void*>(&DropDofStub);
    W(frame, 0, U(frameTable));
    slots[0] = tlsBlock;
    W(tlsBlock, 4, Pick(4) ? U(resource) : 0);
    W(tlsBlock, 8, U(tables + 0x300));
    W(tables + 0x300, 0, U(allocatorTable));

    // Entradas ordenadas por id (ids pequeños para que la búsqueda acierte y falle).
    for (unsigned at = 0; at < 2; ++at) {
        unsigned char* const entries = at ? SourceEntries() : Entries();
        u32 id = Pick(3);
        for (unsigned i = 0; i < 12; ++i, id += Pick(3)) {
            W16(entries, i * 0x14, id);
            for (unsigned o = 4; o <= 0x10; o += 4) W(entries, i * 0x14 + o, Value());
        }
        for (int i = 1; i <= 2; ++i)
            for (unsigned o = 4; o <= 0x10; o += 4) W(entries - i * 0x14, o, Value());
    }
    // Modelos: +4 punteros a mallas, +8 cuenta, +0xC tabla de cubetas, +0x12 capacidad.
    for (unsigned m = 0; m < 2; ++m) {
        unsigned char* const model = Model(m);
        W(model, 4, U(model + 0x40));
        W16(model, 8, Pick(4));
        for (unsigned i = 0; i < 8; ++i) W(model + 0x40, i * 4, U(arena + 0xA000 + i * 0x10));
        const u32 buckets = Pick(5);
        W(model, 0x0C, U(model + 0x80));
        W16(model, 0x10, buckets);
        W16(model, 0x12, c.va == 0x59AED0 || c.va == 0x59AC20 ? (Pick(6) ? 12 : 0) : Pick(9));
        unsigned node = 0;
        for (unsigned b = 0; b < 8; ++b) {
            const unsigned length = Pick(3);
            u32 next = 0;
            for (unsigned k = 0; k < length; ++k) {
                unsigned char* const at = model + 0x100 + node++ * 0x10;
                W16(at, 0, Pick(20));
                W(at, 4, U(arena + 0xB000 + Pick(8) * 0x10));
                W(at, 8, next);
                next = U(at);
            }
            W(model + 0x80, b * 4, next);
        }
        // Sin capacidad no hay memoria para insertar: la tabla queda vacía.
        if (!G16(model, 0x12) && (c.va == 0x59AED0 || c.va == 0x59AC20)) W16(model, 0x10, 0);
    }
    W(self, 0, U(vtableSelf));
    W(self, 0x0C, U(Entries()));
    W16(self, 0x10, Pick(9));
    W16(self, 0x12, Pick(3) ? Pick(12) : 0);
    if ((c.va == 0x59ABC0 || c.va == 0x59B030 || c.va == 0x59ACF0) && !Pick(3)) W(self, 0x0C, 0);
    W(self, 0x14, U(Model(0)));
    W(self, 0x1C, Pick(3));
    W(self, 0x20, Value());
    W(self, 0x24, Pick(4));
    W(self, 0x28, Pick(4));
    // Campos que Relocate anula o reubica.
    if (c.va == 0x59AB10 || c.va == 0x59AC20 || c.va == 0x59ACF0) {
        W(self, 0x14, Pick(3) ? Random() : 0);
        W(self, 0x18, Pick(3) ? Random() : 0);
    }
    if (c.va == 0x59B970) W(self, 8, Pick(3) ? Random() : 0);

    std::memcpy(source, self, 0x30);
    W(source, 0x20, Value());
    W(source, 0x0C, U(SourceEntries()));
    W16(source, 0x10, Pick(9));

    for (unsigned i = 0; i < 3; ++i) a[i] = Random();
    if (c.va >= 0x59B3A0 && c.va <= 0x59B4D0) a[0] = U(frame);
    if (c.va == 0x59AC20) a[2] = U(Model(0));
    if (c.va == 0x59AED0) { a[1] = U(Model(0)); }
    if (c.va == 0x59ACF0) a[0] = U(resource);
    if (c.va == 0x59ADD0) { a[0] = U(resource); a[1] = Pick(5) ? U(self) : 0; }
    if (c.va == 0x59AE20) a[0] = U(source);
    // CopyEntries: this + 0xC contra el mismo miembro del origen, a veces con igual cuenta.
    if (c.va == 0x59B5B0) {
        a[0] = U(source + 0x0C);
        if (!Pick(3)) W16(source, 0x10, G16(self, 0x10));
    }
    if (c.va == 0x59B550) a[0] = Pick(10) ? Pick(12) : 0u - Pick(2);
    blocks = 0;
    dofs = 0;
    allocationsMayFail = c.va == 0x59ADA0 || c.va == 0x59ADF0;
}

static types::BlendShapesDependencies Deps() {
    return { nullptr, BankSlots, U(vtableSelf), U(vtableBase), 0x1089FAC,
             Ext43B4C0, Ext43B540, Ext635C50, Ext635B80, Ext6461B0, Ext659830, Ext6597B0, Ext6597F0, Ext659880,
             Ext44EF60, Ext58D7C0, Ext58D6C0, Ext58E020 };
}
static u32 Ours(u32 va, const u32* a) {
    const auto deps = Deps();
    switch (va) {
    case 0x59AB10: Class::DefaultConstruct(self, deps); return U(self);
    case 0x59ABC0: return U(Class::ScalarDeletingDestructor(self, a[0], deps));
    case 0x59AC20: return U(Class::Construct(self, a[0], a[1], P(a[2]), deps));
    case 0x59ACF0: return U(Class::ResourceConstruct(self, P(a[0]), deps));
    case 0x59ADA0: return U(Class::Create(deps));
    case 0x59ADD0: return U(Class::PlacementConstruct(P(a[0]), P(a[1]), deps));
    case 0x59ADF0: return U(Class::Clone(self, deps));
    case 0x59AE20: return U(Class::CopyConstruct(self, P(a[0]), deps));
    case 0x59AEC0: return Class::Slot10(deps);
    case 0x59AED0: return Class::Initialize(self, U(frame), a[0], P(a[1]), deps);
    case 0x59B030: return Class::Release(self, deps);
    case 0x59B080: return Class::Slot3(self, deps);
    case 0x59B3A0: return Class::Slot4(self, P(a[0]), deps);
    case 0x59B3F0: return Class::Slot5(self, P(a[0]), deps);
    case 0x59B440: return Class::Slot6(self, P(a[0]), deps);
    case 0x59B4D0: return Class::Slot7(self, P(a[0]), deps);
    case 0x59B520: return Class::Slot8(self);
    case 0x59B550: return U(Class::AllocateEntries(a[0], deps));
    case 0x59B5B0: return Class::CopyEntries(self + 0x0C, P(a[0]), deps);
    default: return U(Class::BaseResourceConstruct(self, deps));
    }
}

// Llama a la original con sus registros; devuelve EAX y el desplazamiento de ESP.
static u32 registerEax, registerEcx, registerEsi, registerEdi;
static u32 Invoke(void* entry, unsigned count, const u32* a, u32* stack) {
    static u32 target, result, before, after;
    target = U(entry);
    __asm {
        push ebx
        push ebp
        push esi
        push edi
        mov before, esp
        mov ecx, count
        mov ebx, a
    next:
        test ecx, ecx
        jz ready
        dec ecx
        push dword ptr [ebx + ecx*4]
        jmp next
    ready:
        mov eax, registerEax
        mov ecx, registerEcx
        mov esi, registerEsi
        mov edi, registerEdi
        call target
        mov result, eax
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebp
        pop ebx
    }
    *stack = after - before;
    return result;
}

#ifdef BLENDSHAPES_HOOKED
#include "../../../source/hooks/ReplacementsBatch6.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x6461B0) return Thunk6461B0;
    if (va == 0x659830) return Thunk659830;
    if (va == 0x6597B0) return Thunk6597B0;
    if (va == 0x6597F0) return Thunk6597F0;
    if (va == 0x659880) return Thunk659880;
    if (va == 0x44EF60) return Thunk44EF60;
    if (va == 0x58D7C0) return Thunk58D7C0;
    if (va == 0x58D6C0) return Thunk58D6C0;
    if (va == 0x58E020) return Thunk58E020;
    if (va == 0xEB951C) return vtableSelf;
    if (va == 0xEB94EC) return vtableBase;
    if (va == 0x43B4C0) return reinterpret_cast<void*>(&Ext43B4C0);
    if (va == 0x43B540) return reinterpret_cast<void*>(&Ext43B540);
    if (va == 0x635C50) return reinterpret_cast<void*>(&Ext635C50);
    if (va == 0x635B80) return reinterpret_cast<void*>(&Ext635B80);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
struct Outcome {
    u32 result;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
};
static unsigned badStack;
static Outcome Run(unsigned index, u32 seed, bool original) {
    const Case& c = cases[index];
    u32 a[3];
    Setup(c, seed, a);
    const bool noResult = (c.va >= 0x59B3A0 && c.va <= 0x59B4D0 && G16(self, 0x10) == 0)
        || (c.va == 0x59AED0 && [] {
            for (unsigned b = 0; b < G16(Model(0), 0x10); ++b) if (G32(Model(0), 0x80 + b * 4)) return false;
            return true; }());
    trace.clear();
    Outcome out;
    void* entry = original ? Entry(index) : nullptr;
#ifdef BLENDSHAPES_HOOKED
    if (!original) {
        reiv::hooks::ThreadSlotsBinding = BankSlots;
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    if (entry) {
        registerEax = c.kind == EaxThis ? U(self) : c.kind == EaxCount ? a[0] : 0xAAAAAAAA;
        registerEcx = c.kind == ThisCall ? U(self) : c.kind == EsiThisEcx ? U(frame) : 0xCCCCCCCC;
        registerEsi = c.kind == EsiThis || c.kind == EsiThisEcx ? U(self) : 0x51515151;
        registerEdi = c.kind == EdiThis ? U(self) : c.kind == EdiArray ? U(self + 0x0C) : 0xD1D1D1D1;
        u32 stack = 0;
        out.result = Invoke(entry, c.arguments, a, &stack);
        // ret N devuelve ESP al valor previo; en cdecl quedan los argumentos apilados.
        if (stack != (c.kind == Cdecl ? 0u - 4u * c.arguments : 0u)) ++badStack;
    } else {
        out.result = Ours(c.va, a);
    }
    if (noResult) out.result = 0;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static unsigned crashes;
static bool verbose;
static bool Compare(unsigned index, u32 seed) {
    const Outcome x = Run(index, seed, true), y = Run(index, seed, false);
    if (verbose && !(x.result == y.result && x.trace == y.trace && x.memory == y.memory)) {
        std::printf("eax %08X/%08X trace %u/%u\n", x.result, y.result, unsigned(x.trace.size()), unsigned(y.trace.size()));
        for (unsigned i = 0; i < sizeof arena; ++i)
            if (x.memory[i] != y.memory[i]) { std::printf("mem +%X %02X/%02X\n", i, x.memory[i], y.memory[i]); break; }
    }
    return x.result == y.result && x.trace == y.trace && x.memory == y.memory;
}
static bool Matches(unsigned index, u32 seed) {
    __try {
        return Compare(index, seed);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        return false;
    }
}

int main(int argc, char** argv) {
    if (!Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    const unsigned seeds = 4000;
    if (argc > 1 && std::strcmp(argv[1], "--mutate") == 0) {
        unsigned detected = 0;
        for (unsigned n = 0; n < count; ++n) {
            unsigned char* const at = Entry(n) + cases[n].mutationAt;
            *at ^= cases[n].mutationXor;
            bool seen = false;
            for (u32 seed = 1; seed <= 400 && !seen; ++seed) seen = !Matches(n, seed);
            *at ^= cases[n].mutationXor;
            detected += seen;
            if (!seen) std::printf("no detectada %s\n", cases[n].name);
        }
        std::printf("%s mutations detected=%u/%u (por excepcion: %u)\n", detected == count ? "PASS" : "FAIL", detected, count, crashes);
        return detected == count ? 0 : 1;
    }
    unsigned failures = 0;
    for (unsigned n = 0; n < count; ++n) {
        unsigned bad = 0;
        for (u32 seed = 1; seed <= seeds; ++seed)
            if (!Matches(n, seed)) {
                if (!bad++) {
                    std::printf("FAIL %s seed=%u\n", cases[n].name, seed);
                    verbose = true; Matches(n, seed); verbose = false;
                }
            }
        failures += bad;
    }
    std::printf("%s functions=%u pairs=%u failures=%u crashes=%u bad_stack=%u\n", failures || badStack ? "FAIL" : "PASS", count, count * seeds, failures, crashes, badStack);
    return failures || badStack ? 1 : 0;
}
