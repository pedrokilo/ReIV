// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch4.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }
const u32* Global(u32 va) { return static_cast<const u32*>(Map(va)); }

// Originales con argumentos en registro (convención comprobada contra el ejecutable).
void Replace00510D50(void* oldNode, void* newNode, u32 flag) {
    Regs r = {}; r.eax = U32(oldNode); r.edi = U32(newNode);
    const u32 a[] = { flag }; Call(r, Map(0x510D50), a);
}
void Detach00510CC0(void* node) { Regs r = {}; r.eax = U32(node); Call(r, Map(0x510CC0)); }
void Refresh0050CB00(void* node) { Regs r = {}; r.eax = U32(node); Call(r, Map(0x50CB00)); }
void __cdecl Init005160F0(void* node, u32 field28, u32 field1C, u32 field20, u32 field24, u32 field2C) {
    Regs r = {}; r.esi = U32(node); r.edi = field28;
    const u32 a[] = { field1C, field20, field24, field2C }; Call(r, Map(0x5160F0), a);
}
void Init0050F020(void* node, void* value14, u32 value18, u32 value1C) {
    Regs r = {}; r.esi = U32(node); r.edi = U32(value14);
    const u32 a[] = { value18, value1C }; Call(r, Map(0x50F020), a);
}
void __cdecl Destroy0052E8B0(void* object) { Regs r = {}; r.esi = U32(object); Call(r, Map(0x52E8B0)); }
void __cdecl Destruct0054A2E0(void* object) { Regs r = {}; r.esi = U32(object); Call(r, Map(0x54A2E0)); }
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
    d.source.call00510D50 = Replace00510D50;
    d.source.call00510CC0 = Detach00510CC0;
    d.source.call0050CB00 = Refresh0050CB00;
    return d;
}

rage::crmtRequestBlendDependencies MakecrmtRequestBlendDependencies() {
    rage::crmtRequestBlendDependencies d = {};
    d.source.request = MakecrmtRequestDependencies();
    d.vtable00EB6EA4 = Address(0xEB6EA4);
    Bind(d.call00515FF0, 0x515FF0);
    d.source.call00510D50 = Replace00510D50;
    d.source.call00510CC0 = Detach00510CC0;
    d.source.call0050CB00 = Refresh0050CB00;
    d.call005160F0 = Init005160F0;
    return d;
}

rage::crmtRequestAnimationDependencies MakecrmtRequestAnimationDependencies() {
    rage::crmtRequestAnimationDependencies d = {};
    d.request = MakecrmtRequestDependencies();
    d.vtable00EB6D84 = Address(0xEB6D84);
    d.value00E93650 = Global(0xE93650);
    Bind(d.call0050EED0, 0x50EED0);
    d.call00510D50 = Replace00510D50;
    d.call0050F020 = Init0050F020;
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
    d.destroy0052E8B0 = Destroy0052E8B0;
    d.destruct0054A2E0 = Destruct0054A2E0;
    return d;
}

}  // namespace reiv::hooks
