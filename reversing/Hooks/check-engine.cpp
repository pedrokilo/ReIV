// Banco del motor de sustituciones. Carga las secciones de GTAIV.exe 1.0.7.0 en memoria
// propia (reubicadas; el juego no se ejecuta) e instala cada hook sobre esa copia.
//  1) Estructura, en todos los sitios: Off no toca nada; Replace y Shadow escriben solo
//     el salto; el trampolÃ­n conserva el prÃ³logo; restaurar devuelve los mismos bytes.
//  2) Comportamiento, en los sitios con Shadow (no llaman a nada): Off, Replace y Shadow
//     dan el mismo resultado, los contadores cuadran y la original sigue intacta.
//  3) Mutaciones: un trampolÃ­n alterado debe verse en Shadow y no en Replace; bytes
//     distintos o una entrada reescrita deben rechazarse.
// Uso: check-engine.exe <GTAIV.exe>
#include <cstdio>
#include <cstdlib>
#include <share.h>
#include <vector>
#include <string>
#include "../../source/hooks/Replacements.h"
#include "../../source/hooks/ReplacementStartup.h"
#include "../../source/hooks/Bridge.h"

using namespace reiv::hooks;
using u8 = std::uint8_t;
using u32 = std::uint32_t;

static unsigned char* image;
static u32 delta;
static unsigned failures, checks;

