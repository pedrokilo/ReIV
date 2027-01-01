// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro quedan nulos: solo los usan sitios bloqueados.
#include "Replacements.h"
#include "ReplacementsBatch4.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }
const u32* Global(u32 va) { return static_cast<const u32*>(Map(va)); }
}  // namespace

rage::rageShaderMaterialTemplateDependencies MakeMaterialTemplateDependencies() {
    rage::rageShaderMaterialTemplateDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBB520 = Address(0xEBB520);
    d.global018A874C = Global(0x18A874C);
    Bind(d.destroy00670C10, 0x670C10);
    Bind(d.destroy0066F9E0, 0x66F9E0);
    Bind(d.destroy006508F0, 0x6508F0);
    return d;
}

game::CHtmlNodeDependencies MakeHtmlNodeDependencies() {
    game::CHtmlNodeDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00E9EC78 = Address(0xE9EC78);
    Bind(d.lookup0043B4C0, 0x43B4C0);
    Bind(d.offset0043B540, 0x43B540);
    Bind(d.placeArray0043FC40, 0x43FC40);
    Bind(d.placeMember0044D760, 0x44D760);
    return d;
}

rage::crmtRequestAddSubtractDependencies MakecrmtRequestAddSubtractDependencies() {
    rage::crmtRequestAddSubtractDependencies d = {};
    d.source.request = MakecrmtRequestDependencies();
    d.vtable00EB6EB4 = Address(0xEB6EB4);
    Bind(d.call00515840, 0x515840);
    return d;
}

rage::crmtRequestBlendDependencies MakecrmtRequestBlendDependencies() {
    rage::crmtRequestBlendDependencies d = {};
    d.source.request = MakecrmtRequestDependencies();
    d.vtable00EB6EA4 = Address(0xEB6EA4);
    Bind(d.call00515FF0, 0x515FF0);
    return d;
}

rage::crmtRequestAnimationDependencies MakecrmtRequestAnimationDependencies() {
    rage::crmtRequestAnimationDependencies d = {};
    d.request = MakecrmtRequestDependencies();
    d.vtable00EB6D84 = Address(0xEB6D84);
    d.value00E93650 = Global(0xE93650);
    Bind(d.call0050EED0, 0x50EED0);
    return d;
}

rage::SkyDomeDependencies MakeSkyDomeDependencies() {
    rage::SkyDomeDependencies d = {};
    d.vtable00DC4D64 = Address(0xDC4D64);
    d.vtable00D52950 = Address(0xD52950);
    d.global00D8F340 = Global(0xD8F340);
    d.global00DC4D5C = Global(0xDC4D5C);
    d.global00D7817C = Global(0xD7817C);
    d.threadSlots = Slots;
    Bind(d.construct0052C1B0, 0x52C1B0);
    Bind(d.construct0054A220, 0x54A220);
    Bind(d.destruct0052C330, 0x52C330);
    Bind(d.release0061FEE0, 0x61FEE0);
    Bind(d.destruct0052E6F0, 0x52E6F0);  // original: su reconstruccion esta bloqueada
    return d;
}

}  // namespace reiv::hooks
