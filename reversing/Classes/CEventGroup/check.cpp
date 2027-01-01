// Banco aislado de CEventGroup: cuerpos originales (copiados conservando su disposición, así las
// llamadas entre ellos siguen dentro de la copia) contra la clase C++ sobre la misma memoria
// sintética. Eventos, tareas y funciones externas son sustitutos que registran y alteran el grupo.
// Compara EAX (AL en los bool; ST0 en GetSoundLevel), bytes desapilados, traza y 64 KB.
// Con --mutate se altera un byte de cada original. No ejecuta el juego.
#include <windows.h>
#include <float.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include "fixture.h"
#include "game/event/CEventGroup.h"

using u32 = std::uint32_t;
using u8 = std::uint8_t;
using Class = reiv::game::CEventGroup;

static unsigned char arena[0x10000];
static unsigned char* const self = arena + 0x1000;
static unsigned char* R(unsigned i) { return arena + 0x2000 + i * 0x280; }  // 0x280: ped+0x262

static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void* P(u32 x) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(x)); }
static u32 G32(const void* p, unsigned o = 0) { u32 x; std::memcpy(&x, static_cast<const unsigned char*>(p) + o, 4); return x; }
static void W(void* p, unsigned o, u32 x) { std::memcpy(static_cast<unsigned char*>(p) + o, &x, 4); }
static void W8(void* p, unsigned o, u32 x) { static_cast<unsigned char*>(p)[o] = static_cast<u8>(x); }

static u32 state = 1;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static u32 Pick(u32 n) { return Random() % n; }

// Regiones: 0..19 eventos, 20..23 tareas, 24 y 27 peds, 25 objeto de ped+0x6C, 26 inteligencia.
static const u32 kTypes[] = { 0x20, 0x62, 0x7C, 9, 0x7D, 0x36, 0x37, 5, 7 };
static const u32 kTasks[] = { 0xF3, 0x2C5, 0xCB };
static u32 TypeValue() { return kTypes[Pick(Pick(2) ? 3 : 9)]; }
static u32 AnyEvent() { return U(R(Pick(20))); }

static std::vector<u32> trace;
static unsigned calls[32];  // cobertura
static void Log(u32 id, std::initializer_list<u32> values) {
    trace.push_back(id);
    trace.insert(trace.end(), values);
    for (unsigned o = 0; o < 0x50; o += 4) trace.push_back(G32(self, o));  // estado al llamar
}
// Los eventos alteran el grupo para comprobar las relecturas.
static void Disturb() {
    if (!Pick(12)) W(self, 8, Pick(17));
    if (!Pick(10)) W(self, 0x0C + 4 * Pick(16), AnyEvent());
    if (!Pick(20) && G32(self, 4)) W(self, 4, U(R(Pick(2) ? 24 : 27)));  // el original no revalida el ped
}
static u32 Bool() { return (Random() & 0xFFFFFF00u) | (Pick(3) ? 1u : 0u); }

static void __fastcall VDelete(void* e, void*, u32 flags) { Log(0x100, { U(e), flags }); ++calls[0]; Disturb(); }
static u32 __fastcall VType(void* e, void*) { Log(0x101, { U(e) }); const u32 r = G32(e, 0x40); Disturb(); return r; }
static u32 __fastcall VPriority(void* e, void*) { Log(0x102, { U(e) }); const u32 r = G32(e, 0x44); Disturb(); return r; }
static u32 __fastcall VTaskType(void* t, void*) { Log(0x103, { U(t) }); const u32 r = G32(t, 0x40); Disturb(); return r; }
static void* __fastcall VClone(void* e, void*) { Log(0x104, { U(e) }); ++calls[1]; Disturb(); return R(Pick(20)); }
static u32 __fastcall V14(void* e, void*, u32 a) { Log(0x105, { U(e), a }); Disturb(); return Bool(); }
static void __fastcall V2C(void* e, void*, u32 a) { Log(0x10B, { U(e), a }); Disturb(); }
static u32 __fastcall V30(void* e, void*) { Log(0x10C, { U(e) }); Disturb(); return Bool(); }
static u32 __fastcall V34(void* e, void*) { Log(0x10D, { U(e) }); const u32 r = G32(e, 0x48); Disturb(); return r; }
static u32 __fastcall V38(void* e, void*, u32 a) { Log(0x10E, { U(e), a }); Disturb(); return Bool() & (Pick(3) ? ~1u : ~0u); }
static u32 __fastcall V44(void* e, void*, u32 a) { Log(0x111, { U(e), a }); Disturb(); return Bool(); }
static u32 __fastcall V4C(void* e, void*) { Log(0x113, { U(e) }); Disturb(); return Bool(); }