static void* Address(u32 va) { return image + (va - 0x400000u); }
static u32 U(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
static void Check(bool ok, const Site& site, const char* what) {
    ++checks;
    if (!ok && ++failures <= 40) std::printf("FAIL %s.%s: %s\n", site.owner, site.name, what);
}

static bool Load(const char* path) {
    FILE* file = nullptr;
    if (fopen_s(&file, path, "rb") || !file) return false;
    std::vector<unsigned char> data;
    static unsigned char buffer[65536];
    for (std::size_t n; (n = std::fread(buffer, 1, sizeof buffer, file)) != 0;) data.insert(data.end(), buffer, buffer + n);
    std::fclose(file);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(data.data());
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(data.data() + dos->e_lfanew);
    if (nt->OptionalHeader.ImageBase != 0x400000u) return false;
    image = static_cast<unsigned char*>(VirtualAlloc(nullptr, nt->OptionalHeader.SizeOfImage,
                                                     MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!image) return false;
    delta = U(image) - 0x400000u;
    const auto* section = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section) {
        const u32 size = section->SizeOfRawData < section->Misc.VirtualSize || !section->Misc.VirtualSize
            ? section->SizeOfRawData : section->Misc.VirtualSize;
        std::memcpy(image + section->VirtualAddress, data.data() + section->PointerToRawData, size);
    }
    const auto& table = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    for (u32 at = 0; at + 8 <= table.Size;) {
        const auto* block = reinterpret_cast<const IMAGE_BASE_RELOCATION*>(image + table.VirtualAddress + at);
        if (!block->SizeOfBlock) break;
        const auto* entry = reinterpret_cast<const std::uint16_t*>(block + 1);
        for (u32 i = 0; i < (block->SizeOfBlock - 8) / 2; ++i)
            if ((entry[i] >> 12) == IMAGE_REL_BASED_HIGHLOW) {
                unsigned char* where = image + block->VirtualAddress + (entry[i] & 0xFFF);
                u32 value;
                std::memcpy(&value, where, 4);
                value += delta;
                std::memcpy(where, &value, 4);
            }
        at += block->SizeOfBlock;
    }
    return true;
}

// ---- estructura --------------------------------------------------------------
static void Structure(Site& site) {
    unsigned char* const at = static_cast<unsigned char*>(Address(site.va));
    unsigned char before[32];
    std::memcpy(before, at, sizeof before);

    site.requested = Mode::Off;
    Check(!Install(site, at, delta) && site.mode == Mode::Off && !std::memcmp(at, before, sizeof before), site, "off");

    for (Mode mode : { Mode::Replace, Mode::Shadow }) {
        site.requested = mode;
        const char* reason = Install(site, at, delta);
        if (site.blocked || (mode == Mode::Shadow && !site.shadow)) {
            Check(reason && site.mode == Mode::Off && !std::memcmp(at, before, sizeof before), site, "rechazo");
            continue;
        }
        Check(!reason && site.mode == mode, site, reason ? reason : "modo");
        if (reason) continue;
        u32 displacement;
        std::memcpy(&displacement, at + 1, 4);
        Check(at[0] == 0xE9 && U(at) + 5 + displacement == U(site.entry), site, "salto al puente");
        u32 self;
        std::memcpy(&self, site.entry + 1, 4);
        Check(site.entry[0] == 0x68 && self == U(&site) && site.entry[5] == 0xE9, site, "entrada del puente");
        Check(!std::memcmp(at + 5, before + 5, sizeof before - 5), site, "bytes tras el salto");
        for (unsigned i = 0; i < site.length; ++i)
            if (site.rel < 0 || i < static_cast<unsigned>(site.rel) || i >= static_cast<unsigned>(site.rel) + 4)
                Check(site.trampoline[i] == before[i], site, "trampolÃ­n");
        if (site.rel >= 0) {
            u32 original, moved;
            std::memcpy(&original, before + site.rel, 4);
            std::memcpy(&moved, site.trampoline + site.rel, 4);
            Check(U(at) + site.rel + 4 + original == U(site.trampoline) + site.rel + 4 + moved, site, "rel32 movido");
        }
        u32 back;
        std::memcpy(&back, site.trampoline + site.length + 1, 4);
        Check(site.trampoline[site.length] == 0xE9 && U(site.trampoline) + site.length + 5 + back == U(at) + site.length,
              site, "vuelta del trampolÃ­n");
        Check(std::strcmp(Install(site, at, delta), "ya instalado") == 0, site, "doble instalaciÃ³n");
        // MutaciÃ³n: otro cÃ³digo reescribe la entrada; restaurar no debe pisarlo.
        const unsigned char saved = at[1];
        at[1] ^= 0x40;
        Check(!Remove(site) && site.mode == mode, site, "entrada ajena respetada");
        at[1] = saved;
        Check(Remove(site) && site.mode == Mode::Off && !std::memcmp(at, before, sizeof before), site, "restaurar");
    }
    if (site.blocked) return;
    // MutaciÃ³n: un byte distinto en la entrada impide instalar.
    for (unsigned i = 0; i < site.length; ++i) {
        at[i] ^= 1;
        site.requested = Mode::Replace;
        const bool refused = Install(site, at, delta) != nullptr;
        at[i] ^= 1;
        Check(refused && site.mode == Mode::Off, site, "byte distinto aceptado");
        if (!refused) Remove(site);
    }
}

// ---- comportamiento ----------------------------------------------------------
enum Kind { Word, Byte, Float, None };
struct Shape { const char* key; Kind kind; unsigned arguments; };
static const Shape shapes[] = {
    { "CPed.ReturnFalseSlot9", Byte, 0 }, { "CPed.ReturnFalseSlot30", Byte, 3 }, { "CPed.GetInvertedBit3Field118", Word, 0 },
    { "CPed.GetField1F0", Float, 0 }, { "CPed.ReturnOneSlot66", Word, 2 }, { "CPed.CopyBlock200", None, 1 },
    { "CPed.GetField21C", Word, 0 }, { "CPed.GetField7BC", Word, 0 }, { "CPed.GetField7C4", Word, 0 },
    { "CPed.GetGlobalSlot75", Word, 0 }, { "CPed.GetAddressSlot76", Word, 0 }, { "CPed.GetAddressSlot77", Word, 0 },
    { "CPed.EmptySlot49", None, 0 }, { "CPed.EmptySlot37", None, 1 }, { "CPed.ReturnTrueSlot28", Byte, 0 },
    { "CPed.ReturnOneSlot48", Word, 0 },
    { "CPlayerPed.GetFieldEBC", Word, 0 }, { "CPlayerPed.GetBlockEC0", Word, 0 }, { "CPlayerPed.GetBlockED0", Word, 0 },
    { "CPlayerPed.SetFieldEBC", None, 1 }, { "CPlayerPed.SetFieldEF0", None, 1 }, { "CPlayerPed.CopyBlockEC0", None, 1 },
    { "CPlayerPed.CopyBlockED0", None, 1 }, { "CPlayerPed.ReturnZeroSlot48", Word, 0 }, { "CPlayerPed.ReturnOneSlot74", Byte, 0 },
    { "CPlayerPed.AdvanceFieldEE0", None, 0 }, { "CPlayerPed.TestFieldEE4", Byte, 0 }, { "CPlayerPed.ResetFieldEEC", None, 0 },
    { "CPlayerPed.ClearState3D8", None, 0 },
    { "CDrawRectDC.Construct", Word, 2 }, { "CDrawRectDC.GetSize", Word, 0 }, { "CDrawRectDC.GetSlot5Value", Word, 0 },
    { "CDrawSpriteDC.Construct", Word, 6 }, { "CDrawSpriteDC.GetSize", Word, 0 }, { "CDrawSpriteDC.GetSlot5Value", Word, 0 },
    { "CPed.GetByteA71", Byte, 0 }, { "CPed.SetByteA71", None, 1 }, { "CPed.SetFieldBB0To1B6", None, 0 },
    { "CPed.GetBlock60Of228", Word, 0 }, { "CPed.SetFloatAB0", None, 1 }, { "CPed.SetFloatAB4", None, 1 },
    { "CPed.GetFieldB40IfFlag26C", Word, 0 }, { "CPed.SetState7C8", None, 2 }, { "CPed.SetTimedFloatA74", None, 1 },
    { "CPed.TestState210", Word, 0 }, { "CPed.TestFlags26C", Word, 0 }, { "CPed.SetThresholdFlags214", None, 1 },
    { "rage.atStringHash", Word, 0 },
    { "ptxTimeLine.GetGlobal18A857C", Word, 0 }, { "rageShaderMaterialGroup.GetGlobal18A879C", Word, 0 },
    { "ExpressionFilter.Slot3", Byte, 3 }, { "ExpressionFilter.Slot4", Word, 0 }, { "crWeightSet.Construct", None, 0 },
    { "crmtMotionTree.Construct", None, 0 }, { "CMediaStreamReaderCallback.Construct", None, 0 },
    { "CMediaStreamReaderCallback.Destruct", None, 0 }, { "crmtObserverFunctor.Construct", None, 0 },
    { "crFrame.Construct", None, 0 }, { "grmShaderPreset.Construct", None, 0 }, { "rmPtfxShader.Slot1", Word, 0 },
    { "ptxRulePropList.Slot2", Word, 0 }, { "crCreatureComponentExtraDofs.Slot10", Word, 0 },
    { "crmtRequestExtrapolate.Slot1", None, 0 },
    { "rageShaderMaterialTemplate.Slot1", Word, 0 }, { "crmtRequestAddSubtract.SetField1C", None, 1 },
    { "crmtRequestBlend.SetField1C", None, 1 }, { "crmtRequestAnimation.Set20_21", Byte, 2 },
    { "rageShaderMaterialUserData.Slot1", Word, 0 }, { "ptxDomain.Slot6", Word, 0 }, { "ptxSpriteRulePropList.Slot2", Word, 0 }, { "ptxModelRulePropList.Slot2", Word, 0 }, { "CPedIntelligenceNY.GetField2F0", Word, 0 }, { "CPedIntelligenceNY.GetField330", Word, 0 }, { "fragTuneStruct.Slot1", Word, 0 },
    { "rageShaderMaterial.Slot1", Word, 0 }, { "CReplayButton.UpdateField48", None, 0 }, { "ptxDomainVortex.Slot6", Word, 0 }, { "ptxDomainSphere.Slot6", Word, 0 }, { "crCreatureComponentBlendShapes.Slot10", Word, 0 },
    { "ProceduralTextureVerletWater.Slot5", Word, 0 }, { "phSleep.Destructor", None, 0 }, { "phSleep.DefaultConstructor", None, 0 }, { "phSleep.Slot1", None, 0 }, { "phRopeContact.GetCount", Word, 0 }, { "parStreamInXml.Get_field_44F", Byte, 0 },
};

static unsigned char object[0x1000], other[0x1000], input[0x100];
static u32 arguments[6];
static u32 state = 0x52454956;
static u32 Random() { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
// Globales del juego que leen o escriben estas funciones.
static const u32 globals[] = { 0x12308B0, 0xF1023C, 0xEBE030, 0xEBE02C, 0x11DDE7C, 0xDCC5EC, 0xD81948, 0xD81950,
                               0xDECD60, 0xD81958, 0xD50398, 0xF1D9D8,
                               0x11DDE74, 0xDCEA38, 0xD8F340, 0x18A857C, 0x18A879C, 0x18A847C, 0x18A8570, 0x18A874C,
                               0x18A8794, 0x18A8484, 0x18A8574, 0x18A8578, 0x18A8448,
                               0x18A8744, 0x18A848C, 0x18A8490,
                               0xFD2858, 0xFD285C, 0x10BF564, 0x18A8454 };

static u32 AnyValue() {
    const u32 floats[] = { 0, 0x80000000, 0x3F800000, 0xBF800000, 0x7F800000, 0x7FC00001, 0x7F800001, 1 };
    return Random() & 1 ? floats[Random() % 8] : Random();
}

static void Seed(const Site& site, u32 seed) {
    state = seed * 2654435761u + 1;
    for (unsigned at = 0; at < sizeof object; at += 4) {
        const u32 a = AnyValue(), b = AnyValue();
        std::memcpy(object + at, &a, 4);
        std::memcpy(other + at, &b, 4);
    }
    for (unsigned at = 0; at < sizeof input; at += 4) {
        const u32 value = AnyValue();
        std::memcpy(input + at, &value, 4);
    }
    for (u32 va : globals) {
        const u32 value = AnyValue();
        std::memcpy(Address(va), &value, 4);
    }
    for (auto& a : arguments) a = Random();
    if (std::strstr(site.name, "CopyBlock")) arguments[0] = U(input);
    if (std::strstr(site.name, "Construct"))
        for (unsigned i = 0; i < (site.owner[5] == 'R' ? 1u : 4u); ++i) arguments[i] = U(input + 16 * i);
    const u32 info = U(other);
    std::memcpy(object + 0x228, &info, 4);
    const u32 target = Random() & 1 ? info : 0;
    std::memcpy(object + 0x1BC, &target, 4);
    if (Random() & 1) other[0x60 + 0x3D0] |= 2;
    if (!(Random() & 3)) std::memset(other + 0x60 + 0x3D8, 0, 4);
    for (unsigned i = 0; i < 63; ++i) input[0x80 + i] = static_cast<unsigned char>(Random() % 95 + 32);
    input[0x80 + Random() % 64] = 0;
    if (std::strcmp(site.owner, "ExpressionFilter") == 0) {
        // Lista de una o ninguna entrada (el número es la segunda palabra).
        const u32 list = U(input), entry = U(other), count = Random() & 1;
        std::memcpy(object + 0x0C, &list, 4);
        std::memcpy(input, &entry, 4);
        std::memcpy(input + 4, &count, 4);
        other[0] = static_cast<unsigned char>(Random() & 1);
        other[2] = static_cast<unsigned char>(Random() & 1);
        other[0x0A] = static_cast<unsigned char>(Random() & 1);
        other[0x0B] = static_cast<unsigned char>(Random() & 1);
        if (Random() & 1) { arguments[0] = 5 + (Random() & 1); arguments[1] = 0; }
    }
}

static u32 Invoke(const Site& site, const Shape& shape) {
    void* const at = Address(site.va);
    if (std::strcmp(site.name, "atStringHash") == 0)
        return reinterpret_cast<u32(__cdecl*)(const void*, u32)>(at)(input + 0x80, arguments[0]);
    const u32* a = arguments;
    if (shape.kind == Float) {
        const float value = reinterpret_cast<float(__fastcall*)(void*, void*)>(at)(object, nullptr);
        u32 bits;
        std::memcpy(&bits, &value, 4);
        return bits;
    }
    u32 result = 0;
    switch (shape.arguments) {
    case 0: result = reinterpret_cast<u32(__fastcall*)(void*, void*)>(at)(object, nullptr); break;
    case 1: result = reinterpret_cast<u32(__fastcall*)(void*, void*, u32)>(at)(object, nullptr, a[0]); break;
    case 2: result = reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32)>(at)(object, nullptr, a[0], a[1]); break;
    case 3: result = reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32, u32)>(at)(object, nullptr, a[0], a[1], a[2]); break;
    case 6: result = reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32, u32, u32, u32, u32)>(at)(
                object, nullptr, a[0], a[1], a[2], a[3], a[4], a[5]); break;
    }
    if (shape.kind == None) return 0;
    return shape.kind == Byte ? result & 0xFF : result;
}

