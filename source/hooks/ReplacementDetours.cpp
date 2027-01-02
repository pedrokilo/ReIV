// Detours de CPlayerPed, los comandos de dibujo y rage::atStringHash, y el registro
// completo de sitios (las ranuras de CPed están en ReplacementDetoursPed.cpp).
#include "Replacements.h"

namespace reiv::hooks {

extern Site* const PedSites[];
extern const std::size_t PedSiteCount;
extern Site* const Batch1Sites[];
extern const std::size_t Batch1SiteCount;
extern Site* const Batch2Sites[];
extern const std::size_t Batch2SiteCount;
extern Site* const Batch3Sites[];
extern const std::size_t Batch3SiteCount;
extern Site* const Batch4Sites[];
extern const std::size_t Batch4SiteCount;
extern Site* const Batch5Sites[];
extern const std::size_t Batch5SiteCount;
extern Site* const Batch6Sites[];
extern const std::size_t Batch6SiteCount;
extern Site* const Batch7Sites[];
extern const std::size_t Batch7SiteCount;
extern Site* const Batch8Sites[];
extern const std::size_t Batch8SiteCount;
extern Site* const Batch9Sites[];
extern const std::size_t Batch9SiteCount;
extern Site* const Batch10Sites[];
extern const std::size_t Batch10SiteCount;
extern Site* const Batch11Sites[];
extern Site* const Batch12Sites[];
extern const std::size_t Batch11SiteCount;
extern const std::size_t Batch12SiteCount;

namespace {
using game::CPlayerPed;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

// Estas cinco usan variables del módulo como copia de globales del juego: no hay
// forma de enlazarlas con la memoria real sin reescribir su cuerpo.
const char* const ValueGlobals = "usa copias por valor de globales del juego (fixture aislada)";

const float& AsFloat(const u32& bits) { return reinterpret_cast<const float&>(bits); }

int BoundReceiverHelpers() {
    BindReceiverHelpers();
    return 0;
}

const game::PlayerPedInfoFlagDependencies& InfoFlagDeps() {
    static const game::PlayerPedInfoFlagDependencies deps = MakeInfoFlagDependencies();
    return deps;
}

void __fastcall D_CPlayerPed_SetInfoFlag200(void* self, void*, std::uint32_t enable);
Site S_CPlayerPed_SetInfoFlag200 = { "CPlayerPed", "SetInfoFlag200", 0x009BFCC0, 5, { 0x80, 0x7C, 0x24, 0x04, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_SetInfoFlag200), KeepMask(&D_CPlayerPed_SetInfoFlag200) };
void __fastcall D_CPlayerPed_SetInfoFlag200(void* self, void*, std::uint32_t enable) {
    Count(S_CPlayerPed_SetInfoFlag200);
    CPlayerPed::SetInfoFlag200(self, static_cast<u8>(enable), InfoFlagDeps());
}

void __fastcall D_CPlayerPed_SetInfoFlag400(void* self, void*, std::uint32_t enable);
Site S_CPlayerPed_SetInfoFlag400 = { "CPlayerPed", "SetInfoFlag400", 0x009BFD20, 5, { 0x80, 0x7C, 0x24, 0x04, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_SetInfoFlag400), KeepMask(&D_CPlayerPed_SetInfoFlag400) };
void __fastcall D_CPlayerPed_SetInfoFlag400(void* self, void*, std::uint32_t enable) {
    Count(S_CPlayerPed_SetInfoFlag400);
    CPlayerPed::SetInfoFlag400(self, static_cast<u8>(enable), InfoFlagDeps());
}

// Sombra de ClearState3D8: copia del objeto, de su player info y del global.
template <class Original>
void ShadowClearState(Site& site, void* player, const game::player_detail::StateHelperDependencies& deps,
                      Original original) {
    u32 info;
    std::memcpy(&info, static_cast<unsigned char*>(player) + 0x228, 4);
    if (!info) {
        original();
        return;
    }
    auto* realInfo = reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(info));
    __declspec(align(16)) unsigned char playerCopy[0x22C];
    __declspec(align(16)) unsigned char infoCopy[0x60 + 0x3DC];
    std::memcpy(playerCopy, player, sizeof playerCopy);
    std::memcpy(infoCopy, realInfo, sizeof infoCopy);
    const u32 copyBits = static_cast<u32>(reinterpret_cast<std::uintptr_t>(infoCopy));
    std::memcpy(playerCopy + 0x228, &copyBits, 4);
    u32 destination = *deps.destinationF1D9D8;
    auto shadowDeps = deps;
    shadowDeps.destinationF1D9D8 = &destination;
    CPlayerPed::ClearState3D8(playerCopy, shadowDeps);
    original();
    const u32 theirs = *deps.destinationF1D9D8;
    Compare(site, &destination, &theirs, 4);
    Compare(site, infoCopy, realInfo, sizeof infoCopy);
}

// Sombra de los constructores de comandos: escriben el objeto y el global de secuencia.
template <class Command, class Dependencies, class Ours, class Original>
void ShadowConstruct(Site& site, void* object, const Dependencies& deps, Ours ours, Original original) {
    __declspec(align(16)) unsigned char copy[sizeof(Command)];
    std::memcpy(copy, object, sizeof copy);
    u32 sequence = *deps.sequence;
    Dependencies shadowDeps = deps;
    shadowDeps.sequence = &sequence;
    FloatState state;
    state.Save();
    ours(reinterpret_cast<Command*>(copy), shadowDeps);
    state.Restore();
    original();
    const u32 theirs = *deps.sequence;
    Compare(site, &sequence, &theirs, 4);
    Compare(site, copy, object, sizeof copy);
}

u32 __fastcall D_CPlayerPed_GetFieldEBC(void* self, void*);
Site S_CPlayerPed_GetFieldEBC = { "CPlayerPed", "GetFieldEBC", 0x009C1C90, 6, { 0x8B, 0x81, 0xBC, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_GetFieldEBC), KeepMask(&D_CPlayerPed_GetFieldEBC) };
u32 __fastcall D_CPlayerPed_GetFieldEBC(void* self, void*) {
    if (Count(S_CPlayerPed_GetFieldEBC))
        return ShadowRead<u32>(S_CPlayerPed_GetFieldEBC, [&] { return CPlayerPed::GetFieldEBC(self); }, [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_CPlayerPed_GetFieldEBC.trampoline)(self, nullptr); });
    return CPlayerPed::GetFieldEBC(self);
}

