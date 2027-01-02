// Detours de rageShaderMaterialUserData, CEventGroup, ptxDomain, ptxSprite/ModelRulePropList,
// CPedIntelligence(NY) y fragTuneStruct. Cada uno tiene la ABI nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch5.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::rageShaderMaterialUserDataDependencies& UserDataDeps() {
    static const rage::rageShaderMaterialUserDataDependencies deps = MakeUserDataDependencies();
    return deps;
}
const game::CEventGroupDependencies& EventGroupDeps() {
    static const game::CEventGroupDependencies deps = MakeEventGroupDependencies();
    return deps;
}
const rage::ptxDomainDependencies& DomainDeps() {
    static const rage::ptxDomainDependencies deps = MakeptxDomainDependencies();
    return deps;
}
const rage::ptxSpriteRulePropListDependencies& SpriteListDeps() {
    static const rage::ptxSpriteRulePropListDependencies deps = MakeptxSpriteRulePropListDependencies();
    return deps;
}
const rage::ptxModelRulePropListDependencies& ModelListDeps() {
    static const rage::ptxModelRulePropListDependencies deps = MakeptxModelRulePropListDependencies();
    return deps;
}
const game::CPedIntelligenceDependencies& PedIntelligenceDeps() {
    static const game::CPedIntelligenceDependencies deps = MakeCPedIntelligenceDependencies();
    return deps;
}
const game::CPedIntelligenceNYDependencies& PedIntelligenceNYDeps() {
    static const game::CPedIntelligenceNYDependencies deps = MakeCPedIntelligenceNYDependencies();
    return deps;
}
const rage::fragTuneStructDependencies& FragTuneDeps() {
    static const rage::fragTuneStructDependencies deps = MakefragTuneStructDependencies();
    return deps;
}

u32 __cdecl H_rageShaderMaterialUserData_Destruct(Frame& f);
Site S_rageShaderMaterialUserData_Destruct = { "rageShaderMaterialUserData", "Destruct", 0x00670340, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x68, 0xB9, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&H_rageShaderMaterialUserData_Destruct), 0, true };
u32 __cdecl H_rageShaderMaterialUserData_Destruct(Frame& f) {
    Count(S_rageShaderMaterialUserData_Destruct);
    f.eax = static_cast<u32>(rage::rageShaderMaterialUserData::Destruct(Ptr(f.ecx), UserDataDeps()));
    return 0;
}

u32 __cdecl H_rageShaderMaterialUserData_DeletingDestructor(Frame& f);
Site S_rageShaderMaterialUserData_DeletingDestructor = { "rageShaderMaterialUserData", "DeletingDestructor", 0x00670310, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&H_rageShaderMaterialUserData_DeletingDestructor), 0, true };
u32 __cdecl H_rageShaderMaterialUserData_DeletingDestructor(Frame& f) {
    Count(S_rageShaderMaterialUserData_DeletingDestructor);
    f.eax = U32(rage::rageShaderMaterialUserData::DeletingDestructor(Ptr(f.ecx), f.args[0], UserDataDeps()));
    return 4;
}

u32 __fastcall D_rageShaderMaterialUserData_Slot1(void* self, void*);
Site S_rageShaderMaterialUserData_Slot1 = { "rageShaderMaterialUserData", "Slot1", 0x00670140, 5, { 0xA1, 0x94, 0x87, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterialUserData_Slot1), KeepMask(&D_rageShaderMaterialUserData_Slot1) };
u32 __fastcall D_rageShaderMaterialUserData_Slot1(void* self, void*) {
    if (Count(S_rageShaderMaterialUserData_Slot1)) {
        return ShadowRead<u32>(S_rageShaderMaterialUserData_Slot1, [&] { return rage::rageShaderMaterialUserData::Slot1(UserDataDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_rageShaderMaterialUserData_Slot1.trampoline)(self, nullptr); });
    }
    return rage::rageShaderMaterialUserData::Slot1(UserDataDeps());
}

u32 __cdecl H_CEventGroup_Construct(Frame& f);
Site S_CEventGroup_Construct = { "CEventGroup", "Construct", 0x00AA7A90, 6, { 0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_CEventGroup_Construct), 0, true };
u32 __cdecl H_CEventGroup_Construct(Frame& f) {
    Count(S_CEventGroup_Construct);
    f.eax = U32(game::CEventGroup::Construct(Ptr(f.ecx), Ptr(f.args[0]), EventGroupDeps()));
    return 4;
}

void __fastcall D_CEventGroup_Flush(void* self, void*, u32 a0);
Site S_CEventGroup_Flush = { "CEventGroup", "Flush", 0x00AA7AE0, 5, { 0x51, 0x55, 0x56, 0x33, 0xED }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_Flush), KeepMask(&D_CEventGroup_Flush) };
void __fastcall D_CEventGroup_Flush(void* self, void*, u32 a0) {
    Count(S_CEventGroup_Flush);
    game::CEventGroup::Flush(self, static_cast<std::uint8_t>(a0));
}