struct Outcome {
    u32 result;
    std::vector<unsigned char> memory;
    bool operator==(const Outcome& o) const { return result == o.result && memory == o.memory; }
};

static Outcome Run(const Site& site, const Shape& shape, u32 seed) {
    Seed(site, seed);
    Outcome out;
    out.result = Invoke(site, shape);
    out.memory.assign(object, object + sizeof object);
    out.memory.insert(out.memory.end(), other, other + sizeof other);
    for (u32 va : globals) {
        const auto* p = static_cast<unsigned char*>(Address(va));
        out.memory.insert(out.memory.end(), p, p + 4);
    }
    return out;
}

// TrampolÃ­n que no hace nada salvo devolver algo distinto: simula una original que
// no coincide con la nuestra.
static unsigned char* Impostor(const Shape& shape, bool cdecl_) {
    auto* code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    unsigned n = 0;
    if (shape.kind == Float) { code[n++] = 0xD9; code[n++] = 0xEB; }  // fldpi
    else { const unsigned char mov[] = { 0xB8, 0x5A, 0xA5, 0x3C, 0xC3 }; std::memcpy(code, mov, 5); n = 5; }
    const unsigned bytes = cdecl_ ? 0 : shape.arguments * 4;
    if (bytes) { code[n++] = 0xC2; code[n++] = static_cast<unsigned char>(bytes); code[n++] = 0; }
    else code[n++] = 0xC3;
    return code;
}

