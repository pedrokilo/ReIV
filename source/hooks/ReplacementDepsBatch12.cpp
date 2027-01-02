// Enlaces de la tanda 12 a las direcciones del juego (hooks::Map). Los externos que reciben argumentos en
// registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch1.h"
#include "ReplacementsBatch12.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
u32* Global(u32 va) { return static_cast<u32*>(Map(va)); }
const u8* Byte(u32 va) { return static_cast<const u8*>(Map(va)); }
const float* Float(u32 va) { return static_cast<const float*>(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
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
void ChildUpdate00CE1060(void*, void* child, u32 a, u32 b) {
    reinterpret_cast<void(__fastcall*)(void*, void*, u32, u32)>(Map(0xCE1060))(child, nullptr, a, b);
}
void ChildPlay00CE2AC0(void*, void* child, u32 argument) {
    reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(Map(0xCE2AC0))(child, nullptr, argument);
}
u32 FinishPlay00CE3480(void*, void* self) { return reinterpret_cast<u32(__fastcall*)(void*)>(Map(0xCE3480))(self); }
bool ChildPrepare00CE3140(void*, void* child, u32 argument) {
    return reinterpret_cast<u8(__fastcall*)(void*, void*, u32)>(Map(0xCE3140))(child, nullptr, argument) != 0;
}
void* Create00CEF2F0(void*, void* factory, u32 metadata, void* parent, u32 b, u32 c) {
    return reinterpret_cast<void*(__fastcall*)(void*, void*, u32, void*, u32, u32)>(Map(0xCEF2F0))(
        factory, nullptr, metadata, parent, b, c);
}
void Free00CFA900(void*, void* pool, void* sound, u32 bank) {
    reinterpret_cast<void(__fastcall*)(void*, void*, void*, u32)>(Map(0xCFA900))(pool, nullptr, sound, bank);
}
// cdecl; el resultado vuelve en ST0.
float RandomRange00CDBCC0(void*, float minimum, float maximum) {
    return reinterpret_cast<float(__cdecl*)(float, float)>(Map(0xCDBCC0))(minimum, maximum);
}

// rage::grcVertexBufferD3D: IAT y externos.
void Sleep00D4D268(void*, u32 milliseconds) {
    (*static_cast<void(__stdcall**)(u32)>(Map(0xD4D268)))(milliseconds);
}
u32 ThreadId00D4D200(void*) { return (*static_cast<u32(__stdcall**)()>(Map(0xD4D200)))(); }
void Wait00D4D31C(void*, u32 handle, u32 milliseconds) {
    (*static_cast<u32(__stdcall**)(u32, u32)>(Map(0xD4D31C)))(handle, milliseconds);
}
void Release00D4D280(void*, u32 handle) { (*static_cast<int(__stdcall**)(u32)>(Map(0xD4D280)))(handle); }
void Copy00D10D10(void*, void* to, const void* from, u32 size) {
    reinterpret_cast<void(__cdecl*)(void*, const void*, u32)>(Map(0xD10D10))(to, from, size);
}
void Call006242D0(void*) { reinterpret_cast<void(__cdecl*)()>(Map(0x6242D0))(); }
void Call00D0CA92(void*, u32 function) { reinterpret_cast<void(__cdecl*)(u32)>(Map(0xD0CA92))(function); }
// Cola en EAX y recurso en EDI.
void Call006237D0(void*, u32 queue, void* resource) {
    Regs r = {}; r.eax = queue; r.edi = U32(resource); Call(r, Map(0x6237D0));
}
// Recurso en EAX y cola en la pila (ret 4).
u32 Call00625F60(void*, void* resource, u32 queue) {
    Regs r = {}; r.eax = U32(resource);
    const u32 a[] = { queue }; Call(r, Map(0x625F60), a); return r.eax;
}
// Cola en ESI, puntero en EDX y un cero en la pila (ret 4).
void Call00626680(void*, u32 queue, u32 pointer, u32 zero) {
    Regs r = {}; r.esi = queue; r.edx = pointer;
    const u32 a[] = { zero }; Call(r, Map(0x626680), a);
}
u32 Call00623F10(void*) { return reinterpret_cast<u32(__cdecl*)()>(Map(0x623F10))(); }
// Local de bloqueo en EAX; origen y tamaño en la pila (ret 8).
void Call00640D40(void*, const rage::grcVertexBufferD3DLockScope* scope, const void* source, u32 size) {
    Regs r = {}; r.eax = U32(scope);
    const u32 a[] = { U32(source), size }; Call(r, Map(0x640D40), a);
}
u32 Call005A89E0(void*, u32 size, u32 alignment) {
    return reinterpret_cast<u32(__cdecl*)(u32, u32)>(Map(0x5A89E0))(size, alignment);
}
// this en ESI y tres argumentos en la pila (ret 0xC).
void Call0063C770(void*, void* self, u32 count, u32 format, u32 dynamic) {
    Regs r = {}; r.esi = U32(self);
    const u32 a[] = { count, format, dynamic }; Call(r, Map(0x63C770), a);
}
void Call0063C860(void*, void* self) { Regs r = {}; r.edi = U32(self); Call(r, Map(0x63C860)); }
}  // namespace

rage::audRandomizedSoundDependencies MakeaudRandomizedSoundDependencies() {
    return { nullptr, Address(0xDDC814), Global(0x171903C), Global(0x1719060), Map(0x1716F18), Map(0x1718F78),
             Construct00CE0B00, Destruct00CE1160, Initialise00CE3560, DeleteChild00CEBE90, ChildUpdate00CE1060,
             ChildPlay00CE2AC0, FinishPlay00CE3480, ChildPrepare00CE3140, Create00CEF2F0, Free00CFA900,
             RandomRange00CDBCC0 };
}

rage::audMultitrackSoundDependencies MakeaudMultitrackSoundDependencies() {
    return { nullptr, Address(0xDDF694), Global(0x171903C), Global(0x1719060), Map(0x1716F18), Map(0x1718F78),
             Construct00CE0B00, Destruct00CE1160, Initialise00CE3560, DeleteChild00CEBE90, Create00CEF2F0,
             Free00CFA900 };
}

rage::sysTimeManagerDependencies MakesysTimeManagerDependencies() {
    rage::sysTimeManagerDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBA01C = Address(0xEBA01C);
    Bind(d.ticks005AFB70, 0x5AFB70);
    Bind(d.construct005AFDC0, 0x5AFDC0);
    d.global010C0300 = Float(0x10C0300);
    d.constant00E86A68 = Float(0xE86A68);
    d.constant00E93650 = Float(0xE93650);
    d.constant00E93B54 = Float(0xE93B54);
    d.constant00E7DE90 = Float(0xE7DE90);
    d.constant00E776D8 = Float(0xE776D8);
    d.global018A85D8 = Float(0x18A85D8);
    d.global019A5AB8 = Map(0x19A5AB8);
    return d;
}

rage::grcVertexBufferD3DDependencies MakegrcVertexBufferD3DDependencies() {
    rage::grcVertexBufferD3DDependencies d = {};
    d.vtable00EBB4F0 = Address(0xEBB4F0);
    d.vtable00EBB2D0 = Address(0xEBB2D0);
    d.vtable00D52950 = Address(0xD52950);
    d.vtable00EB7F18 = Address(0xEB7F18);
    d.queue019AF3A8 = Address(0x19AF3A8);
    d.function00D49250 = Address(0xD49250);
    d.listHead01896C6C = Global(0x1896C6C);
    d.bytes018A873C = Global(0x18A873C);
    d.alignedBytes018A8740 = Global(0x18A8740);
    d.flag018A8627 = Byte(0x18A8627);
    d.flag018A8634 = Byte(0x18A8634);
    d.mode00FC7E7B = Byte(0xFC7E7B);
    d.initFlags01A4FBC4 = Global(0x1A4FBC4);
    d.device0188AB48 = static_cast<void* const*>(Map(0x188AB48));
    d.mutex0188ABD0 = Global(0x188ABD0);
    d.threadSlots = Slots;
    d.sleep = Sleep00D4D268;
    d.currentThreadId = ThreadId00D4D200;
    d.waitForSingleObject = Wait00D4D31C;
    d.releaseMutex = Release00D4D280;
    d.copy00D10D10 = Copy00D10D10;
    d.call006242D0 = Call006242D0;
    d.call00D0CA92 = Call00D0CA92;
    d.call006237D0 = Call006237D0;
    d.call00625F60 = Call00625F60;
    d.call00626680 = Call00626680;
    d.call00623F10 = Call00623F10;
    d.call00640D40 = Call00640D40;
    d.call005A89E0 = Call005A89E0;
    d.call0063C770 = Call0063C770;
    d.call0063C860 = Call0063C860;
    return d;
}

}  // namespace reiv::hooks