void __fastcall D_CEventGroup_Remove(void* self, void*, u32 a0);
Site S_CEventGroup_Remove = { "CEventGroup", "Remove", 0x00AA7B90, 7, { 0x57, 0x8B, 0xF9, 0x8B, 0x4C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_Remove), KeepMask(&D_CEventGroup_Remove) };
void __fastcall D_CEventGroup_Remove(void* self, void*, u32 a0) {
    Count(S_CEventGroup_Remove);
    game::CEventGroup::Remove(self, abi::Pointer(a0));
}

bool __fastcall D_CEventGroup_HasEventOfSameType(void* self, void*, u32 a0);
Site S_CEventGroup_HasEventOfSameType = { "CEventGroup", "HasEventOfSameType", 0x00AA7BE0, 7, { 0x51, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_HasEventOfSameType), KeepMask(&D_CEventGroup_HasEventOfSameType) };
bool __fastcall D_CEventGroup_HasEventOfSameType(void* self, void*, u32 a0) {
    Count(S_CEventGroup_HasEventOfSameType);
    return game::CEventGroup::HasEventOfSameType(self, abi::Pointer(a0));
}

bool __fastcall D_CEventGroup_HasEventMatching(void* self, void*, u32 a0);
Site S_CEventGroup_HasEventMatching = { "CEventGroup", "HasEventMatching", 0x00AA7C50, 6, { 0x53, 0x55, 0x56, 0x57, 0x8B, 0xD9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_HasEventMatching), KeepMask(&D_CEventGroup_HasEventMatching) };
bool __fastcall D_CEventGroup_HasEventMatching(void* self, void*, u32 a0) {
    Count(S_CEventGroup_HasEventMatching);
    return game::CEventGroup::HasEventMatching(self, abi::Pointer(a0));
}

u32 __fastcall D_CEventGroup_GetEventOfType(void* self, void*, u32 a0);
Site S_CEventGroup_GetEventOfType = { "CEventGroup", "GetEventOfType", 0x00AA7CA0, 6, { 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_GetEventOfType), KeepMask(&D_CEventGroup_GetEventOfType) };
u32 __fastcall D_CEventGroup_GetEventOfType(void* self, void*, u32 a0) {
    Count(S_CEventGroup_GetEventOfType);
    return abi::Address(game::CEventGroup::GetEventOfType(self, a0));
}

void __fastcall D_CEventGroup_RemoveEventsOfType(void* self, void*, u32 a0);
Site S_CEventGroup_RemoveEventsOfType = { "CEventGroup", "RemoveEventsOfType", 0x00AA7CF0, 6, { 0x53, 0x57, 0x8B, 0xD9, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_RemoveEventsOfType), KeepMask(&D_CEventGroup_RemoveEventsOfType) };
void __fastcall D_CEventGroup_RemoveEventsOfType(void* self, void*, u32 a0) {
    Count(S_CEventGroup_RemoveEventsOfType);
    game::CEventGroup::RemoveEventsOfType(self, a0);
}

bool __fastcall D_CEventGroup_Contains(void* self, void*, u32 a0);
Site S_CEventGroup_Contains = { "CEventGroup", "Contains", 0x00AA7D40, 5, { 0x8B, 0x51, 0x08, 0x33, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_Contains), KeepMask(&D_CEventGroup_Contains) };
bool __fastcall D_CEventGroup_Contains(void* self, void*, u32 a0) {
    Count(S_CEventGroup_Contains);
    return game::CEventGroup::Contains(self, abi::Pointer(a0));
}

void __fastcall D_CEventGroup_TickEvents(void* self, void*);
Site S_CEventGroup_TickEvents = { "CEventGroup", "TickEvents", 0x00AA7D70, 5, { 0x33, 0xD2, 0x39, 0x51, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_TickEvents), KeepMask(&D_CEventGroup_TickEvents) };
void __fastcall D_CEventGroup_TickEvents(void* self, void*) {
    Count(S_CEventGroup_TickEvents);
    game::CEventGroup::TickEvents(self);
}

void __fastcall D_CEventGroup_Reorganise(void* self, void*);
Site S_CEventGroup_Reorganise = { "CEventGroup", "Reorganise", 0x00AA7DA0, 5, { 0x83, 0xEC, 0x40, 0x56, 0x57 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_Reorganise), KeepMask(&D_CEventGroup_Reorganise) };
void __fastcall D_CEventGroup_Reorganise(void* self, void*) {
    Count(S_CEventGroup_Reorganise);
    game::CEventGroup::Reorganise(self);
}

void __fastcall D_CEventGroup_RemoveInvalidEvents(void* self, void*, u32 a0);
Site S_CEventGroup_RemoveInvalidEvents = { "CEventGroup", "RemoveInvalidEvents", 0x00AA7E00, 6, { 0x53, 0x55, 0x8B, 0xE9, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_RemoveInvalidEvents), KeepMask(&D_CEventGroup_RemoveInvalidEvents) };
void __fastcall D_CEventGroup_RemoveInvalidEvents(void* self, void*, u32 a0) {
    Count(S_CEventGroup_RemoveInvalidEvents);
    game::CEventGroup::RemoveInvalidEvents(self, static_cast<std::uint8_t>(a0));
}