// ---- registros que conserva la original -----------------------------------------
// Con marcas en todos los registros: lo que la original devuelve igual que lo recibió
// (bit a bit en EAX; registro entero en los demás) también debe sobrevivir al hook.
static Regs Marked(const Site& site, const Shape& shape, u32 seed, u32& popped) {
    Seed(site, seed);
    Regs r = {};
    r.eax = 0xA1A2A3A4;
    r.ecx = U(object);
    r.edx = 0xD1D2D3D4;
    r.ebx = 0xB1B2B3B4;
    r.esi = 0x51525354;
    r.edi = 0x61626364;
    for (unsigned i = 0; i < 8; ++i)
        for (unsigned j = 0; j < 4; ++j) r.xmm[i][j] = 0x3F000000 + i * 16 + j;
    float st0 = 0;
    const bool text = std::strcmp(site.name, "atStringHash") == 0;
    u32 stack[6];
    std::memcpy(stack, arguments, sizeof stack);
    if (text) { stack[0] = U(input + 0x80); stack[1] = arguments[0]; }
    RegCall(r, Address(site.va), stack, text ? 2 : shape.arguments, shape.kind == Float ? &st0 : nullptr);
    popped = 0;
    return r;
}

static unsigned registersKept, registerChecks;
static void Registers(Site& site, const Shape& shape) {
    constexpr unsigned Samples = 64;
    u32 popped;
    std::vector<Regs> original;
    for (unsigned s = 0; s < Samples; ++s) original.push_back(Marked(site, shape, s, popped));
    for (Mode mode : { Mode::Replace, Mode::Shadow }) {
        site.requested = mode;
        if (Install(site, Address(site.va), delta)) { Check(false, site, "no instala"); continue; }
        bool eax = true, ecx = true, edx = true, others = true, xmm = true;
        for (unsigned s = 0; s < Samples; ++s) {
            const Regs a = original[s], b = Marked(site, shape, s, popped);
            const u32 mark = 0xA1A2A3A4;
            // Byte a byte: xor al,al conserva los tres bytes altos.
            for (unsigned shift = 0; shift < 32; shift += 8)
                if (((a.eax >> shift) & 0xFF) == ((mark >> shift) & 0xFF))
                    eax &= ((b.eax >> shift) & 0xFF) == ((mark >> shift) & 0xFF);
            if (a.ecx == U(object)) ecx &= b.ecx == U(object);
            if (a.edx == 0xD1D2D3D4) edx &= b.edx == 0xD1D2D3D4;
            others &= b.ebx == a.ebx && b.esi == a.esi && b.edi == a.edi;
            for (unsigned i = 0; i < 8; ++i)
                if (a.xmm[i][0] == 0x3F000000 + i * 16) xmm &= !std::memcmp(a.xmm[i], b.xmm[i], 16);
        }
        Check(eax, site, "EAX que la original conserva");
        Check(ecx, site, "ECX que la original conserva");
        Check(edx, site, "EDX que la original conserva");
        Check(others, site, "EBX/ESI/EDI");
        Check(xmm, site, "XMM que la original conserva");
        registerChecks += 5;
        Check(Remove(site), site, "restaurar");
    }
    ++registersKept;
}

