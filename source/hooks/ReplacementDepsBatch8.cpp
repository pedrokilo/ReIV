// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch8.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }

// 0x005C9930: petición en EAX y búfer en EDI.
u32 Issue005C9930(void* request, void* buffer) {
    Regs r = {}; r.eax = U32(request); r.edi = U32(buffer); Call(r, Map(0x5C9930)); return r.eax;
}
void Sleep00D4D268(void*, u32 milliseconds) {
    (*static_cast<void(__stdcall**)(u32)>(Map(0xD4D268)))(milliseconds);
}
void Copy00D10D10(void*, void* to, const void* from, u32 size) {
    reinterpret_cast<void(__cdecl*)(void*, const void*, u32)>(Map(0xD10D10))(to, from, size);
}
void Call006242D0(void*) { reinterpret_cast<void(__cdecl*)()>(Map(0x6242D0))(); }
void Call00D0CA92(void*, u32 function) { reinterpret_cast<void(__cdecl*)(u32)>(Map(0xD0CA92))(function); }
// 0x006237D0: cola en EAX y recurso en EDI.
void Call006237D0(void*, u32 queue, void* resource) {
    Regs r = {}; r.eax = queue; r.edi = U32(resource); Call(r, Map(0x6237D0));
}
void Call0064F0E0(void*, void* self) { Regs r = {}; r.esi = U32(self); Call(r, Map(0x64F0E0)); }
void Call0064F120(void*, void* self) { Regs r = {}; r.edi = U32(self); Call(r, Map(0x64F120)); }
// Objeto en EAX y global en EDI.
template <u32 Va> void __cdecl Register(void* object, u32 global) {
    Regs r = {}; r.eax = U32(object); r.edi = global; Call(r, Map(Va));
}
// Primer argumento en EAX y el segundo en la pila (ret 4).
void __cdecl Call00548C70(u32 global, u32 value) {
    Regs r = {}; r.eax = global;
    const u32 a[] = { value }; Call(r, Map(0x548C70), a);
}
void __cdecl Load00575FD0(void* item, void* owner) {
    Regs r = {}; r.eax = U32(item);
    const u32 a[] = { U32(owner) }; Call(r, Map(0x575FD0), a);
}
}  // namespace

rage::pgBasicSchedulerDependencies MakepgBasicSchedulerDependencies() {
    rage::pgBasicSchedulerDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBA17C = Address(0xEBA17C);
    d.global018A860C = static_cast<u32*>(Map(0x18A860C));
    d.constant00EBDECC = static_cast<const float*>(Map(0xEBDECC));
    d.issue005C9930 = Issue005C9930;
    return d;
}

rage::grcIndexBufferD3DDependencies MakegrcIndexBufferD3DDependencies() {
    rage::grcIndexBufferD3DDependencies d = {};
    d.vtable00EBB4D4 = Address(0xEBB4D4);
    d.vtable00EBB320 = Address(0xEBB320);
    d.vtable00D52950 = Address(0xD52950);
    d.queue019AF3A8 = Address(0x19AF3A8);
    d.function00D49250 = Address(0xD49250);
    d.listHead018A8738 = static_cast<u32*>(Map(0x18A8738));
    d.bytes018A8730 = static_cast<u32*>(Map(0x18A8730));
    d.alignedBytes018A8734 = static_cast<u32*>(Map(0x18A8734));
    d.flag018A8627 = static_cast<const u8*>(Map(0x18A8627));
    d.flag018A8634 = static_cast<const u8*>(Map(0x18A8634));
    d.mode00FC7E7B = static_cast<const u8*>(Map(0xFC7E7B));
    d.initFlags01A4FBC4 = static_cast<u32*>(Map(0x1A4FBC4));
    d.device0188AB48 = static_cast<void* const*>(Map(0x188AB48));
    d.threadSlots = Slots;
    d.sleep = Sleep00D4D268;
    d.copy00D10D10 = Copy00D10D10;
    d.call006242D0 = Call006242D0;
    d.call00D0CA92 = Call00D0CA92;
    d.call006237D0 = Call006237D0;
    d.call0064F0E0 = Call0064F0E0;
    d.call0064F120 = Call0064F120;
    return d;
}

rage::ProceduralTextureVerletWaterDependencies MakeProceduralTextureVerletWaterDependencies() {
    rage::ProceduralTextureVerletWaterDependencies d = {};
    d.vtable00EB807C = Address(0xEB807C);
    d.vtable00EB7FE0 = Address(0xEB7FE0);
    d.vtable00D52950 = Address(0xD52950);
    d.vtable00EB7FFC = Address(0xEB7FFC);
    d.vtable00EB801C = Address(0xEB801C);
    d.vtable00EB803C = Address(0xEB803C);
    d.function00549100 = Address(0x549100);
    d.function0054B230 = Address(0x54B230);
    d.function0054B240 = Address(0x54B240);
    d.global00DCE034 = static_cast<const u32*>(Map(0xDCE034));
    d.global01084450 = static_cast<const u32*>(Map(0x1084450));
    d.global00E03490 = static_cast<const u32*>(Map(0xE03490));
    d.global00E93650 = static_cast<const u32*>(Map(0xE93650));
    d.global00EBE13C = static_cast<const u32*>(Map(0xEBE13C));
    d.global00EBDFE4 = static_cast<const u32*>(Map(0xEBDFE4));
    d.global00E91DB4 = static_cast<const u32*>(Map(0xE91DB4));
    d.global018A8630 = static_cast<void* const*>(Map(0x18A8630));
    d.global019AC988 = static_cast<const u32*>(Map(0x19AC988));
    d.global018A8454 = static_cast<const u32*>(Map(0x18A8454));
    d.threadSlots = Slots;
    d.register0054AEE0 = Register<0x54AEE0>;
    d.register0054AF90 = Register<0x54AF90>;
    d.register0054B040 = Register<0x54B040>;
    d.call00548C70 = Call00548C70;
    Bind(d.compare005AFA50, 0x5AFA50);
    Bind(d.render00549B60, 0x549B60);
    Bind(d.load00575E60, 0x575E60);
    d.load00575FD0 = Load00575FD0;
    return d;
}

}  // namespace reiv::hooks