u32 __fastcall D_CEventGroup_GetLowestPriorityEvent(void* self, void*);
Site S_CEventGroup_GetLowestPriorityEvent = { "CEventGroup", "GetLowestPriorityEvent", 0x00AA7E60, 5, { 0x83, 0xEC, 0x0C, 0x33, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_GetLowestPriorityEvent), KeepMask(&D_CEventGroup_GetLowestPriorityEvent) };
u32 __fastcall D_CEventGroup_GetLowestPriorityEvent(void* self, void*) {
    Count(S_CEventGroup_GetLowestPriorityEvent);
    return abi::Address(game::CEventGroup::GetLowestPriorityEvent(self));
}

u32 __fastcall D_CEventGroup_GetHighestPriorityEvent(void* self, void*);
Site S_CEventGroup_GetHighestPriorityEvent = { "CEventGroup", "GetHighestPriorityEvent", 0x00AA7ED0, 5, { 0x83, 0xEC, 0x0C, 0x33, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_GetHighestPriorityEvent), KeepMask(&D_CEventGroup_GetHighestPriorityEvent) };
u32 __fastcall D_CEventGroup_GetHighestPriorityEvent(void* self, void*) {
    Count(S_CEventGroup_GetHighestPriorityEvent);
    return abi::Address(game::CEventGroup::GetHighestPriorityEvent(self, EventGroupDeps()));
}

bool __fastcall D_CEventGroup_HasScriptCommandOfTaskType(void* self, void*, u32 a0);
Site S_CEventGroup_HasScriptCommandOfTaskType = { "CEventGroup", "HasScriptCommandOfTaskType", 0x00AA7FB0, 6, { 0x55, 0x57, 0x8B, 0xE9, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_HasScriptCommandOfTaskType), KeepMask(&D_CEventGroup_HasScriptCommandOfTaskType) };
bool __fastcall D_CEventGroup_HasScriptCommandOfTaskType(void* self, void*, u32 a0) {
    Count(S_CEventGroup_HasScriptCommandOfTaskType);
    return game::CEventGroup::HasScriptCommandOfTaskType(self, a0);
}

float __fastcall D_CEventGroup_GetSoundLevel(void* self, void*, u32 a0, u32 a1);
Site S_CEventGroup_GetSoundLevel = { "CEventGroup", "GetSoundLevel", 0x00AA8030, 5, { 0x51, 0x0F, 0x57, 0xC0, 0x55 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_GetSoundLevel), KeepMask(&D_CEventGroup_GetSoundLevel) };
float __fastcall D_CEventGroup_GetSoundLevel(void* self, void*, u32 a0, u32 a1) {
    Count(S_CEventGroup_GetSoundLevel);
    return game::CEventGroup::GetSoundLevel(self, abi::Pointer(a0), abi::Pointer(a1), EventGroupDeps());
}

void __fastcall D_CEventGroup_Destruct(void* self, void*);
Site S_CEventGroup_Destruct = { "CEventGroup", "Destruct", 0x00AA80C0, 8, { 0x6A, 0x00, 0xC7, 0x01, 0x84, 0x00, 0xD9, 0x00 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_Destruct), KeepMask(&D_CEventGroup_Destruct) };
void __fastcall D_CEventGroup_Destruct(void* self, void*) {
    Count(S_CEventGroup_Destruct);
    game::CEventGroup::Destruct(self, EventGroupDeps());
}

u32 __fastcall D_CEventGroup_Add(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_CEventGroup_Add = { "CEventGroup", "Add", 0x00AA80D0, 7, { 0x51, 0x57, 0x8B, 0xF9, 0x8B, 0x47, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_Add), KeepMask(&D_CEventGroup_Add) };
u32 __fastcall D_CEventGroup_Add(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_CEventGroup_Add);
    return abi::Address(game::CEventGroup::Add(self, abi::Pointer(a0), static_cast<std::uint8_t>(a1), static_cast<std::uint8_t>(a2), EventGroupDeps()));
}

void __fastcall D_CEventGroup_RemoveType62Matching(void* self, void*, u32 a0);
Site S_CEventGroup_RemoveType62Matching = { "CEventGroup", "RemoveType62Matching", 0x00AA8340, 6, { 0x53, 0x55, 0x8B, 0xE9, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_RemoveType62Matching), KeepMask(&D_CEventGroup_RemoveType62Matching) };
void __fastcall D_CEventGroup_RemoveType62Matching(void* self, void*, u32 a0) {
    Count(S_CEventGroup_RemoveType62Matching);
    game::CEventGroup::RemoveType62Matching(self, a0);
}

u32 __fastcall D_CEventGroup_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CEventGroup_ScalarDeletingDestructor = { "CEventGroup", "ScalarDeletingDestructor", 0x00AA83D0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xE8, 0xFC, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CEventGroup_ScalarDeletingDestructor), KeepMask(&D_CEventGroup_ScalarDeletingDestructor) };
u32 __fastcall D_CEventGroup_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CEventGroup_ScalarDeletingDestructor);
    return abi::Address(game::CEventGroup::ScalarDeletingDestructor(self, a0, EventGroupDeps()));
}