static u32 __fastcall TaskCheck(void* o, void*) { Log(0x200, { U(o) }); return Bool(); }
static u32 __fastcall Query370(void* e, void*, u32 ped, u32 v) { Log(0x201, { U(e), ped, v }); Disturb(); return Bool(); }
static void __fastcall Call230(void* e, void*, u32 ped) { Log(0x202, { U(e), ped }); Disturb(); }
static u32 __fastcall QueryAC0(void* e, void*) { Log(0x203, { U(e) }); Disturb(); return Bool(); }
static void __fastcall CallAD0(void* e, void*, u32 ped) { Log(0x204, { U(e), ped }); ++calls[2]; Disturb(); }
static void __fastcall Call4B0(void* e, void*, u32 ped) { Log(0x205, { U(e), ped }); ++calls[3]; Disturb(); }
static void __fastcall CallB30(void* e, void*, u32 ped) { Log(0x206, { U(e), ped }); Disturb(); }
static void __fastcall Notify(void* i, void*, u32 type, u32 priority) { Log(0x207, { U(i), type, priority }); ++calls[4]; Disturb(); }
static u32 __fastcall Accepts(void* e, void*, u32 ped) { Log(0x208, { U(e), ped }); Disturb(); return Bool(); }
static double __fastcall Level(void* e, void*, u32 source, u32 position) {
    Log(0x209, { U(e), source, position });
    Disturb();
    if (!Pick(8)) return 0.0;
    if (!Pick(8)) return -1.5;
    ++calls[5];
    return (Random() % 100000) / 977.0;
}
static double __cdecl Combine(float sum, float level) {
    u32 a, b;
    std::memcpy(&a, &sum, 4);
    std::memcpy(&b, &level, 4);
    Log(0x20A, { a, b });
    return (Random() % 100000) / 313.0;  // no representable en float: prueba el redondeo
}
static void __cdecl Free(void* m) { Log(0x20B, { U(m) }); ++calls[6]; }

static void* const vtable[] = {
    VDelete, VType, VPriority, VTaskType, VClone, V14, nullptr, nullptr, nullptr, nullptr, nullptr, V2C,
    V30, V34, V38, nullptr, nullptr, V44, nullptr, V4C,
};

static unsigned char* code;
static unsigned char* Entry(u32 va) { return code + (va - 0xaa7a90); }
static bool Load() {
    using namespace eventgroup_fixture;
    code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!code) return false;
    std::memset(code, 0xCC, 0x1000);
#define COPY(va) std::memcpy(Entry(0x##va), B##va, sizeof B##va)
    COPY(AA7A90); COPY(AA7AE0); COPY(AA7B90); COPY(AA7BE0); COPY(AA7C50); COPY(AA7CA0); COPY(AA7CF0);
    COPY(AA7D40); COPY(AA7D70); COPY(AA7DA0); COPY(AA7E00); COPY(AA7E60); COPY(AA7ED0); COPY(AA7FB0);
    COPY(AA8030); COPY(AA80C0); COPY(AA80D0); COPY(AA8340); COPY(AA83D0);
#undef COPY
    // Redirige las llamadas externas, comprobando el destino original.
    struct Patch { u32 at, target; const void* mock; };
    const Patch patches[] = {
        { 0xaa80ee, 0x49f3f0, TaskCheck }, { 0xaa8138, 0x91c370, Query370 }, { 0xaa814c, 0x91c370, Query370 },
        { 0xaa8160, 0x91c370, Query370 }, { 0xaa816b, 0x91c230, Call230 }, { 0xaa8172, 0x916ac0, QueryAC0 },
        { 0xaa8200, 0x9164c0, Accepts }, { 0xaa822b, 0x916ad0, CallAD0 }, { 0xaa8251, 0x91c4b0, Call4B0 },
        { 0xaa825c, 0x916b30, CallB30 }, { 0xaa8280, 0x9c2b80, Notify }, { 0xaa7f6e, 0x9164c0, Accepts },
        { 0xaa8069, 0x916520, Level }, { 0xaa8086, 0x916670, Combine }, { 0xaa83e0, 0x5b1c10, Free },
    };
    for (const Patch& p : patches) {
        unsigned char* const at = Entry(p.at);
        if (at[0] != 0xE8 || p.at + 5 + G32(at, 1) != p.target) return false;
        W(at, 1, U(p.mock) - U(at) - 5);
    }
    return true;
}