void* __fastcall D_CPlayerPed_GetBlockEC0(void* self, void*);
Site S_CPlayerPed_GetBlockEC0 = { "CPlayerPed", "GetBlockEC0", 0x009C1CA0, 6, { 0x8D, 0x81, 0xC0, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_GetBlockEC0), KeepMask(&D_CPlayerPed_GetBlockEC0) };
void* __fastcall D_CPlayerPed_GetBlockEC0(void* self, void*) {
    if (Count(S_CPlayerPed_GetBlockEC0))
        return ShadowRead<void*>(S_CPlayerPed_GetBlockEC0, [&] { return CPlayerPed::GetBlockEC0(self); }, [&] { return reinterpret_cast<void*(__fastcall*)(void*, void*)>(S_CPlayerPed_GetBlockEC0.trampoline)(self, nullptr); });
    return CPlayerPed::GetBlockEC0(self);
}

void* __fastcall D_CPlayerPed_GetBlockED0(void* self, void*);
Site S_CPlayerPed_GetBlockED0 = { "CPlayerPed", "GetBlockED0", 0x009C1CB0, 6, { 0x8D, 0x81, 0xD0, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_GetBlockED0), KeepMask(&D_CPlayerPed_GetBlockED0) };
void* __fastcall D_CPlayerPed_GetBlockED0(void* self, void*) {
    if (Count(S_CPlayerPed_GetBlockED0))
        return ShadowRead<void*>(S_CPlayerPed_GetBlockED0, [&] { return CPlayerPed::GetBlockED0(self); }, [&] { return reinterpret_cast<void*(__fastcall*)(void*, void*)>(S_CPlayerPed_GetBlockED0.trampoline)(self, nullptr); });
    return CPlayerPed::GetBlockED0(self);
}

void __fastcall D_CPlayerPed_SetFieldEBC(void* self, void*, u32 value);
Site S_CPlayerPed_SetFieldEBC = { "CPlayerPed", "SetFieldEBC", 0x009C1CC0, 10, { 0x8B, 0x44, 0x24, 0x04, 0x89, 0x81, 0xBC, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_SetFieldEBC), KeepMask(&D_CPlayerPed_SetFieldEBC) };
void __fastcall D_CPlayerPed_SetFieldEBC(void* self, void*, u32 value) {
    if (Count(S_CPlayerPed_SetFieldEBC)) {
        ShadowWrite<0xEC0>(S_CPlayerPed_SetFieldEBC, self, [&](void* copy) { CPlayerPed::SetFieldEBC(copy, value); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(S_CPlayerPed_SetFieldEBC.trampoline)(self, nullptr, value); });
        return;
    }
    CPlayerPed::SetFieldEBC(self, value);
}

void __fastcall D_CPlayerPed_SetFieldEF0(void* self, void*, u32 value);
Site S_CPlayerPed_SetFieldEF0 = { "CPlayerPed", "SetFieldEF0", 0x009C1CD0, 10, { 0x8B, 0x44, 0x24, 0x04, 0x89, 0x81, 0xF0, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_SetFieldEF0), KeepMask(&D_CPlayerPed_SetFieldEF0) };
void __fastcall D_CPlayerPed_SetFieldEF0(void* self, void*, u32 value) {
    if (Count(S_CPlayerPed_SetFieldEF0)) {
        ShadowWrite<0xEF4>(S_CPlayerPed_SetFieldEF0, self, [&](void* copy) { CPlayerPed::SetFieldEF0(copy, value); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(S_CPlayerPed_SetFieldEF0.trampoline)(self, nullptr, value); });
        return;
    }
    CPlayerPed::SetFieldEF0(self, value);
}

void __fastcall D_CPlayerPed_CopyBlockEC0(void* self, void*, const void* input);
Site S_CPlayerPed_CopyBlockEC0 = { "CPlayerPed", "CopyBlockEC0", 0x009C1D90, 6, { 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_CopyBlockEC0), KeepMask(&D_CPlayerPed_CopyBlockEC0) };
void __fastcall D_CPlayerPed_CopyBlockEC0(void* self, void*, const void* input) {
    if (Count(S_CPlayerPed_CopyBlockEC0)) {
        ShadowWrite<0xED0>(S_CPlayerPed_CopyBlockEC0, self, [&](void* copy) { CPlayerPed::CopyBlockEC0(copy, input); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(S_CPlayerPed_CopyBlockEC0.trampoline)(self, nullptr, input); });
        return;
    }
    CPlayerPed::CopyBlockEC0(self, input);
}

void __fastcall D_CPlayerPed_CopyBlockED0(void* self, void*, const void* input);
Site S_CPlayerPed_CopyBlockED0 = { "CPlayerPed", "CopyBlockED0", 0x009C1DD0, 6, { 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_CopyBlockED0), KeepMask(&D_CPlayerPed_CopyBlockED0) };
void __fastcall D_CPlayerPed_CopyBlockED0(void* self, void*, const void* input) {
    if (Count(S_CPlayerPed_CopyBlockED0)) {
        ShadowWrite<0xEE0>(S_CPlayerPed_CopyBlockED0, self, [&](void* copy) { CPlayerPed::CopyBlockED0(copy, input); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(S_CPlayerPed_CopyBlockED0.trampoline)(self, nullptr, input); });
        return;
    }
    CPlayerPed::CopyBlockED0(self, input);
}

u32 __fastcall D_CPlayerPed_ReturnZeroSlot48(void* self, void*);
Site S_CPlayerPed_ReturnZeroSlot48 = { "CPlayerPed", "ReturnZeroSlot48", 0x007BDC00, 5, { 0x33, 0xC0, 0xC3, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ReturnZeroSlot48), KeepMask(&D_CPlayerPed_ReturnZeroSlot48) };
u32 __fastcall D_CPlayerPed_ReturnZeroSlot48(void* self, void*) {
    if (Count(S_CPlayerPed_ReturnZeroSlot48))
        return ShadowRead<u32>(S_CPlayerPed_ReturnZeroSlot48, [&] { return CPlayerPed::ReturnZeroSlot48(); }, [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_CPlayerPed_ReturnZeroSlot48.trampoline)(self, nullptr); });
    return CPlayerPed::ReturnZeroSlot48();
}