u32 __cdecl H_ptxDomain_ScalarDeletingDestructor(Frame& f);
Site S_ptxDomain_ScalarDeletingDestructor = { "ptxDomain", "ScalarDeletingDestructor", 0x00557500, 10, { 0x56, 0x57, 0x8B, 0xF9, 0x8D, 0xB7, 0x88, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxDomain_ScalarDeletingDestructor), 0, true };
u32 __cdecl H_ptxDomain_ScalarDeletingDestructor(Frame& f) {
    Count(S_ptxDomain_ScalarDeletingDestructor);
    f.eax = U32(rage::ptxDomain::ScalarDeletingDestructor(Ptr(f.ecx), f.args[0], DomainDeps()));
    return 4;
}

u32 __fastcall D_ptxDomain_Slot1(void* self, void*);
Site S_ptxDomain_Slot1 = { "ptxDomain", "Slot1", 0x00557F80, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomain_Slot1), KeepMask(&D_ptxDomain_Slot1) };
u32 __fastcall D_ptxDomain_Slot1(void* self, void*) {
    Count(S_ptxDomain_Slot1);
    return rage::ptxDomain::Slot1(self, DomainDeps());
}

u32 __fastcall D_ptxDomain_Slot2(void* self, void*, u32 a0);
Site S_ptxDomain_Slot2 = { "ptxDomain", "Slot2", 0x00557450, 10, { 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x81, 0xF0, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomain_Slot2), KeepMask(&D_ptxDomain_Slot2) };
u32 __fastcall D_ptxDomain_Slot2(void* self, void*, u32 a0) {
    Count(S_ptxDomain_Slot2);
    return abi::Address(rage::ptxDomain::Slot2(self, static_cast<float*>(abi::Pointer(a0))));
}

u32 __fastcall D_ptxDomain_Slot3(void* self, void*, u32 a0);
Site S_ptxDomain_Slot3 = { "ptxDomain", "Slot3", 0x00557480, 10, { 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x81, 0xE0, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomain_Slot3), KeepMask(&D_ptxDomain_Slot3) };
u32 __fastcall D_ptxDomain_Slot3(void* self, void*, u32 a0) {
    Count(S_ptxDomain_Slot3);
    return abi::Address(rage::ptxDomain::Slot3(self, static_cast<float*>(abi::Pointer(a0))));
}

u32 __fastcall D_ptxDomain_Slot4(void* self, void*, u32 a0, u32 a1);
Site S_ptxDomain_Slot4 = { "ptxDomain", "Slot4", 0x005574B0, 7, { 0x8B, 0x44, 0x24, 0x04, 0x0F, 0x57, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomain_Slot4), KeepMask(&D_ptxDomain_Slot4) };
u32 __fastcall D_ptxDomain_Slot4(void* self, void*, u32 a0, u32 a1) {
    Count(S_ptxDomain_Slot4);
    return abi::Address(rage::ptxDomain::Slot4(static_cast<float*>(abi::Pointer(a0))));
}

u32 __fastcall D_ptxDomain_Slot5(void* self, void*, float a0, u32 a1);
Site S_ptxDomain_Slot5 = { "ptxDomain", "Slot5", 0x00558030, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomain_Slot5), KeepMask(&D_ptxDomain_Slot5) };
u32 __fastcall D_ptxDomain_Slot5(void* self, void*, float a0, u32 a1) {
    Count(S_ptxDomain_Slot5);
    return rage::ptxDomain::Slot5(self, a0, a1, DomainDeps());
}

u32 __fastcall D_ptxDomain_Slot6(void* self, void*);
Site S_ptxDomain_Slot6 = { "ptxDomain", "Slot6", 0x005574D0, 5, { 0xA1, 0x84, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxDomain_Slot6), KeepMask(&D_ptxDomain_Slot6) };
u32 __fastcall D_ptxDomain_Slot6(void* self, void*) {
    if (Count(S_ptxDomain_Slot6)) {
        return ShadowRead<u32>(S_ptxDomain_Slot6, [&] { return rage::ptxDomain::Slot6(DomainDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxDomain_Slot6.trampoline)(self, nullptr); });
    }
    return rage::ptxDomain::Slot6(DomainDeps());
}

void __fastcall D_ptxSpriteRulePropList_Slot1(void* self, void*);
Site S_ptxSpriteRulePropList_Slot1 = { "ptxSpriteRulePropList", "Slot1", 0x0055D710, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxSpriteRulePropList_Slot1), KeepMask(&D_ptxSpriteRulePropList_Slot1) };
void __fastcall D_ptxSpriteRulePropList_Slot1(void* self, void*) {
    Count(S_ptxSpriteRulePropList_Slot1);
    rage::ptxSpriteRulePropList::Slot1(self, SpriteListDeps());
}

