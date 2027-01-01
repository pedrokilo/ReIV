// Enlaces de las dependencias a las direcciones del juego (hooks::Map).
#include "Replacements.h"
#include "ReplacementsBatch2.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
template <class F> F At(u32 va) { return reinterpret_cast<F>(Map(va)); }
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }

void InitMember(void*, void* self) { At<void(__fastcall*)(void*, void*)>(0x881F20)(self, nullptr); }
void Call882800(void*, u32 value) { At<void(__cdecl*)(u32)>(0x882800)(value); }
std::uint64_t PhysicalMemory(void*) { return At<std::uint64_t(__cdecl*)()>(0x5A8A80)(); }
void ReleaseMemory(void*, void* memory) { At<void(__cdecl*)(void*)>(0x5B1C10)(memory); }
void DestroyBase(void*, void* self) { At<void(__fastcall*)(void*, void*)>(0x59BCA0)(self, nullptr); }
void ConstructArray(void*, void* array, u32 size, u32 count, u32 constructor) {
    At<void(__stdcall*)(void*, u32, u32, u32)>(0x401020)(array, size, count, constructor);
}
}  // namespace

rage::CPostFXDependencies MakeCPostFXDependencies() {
    rage::CPostFXDependencies d = {};
    d.vtable00D666C8 = Address(0xD666C8);
    d.global00D50398 = static_cast<const std::uint32_t*>(Map(0xD50398));
    d.global011E8F10 = static_cast<std::uint8_t*>(Map(0x11E8F10));
    d.global011E8F12 = static_cast<std::uint8_t*>(Map(0x11E8F12));
    d.call00881F20 = InitMember;
    d.call00882800 = Call882800;
    d.call005A8A80 = PhysicalMemory;
    d.call005B1C10 = ReleaseMemory;
    d.call0059BCA0 = DestroyBase;
    return d;
}

rage::crmtComposerOptimizedDataDependencies MakecrmtComposerOptimizedDataDependencies() {
    rage::crmtComposerOptimizedDataDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6B88 = Address(0xEB6B88);
    d.vtable00EB6B78 = Address(0xEB6B78);
    d.vtable00D52950 = Address(0xD52950);
    d.call00401020 = ConstructArray;
    d.constructor0050A640 = Address(0x50A640);
    d.constructor00512990 = Address(0x512990);
    return d;
}

rage::crmtComposerOptimizedTypes::CombiningFilterDependencies MakeCombiningFilterDependencies() {
    rage::crmtComposerOptimizedTypes::CombiningFilterDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6F70 = Address(0xEB6F70);
    d.vtable00EB6F88 = Address(0xEB6F88);
    d.vtable00D52950 = Address(0xD52950);
    d.construct005133F0 = At<void* (__fastcall*)(void*, void*)>(0x5133F0);
    return d;
}

rage::crmtObserverFunctorDependencies MakecrmtObserverFunctorDependencies() {
    rage::crmtObserverFunctorDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EB6BAC = Address(0xEB6BAC);
    d.vtable00EB6B98 = Address(0xEB6B98);
    d.vtable00D52950 = Address(0xD52950);
    return d;
}

}  // namespace reiv::hooks