u8 __fastcall D_CPlayerPed_ReturnOneSlot74(void* self, void*);
Site S_CPlayerPed_ReturnOneSlot74 = { "CPlayerPed", "ReturnOneSlot74", 0x00CFAEE0, 5, { 0xB0, 0x01, 0xC3, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ReturnOneSlot74), KeepMask(&D_CPlayerPed_ReturnOneSlot74) };
u8 __fastcall D_CPlayerPed_ReturnOneSlot74(void* self, void*) {
    if (Count(S_CPlayerPed_ReturnOneSlot74))
        return ShadowRead<u8>(S_CPlayerPed_ReturnOneSlot74, [&] { return CPlayerPed::ReturnOneSlot74(); }, [&] { return reinterpret_cast<u8(__fastcall*)(void*, void*)>(S_CPlayerPed_ReturnOneSlot74.trampoline)(self, nullptr); });
    return CPlayerPed::ReturnOneSlot74();
}

void __fastcall D_CPlayerPed_AdvanceFieldEE0(void* self, void*);
Site S_CPlayerPed_AdvanceFieldEE0 = { "CPlayerPed", "AdvanceFieldEE0", 0x009BF5F0, 8, { 0xF3, 0x0F, 0x10, 0x05, 0x7C, 0xDE, 0x1D, 0x01 }, -1, 4, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_AdvanceFieldEE0), KeepMask(&D_CPlayerPed_AdvanceFieldEE0) };
void __fastcall D_CPlayerPed_AdvanceFieldEE0(void* self, void*) {
    static const auto deps = MakeAccumulationGlobals();
    if (Count(S_CPlayerPed_AdvanceFieldEE0)) {
        ShadowWrite<0xEE8>(S_CPlayerPed_AdvanceFieldEE0, self, [&](void* copy) { CPlayerPed::AdvanceFieldEE0(copy, deps); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CPlayerPed_AdvanceFieldEE0.trampoline)(self, nullptr); });
        return;
    }
    CPlayerPed::AdvanceFieldEE0(self, deps);
}

u8 __fastcall D_CPlayerPed_TestFieldEE4(void* self, void*);
Site S_CPlayerPed_TestFieldEE4 = { "CPlayerPed", "TestFieldEE4", 0x009BF5D0, 8, { 0xF3, 0x0F, 0x10, 0x81, 0xE4, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_TestFieldEE4), KeepMask(&D_CPlayerPed_TestFieldEE4) };
u8 __fastcall D_CPlayerPed_TestFieldEE4(void* self, void*) {
    static const auto deps = MakeExtraFieldsGlobals();
    if (Count(S_CPlayerPed_TestFieldEE4))
        return ShadowRead<u8>(S_CPlayerPed_TestFieldEE4, [&] { return CPlayerPed::TestFieldEE4(self, deps); }, [&] { return reinterpret_cast<u8(__fastcall*)(void*, void*)>(S_CPlayerPed_TestFieldEE4.trampoline)(self, nullptr); });
    return CPlayerPed::TestFieldEE4(self, deps);
}

void __fastcall D_CPlayerPed_ResetFieldEEC(void* self, void*);
Site S_CPlayerPed_ResetFieldEEC = { "CPlayerPed", "ResetFieldEEC", 0x009BF640, 10, { 0x0F, 0x57, 0xC0, 0x0F, 0x2F, 0x81, 0xEC, 0x0E, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ResetFieldEEC), KeepMask(&D_CPlayerPed_ResetFieldEEC) };
void __fastcall D_CPlayerPed_ResetFieldEEC(void* self, void*) {
    static const auto deps = MakeExtraFieldsGlobals();
    if (Count(S_CPlayerPed_ResetFieldEEC)) {
        ShadowWrite<0xEF0>(S_CPlayerPed_ResetFieldEEC, self, [&](void* copy) { CPlayerPed::ResetFieldEEC(copy, deps); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CPlayerPed_ResetFieldEEC.trampoline)(self, nullptr); });
        return;
    }
    CPlayerPed::ResetFieldEEC(self, deps);
}

void __fastcall D_CPlayerPed_Destroy(void* self, void*);
Site S_CPlayerPed_Destroy = { "CPlayerPed", "Destroy", 0x009C1E60, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xA8, 0x0E, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_Destroy), KeepMask(&D_CPlayerPed_Destroy) };
void __fastcall D_CPlayerPed_Destroy(void* self, void*) {
    static const auto deps = MakeDestructionDependencies();
    Count(S_CPlayerPed_Destroy);
    CPlayerPed::Destroy(self, deps);
}

void* __fastcall D_CPlayerPed_DestroyDeleting(void* self, void*, u32 flags);
Site S_CPlayerPed_DestroyDeleting = { "CPlayerPed", "DestroyDeleting", 0x009C2260, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xF8, 0xFB, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_DestroyDeleting), KeepMask(&D_CPlayerPed_DestroyDeleting) };
void* __fastcall D_CPlayerPed_DestroyDeleting(void* self, void*, u32 flags) {
    static const auto deps = MakeDestructionDependencies();
    Count(S_CPlayerPed_DestroyDeleting);
    return CPlayerPed::DestroyDeleting(self, flags, deps);
}

u32 __fastcall D_CPlayerPed_ApplyModel(void* self, void*, u32 model);
Site S_CPlayerPed_ApplyModel = { "CPlayerPed", "ApplyModel", 0x009C0AA0, 6, { 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ApplyModel), KeepMask(&D_CPlayerPed_ApplyModel) };
u32 __fastcall D_CPlayerPed_ApplyModel(void* self, void*, u32 model) {
    static const auto deps = MakeControlDependencies();
    Count(S_CPlayerPed_ApplyModel);
    return CPlayerPed::ApplyModel(self, model, deps);
}

void* __fastcall D_CPlayerPed_CreateControl(void* self, void*, u32 a, u32 b, u32 c, u32 e, u32 count);
Site S_CPlayerPed_CreateControl = { "CPlayerPed", "CreateControl", 0x009C1E10, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x9C, 0x83, 0x8A, 0x01 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_CreateControl), KeepMask(&D_CPlayerPed_CreateControl) };
void* __fastcall D_CPlayerPed_CreateControl(void* self, void*, u32 a, u32 b, u32 c, u32 e, u32 count) {
    static const auto deps = MakeControlDependencies();
    Count(S_CPlayerPed_CreateControl);
    return CPlayerPed::CreateControl(self, a, b, c, e, count, deps);
}