u32 __fastcall D_ptxSpriteRulePropList_Slot2(void* self, void*);
Site S_ptxSpriteRulePropList_Slot2 = { "ptxSpriteRulePropList", "Slot2", 0x0055D9E0, 5, { 0xA1, 0x74, 0x85, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxSpriteRulePropList_Slot2), KeepMask(&D_ptxSpriteRulePropList_Slot2) };
u32 __fastcall D_ptxSpriteRulePropList_Slot2(void* self, void*) {
    if (Count(S_ptxSpriteRulePropList_Slot2)) {
        return ShadowRead<u32>(S_ptxSpriteRulePropList_Slot2, [&] { return rage::ptxSpriteRulePropList::Slot2(SpriteListDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxSpriteRulePropList_Slot2.trampoline)(self, nullptr); });
    }
    return rage::ptxSpriteRulePropList::Slot2(SpriteListDeps());
}

u32 __cdecl H_ptxSpriteRulePropList_ScalarDeletingDestructor(Frame& f);
Site S_ptxSpriteRulePropList_ScalarDeletingDestructor = { "ptxSpriteRulePropList", "ScalarDeletingDestructor", 0x0055D9F0, 8, { 0x57, 0x8B, 0xF9, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxSpriteRulePropList_ScalarDeletingDestructor), 0, true };
u32 __cdecl H_ptxSpriteRulePropList_ScalarDeletingDestructor(Frame& f) {
    Count(S_ptxSpriteRulePropList_ScalarDeletingDestructor);
    f.eax = U32(rage::ptxSpriteRulePropList::ScalarDeletingDestructor(Ptr(f.ecx), f.args[0], SpriteListDeps()));
    return 4;
}

u32 __cdecl H_ptxSpriteRulePropList_Destruct(Frame& f);
Site S_ptxSpriteRulePropList_Destruct = { "ptxSpriteRulePropList", "Destruct", 0x0055DA20, 7, { 0x56, 0x8D, 0xB7, 0xBC, 0x04, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxSpriteRulePropList_Destruct), 0, true };
u32 __cdecl H_ptxSpriteRulePropList_Destruct(Frame& f) {
    Count(S_ptxSpriteRulePropList_Destruct);
    rage::ptxSpriteRulePropList::Destruct(Ptr(f.edi), SpriteListDeps());
    return 0;
}

u32 __cdecl H_ptxSpriteRulePropList_Construct(Frame& f);
Site S_ptxSpriteRulePropList_Construct = { "ptxSpriteRulePropList", "Construct", 0x0055D690, 9, { 0x56, 0x57, 0x8B, 0xF8, 0xE8, 0xC7, 0xF6, 0xFF, 0xFF }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxSpriteRulePropList_Construct), 0, true };
u32 __cdecl H_ptxSpriteRulePropList_Construct(Frame& f) {
    Count(S_ptxSpriteRulePropList_Construct);
    f.eax = U32(rage::ptxSpriteRulePropList::Construct(Ptr(f.eax), SpriteListDeps()));
    return 0;
}

u32 __cdecl H_ptxSpriteRulePropList_ResourceConstruct(Frame& f);
Site S_ptxSpriteRulePropList_ResourceConstruct = { "ptxSpriteRulePropList", "ResourceConstruct", 0x00584740, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxSpriteRulePropList_ResourceConstruct), 0, true };
u32 __cdecl H_ptxSpriteRulePropList_ResourceConstruct(Frame& f) {
    Count(S_ptxSpriteRulePropList_ResourceConstruct);
    f.eax = U32(rage::ptxSpriteRulePropList::ResourceConstruct(Ptr(f.eax), Ptr(f.args[0]), SpriteListDeps()));
    return 4;
}

void __fastcall D_ptxModelRulePropList_Slot1(void* self, void*);
Site S_ptxModelRulePropList_Slot1 = { "ptxModelRulePropList", "Slot1", 0x0056A5C0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxModelRulePropList_Slot1), KeepMask(&D_ptxModelRulePropList_Slot1) };
void __fastcall D_ptxModelRulePropList_Slot1(void* self, void*) {
    Count(S_ptxModelRulePropList_Slot1);
    rage::ptxModelRulePropList::Slot1(self, ModelListDeps());
}

u32 __fastcall D_ptxModelRulePropList_Slot2(void* self, void*);
Site S_ptxModelRulePropList_Slot2 = { "ptxModelRulePropList", "Slot2", 0x0056A8B0, 5, { 0xA1, 0x78, 0x85, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxModelRulePropList_Slot2), KeepMask(&D_ptxModelRulePropList_Slot2) };
u32 __fastcall D_ptxModelRulePropList_Slot2(void* self, void*) {
    if (Count(S_ptxModelRulePropList_Slot2)) {
        return ShadowRead<u32>(S_ptxModelRulePropList_Slot2, [&] { return rage::ptxModelRulePropList::Slot2(ModelListDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxModelRulePropList_Slot2.trampoline)(self, nullptr); });
    }
    return rage::ptxModelRulePropList::Slot2(ModelListDeps());
}

