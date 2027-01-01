// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro quedan nulos: solo los usan sitios bloqueados.
#include "Replacements.h"
#include "ReplacementsBatch6.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }
u32* Global(u32 va) { return static_cast<u32*>(Map(va)); }
const float* Constant(u32 va) { return static_cast<const float*>(Map(va)); }
void Normalize0042F5D0(void*, float* vector) { reinterpret_cast<void(__fastcall*)(float*)>(Map(0x42F5D0))(vector); }
}  // namespace

rage::rageShaderMaterialDependencies MakeShaderMaterialDependencies() {
    rage::rageShaderMaterialDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBB514 = Address(0xEBB514);
    d.global018A8744 = Global(0x18A8744);
    Bind(d.duplicate0051F940, 0x51F940);
    Bind(d.string00E051E8, 0xE051E8);
    Bind(d.string00E051F8, 0xE051F8);
    return d;
}

rage::parStreamOutXmlDependencies MakeparStreamOutXmlDependencies() {
    rage::parStreamOutXmlDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB9ED8 = Address(0xEB9ED8);
    d.vtable00EB9EA4 = Address(0xEB9EA4);
    Bind(d.settings019AB8DC, 0x19AB8DC);
    Bind(d.base64Alphabet00FE7738, 0xFE7738);
    Bind(d.write005B5180, 0x5B5180);
    Bind(d.print005B5360, 0x5B5360);
    return d;
}

game::CReplayButtonDependencies MakeCReplayButtonDependencies() {
    game::CReplayButtonDependencies d = {};
    d.vtable00DBBDEC = Address(0xDBBDEC);
    d.vtable00DBAE0C = Address(0xDBAE0C);
    d.name00DBBB4C = Address(0xDBBB4C);
    Bind(d.global016D8260, 0x16D8260);
    Bind(d.global00FDCEA4, 0xFDCEA4);
    Bind(d.global00FDCEAC, 0xFDCEAC);
    Bind(d.global00FDCEA8, 0xFDCEA8);
    Bind(d.global00FDCEB0, 0xFDCEB0);
    Bind(d.allocate004011D0, 0x4011D0);
    Bind(d.free005B1C10, 0x5B1C10);
    Bind(d.load008534A0, 0x8534A0);
    Bind(d.release008523E0, 0x8523E0);
    Bind(d.assign00852440, 0x852440);
    Bind(d.bind00852480, 0x852480);
    Bind(d.end00852500, 0x852500);
    Bind(d.draw00853160, 0x853160);
    Bind(d.color00869CA0, 0x869CA0);
    Bind(d.select006220F0, 0x6220F0);
    Bind(d.call00C3BDE0, 0xC3BDE0);
    Bind(d.call00C3BEA0, 0xC3BEA0);
    return d;
}

rage::ptxDomainChildDependencies MakeptxDomainChildDependencies() {
    rage::ptxDomainChildDependencies d = {};
    d.vtable00EB85C0 = Address(0xEB85C0);
    d.vtable00EB8600 = Address(0xEB8600);
    d.global00E93650 = Constant(0xE93650);
    d.global00EBE440 = Constant(0xEBE440);
    d.global00EBE274 = Constant(0xEBE274);
    d.global00EBE128 = Constant(0xEBE128);
    d.global0108BCB0 = Global(0x108BCB0);
    d.global018A848C = Global(0x18A848C);
    d.global018A8490 = Global(0x18A8490);
    d.threadSlots = Slots;
    d.call0042F5D0 = Normalize0042F5D0;
    return d;
}

rage::crCreatureComponentBlendShapesTypes::BlendShapesDependencies MakeBlendShapesDependencies() {
    rage::crCreatureComponentBlendShapesTypes::BlendShapesDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB951C = Address(0xEB951C);
    d.vtable00EB94EC = Address(0xEB94EC);
    d.descriptor01089FAC = Address(0x1089FAC);
    Bind(d.call0043B4C0, 0x43B4C0);
    Bind(d.call0043B540, 0x43B540);
    Bind(d.call00635C50, 0x635C50);
    Bind(d.call00635B80, 0x635B80);
    return d;
}

}  // namespace reiv::hooks
