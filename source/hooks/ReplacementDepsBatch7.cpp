// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch7.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }
const u32* Global(u32 va) { return static_cast<const u32*>(Map(va)); }
void VectorDestroy00401240(void*, void* array, u32 size, u32 count, u32 destructor) {
    reinterpret_cast<void(__stdcall*)(void*, u32, u32, u32)>(Map(0x401240))(array, size, count, destructor);
}

// Originales con argumentos en registro (convención comprobada contra el ejecutable).
void Call0069AEA0(void*, void* self, float* out1, u32 first, u32 second, float* out2, float* out3, float* out4,
    float* out5) {
    Regs r = {}; r.esi = U32(self); r.edi = U32(out1);
    const u32 a[] = { first, second, U32(out2), U32(out3), U32(out4), U32(out5) }; Call(r, Map(0x69AEA0), a);
}
const u32* __cdecl MapFind005CF940(void* map, const char* const* name) {
    Regs r = {}; r.edi = U32(map);
    const u32 a[] = { U32(name) }; Call(r, Map(0x5CF940), a); return Ptr<const u32>(r.eax);
}
u32* __cdecl MapInsert005CF9C0(void* map, const char* const* name) {
    Regs r = {}; r.eax = U32(map);
    const u32 a[] = { U32(name) }; Call(r, Map(0x5CF9C0), a); return Ptr<u32>(r.eax);
}
u32 __cdecl Encoding005B95E0(const char* name) { Regs r = {}; r.eax = U32(name); Call(r, Map(0x5B95E0)); return r.eax; }
std::int32_t __cdecl ReadData005B6990(std::int32_t type, std::int32_t size, void* self, void* data) {
    Regs r = {}; r.eax = static_cast<u32>(type); r.ecx = static_cast<u32>(size);
    const u32 a[] = { U32(self), U32(data) }; Call(r, Map(0x5B6990), a); return static_cast<std::int32_t>(r.eax);
}
}  // namespace

rage::phSleepDependencies MakephSleepDependencies() {
    rage::phSleepDependencies d = {};
    d.vtable00EBBCE0 = Address(0xEBBCE0);
    d.destructor006975C0 = Address(0x6975C0);
    d.global00FD2858 = Global(0xFD2858);
    d.global00FD285C = Global(0xFD285C);
    d.global010BF564 = Global(0x10BF564);
    d.slot1Entry00EBBCE4 = static_cast<const void* const*>(Map(0xEBBCE4));
    d.threadSlots = Slots;
    d.call00401240 = VectorDestroy00401240;
    d.call0069AEA0 = Call0069AEA0;
    return d;
}

rage::phRopeContactDependencies MakephRopeContactDependencies() {
    rage::phRopeContactDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBCA64 = Address(0xEBCA64);
    d.threshold00DCC5D0 = static_cast<const float*>(Map(0xDCC5D0));
    return d;
}

rage::parStreamOutRbfDependencies MakeparStreamOutRbfDependencies() {
    rage::parStreamOutRbfDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBA3D8 = Address(0xEBA3D8);
    d.vtable00EB9EA4 = Address(0xEB9EA4);
    Bind(d.destroyMap0051F8B0, 0x51F8B0);
    Bind(d.write005B5180, 0x5B5180);
    Bind(d.flush005B52F0, 0x5B52F0);
    Bind(d.findAttribute005B35B0, 0x5B35B0);
    Bind(d.report005A8CB0, 0x5A8CB0);
    d.mapFind005CF940 = MapFind005CF940;
    d.mapInsert005CF9C0 = MapInsert005CF9C0;
    d.encodingFromName005B95E0 = Encoding005B95E0;
    return d;
}

rage::parStreamInXmlDependencies MakeparStreamInXmlDependencies() {
    rage::parStreamInXmlDependencies d = {};
    d.vtable00EB9EAC = Address(0xEB9EAC);
    Bind(d.read005B5080, 0x5B5080);
    Bind(d.parseElement005B6B20, 0x5B6B20);
    d.readData005B6990 = ReadData005B6990;
    return d;
}

}  // namespace reiv::hooks
