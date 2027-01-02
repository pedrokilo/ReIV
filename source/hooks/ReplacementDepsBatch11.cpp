// Enlaces de la tanda 11 a las direcciones del juego (hooks::Map). Los externos que reciben argumentos en
// registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch11.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
u32* Global(u32 va) { return static_cast<u32*>(Map(va)); }
const float* Float(u32 va) { return static_cast<const float*>(Map(va)); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }

// rage::audSound y su entorno: todas thiscall (__fastcall con EDX sin usar).
void Construct00CE0B00(void*, void* self) { reinterpret_cast<void(__fastcall*)(void*)>(Map(0xCE0B00))(self); }
void Destruct00CE1160(void*, void* self) { reinterpret_cast<void(__fastcall*)(void*)>(Map(0xCE1160))(self); }
bool Initialise00CE3560(void*, void* self, u32 a, u32 b, u32 c) {
    return reinterpret_cast<u8(__fastcall*)(void*, void*, u32, u32, u32)>(Map(0xCE3560))(self, nullptr, a, b, c) != 0;
}
void DeleteChild00CEBE90(void*, void* self, u32 child) {
    reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(Map(0xCEBE90))(self, nullptr, child);
}
void* Create00CEF2F0(void*, void* factory, u32 metadata, void* parent, u32 b, u32 c) {
    return reinterpret_cast<void*(__fastcall*)(void*, void*, u32, void*, u32, u32)>(Map(0xCEF2F0))(
        factory, nullptr, metadata, parent, b, c);
}
void Free00CFA900(void*, void* pool, void* sound, u32 bank) {
    reinterpret_cast<void(__fastcall*)(void*, void*, void*, u32)>(Map(0xCFA900))(pool, nullptr, sound, bank);
}

// fragDrawable: 0x00552230 recibe this en EDI; 0x006361C0 en ESI (y un argumento, ret 4).
void Destructor00552230(void*, void* self) { Regs r = {}; r.edi = U32(self); Call(r, Map(0x552230)); }
void BaseConstructor006361C0(void*, void* self, u32 argument) {
    Regs r = {}; r.esi = U32(self);
    const u32 a[] = { argument }; Call(r, Map(0x6361C0), a);
}
// El campo en EAX.
void Fixup00553350(void*, void* field) { Regs r = {}; r.eax = U32(field); Call(r, Map(0x553350)); }
void Fixup00553660(void*, void* field) { Regs r = {}; r.eax = U32(field); Call(r, Map(0x553660)); }
// Raíz en EAX y puntero a la clave en ECX.
u32 Find00553560(void*, const void* root, const u32* key) {
    Regs r = {}; r.eax = U32(root); r.ecx = U32(key); Call(r, Map(0x553560)); return r.eax;
}
}  // namespace

rage::audWrapperSoundDependencies MakeaudWrapperSoundDependencies() {
    return { nullptr, Address(0xDDFF6C), Global(0x171903C), Global(0x1719060), Map(0x1716F18), Map(0x1718F78),
             Construct00CE0B00, Destruct00CE1160, Initialise00CE3560, DeleteChild00CEBE90, Create00CEF2F0, Free00CFA900 };
}

rage::audVariableCurveSoundDependencies MakeaudVariableCurveSoundDependencies() {
    rage::audVariableCurveSoundDependencies d = {};
    d.vtable00DDF3A4 = Address(0xDDF3A4);
    d.object01716F18 = Map(0x1716F18);
    d.object01718F78 = Map(0x1718F78);
    d.global0171903C = Global(0x171903C);
    d.global01719060 = Global(0x1719060);
    Bind(d.audSoundConstruct, 0xCE0B00);
    Bind(d.curveConstruct, 0xCE4330);
    Bind(d.audSoundInit, 0xCE3560);
    Bind(d.create00CEF2F0, 0xCEF2F0);
    Bind(d.setChild, 0xCE1110);
    Bind(d.curveInit, 0xCE4A50);
    Bind(d.audSoundDestruct, 0xCE1160);
    Bind(d.deleteChild, 0xCEBE90);
    Bind(d.release00CFA900, 0xCFA900);
    return d;
}

rage::fragDrawableDependencies MakefragDrawableDependencies() {
    rage::fragDrawableDependencies d = {};
    d.resource = MakedatResourceDependencies();
    d.destructor00552230 = Destructor00552230;
    d.baseConstructor006361C0 = BaseConstructor006361C0;
    Bind(d.fixup005535D0, 0x5535D0);
    Bind(d.fixup00552FE0, 0x552FE0);
    d.fixup00553350 = Fixup00553350;
    d.fixup00553660 = Fixup00553660;
    d.find00553560 = Find00553560;
    Bind(d.load00635500, 0x635500);
    d.vtable00EB813C = Address(0xEB813C);
    return d;
}

game::CVehicleFactoryNYDependencies MakeCVehicleFactoryNYDependencies() {
    game::CVehicleFactoryNYDependencies d = {};
    d.memory = MakeengineMemoryDependencies();
    d.vtable00E9ED50 = Address(0xE9ED50);
    d.global0108E010 = Global(0x108E010);
    d.modelInfos015F73B0 = static_cast<void* const*>(Map(0x15F73B0));
    d.constant00E93650 = Global(0xE93650);
    d.constant00E93F30 = static_cast<const char*>(Map(0xE93F30));
    d.global018A82FD = static_cast<const u8*>(Map(0x18A82FD));
    d.object011DC4B0 = Map(0x11DC4B0);
    d.object018EDB70 = Map(0x18EDB70);
    Bind(d.destruct00973BE0, 0x973BE0);
    Bind(d.create00973AF0, 0x973AF0);
    Bind(d.query00462F90, 0x462F90);
    Bind(d.call00443FB0, 0x443FB0);
    Bind(d.value00833900, 0x833900);
    Bind(d.call009E6BD0, 0x9E6BD0);
    Bind(d.parse00973990, 0x973990);
    return d;
}

game::CAnimPlayerDependencies MakeCAnimPlayerDependencies() {
    game::CAnimPlayerDependencies d = {};
    d.memory = MakeengineMemoryDependencies();
    d.vtable00D8ACB8 = Address(0xD8ACB8);
    d.vtable00D8ACA4 = Address(0xD8ACA4);
    d.function00C28820 = Address(0xC28820);
    d.constant00EBDED4 = Float(0xEBDED4);
    d.constant00D50398 = Float(0xD50398);
    d.constant00D886BC = Float(0xD886BC);
    d.constant00D50978 = Float(0xD50978);
    d.global011DDE7C = Float(0x11DDE7C);
    d.global016397C8 = static_cast<CPool* const*>(Map(0x16397C8));
    Bind(d.release009C0A70, 0x9C0A70);
    Bind(d.construct0050B710, 0x50B710);
    return d;
}

}  // namespace reiv::hooks