void __fastcall D_CPlayerPed_UpdateCounter(void* self, void*);
Site S_CPlayerPed_UpdateCounter = { "CPlayerPed", "UpdateCounter", 0x009BE610, 6, { 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_UpdateCounter), KeepMask(&D_CPlayerPed_UpdateCounter) };
void __fastcall D_CPlayerPed_UpdateCounter(void* self, void*) {
    static const auto deps = MakeCounterDependencies();
    Count(S_CPlayerPed_UpdateCounter);
    CPlayerPed::UpdateCounter(self, deps);
}

void __fastcall D_CPlayerPed_UpdateSlot73(void* self, void*);
Site S_CPlayerPed_UpdateSlot73 = { "CPlayerPed", "UpdateSlot73", 0x009BE770, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0x52, 0xEE, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_UpdateSlot73), KeepMask(&D_CPlayerPed_UpdateSlot73) };
void __fastcall D_CPlayerPed_UpdateSlot73(void* self, void*) {
    static const auto deps = MakeCounterDependencies();
    Count(S_CPlayerPed_UpdateSlot73);
    CPlayerPed::UpdateSlot73(self, deps);
}

void __fastcall D_CPlayerPed_SetProtectedAndFlags(void* self, void*, u32 bits);
Site S_CPlayerPed_SetProtectedAndFlags = { "CPlayerPed", "SetProtectedAndFlags", 0x009C1CF0, 5, { 0xD9, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_SetProtectedAndFlags), KeepMask(&D_CPlayerPed_SetProtectedAndFlags) };
void __fastcall D_CPlayerPed_SetProtectedAndFlags(void* self, void*, u32 bits) {
    static const auto deps = MakeProtectedCallbacks();
    Count(S_CPlayerPed_SetProtectedAndFlags);
    CPlayerPed::SetProtectedAndFlags(self, AsFloat(bits), deps);
}

void __fastcall D_CPlayerPed_SetProtectedAndFlagsWithUnused(void* self, void*, u32 bits, u32 unused);
Site S_CPlayerPed_SetProtectedAndFlagsWithUnused = { "CPlayerPed", "SetProtectedAndFlagsWithUnused", 0x009C1D20, 5, { 0xD9, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_SetProtectedAndFlagsWithUnused), KeepMask(&D_CPlayerPed_SetProtectedAndFlagsWithUnused) };
void __fastcall D_CPlayerPed_SetProtectedAndFlagsWithUnused(void* self, void*, u32 bits, u32 unused) {
    static const auto deps = MakeProtectedCallbacks();
    Count(S_CPlayerPed_SetProtectedAndFlagsWithUnused);
    CPlayerPed::SetProtectedAndFlagsWithUnused(self, AsFloat(bits), unused, deps);
}

void __fastcall D_CPlayerPed_AddProtectedAndFlags(void* self, void*, u32 bits);
Site S_CPlayerPed_AddProtectedAndFlags = { "CPlayerPed", "AddProtectedAndFlags", 0x009C1D50, 10, { 0x56, 0x8B, 0xF1, 0x57, 0x8D, 0xBE, 0xAC, 0x0E, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_AddProtectedAndFlags), KeepMask(&D_CPlayerPed_AddProtectedAndFlags) };
void __fastcall D_CPlayerPed_AddProtectedAndFlags(void* self, void*, u32 bits) {
    static const auto deps = MakeProtectedCallbacks();
    Count(S_CPlayerPed_AddProtectedAndFlags);
    CPlayerPed::AddProtectedAndFlags(self, AsFloat(bits), deps);
}

float __fastcall D_CPlayerPed_GetPlayerProtected(void* self, void*);
Site S_CPlayerPed_GetPlayerProtected = { "CPlayerPed", "GetPlayerProtected", 0x009C1CE0, 6, { 0x81, 0xC1, 0xAC, 0x0E, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_GetPlayerProtected), KeepMask(&D_CPlayerPed_GetPlayerProtected) };
float __fastcall D_CPlayerPed_GetPlayerProtected(void* self, void*) {
    static const auto deps = MakeProtectedCallbacks();
    Count(S_CPlayerPed_GetPlayerProtected);
    return CPlayerPed::GetPlayerProtected(self, deps);
}

void* __fastcall D_CPlayerPed_Construct(void* self, void*, u32 a1, u32 a2, u32 a3);
Site S_CPlayerPed_Construct = { "CPlayerPed", "Construct", 0x009C1910, 7, { 0x8B, 0x44, 0x24, 0x08, 0x83, 0xEC, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_Construct), KeepMask(&D_CPlayerPed_Construct) };
void* __fastcall D_CPlayerPed_Construct(void* self, void*, u32 a1, u32 a2, u32 a3) {
    static const auto deps = MakeConstructionDependencies();
    Count(S_CPlayerPed_Construct);
    return CPlayerPed::Construct(self, a1, a2, a3, deps);
}

void __fastcall D_CPlayerPed_ResetModelState(void* self, void*, u32 argument);
Site S_CPlayerPed_ResetModelState = { "CPlayerPed", "ResetModelState", 0x009BF660, 8, { 0xF3, 0x0F, 0x10, 0x05, 0x98, 0x03, 0xD5, 0x00 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ResetModelState), KeepMask(&D_CPlayerPed_ResetModelState) };
void __fastcall D_CPlayerPed_ResetModelState(void* self, void*, u32 argument) {
    static const auto deps = MakeModelResetDependencies();
    Count(S_CPlayerPed_ResetModelState);
    CPlayerPed::ResetModelState(self, static_cast<u8>(argument), deps);
}

void* __fastcall D_CPlayerPed_ResolveIfPlayerFlags(void* self, void*);
Site S_CPlayerPed_ResolveIfPlayerFlags = { "CPlayerPed", "ResolveIfPlayerFlags", 0x009BE5D0, 7, { 0x80, 0xB9, 0x18, 0x02, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ResolveIfPlayerFlags), KeepMask(&D_CPlayerPed_ResolveIfPlayerFlags) };
void* __fastcall D_CPlayerPed_ResolveIfPlayerFlags(void* self, void*) {
    static const auto deps = MakeNonvirtualDependencies();
    Count(S_CPlayerPed_ResolveIfPlayerFlags);
    return CPlayerPed::ResolveIfPlayerFlags(self, deps);
}

