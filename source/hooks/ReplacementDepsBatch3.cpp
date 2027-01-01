// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro quedan nulos: solo los usan sitios bloqueados.
#include "Replacements.h"
#include "ReplacementsBatch3.h"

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
    return d;
}

rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies MakeExtraDofsDependencies() {
    rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB9550 = Address(0xEB9550);
    d.vtable00EB94EC = Address(0xEB94EC);
    d.vtable00EB94D4 = Address(0xEB94D4);
    d.descriptor01089FBC = Address(0x1089FBC);
    return d;
}

rage::crmtRequestDependencies MakecrmtRequestDependencies() {
    rage::crmtRequestDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6D64 = Address(0xEB6D64);
    d.vtable00EB6B98 = Address(0xEB6B98);
    d.vtable00D52950 = Address(0xD52950);
    return d;
}

rage::crmtRequestExtrapolateDependencies MakecrmtRequestExtrapolateDependencies() {
    rage::crmtRequestExtrapolateDependencies d = {};
    d.source.request = MakecrmtRequestDependencies();
    d.vtable00EB6EC4 = Address(0xEB6EC4);
    return d;
}

rage::crmtRequestFrameDependencies MakecrmtRequestFrameDependencies() {
    rage::crmtRequestFrameDependencies d = {};
    d.request = MakecrmtRequestDependencies();
    d.vtable00EB6ED4 = Address(0xEB6ED4);
    return d;
}

}  // namespace reiv::hooks