static reiv::game::CEventGroupDependencies Deps() {
    using D = reiv::game::CEventGroupDependencies;
    D d{};
    d.vtable00D90084 = 0xd90084;
#define SET(member, f) d.member = reinterpret_cast<decltype(d.member)>(&f)
    SET(taskCheck0049F3F0, TaskCheck); SET(query0091C370, Query370); SET(call0091C230, Call230);
    SET(query00916AC0, QueryAC0); SET(call00916AD0, CallAD0); SET(call0091C4B0, Call4B0);
    SET(call00916B30, CallB30); SET(notify009C2B80, Notify); SET(accepts009164C0, Accepts);
    SET(level00916520, Level); SET(combine00916670, Combine); SET(free005B1C10, Free);
#undef SET
    return d;
}

#ifdef EVENTGROUP_HOOKED
#include "../../../source/hooks/ReplacementsBatch5.h"
static void* BankMap(std::uint32_t va);
#include "../../Hooks/hooked-copy.h"
static void* BankMap(std::uint32_t va) {
    if (va == 0x49F3F0) return reinterpret_cast<void*>(&TaskCheck);
    if (va == 0x91C370) return reinterpret_cast<void*>(&Query370);
    if (va == 0x91C230) return reinterpret_cast<void*>(&Call230);
    if (va == 0x916AC0) return reinterpret_cast<void*>(&QueryAC0);
    if (va == 0x916AD0) return reinterpret_cast<void*>(&CallAD0);
    if (va == 0x91C4B0) return reinterpret_cast<void*>(&Call4B0);
    if (va == 0x916B30) return reinterpret_cast<void*>(&CallB30);
    if (va == 0x9C2B80) return reinterpret_cast<void*>(&Notify);
    if (va == 0x9164C0) return reinterpret_cast<void*>(&Accepts);
    if (va == 0x916520) return reinterpret_cast<void*>(&Level);
    if (va == 0x916670) return reinterpret_cast<void*>(&Combine);
    if (va == 0x5B1C10) return reinterpret_cast<void*>(&Free);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(va));
}
#endif
enum Return { None, Full, Low, Float };
struct Case { u32 va; const char* name; unsigned arguments; Return kind; bool nulls; unsigned mutationAt; u8 mutationXor; };
static const Case cases[] = {
    { 0xaa7a90, "Construct", 1, Full, true, 0x08, 0x01 },
    { 0xaa7ae0, "Flush", 1, None, false, 0x3F, 0x01 },
    { 0xaa7b90, "Remove", 1, None, true, 0x2F, 0x01 },
    { 0xaa7be0, "HasEventOfSameType", 1, Low, false, 0x0F, 0x01 },
    { 0xaa7c50, "HasEventMatching", 1, Low, true, 0x24, 0x04 },
    { 0xaa7ca0, "GetEventOfType", 1, Full, false, 0x3A, 0x04 },
    { 0xaa7cf0, "RemoveEventsOfType", 1, None, false, 0x2C, 0x02 },
    { 0xaa7d40, "Contains", 1, Low, true, 0x26, 0x01 },
    { 0xaa7d70, "TickEvents", 0, None, false, 0x15, 0x03 },
    { 0xaa7da0, "Reorganise", 0, None, true, 0x35, 0x04 },
    { 0xaa7e00, "RemoveInvalidEvents", 1, None, true, 0x39, 0x01 },
    { 0xaa7e60, "GetLowestPriorityEvent", 0, Full, false, 0x17, 0x60 },
    { 0xaa7ed0, "GetHighestPriorityEvent", 0, Full, false, 0x46, 0x02 },
    { 0xaa7fb0, "HasScriptCommandOfTaskType", 1, Low, true, 0x26, 0x01 },
    { 0xaa8030, "GetSoundLevel", 2, Float, false, 0x2F, 0x01 },
    { 0xaa80c0, "Destruct", 0, None, true, 0x01, 0x01 },
    { 0xaa80d0, "Add", 3, Full, false, 0x1C3, 0x01 },
    { 0xaa8340, "RemoveType62Matching", 1, None, true, 0x21, 0x01 },
    { 0xaa83d0, "ScalarDeletingDestructor", 1, Full, true, 0x0C, 0x03 },
};

