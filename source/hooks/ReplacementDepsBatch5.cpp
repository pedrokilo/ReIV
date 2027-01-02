// Enlaces de las dependencias a las direcciones del juego (hooks::Map). Los externos que
// reciben argumentos en registro pasan por RegCall (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch5.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
template <class F> F At(u32 va) { return reinterpret_cast<F>(Map(va)); }
template <class F> void Bind(F& target, u32 va) { target = reinterpret_cast<F>(Map(va)); }
u32 Address(u32 va) { return abi::Address(Map(va)); }
void* const* Slots(void*) { return ThreadSlotsBinding(nullptr); }
const u32* Global(u32 va) { return static_cast<const u32*>(Map(va)); }

u32 Key005803B0(void*, void* member, float key, const float* value) {
    return At<u32(__stdcall*)(void*, float, const float*)>(0x5803B0)(member, key, value);
}
template <u32 Va> u32 Shape(void*, void* self, float time, u32 argument) {
    return At<u32(__fastcall*)(void*, void*, float, u32)>(Va)(self, nullptr, time, argument);
}

// Originales con argumentos en registro (convención comprobada contra el ejecutable).
void Call006703C0(void*, void* self) { Regs r = {}; r.esi = U32(self); Call(r, Map(0x6703C0)); }
void Call005802A0(void*, void* member) { Regs r = {}; r.esi = U32(member); Call(r, Map(0x5802A0)); }
void Call0055DA20(void*, void* self) { Regs r = {}; r.edi = U32(self); Call(r, Map(0x55DA20)); }
void Call0056A8F0(void*, void* self) { Regs r = {}; r.edi = U32(self); Call(r, Map(0x56A8F0)); }
u32 __cdecl Construct00449B60(void* object, u32 first, u32 second) {
    Regs r = {}; r.esi = U32(object);
    const u32 a[] = { first, second }; Call(r, Map(0x449B60), a); return r.eax;
}
u32 __cdecl Construct0044A4D0(void* object, u32 first, u32 second) {
    Regs r = {}; r.esi = U32(object);
    const u32 a[] = { first, second }; Call(r, Map(0x44A4D0), a); return r.eax;
}
u32 __cdecl Construct0044B2A0(void* object) { Regs r = {}; r.esi = U32(object); Call(r, Map(0x44B2A0)); return r.eax; }
u32 __cdecl Query00449A50(void* position, float radius, void* a0, void* b, u32 c) {
    Regs r = {}; r.eax = U32(position);
    u32 bits; std::memcpy(&bits, &radius, 4);
    const u32 a[] = { bits, U32(a0), U32(b), c }; Call(r, Map(0x449A50), a); return r.eax;
}
}  // namespace

rage::rageShaderMaterialUserDataDependencies MakeUserDataDependencies() {
    rage::rageShaderMaterialUserDataDependencies d = {};
    d.threadSlots = Slots;
    d.vtable00EBB968 = Address(0xEBB968);
    d.global018A8794 = Global(0x18A8794);
    Bind(d.destroy00670C10, 0x670C10);
    Bind(d.destroy0066F9E0, 0x66F9E0);
    d.call006703C0 = Call006703C0;
    return d;
}

game::CEventGroupDependencies MakeEventGroupDependencies() {
    game::CEventGroupDependencies d = {};
    d.vtable00D90084 = Address(0xD90084);
    Bind(d.taskCheck0049F3F0, 0x49F3F0);
    Bind(d.query0091C370, 0x91C370);
    Bind(d.call0091C230, 0x91C230);
    Bind(d.query00916AC0, 0x916AC0);
    Bind(d.call00916AD0, 0x916AD0);
    Bind(d.call0091C4B0, 0x91C4B0);
    Bind(d.call00916B30, 0x916B30);
    Bind(d.notify009C2B80, 0x9C2B80);
    Bind(d.accepts009164C0, 0x9164C0);
    Bind(d.level00916520, 0x916520);
    Bind(d.combine00916670, 0x916670);
    Bind(d.free005B1C10, 0x5B1C10);
    return d;
}

rage::ptxDomainDependencies MakeptxDomainDependencies() {
    rage::ptxDomainDependencies d = {};
    d.vtable00EB85A0 = Address(0xEB85A0);
    d.vtable00D52950 = Address(0xD52950);
    d.threadSlots = Slots;
    d.global00E93650 = Global(0xE93650);
    d.global018A8484 = Global(0x18A8484);
    d.call005803B0 = Key005803B0;
    d.call00558190 = Shape<0x558190>;
    d.call00559380 = Shape<0x559380>;
    d.call00559A30 = Shape<0x559A30>;
    d.call005802A0 = Call005802A0;
    return d;
}

rage::ptxSpriteRulePropListDependencies MakeptxSpriteRulePropListDependencies() {
    rage::ptxSpriteRulePropListDependencies d = {};
    d.base = MakeptxRulePropListDependencies();
    d.vtable00EB8760 = Address(0xEB8760);
    d.global018A8574 = Global(0x18A8574);
    d.call0055DA20 = Call0055DA20;
    return d;
}