// La comprobación de arriba debe fallar sin el puente: un detour en C++ saltado
// directamente pisa ECX o EDX, como hacía la versión que tumbó el juego.
static void RegisterMutation() {
    for (Site* each : Sites()) {
        Site& site = *each;
        if (std::strcmp(site.owner, "CPlayerPed") || std::strcmp(site.name, "ReturnZeroSlot48")) continue;
        unsigned char* const at = static_cast<unsigned char*>(Address(site.va));
        site.requested = Mode::Shadow;
        if (Install(site, at, delta)) { Check(false, site, "no instala"); return; }
        Shape shape{ "", Word, 0 };
        unsigned char saved[5];
        std::memcpy(saved, at, 5);
        const u32 displacement = U(site.detour) - (U(at) + 5);
        std::memcpy(at + 1, &displacement, 4);
        u32 popped;
        const Regs direct = Marked(site, shape, 1, popped);
        std::memcpy(at, saved, 5);
        const Regs bridged = Marked(site, shape, 1, popped);
        Check(direct.ecx != U(object) || direct.edx != 0xD1D2D3D4, site, "el detour directo no pisa nada");
        Check(bridged.ecx == U(object) && bridged.edx == 0xD1D2D3D4, site, "el puente no conserva ECX/EDX");
        Check(Remove(site), site, "restaurar");
        return;
    }
    ++failures;
}

