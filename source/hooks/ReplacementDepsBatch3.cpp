// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch3.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
template <class F> F At(u32 va) { return reinterpret_cast<F>(Map(va)); }
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }

void Destroy0064FED0(void* node, void*) { At<void(__fastcall*)(void*, void*)>(0x64FED0)(node, nullptr); }
void Call00584880(void*, void* self, void* member) { At<void(__stdcall*)(void*, void*)>(0x584880)(self, member); }
void Call005803B0(void*, void* member, float key, const float* value) {
    At<void(__stdcall*)(void*, float, const float*)>(0x5803B0)(member, key, value);
}
void Call0055CE20(void*, void* self) { At<void(__fastcall*)(void*, void*)>(0x55CE20)(self, nullptr); }

// Originales con argumentos en registro (convención comprobada contra el ejecutable).
void Call0055CCF0(void*, void* member) { Regs r = {}; r.esi = U32(member); Call(r, Map(0x55CCF0)); }
void Call005802A0(void*, void* member) { Regs r = {}; r.esi = U32(member); Call(r, Map(0x5802A0)); }
void Call00566A00(void*, u32 capacity, void* elements) {
    Regs r = {}; r.eax = capacity;
    const u32 a[] = { U32(elements) }; Call(r, Map(0x566A00), a);
}
void Call00585000(void*, void* array, void* resource) {
    Regs r = {}; r.edi = U32(array);
    const u32 a[] = { U32(resource) }; Call(r, Map(0x585000), a);
}
void Call00584610(void*, void* member, void* resource) {
    Regs r = {}; r.edi = U32(member); r.eax = U32(resource); Call(r, Map(0x584610));
}
u32 Call00524C80(void* reference) { Regs r = {}; r.eax = U32(reference); Call(r, Map(0x524C80)); return r.eax; }
u32 Call0058E1F0(void* const* holder, void* argument, void* filter) {
    Regs r = {}; r.edi = U32(filter);
    const u32 a[] = { U32(holder), U32(argument) }; Call(r, Map(0x58E1F0), a); return r.eax;
}
u32 Call0058CAB0(void* destination, void* source, u32 flag, u32 argument) {
    Regs r = {}; r.edi = U32(destination);
    const u32 a[] = { U32(source), flag, argument }; Call(r, Map(0x58CAB0), a); return r.eax;
}
u32 Call00592200(void* const* holder, void* source) {
    Regs r = {}; r.eax = U32(holder);
    const u32 a[] = { U32(source) }; Call(r, Map(0x592200), a); return r.eax;
}
u32 Call005922D0(void* source, void* const* holder) {
    Regs r = {}; r.eax = U32(source);
    const u32 a[] = { U32(holder) }; Call(r, Map(0x5922D0), a); return r.eax;
}
void Call00510DF0(void* observer, void* subject) {
    Regs r = {}; r.esi = U32(observer); r.edi = U32(subject); Call(r, Map(0x510DF0));
}
void Call00510D50(void* oldNode, void* newNode, u32 flag) {
    Regs r = {}; r.eax = U32(oldNode); r.edi = U32(newNode);
    const u32 a[] = { flag }; Call(r, Map(0x510D50), a);
}
void Call00510CC0(void* node) { Regs r = {}; r.eax = U32(node); Call(r, Map(0x510CC0)); }
void Call0050CB00(void* node) { Regs r = {}; r.eax = U32(node); Call(r, Map(0x50CB00)); }
void* Call005159F0(void* tree) { return At<void*(__cdecl*)(void*)>(0x5159F0)(tree); }
void* Call0050BB60(void* tree) { return At<void*(__cdecl*)(void*)>(0x50BB60)(tree); }
void Call0050BC30(void* node, u32 value1C, u32 value18, u32 value20, u32 value24, u32 value25) {
    Regs r = {}; r.esi = U32(node); r.ecx = value1C;
    const u32 a[] = { value18, value20, value24, value25 }; Call(r, Map(0x50BC30), a);
}
}  // namespace

rage::crFrameDependencies MakecrFrameDependencies() {
    rage::crFrameDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB94D4 = Address(0xEB94D4);
    d.vtable00D61B88 = Address(0xD61B88);
    d.vtable00D61BC4 = Address(0xD61BC4);
    d.vtable00DB8EEC = Address(0xDB8EEC);
    d.vtable00EB9494 = Address(0xEB9494);
    return d;
}

rage::rmPtfxShaderDependencies MakermPtfxShaderDependencies() {
    rage::rmPtfxShaderDependencies d = {};
    d.vtable00EB858C = Address(0xEB858C);
    d.global018A847C = static_cast<const std::uint32_t*>(Map(0x18A847C));
    d.threadSlots = Slots;
    return d;
}

rage::grmShaderPresetDependencies MakegrmShaderPresetDependencies() {
    rage::grmShaderPresetDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBB2F4 = Address(0xEBB2F4);
    d.vtable00D52950 = Address(0xD52950);
    d.destroy0064FED0 = reinterpret_cast<void(__fastcall*)(void*, void*)>(Map(0x64FED0));
    return d;
}

rage::ptxRulePropListDependencies MakeptxRulePropListDependencies() {
    rage::ptxRulePropListDependencies d = {};
    d.vtable00EB8750 = Address(0xEB8750);
    d.vtable00D52950 = Address(0xD52950);
    d.threadSlots = Slots;
    d.global018A8570 = static_cast<const std::uint32_t*>(Map(0x18A8570));
    d.call00584880 = Call00584880;
    d.call005803B0 = Call005803B0;
    d.call0055CE20 = Call0055CE20;
    d.call0055CCF0 = Call0055CCF0;
    d.call005802A0 = Call005802A0;
    d.call00566A00 = Call00566A00;
    d.call00585000 = Call00585000;
    d.call00584610 = Call00584610;
    return d;
}

rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies MakeExtraDofsDependencies() {
    rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB9550 = Address(0xEB9550);
    d.vtable00EB94EC = Address(0xEB94EC);
    d.vtable00EB94D4 = Address(0xEB94D4);
    d.descriptor01089FBC = Address(0x1089FBC);
    d.call00524C80 = Call00524C80;
    d.call0058E1F0 = Call0058E1F0;
    d.call0058CAB0 = Call0058CAB0;
    d.call00592200 = Call00592200;
    d.call005922D0 = Call005922D0;
    return d;
}

rage::crmtRequestDependencies MakecrmtRequestDependencies() {
    rage::crmtRequestDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6D64 = Address(0xEB6D64);
    d.vtable00EB6B98 = Address(0xEB6B98);
    d.vtable00D52950 = Address(0xD52950);
    d.call00510DF0 = Call00510DF0;
    return d;
}

rage::crmtRequestExtrapolateDependencies MakecrmtRequestExtrapolateDependencies() {
    rage::crmtRequestExtrapolateDependencies d = {};
    d.source.request = MakecrmtRequestDependencies();
    d.vtable00EB6EC4 = Address(0xEB6EC4);
    d.source.call00510D50 = Call00510D50;
    d.source.call00510CC0 = Call00510CC0;
    d.source.call0050CB00 = Call0050CB00;
    d.call0050BB60 = Call0050BB60;
    d.call0050BC30 = Call0050BC30;
    return d;
}

rage::crmtRequestFrameDependencies MakecrmtRequestFrameDependencies() {
    rage::crmtRequestFrameDependencies d = {};
    d.request = MakecrmtRequestDependencies();
    d.vtable00EB6ED4 = Address(0xEB6ED4);
    d.call005159F0 = Call005159F0;
    d.call00510D50 = Call00510D50;
    return d;
}

}  // namespace reiv::hooks
