// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch6.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }
u32* Global(u32 va) { return static_cast<u32*>(Map(va)); }
const float* Constant(u32 va) { return static_cast<const float*>(Map(va)); }
void Normalize0042F5D0(void*, float* vector) { reinterpret_cast<void(__fastcall*)(float*)>(Map(0x42F5D0))(vector); }

// Originales con argumentos en registro (convención comprobada contra el ejecutable).
u32 Bits(float value) { u32 bits; std::memcpy(&bits, &value, 4); return bits; }
void Call00557300(void*, void* self, u32 argument, u32 shape) {
    Regs r = {}; r.esi = U32(self);
    const u32 a[] = { argument, shape }; Call(r, Map(0x557300), a);
}
void Call00557F80(void*, void* self) { Regs r = {}; r.ecx = U32(self); Call(r, Map(0x557F80)); }
u32 Call00557230(void*, u32 set, float* out, float time, void* member, u32 row, u32 index) {
    Regs r = {}; r.edx = row; r.edi = index;
    const u32 a[] = { set, U32(out), Bits(time), U32(member) }; Call(r, Map(0x557230), a); return r.eax;
}
void Call00528550(void*, float* matrix, const float* axis, float angle) {
    Regs r = {}; r.ecx = U32(matrix);
    const u32 a[] = { U32(axis), Bits(angle) }; Call(r, Map(0x528550), a);
}
u32 Call00424CA0(void*, void* self, const float* matrix) {
    Regs r = {}; r.ecx = U32(self);
    const u32 a[] = { U32(matrix) }; Call(r, Map(0x424CA0), a); return r.eax;
}
u32 Call00513430(void*, void* self, const void* matrix) {
    Regs r = {}; r.ecx = U32(self);
    const u32 a[] = { U32(matrix) }; Call(r, Map(0x513430), a); return r.eax;
}
const char* __cdecl FormatValue005B8C50(const void* attribute, char* buffer) {
    Regs r = {}; r.eax = U32(attribute); r.esi = U32(buffer); Call(r, Map(0x5B8C50)); return Ptr<const char>(r.eax);
}
u32 __cdecl Encoding005B95E0(const char* name) { Regs r = {}; r.eax = U32(name); Call(r, Map(0x5B95E0)); return r.eax; }
void Call006461B0(void* object, float value) {
    Regs r = {}; r.esi = U32(object);
    const u32 a[] = { Bits(value) }; Call(r, Map(0x6461B0), a);
}
template <u32 Va> void Mesh(void* mesh) { Regs r = {}; r.edi = U32(mesh); Call(r, Map(Va)); }
void Call0044EF60(rage::crCreatureComponentBlendShapesTypes::BucketIterator* iterator) {
    Regs r = {}; r.eax = U32(iterator); Call(r, Map(0x44EF60));
}
void* Call0058D7C0(void* frame, std::uint16_t id, u32 type) {
    Regs r = {}; r.eax = U32(frame); r.ecx = id;
    const u32 a[] = { type }; Call(r, Map(0x58D7C0), a); return Ptr(r.eax);
}
bool Call0058D6C0(void* frame, void* entry) {
    Regs r = {}; r.edi = U32(frame);
    const u32 a[] = { U32(entry) }; Call(r, Map(0x58D6C0), a); return (r.eax & 0xFF) != 0;
}
u32 Call0058E020(void* frame) { Regs r = {}; r.edx = U32(frame); Call(r, Map(0x58E020)); return r.eax; }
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
    d.formatValue005B8C50 = FormatValue005B8C50;
    d.encodingFromName005B95E0 = Encoding005B95E0;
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
    d.call00557300 = Call00557300;
    d.call00557F80 = Call00557F80;
    d.call00557230 = Call00557230;
    d.call00528550 = Call00528550;
    d.call00424CA0 = Call00424CA0;
    d.call00513430 = Call00513430;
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
    d.call006461B0 = Call006461B0;
    d.call00659830 = Mesh<0x659830>;
    d.call006597B0 = Mesh<0x6597B0>;
    d.call006597F0 = Mesh<0x6597F0>;
    d.call00659880 = Mesh<0x659880>;
    d.call0044EF60 = Call0044EF60;
    d.call0058D7C0 = Call0058D7C0;
    d.call0058D6C0 = Call0058D6C0;
    d.call0058E020 = Call0058E020;
    return d;
}

}  // namespace reiv::hooks