void __fastcall D_CPlayerPed_CallBlockIfPlayerFlags(void* self, void*);
Site S_CPlayerPed_CallBlockIfPlayerFlags = { "CPlayerPed", "CallBlockIfPlayerFlags", 0x009BEE70, 7, { 0x80, 0xB9, 0x18, 0x02, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_CallBlockIfPlayerFlags), KeepMask(&D_CPlayerPed_CallBlockIfPlayerFlags) };
void __fastcall D_CPlayerPed_CallBlockIfPlayerFlags(void* self, void*) {
    static const auto deps = MakeNonvirtualDependencies();
    Count(S_CPlayerPed_CallBlockIfPlayerFlags);
    CPlayerPed::CallBlockIfPlayerFlags(self, deps);
}

void __fastcall D_CPlayerPed_InitializeRelations(void* self, void*);
Site S_CPlayerPed_InitializeRelations = { "CPlayerPed", "InitializeRelations", 0x009BE4C0, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x28, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_InitializeRelations), KeepMask(&D_CPlayerPed_InitializeRelations) };
void __fastcall D_CPlayerPed_InitializeRelations(void* self, void*) {
    static const auto deps = MakeInitializationDependencies();
    Count(S_CPlayerPed_InitializeRelations);
    CPlayerPed::InitializeRelations(self, deps);
}

void __fastcall D_CPlayerPed_ClearState3D8(void* self, void*);
Site S_CPlayerPed_ClearState3D8 = { "CPlayerPed", "ClearState3D8", 0x009BF070, 6, { 0x8B, 0x81, 0x28, 0x02, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ClearState3D8), KeepMask(&D_CPlayerPed_ClearState3D8) };
void __fastcall D_CPlayerPed_ClearState3D8(void* self, void*) {
    static const auto deps = MakeStateHelperDependencies();
    if (Count(S_CPlayerPed_ClearState3D8)) {
        ShadowClearState(
            S_CPlayerPed_ClearState3D8, self, deps,
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CPlayerPed_ClearState3D8.trampoline)(self, nullptr); });
        return;
    }
    CPlayerPed::ClearState3D8(self, deps);
}

void __fastcall D_CPlayerPed_StoreQuery7(void* self, void*);
Site S_CPlayerPed_StoreQuery7 = { "CPlayerPed", "StoreQuery7", 0x009BF2D0, 6, { 0x8B, 0x81, 0x28, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_StoreQuery7), KeepMask(&D_CPlayerPed_StoreQuery7) };
void __fastcall D_CPlayerPed_StoreQuery7(void* self, void*) {
    static const auto deps = MakeStateHelperDependencies();
    Count(S_CPlayerPed_StoreQuery7);
    CPlayerPed::StoreQuery7(self, deps);
}

void __fastcall D_CPlayerPed_StoreQuery8AndClearFlag(void* self, void*);
Site S_CPlayerPed_StoreQuery8AndClearFlag = { "CPlayerPed", "StoreQuery8AndClearFlag", 0x009BF310, 10, { 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x87, 0x28, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_StoreQuery8AndClearFlag), KeepMask(&D_CPlayerPed_StoreQuery8AndClearFlag) };
void __fastcall D_CPlayerPed_StoreQuery8AndClearFlag(void* self, void*) {
    static const auto deps = MakeStateHelperDependencies();
    Count(S_CPlayerPed_StoreQuery8AndClearFlag);
    CPlayerPed::StoreQuery8AndClearFlag(self, deps);
}

void __fastcall D_CPlayerPed_ClearReferenceE74(void* self, void*);
Site S_CPlayerPed_ClearReferenceE74 = { "CPlayerPed", "ClearReferenceE74", 0x009BEED0, 7, { 0x56, 0x8D, 0xB1, 0x74, 0x0E, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ClearReferenceE74), KeepMask(&D_CPlayerPed_ClearReferenceE74) };
void __fastcall D_CPlayerPed_ClearReferenceE74(void* self, void*) {
    static const auto deps = MakeReferenceClearDependencies();
    Count(S_CPlayerPed_ClearReferenceE74);
    CPlayerPed::ClearReferenceE74(self, deps);
}

u8 __fastcall D_CPlayerPed_TestEitherPredicate(void* self, void*);
Site S_CPlayerPed_TestEitherPredicate = { "CPlayerPed", "TestEitherPredicate", 0x009BE5F0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x98, 0x4D, 0xEE, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_TestEitherPredicate), KeepMask(&D_CPlayerPed_TestEitherPredicate) };
u8 __fastcall D_CPlayerPed_TestEitherPredicate(void* self, void*) {
    static const auto deps = BoundReceiverHelpers();
    Count(S_CPlayerPed_TestEitherPredicate);
    return CPlayerPed::TestEitherPredicate(self);
}

u32 __fastcall D_CPlayerPed_DispatchPairFirstRaw(void* self, void*, u32 a1, u32 a2);
Site S_CPlayerPed_DispatchPairFirstRaw = { "CPlayerPed", "DispatchPairFirstRaw", 0x009BEEF0, 6, { 0x8B, 0x81, 0x28, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_DispatchPairFirstRaw), KeepMask(&D_CPlayerPed_DispatchPairFirstRaw) };
u32 __fastcall D_CPlayerPed_DispatchPairFirstRaw(void* self, void*, u32 a1, u32 a2) {
    static const auto deps = BoundReceiverHelpers();
    Count(S_CPlayerPed_DispatchPairFirstRaw);
    return CPlayerPed::DispatchPairFirstRaw(self, a1, a2);
}

u32 __fastcall D_CPlayerPed_DispatchPairSecondRaw(void* self, void*, u32 a1, u32 a2);
Site S_CPlayerPed_DispatchPairSecondRaw = { "CPlayerPed", "DispatchPairSecondRaw", 0x009BEF20, 6, { 0x8B, 0x81, 0x28, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_DispatchPairSecondRaw), KeepMask(&D_CPlayerPed_DispatchPairSecondRaw) };
u32 __fastcall D_CPlayerPed_DispatchPairSecondRaw(void* self, void*, u32 a1, u32 a2) {
    static const auto deps = BoundReceiverHelpers();
    Count(S_CPlayerPed_DispatchPairSecondRaw);
    return CPlayerPed::DispatchPairSecondRaw(self, a1, a2);
}