static unsigned Behaviour(Site& site, const Shape& shape) {
    constexpr unsigned Samples = 2000;
    unsigned char* const at = static_cast<unsigned char*>(Address(site.va));
    std::vector<Outcome> original;
    for (unsigned s = 0; s < Samples; ++s) original.push_back(Run(site, shape, s));
    unsigned run = 0;
    for (Mode mode : { Mode::Replace, Mode::Shadow }) {
        site.requested = mode;
        site.calls = site.comparisons = site.mismatches = 0;
        if (Install(site, at, delta)) { Check(false, site, "no instala"); continue; }
        unsigned different = 0;
        for (unsigned s = 0; s < Samples; ++s, ++run) different += !(Run(site, shape, s) == original[s]);
        Check(different == 0, site, mode == Mode::Replace ? "Replace difiere" : "Shadow difiere");
        Check(site.calls == Samples, site, "contador de llamadas");
        const bool compares = mode == Mode::Shadow;
        Check(compares ? site.comparisons >= static_cast<long>(Samples) : site.comparisons == 0, site, "comparaciones");
        Check(site.mismatches == 0, site, "diferencias inesperadas");

        // MutaciÃ³n: con un impostor en el trampolÃ­n, Replace no cambia y Shadow lo nota.
        unsigned char* const real = site.trampoline;
        const bool cdecl_ = std::strcmp(site.name, "atStringHash") == 0;
        site.trampoline = Impostor(shape, cdecl_);
        site.mismatches = 0;
        unsigned changed = 0;
        for (unsigned s = 0; s < 64; ++s) changed += !(Run(site, shape, s) == original[s]);
        if (mode == Mode::Replace) Check(changed == 0 && site.mismatches == 0, site, "Replace usÃ³ la original");
        // Las ranuras vacÃ­as no tienen nada que comparar.
        else if (!std::strstr(site.name, "Empty")) Check(site.mismatches > 0, site, "Shadow no vio el impostor");
        // En Shadow el juego recibe lo de la original (aquí, el impostor).
        if (mode == Mode::Shadow && shape.kind == Word)
            Check(Run(site, shape, 1).result == 0xC33CA55Au, site, "Shadow no devolvió lo de la original");
        if (mode == Mode::Shadow && std::strstr(site.name, "Block") && shape.kind == None)
            Check(changed > 0, site, "Shadow escribió el objeto real");
        VirtualFree(site.trampoline, 0, MEM_RELEASE);
        site.trampoline = real;
        Check(Remove(site), site, "restaurar");
    }
    for (unsigned s = 0; s < 64; ++s) Check(Run(site, shape, s) == original[s], site, "original alterada");
    return run;
}