static void Setup(const Case& c, u32 seed, u32 (&arguments)[3]) {
    state = seed * 2654435761u ^ c.va;
    if (!state) state = 1;
    for (unsigned at = 0; at < sizeof arena; at += 4) W(arena, at, Random());
    for (unsigned i = 0; i < 20; ++i) {
        unsigned char* const e = R(i);
        W(e, 0, U(vtable));
        W8(e, 0x0C, Pick(2));
        W(e, 0x10, Pick(4) ? U(R(20 + Pick(4))) : 0);
        W(e, 0x40, TypeValue());
        W(e, 0x44, Pick(0x90) - 4);
        W(e, 0x48, Pick(3) ? U(R(Pick(2))) : 0);
    }
    for (unsigned i = 20; i < 24; ++i) {
        W(R(i), 0, U(vtable));
        W(R(i), 0x40, kTasks[Pick(3)]);
    }
    W(R(24), 0x6C, Pick(3) ? 0 : U(R(25)));
    W(R(24), 0x224, U(R(26)));
    W8(R(24), 0x262, Pick(2));
    W(R(27), 0x6C, 0);
    W(R(27), 0x224, U(R(28)));
    W8(R(27), 0x262, Pick(2));
    W8(R(25), 0x0E, Pick(4) ? 0 : 1);

    W(self, 4, Pick(4) ? U(R(24)) : 0);
    W(self, 8, Pick(3) ? Pick(17) : (Pick(2) ? 16 : Pick(3)));
    for (unsigned i = 0; i < 16; ++i) W(self, 0x0C + 4 * i, c.nulls && !Pick(4) ? 0 : AnyEvent());

    const u32 held = Pick(3) ? G32(self, 0x0C + 4 * Pick(16)) : AnyEvent();
    arguments[0] = Random();
    arguments[1] = Random();
    arguments[2] = Random();
    switch (c.va) {
    case 0xaa7a90: arguments[0] = Random(); break;
    case 0xaa7ae0: case 0xaa7e00: arguments[0] = (Random() & ~0xFFu) | (Pick(2) ? 1 + Pick(255) : 0); break;
    case 0xaa7b90: case 0xaa7be0: arguments[0] = Pick(6) ? held : 0; break;
    case 0xaa7c50: case 0xaa7d40: arguments[0] = held; break;
    case 0xaa7ca0: case 0xaa7cf0: arguments[0] = TypeValue(); break;
    case 0xaa7fb0: arguments[0] = kTasks[Pick(3)]; break;
    case 0xaa8030: arguments[0] = Pick(3) ? U(R(Pick(2))) : 0; break;
    case 0xaa80d0:
        arguments[0] = AnyEvent();
        if (!Pick(3)) arguments[2] &= ~0xFFu;
        break;
    }
}

static u32 Ours(u32 va, const u32 (&a)[3], float* level) {
    const auto deps = Deps();
    switch (va) {
    case 0xaa7a90: return U(Class::Construct(self, P(a[0]), deps));
    case 0xaa7ae0: Class::Flush(self, static_cast<u8>(a[0])); return 0;
    case 0xaa7b90: Class::Remove(self, P(a[0])); return 0;
    case 0xaa7be0: return Class::HasEventOfSameType(self, P(a[0]));
    case 0xaa7c50: return Class::HasEventMatching(self, P(a[0]));
    case 0xaa7ca0: return U(Class::GetEventOfType(self, a[0]));
    case 0xaa7cf0: Class::RemoveEventsOfType(self, a[0]); return 0;
    case 0xaa7d40: return Class::Contains(self, P(a[0]));
    case 0xaa7d70: Class::TickEvents(self); return 0;
    case 0xaa7da0: Class::Reorganise(self); return 0;
    case 0xaa7e00: Class::RemoveInvalidEvents(self, static_cast<u8>(a[0])); return 0;
    case 0xaa7e60: return U(Class::GetLowestPriorityEvent(self));
    case 0xaa7ed0: return U(Class::GetHighestPriorityEvent(self, deps));
    case 0xaa7fb0: return Class::HasScriptCommandOfTaskType(self, a[0]);
    case 0xaa8030: *level = Class::GetSoundLevel(self, P(a[0]), P(a[1]), deps); return 0;
    case 0xaa80c0: Class::Destruct(self, deps); return 0;
    case 0xaa80d0: return U(Class::Add(self, P(a[0]), static_cast<u8>(a[1]), static_cast<u8>(a[2]), deps));
    case 0xaa8340: Class::RemoveType62Matching(self, a[0]); return 0;
    case 0xaa83d0: return U(Class::ScalarDeletingDestructor(self, a[0], deps));
    }
    return 0;
}

