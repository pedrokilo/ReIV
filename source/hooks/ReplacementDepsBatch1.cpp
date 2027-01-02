// Enlaces de las dependencias de la tanda 1 a las direcciones del juego (hooks::Map).
// Las llamadas con convención por registro no se pueden enlazar en C++: quedan nulas y
// los sitios que las usan están bloqueados.
#include "Replacements.h"
#include "ReplacementsBatch1.h"
#include "Bridge.h"

namespace reiv::hooks {

abi::ThreadSlots ThreadSlotsBinding = abi::CurrentThreadSlots;

namespace {
using u32 = std::uint32_t;
template <class F> F At(u32 va) { return reinterpret_cast<F>(Map(va)); }
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }

void Resize(void*, void* array, u32 count) {
    At<void(__fastcall*)(void*, void*, u32)>(0x58BB10)(array, nullptr, count);
}
void Copy(void*, void* destination, const void* source, u32 size) {
    At<void(__cdecl*)(void*, const void*, u32)>(0xD10D10)(destination, source, size);
}
void DestroyNode(void*, void* node) { At<void(__fastcall*)(void*, void*)>(0x58C9C0)(node, nullptr); }
u32 CompareIds(void*, const void* first, const void* second) {
    return At<u32(__cdecl*)(const void*, const void*)>(0x404CE0)(first, second);
}
void ReleaseMemory(void*, void* memory) { At<void(__cdecl*)(void*)>(0x5B1C10)(memory); }
void Notify(void*, void* receiver, u32 argument) {
    At<void(__fastcall*)(void*, void*, u32)>(0xB4D3B0)(receiver, nullptr, argument);
}
void Deliver(void*, void* receiver, const u32* a) {
    At<void(__fastcall*)(void*, void*, u32, u32, u32, u32, u32, u32, u32)>(0xB4E290)(
        receiver, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
}

// Originales con argumentos en registro (convención comprobada contra el ejecutable).
void Call0061DE90(void*, void* array, u32 count) {
    Regs r = {}; r.edi = U32(array);
    const u32 a[] = { count }; Call(r, Map(0x61DE90), a);
}
void Call006709C0(void*, u32 count, void* array) {
    Regs r = {}; r.eax = count;
    const u32 a[] = { U32(array) }; Call(r, Map(0x6709C0), a);
}
void Call0050C890(void*, void* object, void* argument) {
    Regs r = {}; r.esi = U32(object);
    const u32 a[] = { U32(argument) }; Call(r, Map(0x50C890), a);
}
void Call0058CAB0(void*, void* node, u32 source, u32 first, u32 second) {
    Regs r = {}; r.edi = U32(node);
    const u32 a[] = { source, first, second }; Call(r, Map(0x58CAB0), a);
}
}  // namespace

rage::ptxTimeLineDependencies MakeptxTimeLineDependencies() {
    rage::ptxTimeLineDependencies d = {};
    d.threadSlots = Slots;
    d.g018A857C = static_cast<const std::uint32_t*>(Map(0x18A857C));
    d.vtable00EB89C4 = Address(0xEB89C4);
    return d;
}

rage::rageShaderMaterialGroupDependencies MakerageShaderMaterialGroupDependencies() {
    rage::rageShaderMaterialGroupDependencies d = {};
    d.threadSlots = Slots;
    d.g018A879C = static_cast<const std::uint32_t*>(Map(0x18A879C));
    d.vtable00EBB980 = Address(0xEBB980);
    d.call0061DE90 = Call0061DE90;
    d.call006709C0 = Call006709C0;
    return d;
}

rage::crExpressionProcessorTypes::ExpressionFilterDependencies MakeExpressionFilterDependencies() {
    rage::crExpressionProcessorTypes::ExpressionFilterDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00D52950 = Address(0xD52950);
    return d;
}

rage::crWeightSetDependencies MakecrWeightSetDependencies() {
    rage::crWeightSetDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB94E4 = Address(0xEB94E4);
    d.vtable00D52950 = Address(0xD52950);
    d.call0058BB10 = Resize;
    return d;
}

rage::crmtMotionTreeDependencies MakecrmtMotionTreeDependencies() {
    rage::crmtMotionTreeDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6C5C = Address(0xEB6C5C);
    d.vtable00D52950 = Address(0xD52950);
    d.call0050C890 = Call0050C890;
    return d;
}

ART::AgentComponentsManagerDependencies MakeAgentComponentsManagerDependencies() {
    ART::AgentComponentsManagerDependencies d = {};
    d.threadSlots = Slots;
    d.address00E16AF4 = Address(0xE16AF4);
    d.address00E16AF8 = Address(0xE16AF8);
    d.address00E16AFC = Address(0xE16AFC);
    d.address00E16B00 = Address(0xE16B00);
    d.address00E16B04 = Address(0xE16B04);
    d.address00E16B08 = Address(0xE16B08);
    d.address00E16B0C = Address(0xE16B0C);
    d.address00E16B10 = Address(0xE16B10);
    d.vtable00EBA5FC = Address(0xEBA5FC);
    d.vtable00EBA5EC = Address(0xEBA5EC);
    d.call00D10D10 = Copy;
    return d;
}

ART::AssetManagerDependencies MakeAssetManagerDependencies() {
    ART::AssetManagerDependencies d = {};
    d.threadSlots = Slots;
    d.address00E16A90 = Address(0xE16A90);
    d.address00E16A94 = Address(0xE16A94);
    d.address00E16A98 = Address(0xE16A98);
    d.address00E16A9C = Address(0xE16A9C);
    d.vtable00EBA60C = Address(0xEBA60C);
    d.vtable00EBA5EC = Address(0xEBA5EC);
    d.call00D10D10 = Copy;
    return d;
}

rage::crmtFrameBufferDynamicDependencies MakecrmtFrameBufferDynamicDependencies() {
    rage::crmtFrameBufferDynamicDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6FA0 = Address(0xEB6FA0);
    d.vtable00D83F34 = Address(0xD83F34);
    d.vtable00EB94D4 = Address(0xEB94D4);
    d.deleteCriticalSection = static_cast<void (__stdcall* const*)(void*)>(Map(0xD4D234));
    d.enterCriticalSection = static_cast<void (__stdcall* const*)(void*)>(Map(0xD4D240));
    d.leaveCriticalSection = static_cast<void (__stdcall* const*)(void*)>(Map(0xD4D23C));
    d.call0058C9C0 = DestroyNode;
    d.call0058CAB0 = Call0058CAB0;
    return d;
}

game::CMediaStreamReaderCallbackDependencies MakeCMediaStreamReaderCallbackDependencies() {
    game::CMediaStreamReaderCallbackDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00DA8D3C = Address(0xDA8D3C);
    d.address00E9E5B0 = static_cast<const void*>(Map(0xE9E5B0));
    d.g017237B0 = static_cast<const std::uint32_t*>(Map(0x17237B0));
    d.interlockedIncrement = static_cast<long (__stdcall* const*)(long*)>(Map(0xD4D24C));
    d.interlockedDecrement = static_cast<long (__stdcall* const*)(long*)>(Map(0xD4D244));
    d.setEvent = static_cast<int (__stdcall* const*)(void*)>(Map(0xD4D250));
    d.call00404CE0 = CompareIds;
    d.call005B1C10 = ReleaseMemory;
    d.call00B4D3B0 = Notify;
    d.call00B4E290 = Deliver;
    return d;
}

}  // namespace reiv::hooks