u32 __fastcall D_CPlayerPed_DispatchRelatedRaw(void* self, void*);
Site S_CPlayerPed_DispatchRelatedRaw = { "CPlayerPed", "DispatchRelatedRaw", 0x009BEF70, 6, { 0x8B, 0x81, 0x28, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_DispatchRelatedRaw), KeepMask(&D_CPlayerPed_DispatchRelatedRaw) };
u32 __fastcall D_CPlayerPed_DispatchRelatedRaw(void* self, void*) {
    static const auto deps = BoundReceiverHelpers();
    Count(S_CPlayerPed_DispatchRelatedRaw);
    return CPlayerPed::DispatchRelatedRaw(self);
}

u8 __fastcall D_CPlayerPed_TestActionAllowed(void* self, void*, u32 action, u32 flag);
Site S_CPlayerPed_TestActionAllowed = { "CPlayerPed", "TestActionAllowed", 0x009BE790, 6, { 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_TestActionAllowed), KeepMask(&D_CPlayerPed_TestActionAllowed) };
u8 __fastcall D_CPlayerPed_TestActionAllowed(void* self, void*, u32 action, u32 flag) {
    static const auto deps = BoundReceiverHelpers();
    Count(S_CPlayerPed_TestActionAllowed);
    return CPlayerPed::TestActionAllowed(self, action, flag);
}

u32 __fastcall D_CPlayerPed_UpdateRelatedFlagsRaw(void* self, void*);
Site S_CPlayerPed_UpdateRelatedFlagsRaw = { "CPlayerPed", "UpdateRelatedFlagsRaw", 0x009BF250, 5, { 0x55, 0x56, 0x57, 0x8B, 0xE9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_UpdateRelatedFlagsRaw), KeepMask(&D_CPlayerPed_UpdateRelatedFlagsRaw) };
u32 __fastcall D_CPlayerPed_UpdateRelatedFlagsRaw(void* self, void*) {
    const auto deps = MakeRelatedFlagDependencies();
    Count(S_CPlayerPed_UpdateRelatedFlagsRaw);
    return CPlayerPed::UpdateRelatedFlagsRaw(self, deps);
}

Site S_CPlayerPed_UpdateIsolated = { "CPlayerPed", "UpdateIsolated", 0x009C0B00, 6, {}, -1, -1, false, ValueGlobals, nullptr };

Site S_CPlayerPed_AdjustValueIsolated = { "CPlayerPed", "AdjustValueIsolated", 0x009BFD80, 6, {}, -1, -1, false, ValueGlobals, nullptr };

Site S_CPlayerPed_SelectInputIsolated = { "CPlayerPed", "SelectInputIsolated", 0x009BE7D0, 5, {}, -1, -1, false, ValueGlobals, nullptr };

Site S_CPlayerPed_ActInRangeIsolated = { "CPlayerPed", "ActInRangeIsolated", 0x009C1F90, 5, {}, -1, -1, false, ValueGlobals, nullptr };

Site S_CPlayerPed_RequestActionIsolated = { "CPlayerPed", "RequestActionIsolated", 0x009C2180, 5, {}, -1, -1, false, ValueGlobals, nullptr };

void* __fastcall D_CDrawRectDC_Construct(void* self, void*, const game::DrawRectBounds* rect, u32 color);
Site S_CDrawRectDC_Construct = { "CDrawRectDC", "Construct", 0x007C1110, 8, { 0xF3, 0x0F, 0x10, 0x05, 0x30, 0xE0, 0xEB, 0x00 }, -1, 4, true, nullptr,
    reinterpret_cast<void*>(&D_CDrawRectDC_Construct), KeepMask(&D_CDrawRectDC_Construct) };
void* __fastcall D_CDrawRectDC_Construct(void* self, void*, const game::DrawRectBounds* rect, u32 color) {
    static const auto deps = MakeDrawRectDependencies();
    if (Count(S_CDrawRectDC_Construct)) {
        void* theirs = nullptr;
        ShadowConstruct<game::CDrawRectDC>(S_CDrawRectDC_Construct, self, deps,
            [&](game::CDrawRectDC* copy, const auto& shadowDeps) { copy->Construct(rect, color, shadowDeps); },
            [&] { theirs = reinterpret_cast<void*(__fastcall*)(void*, void*, const game::DrawRectBounds*, u32)>(S_CDrawRectDC_Construct.trampoline)(self, nullptr, rect, color); });
        return theirs;
    }
    return static_cast<game::CDrawRectDC*>(self)->Construct(rect, color, deps);
}

void __fastcall D_CDrawRectDC_Draw(void* self, void*);
Site S_CDrawRectDC_Draw = { "CDrawRectDC", "Draw", 0x007BF4A0, 7, { 0x8D, 0x41, 0x18, 0x50, 0x83, 0xC1, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CDrawRectDC_Draw), KeepMask(&D_CDrawRectDC_Draw) };
void __fastcall D_CDrawRectDC_Draw(void* self, void*) {
    static const auto deps = MakeDrawRectDependencies();
    Count(S_CDrawRectDC_Draw);
    static_cast<game::CDrawRectDC*>(self)->Draw(deps);
}

std::int32_t __fastcall D_CDrawRectDC_GetSize(void* self, void*);
Site S_CDrawRectDC_GetSize = { "CDrawRectDC", "GetSize", 0x00B54E10, 5, { 0xB8, 0x1C, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CDrawRectDC_GetSize), KeepMask(&D_CDrawRectDC_GetSize) };
std::int32_t __fastcall D_CDrawRectDC_GetSize(void* self, void*) {
    if (Count(S_CDrawRectDC_GetSize))
        return ShadowRead<std::int32_t>(S_CDrawRectDC_GetSize, [] { return game::CDrawRectDC::GetSize(); },
            [&] { return reinterpret_cast<std::int32_t(__fastcall*)(void*, void*)>(S_CDrawRectDC_GetSize.trampoline)(self, nullptr); });
    return game::CDrawRectDC::GetSize();
}