// El arranque de la ASI: sin archivo no crea el registro ni instala; con archivo lee la
// configuración. Aquí la base del "juego" es este banco, así que todo debe rechazarse.
static void Startup() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring folder(path);
    folder.erase(folder.find_last_of(L"\\/") + 1);
    const std::wstring ini = folder + L"ReIV.hooks.ini", log = folder + L"ReIV.hooks.log";
    DeleteFileW(ini.c_str());
    DeleteFileW(log.c_str());
    const Site& first = *Sites()[0];
    StartReplacements(nullptr);
    Check(GetFileAttributesW(log.c_str()) == INVALID_FILE_ATTRIBUTES && first.requested == Mode::Off, first,
          "arranque sin configuración");
    FILE* file = nullptr;
    if (_wfopen_s(&file, ini.c_str(), L"wb") || !file) { Check(false, first, "no se pudo escribir la configuración"); return; }
    std::fputs("\xEF\xBB\xBF" "CPed=replace\r\nbasura\r\n", file);
    std::fclose(file);
    StartReplacements(nullptr);
    std::string text;
    if ((file = _wfsopen(log.c_str(), L"rb", _SH_DENYNO)) != nullptr) {
        static char buffer[65536];
        text.assign(buffer, std::fread(buffer, 1, sizeof buffer, file));
        std::fclose(file);
    }
    Check(text.find("basura") != std::string::npos && text.find("0 de 544 sitios instalados") != std::string::npos,
          first, "arranque con configuración");
    for (const Site* site : Sites()) Check(site->mode == Mode::Off, *site, "instalado fuera del juego");
    DeleteFileW(ini.c_str());
}

int main(int count, char** argument) {
    if (count != 2 || !Load(argument[1])) { std::puts("uso: check-engine.exe <GTAIV.exe 1.0.7.0>"); return 2; }
    Startup();
    Map = Address;

    // ConfiguraciÃ³n: grupo, excepciÃ³n individual, lÃ­neas errÃ³neas.
    std::vector<std::string> errors;
    Configure("CPed.GetField7C4 = shadow ; comentario\n# otro\nCPed=replace\nNada=off\nCPed.No=off\nbasura\n", errors);
    unsigned replaced = 0, shadowed = 0;
    for (const Site* s : Sites()) { replaced += s->requested == Mode::Replace; shadowed += s->requested == Mode::Shadow; }
    Check(replaced == 104 && shadowed == 1 && errors.size() == 3, *Sites()[0], "configuraciÃ³n");
    Configure("", errors);
    for (const Site* s : Sites()) Check(s->requested == Mode::Off && s->mode == Mode::Off, *s, "sin configuraciÃ³n no es off");

    unsigned installable = 0, shadow = 0, blocked = 0, calls = 0;
    std::vector<u32> addresses;
    for (Site* site : Sites()) {
        for (u32 va : addresses) Check(va != site->va, *site, "direcciÃ³n repetida");
        addresses.push_back(site->va);
        Structure(*site);
        if (site->blocked) { ++blocked; continue; }
        ++installable;
        if (!site->shadow) continue;
        ++shadow;
        const std::string key = std::string(site->owner) + "." + site->name;
        const Shape* shape = nullptr;
        for (const auto& s : shapes)
            if (key == s.key) shape = &s;
        if (!shape) { Check(false, *site, "Shadow sin prueba de comportamiento"); continue; }
        calls += Behaviour(*site, *shape);
        Registers(*site, *shape);
    }
    RegisterMutation();
    std::printf("registros comprobados en %u sitios (%u comprobaciones)\n", registersKept, registerChecks);
    std::printf("sites=%u installable=%u shadow=%u blocked=%u\n", static_cast<unsigned>(Sites().size()), installable, shadow, blocked);
    if (failures) { std::printf("FAILED checks=%u failures=%u\n", checks, failures); return 1; }
    std::printf("PASS checks=%u hooked_calls=%u failures=0\n", checks, calls);
    return 0;
}