u32 __cdecl H_ptxModelRulePropList_ScalarDeletingDestructor(Frame& f);
Site S_ptxModelRulePropList_ScalarDeletingDestructor = { "ptxModelRulePropList", "ScalarDeletingDestructor", 0x0056A8C0, 8, { 0x57, 0x8B, 0xF9, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxModelRulePropList_ScalarDeletingDestructor), 0, true };
u32 __cdecl H_ptxModelRulePropList_ScalarDeletingDestructor(Frame& f) {
    Count(S_ptxModelRulePropList_ScalarDeletingDestructor);
    f.eax = U32(rage::ptxModelRulePropList::ScalarDeletingDestructor(Ptr(f.ecx), f.args[0], ModelListDeps()));
    return 4;
}

u32 __cdecl H_ptxModelRulePropList_Destruct(Frame& f);
Site S_ptxModelRulePropList_Destruct = { "ptxModelRulePropList", "Destruct", 0x0056A8F0, 7, { 0x56, 0x8D, 0xB7, 0xF0, 0x04, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxModelRulePropList_Destruct), 0, true };
u32 __cdecl H_ptxModelRulePropList_Destruct(Frame& f) {
    Count(S_ptxModelRulePropList_Destruct);
    rage::ptxModelRulePropList::Destruct(Ptr(f.edi), ModelListDeps());
    return 0;
}

u32 __cdecl H_ptxModelRulePropList_Construct(Frame& f);
Site S_ptxModelRulePropList_Construct = { "ptxModelRulePropList", "Construct", 0x0056A530, 9, { 0x56, 0x57, 0x8B, 0xF8, 0xE8, 0x27, 0x28, 0xFF, 0xFF }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxModelRulePropList_Construct), 0, true };
u32 __cdecl H_ptxModelRulePropList_Construct(Frame& f) {
    Count(S_ptxModelRulePropList_Construct);
    f.eax = U32(rage::ptxModelRulePropList::Construct(Ptr(f.eax), ModelListDeps()));
    return 0;
}

u32 __cdecl H_ptxModelRulePropList_ResourceConstruct(Frame& f);
Site S_ptxModelRulePropList_ResourceConstruct = { "ptxModelRulePropList", "ResourceConstruct", 0x005847E0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxModelRulePropList_ResourceConstruct), 0, true };
u32 __cdecl H_ptxModelRulePropList_ResourceConstruct(Frame& f) {
    Count(S_ptxModelRulePropList_ResourceConstruct);
    f.eax = U32(rage::ptxModelRulePropList::ResourceConstruct(Ptr(f.eax), Ptr(f.args[0]), ModelListDeps()));
    return 4;
}

u32 __fastcall D_CPedIntelligenceNY_GetField2F0(void* self, void*);
Site S_CPedIntelligenceNY_GetField2F0 = { "CPedIntelligenceNY", "GetField2F0", 0x00451A00, 6, { 0x8D, 0x81, 0xF0, 0x02, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligenceNY_GetField2F0), KeepMask(&D_CPedIntelligenceNY_GetField2F0) };
u32 __fastcall D_CPedIntelligenceNY_GetField2F0(void* self, void*) {
    if (Count(S_CPedIntelligenceNY_GetField2F0)) {
        return ShadowRead<u32>(S_CPedIntelligenceNY_GetField2F0, [&] { return abi::Address(game::CPedIntelligenceNY::GetField2F0(self)); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_CPedIntelligenceNY_GetField2F0.trampoline)(self, nullptr); });
    }
    return abi::Address(game::CPedIntelligenceNY::GetField2F0(self));
}

u32 __fastcall D_CPedIntelligenceNY_GetField330(void* self, void*);
Site S_CPedIntelligenceNY_GetField330 = { "CPedIntelligenceNY", "GetField330", 0x00451A10, 6, { 0x8D, 0x81, 0x30, 0x03, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligenceNY_GetField330), KeepMask(&D_CPedIntelligenceNY_GetField330) };
u32 __fastcall D_CPedIntelligenceNY_GetField330(void* self, void*) {
    if (Count(S_CPedIntelligenceNY_GetField330)) {
        return ShadowRead<u32>(S_CPedIntelligenceNY_GetField330, [&] { return abi::Address(game::CPedIntelligenceNY::GetField330(self)); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_CPedIntelligenceNY_GetField330.trampoline)(self, nullptr); });
    }
    return abi::Address(game::CPedIntelligenceNY::GetField330(self));
}

u32 __cdecl H_CPedIntelligenceNY_Construct(Frame& f);
Site S_CPedIntelligenceNY_Construct = { "CPedIntelligenceNY", "Construct", 0x00451A20, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_CPedIntelligenceNY_Construct), 0, true };
u32 __cdecl H_CPedIntelligenceNY_Construct(Frame& f) {
    Count(S_CPedIntelligenceNY_Construct);
    f.eax = U32(game::CPedIntelligenceNY::Construct(Ptr(f.esi), Ptr(f.args[0]), PedIntelligenceNYDeps()));
    return 4;
}