std::int32_t __fastcall D_CDrawRectDC_GetSlot5Value(void* self, void*);
Site S_CDrawRectDC_GetSlot5Value = { "CDrawRectDC", "GetSlot5Value", 0x008C3640, 5, { 0xB8, 0x40, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CDrawRectDC_GetSlot5Value), KeepMask(&D_CDrawRectDC_GetSlot5Value) };
std::int32_t __fastcall D_CDrawRectDC_GetSlot5Value(void* self, void*) {
    if (Count(S_CDrawRectDC_GetSlot5Value))
        return ShadowRead<std::int32_t>(S_CDrawRectDC_GetSlot5Value, [] { return game::CDrawRectDC::GetSlot5Value(); },
            [&] { return reinterpret_cast<std::int32_t(__fastcall*)(void*, void*)>(S_CDrawRectDC_GetSlot5Value.trampoline)(self, nullptr); });
    return game::CDrawRectDC::GetSlot5Value();
}

void* __fastcall D_CDrawSpriteDC_Construct(void* self, void*, const game::DrawSpriteVertex* bl, const game::DrawSpriteVertex* tl, const game::DrawSpriteVertex* br, const game::DrawSpriteVertex* tr, u32 color, u32 texture);
Site S_CDrawSpriteDC_Construct = { "CDrawSpriteDC", "Construct", 0x007C0F00, 5, { 0x8B, 0xC1, 0x8B, 0x48, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CDrawSpriteDC_Construct), KeepMask(&D_CDrawSpriteDC_Construct) };
void* __fastcall D_CDrawSpriteDC_Construct(void* self, void*, const game::DrawSpriteVertex* bl, const game::DrawSpriteVertex* tl, const game::DrawSpriteVertex* br, const game::DrawSpriteVertex* tr, u32 color, u32 texture) {
    static const auto deps = MakeDrawSpriteDependencies();
    if (Count(S_CDrawSpriteDC_Construct)) {
        void* theirs = nullptr;
        ShadowConstruct<game::CDrawSpriteDC>(S_CDrawSpriteDC_Construct, self, deps,
            [&](game::CDrawSpriteDC* copy, const auto& shadowDeps) { copy->Construct(bl, tl, br, tr, color, texture, shadowDeps); },
            [&] { theirs = reinterpret_cast<void*(__fastcall*)(void*, void*, const game::DrawSpriteVertex*, const game::DrawSpriteVertex*, const game::DrawSpriteVertex*, const game::DrawSpriteVertex*, u32, u32)>(S_CDrawSpriteDC_Construct.trampoline)(self, nullptr, bl, tl, br, tr, color, texture); });
        return theirs;
    }
    return static_cast<game::CDrawSpriteDC*>(self)->Construct(bl, tl, br, tr, color, texture, deps);
}

void __fastcall D_CDrawSpriteDC_Draw(void* self, void*);
Site S_CDrawSpriteDC_Draw = { "CDrawSpriteDC", "Draw", 0x007BF270, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x28 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CDrawSpriteDC_Draw), KeepMask(&D_CDrawSpriteDC_Draw) };
void __fastcall D_CDrawSpriteDC_Draw(void* self, void*) {
    static const auto deps = MakeDrawSpriteDependencies();
    Count(S_CDrawSpriteDC_Draw);
    static_cast<game::CDrawSpriteDC*>(self)->Draw(deps);
}

std::int32_t __fastcall D_CDrawSpriteDC_GetSize(void* self, void*);
Site S_CDrawSpriteDC_GetSize = { "CDrawSpriteDC", "GetSize", 0x004C85D0, 5, { 0xB8, 0x30, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CDrawSpriteDC_GetSize), KeepMask(&D_CDrawSpriteDC_GetSize) };
std::int32_t __fastcall D_CDrawSpriteDC_GetSize(void* self, void*) {
    if (Count(S_CDrawSpriteDC_GetSize))
        return ShadowRead<std::int32_t>(S_CDrawSpriteDC_GetSize, [] { return game::CDrawSpriteDC::GetSize(); },
            [&] { return reinterpret_cast<std::int32_t(__fastcall*)(void*, void*)>(S_CDrawSpriteDC_GetSize.trampoline)(self, nullptr); });
    return game::CDrawSpriteDC::GetSize();
}

std::int32_t __fastcall D_CDrawSpriteDC_GetSlot5Value(void* self, void*);
Site S_CDrawSpriteDC_GetSlot5Value = { "CDrawSpriteDC", "GetSlot5Value", 0x00918F90, 5, { 0xB8, 0x3E, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CDrawSpriteDC_GetSlot5Value), KeepMask(&D_CDrawSpriteDC_GetSlot5Value) };
std::int32_t __fastcall D_CDrawSpriteDC_GetSlot5Value(void* self, void*) {
    if (Count(S_CDrawSpriteDC_GetSlot5Value))
        return ShadowRead<std::int32_t>(S_CDrawSpriteDC_GetSlot5Value, [] { return game::CDrawSpriteDC::GetSlot5Value(); },
            [&] { return reinterpret_cast<std::int32_t(__fastcall*)(void*, void*)>(S_CDrawSpriteDC_GetSlot5Value.trampoline)(self, nullptr); });
    return game::CDrawSpriteDC::GetSlot5Value();
}

void* __fastcall D_CDrawRectDC_DeletingDestructor(void* self, void*, u32 flags);
Site S_CDrawRectDC_DeletingDestructor = { "CDrawRectDC", "DeletingDestructor", 0x007BF810, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CDrawRectDC_DeletingDestructor), KeepMask(&D_CDrawRectDC_DeletingDestructor) };
void* __fastcall D_CDrawRectDC_DeletingDestructor(void* self, void*, u32 flags) {
    static const auto deps = MakeDrawRectDependencies();
    Count(S_CDrawRectDC_DeletingDestructor);
    return static_cast<game::CDrawRectDC*>(self)->DeletingDestructor(flags, deps);
}

void __fastcall D_CBaseDC_Add(void* self, void*);
Site S_CBaseDC_Add = { "CBaseDC", "Add", 0x00404E90, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CBaseDC_Add), KeepMask(&D_CBaseDC_Add) };
void __fastcall D_CBaseDC_Add(void* self, void*) {
    Count(S_CBaseDC_Add);
    static_cast<game::CBaseDC*>(self)->Add();
}