// Llama al original (thiscall); devuelve EAX, ST0 si procede y los bytes desapilados.
static u32 Invoke(void* entry, unsigned total, const u32* arguments, u32 eaxValue, u32 isFloat, float* level, u32* popped) {
    const u32 object = U(self);
    u32 result, before, after;
    float value = 0;
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov ecx, total
        mov edx, arguments
    pushing:
        test ecx, ecx
        jz ready
        push dword ptr [edx + ecx * 4 - 4]
        dec ecx
        jmp pushing
    ready:
        mov ecx, object
        mov eax, eaxValue
        call entry
        mov result, eax
        mov after, esp
        cmp isFloat, 0
        je done
        fstp value
    done:
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    *popped = after - (before - total * 4);
    *level = value;
    return result;
}

struct Outcome {
    u32 result, level;
    std::vector<u32> trace;
    std::vector<unsigned char> memory;
    bool stack;
};

static Outcome Run(const Case& c, u32 seed, bool original) {
    u32 arguments[3];
    Setup(c, seed, arguments);
    trace.clear();
    // Precisión x87: 53 bits (CRT) o 24 (la habitual con Direct3D 9).
    unsigned control;
    _controlfp_s(&control, seed & 1 ? _PC_24 : _PC_53, _MCW_PC);
    Outcome out;
    float level = 0;
    u32 popped = c.arguments * 4;
    void* entry = original ? Entry(c.va) : nullptr;
#ifdef EVENTGROUP_HOOKED
    if (!original) {
        entry = reiv::hooks::HookedByVa(c.va);
    }
#endif
    out.result = entry ? Invoke(entry, c.arguments, arguments, seed * 7919u, c.kind == Float, &level, &popped)
                       : Ours(c.va, arguments, &level);
    _controlfp_s(&control, _PC_53, _MCW_PC);
    if (c.kind == None || c.kind == Float) out.result = 0;
    if (c.kind == Low) out.result &= 0xFF;
    std::memcpy(&out.level, &level, 4);
    out.stack = popped == c.arguments * 4;
    out.trace = trace;
    out.memory.assign(arena, arena + sizeof arena);
    return out;
}

static bool Matches(const Case& c, u32 seed, bool report) {
    const Outcome a = Run(c, seed, true), b = Run(c, seed, false);
    if (a.stack && a.result == b.result && a.level == b.level && a.trace == b.trace && a.memory == b.memory) return true;
    if (report)
        std::printf("FAIL %s seed=%u eax %08x/%08x st0 %08x/%08x traza %u/%u pila %d\n", c.name, seed, a.result,
                    b.result, a.level, b.level, static_cast<unsigned>(a.trace.size()),
                    static_cast<unsigned>(b.trace.size()), a.stack);
    return false;
}

static unsigned crashes;
static bool Guarded(const Case& c, u32 seed) {
    __try {
        return Matches(c, seed, false);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ++crashes;
        return false;
    }
}

int main(int count, char** arguments) {
    const bool mutate = count > 1 && std::strcmp(arguments[1], "--mutate") == 0;
    if (!Load()) { std::puts("FAIL no se pudieron cargar los originales"); return 2; }
    unsigned failures = 0, total = 0;
    for (const auto& c : cases) {
        ++total;
        if (mutate) {
            unsigned char* const at = Entry(c.va) + c.mutationAt;
            *at ^= c.mutationXor;
            u32 seed = 1;
            while (seed <= 20000 && Guarded(c, seed)) ++seed;
            *at ^= c.mutationXor;
            if (seed > 20000) { std::printf("FAIL mutacion sin detectar en %s\n", c.name); ++failures; }
        } else {
            for (u32 seed = 1; seed <= 20000; ++seed)
                if (!Guarded(c, seed)) {
                    std::printf("fallo %s seed=%u excepciones %u\n", c.name, seed, crashes);
                    std::fflush(stdout);
                    if (!crashes) Matches(c, seed, true);
                    ++failures;
                    break;
                }
        }
    }
    if (mutate)
        std::printf("%u/%u mutaciones detectadas (%u por excepcion)\n", total - failures, total, crashes);
    else
        std::printf("%u/%u funciones iguales, 20000 semillas cada una; borrados %u, copias %u, 916AD0 %u, 91C4B0 %u, avisos %u, niveles %u, liberaciones %u\n",
                    total - failures, total, calls[0] / 2, calls[1] / 2, calls[2] / 2, calls[3] / 2, calls[4] / 2, calls[5] / 2, calls[6] / 2);
    return failures ? 1 : 0;
}