u32 __fastcall D_CPedIntelligenceNY_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CPedIntelligenceNY_ScalarDeletingDestructor = { "CPedIntelligenceNY", "ScalarDeletingDestructor", 0x00451A70, 9, { 0x56, 0x8B, 0xF1, 0x8D, 0x8E, 0x30, 0x03, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligenceNY_ScalarDeletingDestructor), KeepMask(&D_CPedIntelligenceNY_ScalarDeletingDestructor) };
u32 __fastcall D_CPedIntelligenceNY_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CPedIntelligenceNY_ScalarDeletingDestructor);
    return abi::Address(game::CPedIntelligenceNY::ScalarDeletingDestructor(self, a0, PedIntelligenceNYDeps()));
}

u32 __fastcall D_CPedIntelligenceNY_Slot3(void* self, void*, u32 a0);
Site S_CPedIntelligenceNY_Slot3 = { "CPedIntelligenceNY", "Slot3", 0x00451AE0, 5, { 0x56, 0x8B, 0x74, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligenceNY_Slot3), KeepMask(&D_CPedIntelligenceNY_Slot3) };
u32 __fastcall D_CPedIntelligenceNY_Slot3(void* self, void*, u32 a0) {
    Count(S_CPedIntelligenceNY_Slot3);
    return game::CPedIntelligenceNY::Slot3(self, abi::Pointer(a0), PedIntelligenceNYDeps());
}

u32 __cdecl H_CPedIntelligenceNY_Slot4(Frame& f);
Site S_CPedIntelligenceNY_Slot4 = { "CPedIntelligenceNY", "Slot4", 0x00451B50, 6, { 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_CPedIntelligenceNY_Slot4), 0, true };
u32 __cdecl H_CPedIntelligenceNY_Slot4(Frame& f) {
    Count(S_CPedIntelligenceNY_Slot4);
    f.eax = static_cast<u32>(game::CPedIntelligenceNY::Slot4(Ptr(f.ecx), Ptr(f.args[0]), PedIntelligenceNYDeps()));
    return 4;
}

u32 __cdecl H_CPedIntelligenceNY_Slot5(Frame& f);
Site S_CPedIntelligenceNY_Slot5 = { "CPedIntelligenceNY", "Slot5", 0x00451BD0, 10, { 0x8B, 0x4C, 0x24, 0x04, 0xD9, 0x05, 0x64, 0x6A, 0xE8, 0x00 }, -1, 6, false, nullptr,
    reinterpret_cast<void*>(&H_CPedIntelligenceNY_Slot5), 0, true };
u32 __cdecl H_CPedIntelligenceNY_Slot5(Frame& f) {
    Count(S_CPedIntelligenceNY_Slot5);
    f.eax = static_cast<u32>(game::CPedIntelligenceNY::Slot5(Ptr(f.ecx), Ptr(f.args[0]), PedIntelligenceNYDeps()));
    return 4;
}

u32 __fastcall D_CPedIntelligenceNY_Slot6(void* self, void*, u32 a0, u32 a1);
Site S_CPedIntelligenceNY_Slot6 = { "CPedIntelligenceNY", "Slot6", 0x00451C00, 11, { 0x8B, 0x44, 0x24, 0x08, 0xF6, 0x80, 0x6C, 0x02, 0x00, 0x00, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligenceNY_Slot6), KeepMask(&D_CPedIntelligenceNY_Slot6) };
u32 __fastcall D_CPedIntelligenceNY_Slot6(void* self, void*, u32 a0, u32 a1) {
    Count(S_CPedIntelligenceNY_Slot6);
    return game::CPedIntelligenceNY::Slot6(self, abi::Pointer(a0), abi::Pointer(a1), PedIntelligenceNYDeps());
}

u32 __fastcall D_CPedIntelligence_Construct(void* self, void*, u32 a0);
Site S_CPedIntelligence_Construct = { "CPedIntelligence", "Construct", 0x009C3F40, 5, { 0x53, 0x55, 0x56, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligence_Construct), KeepMask(&D_CPedIntelligence_Construct) };
u32 __fastcall D_CPedIntelligence_Construct(void* self, void*, u32 a0) {
    Count(S_CPedIntelligence_Construct);
    return abi::Address(game::CPedIntelligence::Construct(self, abi::Pointer(a0), PedIntelligenceDeps()));
}

void __fastcall D_CPedIntelligence_Destruct(void* self, void*);
Site S_CPedIntelligence_Destruct = { "CPedIntelligence", "Destruct", 0x009C4160, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x5C, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPedIntelligence_Destruct), KeepMask(&D_CPedIntelligence_Destruct) };
void __fastcall D_CPedIntelligence_Destruct(void* self, void*) {
    Count(S_CPedIntelligence_Destruct);
    game::CPedIntelligence::Destruct(self, PedIntelligenceDeps());
}

u32 __fastcall D_fragTuneStruct_Construct(void* self, void*);
Site S_fragTuneStruct_Construct = { "fragTuneStruct", "Construct", 0x00534560, 9, { 0x51, 0xF3, 0x0F, 0x10, 0x05, 0x68, 0xE6, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_fragTuneStruct_Construct), KeepMask(&D_fragTuneStruct_Construct) };
u32 __fastcall D_fragTuneStruct_Construct(void* self, void*) {
    Count(S_fragTuneStruct_Construct);
    return abi::Address(rage::fragTuneStruct::Construct(self, FragTuneDeps()));
}