void* __cdecl D_CBaseDC_OperatorNew(u32 size, u32 argument);
Site S_CBaseDC_OperatorNew = { "CBaseDC", "OperatorNew", 0x007BDD80, 5, { 0x8B, 0x44, 0x24, 0x08, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CBaseDC_OperatorNew), KeepMask(&D_CBaseDC_OperatorNew) };
void* __cdecl D_CBaseDC_OperatorNew(u32 size, u32 argument) {
    static const auto deps = MakeDrawCommandDependencies();
    Count(S_CBaseDC_OperatorNew);
    return game::CBaseDC::OperatorNew(size, argument, deps);
}

u32 __cdecl D_rage_atStringHash(const char* text, u32 seed);
Site S_rage_atStringHash = { "rage", "atStringHash", 0x005B1C30, 5, { 0x8B, 0x4C, 0x24, 0x08, 0x56 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_rage_atStringHash), KeepMask(&D_rage_atStringHash) };
u32 __cdecl D_rage_atStringHash(const char* text, u32 seed) {
    if (Count(S_rage_atStringHash))
        return ShadowRead<u32>(S_rage_atStringHash, [&] { return reiv::AtStringHash(text, seed); },
            [&] { return reinterpret_cast<u32(__cdecl*)(const char*, u32)>(S_rage_atStringHash.trampoline)(text, seed); });
    return reiv::AtStringHash(text, seed);
}

}  // namespace

const std::vector<Site*>& Sites() {
    static const std::vector<Site*> all = [] {
        std::vector<Site*> list(PedSites, PedSites + PedSiteCount);
        list.insert(list.end(), Batch1Sites, Batch1Sites + Batch1SiteCount);
        list.insert(list.end(), Batch2Sites, Batch2Sites + Batch2SiteCount);
        list.insert(list.end(), Batch3Sites, Batch3Sites + Batch3SiteCount);
        list.insert(list.end(), Batch4Sites, Batch4Sites + Batch4SiteCount);
        list.insert(list.end(), Batch5Sites, Batch5Sites + Batch5SiteCount);
        list.insert(list.end(), Batch6Sites, Batch6Sites + Batch6SiteCount);
        list.insert(list.end(), Batch7Sites, Batch7Sites + Batch7SiteCount);
        list.insert(list.end(), Batch8Sites, Batch8Sites + Batch8SiteCount);
        list.insert(list.end(), Batch9Sites, Batch9Sites + Batch9SiteCount);
        list.insert(list.end(), Batch10Sites, Batch10Sites + Batch10SiteCount);
        list.insert(list.end(), Batch11Sites, Batch11Sites + Batch11SiteCount);
        list.insert(list.end(), Batch12Sites, Batch12Sites + Batch12SiteCount);
        for (Site* site : {
                 &S_CPlayerPed_GetFieldEBC,
                 &S_CPlayerPed_GetBlockEC0,
                 &S_CPlayerPed_GetBlockED0,
                 &S_CPlayerPed_SetFieldEBC,
                 &S_CPlayerPed_SetFieldEF0,
                 &S_CPlayerPed_CopyBlockEC0,
                 &S_CPlayerPed_CopyBlockED0,
                 &S_CPlayerPed_ReturnZeroSlot48,
                 &S_CPlayerPed_ReturnOneSlot74,
                 &S_CPlayerPed_AdvanceFieldEE0,
                 &S_CPlayerPed_TestFieldEE4,
                 &S_CPlayerPed_ResetFieldEEC,
                 &S_CPlayerPed_Destroy,
                 &S_CPlayerPed_DestroyDeleting,
                 &S_CPlayerPed_ApplyModel,
                 &S_CPlayerPed_CreateControl,
                 &S_CPlayerPed_UpdateCounter,
                 &S_CPlayerPed_UpdateSlot73,
                 &S_CPlayerPed_SetProtectedAndFlags,
                 &S_CPlayerPed_SetProtectedAndFlagsWithUnused,
                 &S_CPlayerPed_AddProtectedAndFlags,
                 &S_CPlayerPed_GetPlayerProtected,
                 &S_CPlayerPed_Construct,
                 &S_CPlayerPed_ResetModelState,
                 &S_CPlayerPed_ResolveIfPlayerFlags,
                 &S_CPlayerPed_CallBlockIfPlayerFlags,
                 &S_CPlayerPed_InitializeRelations,
                 &S_CPlayerPed_ClearState3D8,
                 &S_CPlayerPed_StoreQuery7,
                 &S_CPlayerPed_StoreQuery8AndClearFlag,
                 &S_CPlayerPed_ClearReferenceE74,
                 &S_CPlayerPed_TestEitherPredicate,
                 &S_CPlayerPed_DispatchPairFirstRaw,
                 &S_CPlayerPed_DispatchPairSecondRaw,
                 &S_CPlayerPed_DispatchRelatedRaw,
                 &S_CPlayerPed_TestActionAllowed,
                 &S_CPlayerPed_UpdateRelatedFlagsRaw,
                 &S_CPlayerPed_SetInfoFlag200,
                 &S_CPlayerPed_SetInfoFlag400,
                 &S_CPlayerPed_UpdateIsolated,
                 &S_CPlayerPed_AdjustValueIsolated,
                 &S_CPlayerPed_SelectInputIsolated,
                 &S_CPlayerPed_ActInRangeIsolated,
                 &S_CPlayerPed_RequestActionIsolated,
                 &S_CDrawRectDC_Construct,
                 &S_CDrawRectDC_Draw,
                 &S_CDrawRectDC_GetSize,
                 &S_CDrawRectDC_GetSlot5Value,
                 &S_CDrawSpriteDC_Construct,
                 &S_CDrawSpriteDC_Draw,
                 &S_CDrawSpriteDC_GetSize,
                 &S_CDrawSpriteDC_GetSlot5Value,
                 &S_CDrawRectDC_DeletingDestructor,
                 &S_CBaseDC_Add,
                 &S_CBaseDC_OperatorNew,
                 &S_rage_atStringHash,
             })
            list.push_back(site);
        return list;
    }();
    return all;
}

}  // namespace reiv::hooks