rage::ptxModelRulePropListDependencies MakeptxModelRulePropListDependencies() {
    rage::ptxModelRulePropListDependencies d = {};
    d.base = MakeptxRulePropListDependencies();
    d.vtable00EB8924 = Address(0xEB8924);
    d.global018A8578 = Global(0x18A8578);
    d.call0056A8F0 = Call0056A8F0;
    return d;
}

game::CPedIntelligenceDependencies MakeCPedIntelligenceDependencies() {
    game::CPedIntelligenceDependencies d = {};
    d.vtable00D81CE8 = Address(0xD81CE8);
    d.vtable00D81CD8 = Address(0xD81CD8);
    d.callback00C88280 = Address(0xC88280);
    d.global00D50960 = Global(0xD50960);
    d.global00D7817C = Global(0xD7817C);
    d.global011DDE74 = Global(0x11DDE74);
    d.global00D81CE0 = Global(0xD81CE0);
    d.global00D81C60 = Global(0xD81C60);
    Bind(d.construct009C2DD0, 0x9C2DD0);
    Bind(d.construct009E55A0, 0x9E55A0);
    Bind(d.construct00AA7A90, 0xAA7A90);
    Bind(d.construct00A52920, 0xA52920);
    Bind(d.construct00A52960, 0xA52960);
    Bind(d.construct00A50CA0, 0xA50CA0);
    Bind(d.construct00A50C80, 0xA50C80);
    Bind(d.construct0089DEB0, 0x89DEB0);
    Bind(d.register0089DED0, 0x89DED0);
    Bind(d.construct009A44A0, 0x9A44A0);
    Bind(d.destruct009A69C0, 0x9A69C0);
    Bind(d.unregister0089DF30, 0x89DF30);
    Bind(d.destruct008A5690, 0x8A5690);
    Bind(d.destruct00A52900, 0xA52900);
    Bind(d.destruct00A52980, 0xA52980);
    Bind(d.destruct00A52940, 0xA52940);
    Bind(d.destruct00AA80C0, 0xAA80C0);
    Bind(d.destruct009E55E0, 0x9E55E0);
    Bind(d.destruct009C3660, 0x9C3660);
    return d;
}

game::CPedIntelligenceNYDependencies MakeCPedIntelligenceNYDependencies() {
    game::CPedIntelligenceNYDependencies d = {};
    d.vtable00E9F3DC = Address(0xE9F3DC);
    d.vtable00E9F274 = Address(0xE9F274);
    d.vtable00E9F3C8 = Address(0xE9F3C8);
    d.pool018A82B0 = static_cast<void* const*>(Map(0x18A82B0));
    d.global01618014 = static_cast<void* const*>(Map(0x1618014));
    d.global0164B01C = static_cast<void* const*>(Map(0x164B01C));
    d.constant00E86A64 = static_cast<const float*>(Map(0xE86A64));
    Bind(d.parentConstruct009C3F40, 0x9C3F40);
    Bind(d.parentDestruct009C4160, 0x9C4160);
    Bind(d.construct00A6DD10, 0xA6DD10);
    Bind(d.destruct00A6DD90, 0xA6DD90);
    Bind(d.construct00A53980, 0xA53980);
    Bind(d.destruct00A53AD0, 0xA53AD0);
    Bind(d.allocate00439CB0, 0x439CB0);
    Bind(d.construct009A02C0, 0x9A02C0);
    Bind(d.construct009A0BF0, 0x9A0BF0);
    Bind(d.find00426850, 0x426850);
    Bind(d.test009EBF50, 0x9EBF50);
    d.construct00449B60 = Construct00449B60;
    d.construct0044A4D0 = Construct0044A4D0;
    d.construct0044B2A0 = Construct0044B2A0;
    d.query00449A50 = Query00449A50;
    return d;
}

rage::fragTuneStructDependencies MakefragTuneStructDependencies() {
    rage::fragTuneStructDependencies d = {};
    d.vtable00EB78F8 = Address(0xEB78F8);
    d.vtable00D52950 = Address(0xD52950);
    d.vtable00D55F2C = Address(0xD55F2C);
    d.address00E7626C = Address(0xE7626C);
    d.global00EBE668 = Global(0xEBE668);
    d.global00E93650 = Global(0xE93650);
    d.global00E7DE90 = Global(0xE7DE90);
    d.global00EBE5EC = Global(0xEBE5EC);
    d.global00E0348C = Global(0xE0348C);
    d.global00E03490 = Global(0xE03490);
    d.global00E91DB8 = Global(0xE91DB8);
    d.global0108434C = Global(0x108434C);
    d.global018A8448 = Global(0x18A8448);
    d.global019AB8DC = Global(0x19AB8DC);
    d.threadSlots = Slots;
    Bind(d.register00534420, 0x534420);
    Bind(d.unregister005ADA30, 0x5ADA30);
    return d;
}

}  // namespace reiv::hooks