void __fastcall D_fragTuneStruct_Destruct(void* self, void*);
Site S_fragTuneStruct_Destruct = { "fragTuneStruct", "Destruct", 0x005347A0, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x60 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fragTuneStruct_Destruct), KeepMask(&D_fragTuneStruct_Destruct) };
void __fastcall D_fragTuneStruct_Destruct(void* self, void*) {
    Count(S_fragTuneStruct_Destruct);
    rage::fragTuneStruct::Destruct(self, FragTuneDeps());
}

u32 __fastcall D_fragTuneStruct_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_fragTuneStruct_ScalarDeletingDestructor = { "fragTuneStruct", "ScalarDeletingDestructor", 0x00534770, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fragTuneStruct_ScalarDeletingDestructor), KeepMask(&D_fragTuneStruct_ScalarDeletingDestructor) };
u32 __fastcall D_fragTuneStruct_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_fragTuneStruct_ScalarDeletingDestructor);
    return abi::Address(rage::fragTuneStruct::ScalarDeletingDestructor(self, a0, FragTuneDeps()));
}

u32 __fastcall D_fragTuneStruct_Slot1(void* self, void*);
Site S_fragTuneStruct_Slot1 = { "fragTuneStruct", "Slot1", 0x00534410, 5, { 0xA1, 0x48, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_fragTuneStruct_Slot1), KeepMask(&D_fragTuneStruct_Slot1) };
u32 __fastcall D_fragTuneStruct_Slot1(void* self, void*) {
    if (Count(S_fragTuneStruct_Slot1)) {
        return ShadowRead<u32>(S_fragTuneStruct_Slot1, [&] { return rage::fragTuneStruct::Slot1(FragTuneDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_fragTuneStruct_Slot1.trampoline)(self, nullptr); });
    }
    return rage::fragTuneStruct::Slot1(FragTuneDeps());
}

}  // namespace

extern Site* const Batch5Sites[] = {
    &S_rageShaderMaterialUserData_Destruct,
    &S_rageShaderMaterialUserData_DeletingDestructor,
    &S_rageShaderMaterialUserData_Slot1,
    &S_CEventGroup_Construct,
    &S_CEventGroup_Flush,
    &S_CEventGroup_Remove,
    &S_CEventGroup_HasEventOfSameType,
    &S_CEventGroup_HasEventMatching,
    &S_CEventGroup_GetEventOfType,
    &S_CEventGroup_RemoveEventsOfType,
    &S_CEventGroup_Contains,
    &S_CEventGroup_TickEvents,
    &S_CEventGroup_Reorganise,
    &S_CEventGroup_RemoveInvalidEvents,
    &S_CEventGroup_GetLowestPriorityEvent,
    &S_CEventGroup_GetHighestPriorityEvent,
    &S_CEventGroup_HasScriptCommandOfTaskType,
    &S_CEventGroup_GetSoundLevel,
    &S_CEventGroup_Destruct,
    &S_CEventGroup_Add,
    &S_CEventGroup_RemoveType62Matching,
    &S_CEventGroup_ScalarDeletingDestructor,
    &S_ptxDomain_ScalarDeletingDestructor,
    &S_ptxDomain_Slot1,
    &S_ptxDomain_Slot2,
    &S_ptxDomain_Slot3,
    &S_ptxDomain_Slot4,
    &S_ptxDomain_Slot5,
    &S_ptxDomain_Slot6,
    &S_ptxSpriteRulePropList_Slot1,
    &S_ptxSpriteRulePropList_Slot2,
    &S_ptxSpriteRulePropList_ScalarDeletingDestructor,
    &S_ptxSpriteRulePropList_Destruct,
    &S_ptxSpriteRulePropList_Construct,
    &S_ptxSpriteRulePropList_ResourceConstruct,
    &S_ptxModelRulePropList_Slot1,
    &S_ptxModelRulePropList_Slot2,
    &S_ptxModelRulePropList_ScalarDeletingDestructor,
    &S_ptxModelRulePropList_Destruct,
    &S_ptxModelRulePropList_Construct,
    &S_ptxModelRulePropList_ResourceConstruct,
    &S_CPedIntelligenceNY_GetField2F0,
    &S_CPedIntelligenceNY_GetField330,
    &S_CPedIntelligenceNY_Construct,
    &S_CPedIntelligenceNY_ScalarDeletingDestructor,
    &S_CPedIntelligenceNY_Slot3,
    &S_CPedIntelligenceNY_Slot4,
    &S_CPedIntelligenceNY_Slot5,
    &S_CPedIntelligenceNY_Slot6,
    &S_CPedIntelligence_Construct,
    &S_CPedIntelligence_Destruct,
    &S_fragTuneStruct_Construct,
    &S_fragTuneStruct_Destruct,
    &S_fragTuneStruct_ScalarDeletingDestructor,
    &S_fragTuneStruct_Slot1,
};
extern const std::size_t Batch5SiteCount = 55;

}  // namespace reiv::hooks
