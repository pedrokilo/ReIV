// Detours de las clases de la tanda 1. Cada uno tiene la ABI nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch1.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
const rage::ptxTimeLineDependencies& ptxTimeLineDeps() {
    static const rage::ptxTimeLineDependencies deps = MakeptxTimeLineDependencies();
    return deps;
}
const rage::rageShaderMaterialGroupDependencies& rageShaderMaterialGroupDeps() {
    static const rage::rageShaderMaterialGroupDependencies deps = MakerageShaderMaterialGroupDependencies();
    return deps;
}
const rage::crExpressionProcessorTypes::ExpressionFilterDependencies& ExpressionFilterDeps() {
    static const rage::crExpressionProcessorTypes::ExpressionFilterDependencies deps = MakeExpressionFilterDependencies();
    return deps;
}
const rage::crWeightSetDependencies& crWeightSetDeps() {
    static const rage::crWeightSetDependencies deps = MakecrWeightSetDependencies();
    return deps;
}
const rage::crmtMotionTreeDependencies& crmtMotionTreeDeps() {
    static const rage::crmtMotionTreeDependencies deps = MakecrmtMotionTreeDependencies();
    return deps;
}
const ART::AgentComponentsManagerDependencies& AgentComponentsManagerDeps() {
    static const ART::AgentComponentsManagerDependencies deps = MakeAgentComponentsManagerDependencies();
    return deps;
}
const ART::AssetManagerDependencies& AssetManagerDeps() {
    static const ART::AssetManagerDependencies deps = MakeAssetManagerDependencies();
    return deps;
}
const rage::crmtFrameBufferDynamicDependencies& crmtFrameBufferDynamicDeps() {
    static const rage::crmtFrameBufferDynamicDependencies deps = MakecrmtFrameBufferDynamicDependencies();
    return deps;
}
const game::CMediaStreamReaderCallbackDependencies& CMediaStreamReaderCallbackDeps() {
    static const game::CMediaStreamReaderCallbackDependencies deps = MakeCMediaStreamReaderCallbackDependencies();
    return deps;
}

u32 __fastcall D_ptxTimeLine_GetGlobal18A857C(void* self, void*);
Site S_ptxTimeLine_GetGlobal18A857C = { "ptxTimeLine", "GetGlobal18A857C", 0x0056F960, 5, { 0xA1, 0x7C, 0x85, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxTimeLine_GetGlobal18A857C), KeepMask(&D_ptxTimeLine_GetGlobal18A857C) };
u32 __fastcall D_ptxTimeLine_GetGlobal18A857C(void* self, void*) {
    if (Count(S_ptxTimeLine_GetGlobal18A857C))
        return ShadowRead<u32>(S_ptxTimeLine_GetGlobal18A857C, [&] { return rage::ptxTimeLine::GetGlobal18A857C(ptxTimeLineDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxTimeLine_GetGlobal18A857C.trampoline)(self, nullptr); });
    return rage::ptxTimeLine::GetGlobal18A857C(ptxTimeLineDeps());
}

u32 __fastcall D_ptxTimeLine_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_ptxTimeLine_ScalarDeletingDestructor = { "ptxTimeLine", "ScalarDeletingDestructor", 0x0056F970, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xE8, 0x59, 0x01, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxTimeLine_ScalarDeletingDestructor), KeepMask(&D_ptxTimeLine_ScalarDeletingDestructor) };
u32 __fastcall D_ptxTimeLine_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_ptxTimeLine_ScalarDeletingDestructor);
    return abi::Address(rage::ptxTimeLine::ScalarDeletingDestructor(self, a0, ptxTimeLineDeps()));
}

void __fastcall D_ptxTimeLine_Destruct(void* self, void*);
Site S_ptxTimeLine_Destruct = { "ptxTimeLine", "Destruct", 0x00585360, 8, { 0x56, 0x8B, 0xF1, 0x57, 0x0F, 0xB7, 0x7E, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxTimeLine_Destruct), KeepMask(&D_ptxTimeLine_Destruct) };
void __fastcall D_ptxTimeLine_Destruct(void* self, void*) {
    Count(S_ptxTimeLine_Destruct);
    rage::ptxTimeLine::Destruct(self, ptxTimeLineDeps());
}

u32 __fastcall D_rageShaderMaterialGroup_GetGlobal18A879C(void* self, void*);
Site S_rageShaderMaterialGroup_GetGlobal18A879C = { "rageShaderMaterialGroup", "GetGlobal18A879C", 0x006707A0, 5, { 0xA1, 0x9C, 0x87, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterialGroup_GetGlobal18A879C), KeepMask(&D_rageShaderMaterialGroup_GetGlobal18A879C) };
u32 __fastcall D_rageShaderMaterialGroup_GetGlobal18A879C(void* self, void*) {
    if (Count(S_rageShaderMaterialGroup_GetGlobal18A879C))
        return ShadowRead<u32>(S_rageShaderMaterialGroup_GetGlobal18A879C, [&] { return rage::rageShaderMaterialGroup::GetGlobal18A879C(rageShaderMaterialGroupDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_rageShaderMaterialGroup_GetGlobal18A879C.trampoline)(self, nullptr); });
    return rage::rageShaderMaterialGroup::GetGlobal18A879C(rageShaderMaterialGroupDeps());
}

u32 __cdecl H_rageShaderMaterialGroup_ScalarDeletingDestructor(Frame& f);
Site S_rageShaderMaterialGroup_ScalarDeletingDestructor = { "rageShaderMaterialGroup", "ScalarDeletingDestructor", 0x00670920, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&H_rageShaderMaterialGroup_ScalarDeletingDestructor), 0, true };
u32 __cdecl H_rageShaderMaterialGroup_ScalarDeletingDestructor(Frame& f) {
    Count(S_rageShaderMaterialGroup_ScalarDeletingDestructor);
    f.eax = U32(rage::rageShaderMaterialGroup::ScalarDeletingDestructor(Ptr(f.ecx), f.args[0], rageShaderMaterialGroupDeps()));
    return 4;
}

u32 __cdecl H_rageShaderMaterialGroup_Destruct(Frame& f);
Site S_rageShaderMaterialGroup_Destruct = { "rageShaderMaterialGroup", "Destruct", 0x00670950, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x80, 0xB9, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&H_rageShaderMaterialGroup_Destruct), 0, true };
u32 __cdecl H_rageShaderMaterialGroup_Destruct(Frame& f) {
    Count(S_rageShaderMaterialGroup_Destruct);
    rage::rageShaderMaterialGroup::Destruct(Ptr(f.ecx), rageShaderMaterialGroupDeps());
    return 0;
}

u32 __fastcall D_ExpressionFilter_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_ExpressionFilter_ScalarDeletingDestructor = { "ExpressionFilter", "ScalarDeletingDestructor", 0x0050ECC0, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ExpressionFilter_ScalarDeletingDestructor), KeepMask(&D_ExpressionFilter_ScalarDeletingDestructor) };
u32 __fastcall D_ExpressionFilter_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_ExpressionFilter_ScalarDeletingDestructor);
    return abi::Address(rage::crExpressionProcessorTypes::ExpressionFilter::ScalarDeletingDestructor(self, a0, ExpressionFilterDeps()));
}

u8 __fastcall D_ExpressionFilter_Slot3(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_ExpressionFilter_Slot3 = { "ExpressionFilter", "Slot3", 0x0050ECF0, 5, { 0x8B, 0x41, 0x0C, 0x85, 0xC0 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_ExpressionFilter_Slot3), KeepMask(&D_ExpressionFilter_Slot3) };
u8 __fastcall D_ExpressionFilter_Slot3(void* self, void*, u32 a0, u32 a1, u32 a2) {
    if (Count(S_ExpressionFilter_Slot3))
        return ShadowRead<u8>(S_ExpressionFilter_Slot3, [&] { return rage::crExpressionProcessorTypes::ExpressionFilter::Slot3(self, static_cast<u8>(a0), static_cast<std::uint16_t>(a1)); },
            [&] { return reinterpret_cast<u8(__fastcall*)(void*, void*, u32, u32, u32)>(S_ExpressionFilter_Slot3.trampoline)(self, nullptr, a0, a1, a2); });
    return rage::crExpressionProcessorTypes::ExpressionFilter::Slot3(self, static_cast<u8>(a0), static_cast<std::uint16_t>(a1));
}

u32 __fastcall D_ExpressionFilter_Slot4(void* self, void*);
Site S_ExpressionFilter_Slot4 = { "ExpressionFilter", "Slot4", 0x0050ED70, 5, { 0x8B, 0x51, 0x0C, 0x33, 0xC0 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_ExpressionFilter_Slot4), KeepMask(&D_ExpressionFilter_Slot4) };
u32 __fastcall D_ExpressionFilter_Slot4(void* self, void*) {
    if (Count(S_ExpressionFilter_Slot4))
        return ShadowRead<u32>(S_ExpressionFilter_Slot4, [&] { return rage::crExpressionProcessorTypes::ExpressionFilter::Slot4(self); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ExpressionFilter_Slot4.trampoline)(self, nullptr); });
    return rage::crExpressionProcessorTypes::ExpressionFilter::Slot4(self);
}

u32 __fastcall D_crWeightSet_Construct(void* self, void*);
Site S_crWeightSet_Construct = { "crWeightSet", "Construct", 0x0059A8E0, 10, { 0x8B, 0xC1, 0x33, 0xC9, 0xC7, 0x00, 0xE4, 0x94, 0xEB, 0x00 }, -1, 6, true, nullptr,
    reinterpret_cast<void*>(&D_crWeightSet_Construct), KeepMask(&D_crWeightSet_Construct) };
u32 __fastcall D_crWeightSet_Construct(void* self, void*) {
    if (Count(S_crWeightSet_Construct)) {
        ShadowWrite<0x18>(S_crWeightSet_Construct, self, [&](void* copy) { rage::crWeightSet::Construct(copy, crWeightSetDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_crWeightSet_Construct.trampoline)(self, nullptr); });
        return abi::Address(self);
    }
    return abi::Address(rage::crWeightSet::Construct(self, crWeightSetDeps()));
}

u32 __fastcall D_crWeightSet_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crWeightSet_ScalarDeletingDestructor = { "crWeightSet", "ScalarDeletingDestructor", 0x0059A910, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x68, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crWeightSet_ScalarDeletingDestructor), KeepMask(&D_crWeightSet_ScalarDeletingDestructor) };
u32 __fastcall D_crWeightSet_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crWeightSet_ScalarDeletingDestructor);
    return abi::Address(rage::crWeightSet::ScalarDeletingDestructor(self, a0, crWeightSetDeps()));
}

u32 __fastcall D_crWeightSet_ConstructFrom(void* self, void*, u32 a0);
Site S_crWeightSet_ConstructFrom = { "crWeightSet", "ConstructFrom", 0x0059A940, 5, { 0x33, 0xC0, 0x56, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crWeightSet_ConstructFrom), KeepMask(&D_crWeightSet_ConstructFrom) };
u32 __fastcall D_crWeightSet_ConstructFrom(void* self, void*, u32 a0) {
    Count(S_crWeightSet_ConstructFrom);
    return abi::Address(rage::crWeightSet::Construct(self, abi::Pointer(a0), crWeightSetDeps()));
}

u32 __cdecl H_crWeightSet_Destruct(Frame& f);
Site S_crWeightSet_Destruct = { "crWeightSet", "Destruct", 0x0059A980, 9, { 0x57, 0x33, 0xFF, 0xC7, 0x06, 0xE4, 0x94, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&H_crWeightSet_Destruct), 0, true };
u32 __cdecl H_crWeightSet_Destruct(Frame& f) {
    Count(S_crWeightSet_Destruct);
    rage::crWeightSet::Destruct(Ptr(f.esi), crWeightSetDeps());
    return 0;
}

void __fastcall D_crWeightSet_Reset(void* self, void*, u32 a0);
Site S_crWeightSet_Reset = { "crWeightSet", "Reset", 0x0059AA00, 5, { 0x8B, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crWeightSet_Reset), KeepMask(&D_crWeightSet_Reset) };
void __fastcall D_crWeightSet_Reset(void* self, void*, u32 a0) {
    Count(S_crWeightSet_Reset);
    rage::crWeightSet::Reset(self, abi::Pointer(a0), crWeightSetDeps());
}

u32 __fastcall D_crmtMotionTree_Construct(void* self, void*);
Site S_crmtMotionTree_Construct = { "crmtMotionTree", "Construct", 0x0050CB40, 7, { 0x8B, 0xC1, 0x33, 0xC9, 0x89, 0x48, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_crmtMotionTree_Construct), KeepMask(&D_crmtMotionTree_Construct) };
u32 __fastcall D_crmtMotionTree_Construct(void* self, void*) {
    if (Count(S_crmtMotionTree_Construct)) {
        ShadowWrite<0x24>(S_crmtMotionTree_Construct, self, [&](void* copy) { rage::crmtMotionTree::Construct(copy, crmtMotionTreeDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_crmtMotionTree_Construct.trampoline)(self, nullptr); });
        return abi::Address(self);
    }
    return abi::Address(rage::crmtMotionTree::Construct(self, crmtMotionTreeDeps()));
}

u32 __cdecl H_crmtMotionTree_ScalarDeletingDestructor(Frame& f);
Site S_crmtMotionTree_ScalarDeletingDestructor = { "crmtMotionTree", "ScalarDeletingDestructor", 0x0050CB70, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x5C, 0x6C, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&H_crmtMotionTree_ScalarDeletingDestructor), 0, true };
u32 __cdecl H_crmtMotionTree_ScalarDeletingDestructor(Frame& f) {
    Count(S_crmtMotionTree_ScalarDeletingDestructor);
    f.eax = U32(rage::crmtMotionTree::ScalarDeletingDestructor(Ptr(f.ecx), f.args[0], crmtMotionTreeDeps()));
    return 4;
}

u32 __cdecl H_crmtMotionTree_Destruct(Frame& f);
Site S_crmtMotionTree_Destruct = { "crmtMotionTree", "Destruct", 0x0050CBB0, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x5C, 0x6C, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&H_crmtMotionTree_Destruct), 0, true };
u32 __cdecl H_crmtMotionTree_Destruct(Frame& f) {
    Count(S_crmtMotionTree_Destruct);
    rage::crmtMotionTree::Destruct(Ptr(f.ecx), crmtMotionTreeDeps());
    return 0;
}

u32 __cdecl H_crmtMotionTree_Reset(Frame& f);
Site S_crmtMotionTree_Reset = { "crmtMotionTree", "Reset", 0x0050CC10, 7, { 0x53, 0x57, 0x8B, 0xF9, 0x8B, 0x4F, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtMotionTree_Reset), 0, true };
u32 __cdecl H_crmtMotionTree_Reset(Frame& f) {
    Count(S_crmtMotionTree_Reset);
    rage::crmtMotionTree::Reset(Ptr(f.ecx), crmtMotionTreeDeps());
    return 0;
}

u32 __fastcall D_AgentComponentsManager_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_AgentComponentsManager_ScalarDeletingDestructor = { "AgentComponentsManager", "ScalarDeletingDestructor", 0x005D7090, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AgentComponentsManager_ScalarDeletingDestructor), KeepMask(&D_AgentComponentsManager_ScalarDeletingDestructor) };
u32 __fastcall D_AgentComponentsManager_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_AgentComponentsManager_ScalarDeletingDestructor);
    return abi::Address(ART::AgentComponentsManager::ScalarDeletingDestructor(self, a0, AgentComponentsManagerDeps()));
}

u8 __fastcall D_AgentComponentsManager_Slot1(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_AgentComponentsManager_Slot1 = { "AgentComponentsManager", "Slot1", 0x005D70F0, 5, { 0x83, 0x7C, 0x24, 0x08, 0x03 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AgentComponentsManager_Slot1), KeepMask(&D_AgentComponentsManager_Slot1) };
u8 __fastcall D_AgentComponentsManager_Slot1(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_AgentComponentsManager_Slot1);
    return ART::AgentComponentsManager::Slot1(self, a0, a1, abi::Pointer(a2), a3, AgentComponentsManagerDeps());
}

u8 __fastcall D_AgentComponentsManager_Slot2(void* self, void*, u32 a0, u32 a1);
Site S_AgentComponentsManager_Slot2 = { "AgentComponentsManager", "Slot2", 0x005D7160, 7, { 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x41, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AgentComponentsManager_Slot2), KeepMask(&D_AgentComponentsManager_Slot2) };
u8 __fastcall D_AgentComponentsManager_Slot2(void* self, void*, u32 a0, u32 a1) {
    Count(S_AgentComponentsManager_Slot2);
    return ART::AgentComponentsManager::Slot2(self, a0, AgentComponentsManagerDeps());
}

u32 __fastcall D_AssetManager_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_AssetManager_ScalarDeletingDestructor = { "AssetManager", "ScalarDeletingDestructor", 0x005D7B90, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AssetManager_ScalarDeletingDestructor), KeepMask(&D_AssetManager_ScalarDeletingDestructor) };
u32 __fastcall D_AssetManager_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_AssetManager_ScalarDeletingDestructor);
    return abi::Address(ART::AssetManager::ScalarDeletingDestructor(self, a0, AssetManagerDeps()));
}

void __fastcall D_AssetManager_Destruct(void* self, void*);
Site S_AssetManager_Destruct = { "AssetManager", "Destruct", 0x005D7BC0, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x24 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AssetManager_Destruct), KeepMask(&D_AssetManager_Destruct) };
void __fastcall D_AssetManager_Destruct(void* self, void*) {
    Count(S_AssetManager_Destruct);
    ART::AssetManager::Destruct(self, AssetManagerDeps());
}

u8 __fastcall D_AssetManager_Slot1(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_AssetManager_Slot1 = { "AssetManager", "Slot1", 0x005D7C40, 11, { 0x8B, 0x44, 0x24, 0x04, 0x8D, 0x14, 0xC5, 0x00, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AssetManager_Slot1), KeepMask(&D_AssetManager_Slot1) };
u8 __fastcall D_AssetManager_Slot1(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_AssetManager_Slot1);
    return ART::AssetManager::Slot1(self, a0, a1, abi::Pointer(a2), a3, AssetManagerDeps());
}

u8 __fastcall D_AssetManager_Slot2(void* self, void*, u32 a0, u32 a1);
Site S_AssetManager_Slot2 = { "AssetManager", "Slot2", 0x005D7CB0, 11, { 0x8B, 0x44, 0x24, 0x04, 0x8D, 0x14, 0xC5, 0x00, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_AssetManager_Slot2), KeepMask(&D_AssetManager_Slot2) };
u8 __fastcall D_AssetManager_Slot2(void* self, void*, u32 a0, u32 a1) {
    Count(S_AssetManager_Slot2);
    return ART::AssetManager::Slot2(self, a0, a1, AssetManagerDeps());
}

u32 __fastcall D_crmtFrameBufferDynamic_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtFrameBufferDynamic_ScalarDeletingDestructor = { "crmtFrameBufferDynamic", "ScalarDeletingDestructor", 0x00513EE0, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0xA0, 0x6F, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_crmtFrameBufferDynamic_ScalarDeletingDestructor), KeepMask(&D_crmtFrameBufferDynamic_ScalarDeletingDestructor) };
u32 __fastcall D_crmtFrameBufferDynamic_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtFrameBufferDynamic_ScalarDeletingDestructor);
    return abi::Address(rage::crmtFrameBufferDynamic::ScalarDeletingDestructor(self, a0, crmtFrameBufferDynamicDeps()));
}

u32 __cdecl H_crmtFrameBufferDynamic_Destroy(Frame& f);
Site S_crmtFrameBufferDynamic_Destroy = { "crmtFrameBufferDynamic", "Destroy", 0x00514030, 5, { 0x83, 0x7E, 0x08, 0x00, 0x57 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtFrameBufferDynamic_Destroy), 0, true };
u32 __cdecl H_crmtFrameBufferDynamic_Destroy(Frame& f) {
    Count(S_crmtFrameBufferDynamic_Destroy);
    rage::crmtFrameBufferDynamic::Destroy(Ptr(f.esi), crmtFrameBufferDynamicDeps());
    return 0;
}

u32 __cdecl H_crmtFrameBufferDynamic_Slot1(Frame& f);
Site S_crmtFrameBufferDynamic_Slot1 = { "crmtFrameBufferDynamic", "Slot1", 0x005140A0, 5, { 0x53, 0x55, 0x56, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtFrameBufferDynamic_Slot1), 0, true };
u32 __cdecl H_crmtFrameBufferDynamic_Slot1(Frame& f) {
    Count(S_crmtFrameBufferDynamic_Slot1);
    f.eax = U32(rage::crmtFrameBufferDynamic::Slot1(Ptr(f.ecx), crmtFrameBufferDynamicDeps()));
    return 0;
}

void __fastcall D_crmtFrameBufferDynamic_Slot2(void* self, void*, u32 a0);
Site S_crmtFrameBufferDynamic_Slot2 = { "crmtFrameBufferDynamic", "Slot2", 0x00514130, 7, { 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x0C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtFrameBufferDynamic_Slot2), KeepMask(&D_crmtFrameBufferDynamic_Slot2) };
void __fastcall D_crmtFrameBufferDynamic_Slot2(void* self, void*, u32 a0) {
    Count(S_crmtFrameBufferDynamic_Slot2);
    rage::crmtFrameBufferDynamic::Slot2(self, abi::Pointer(a0), crmtFrameBufferDynamicDeps());
}

u32 __fastcall D_CMediaStreamReaderCallback_Construct(void* self, void*);
Site S_CMediaStreamReaderCallback_Construct = { "CMediaStreamReaderCallback", "Construct", 0x00B4E2F0, 10, { 0x8B, 0xC1, 0x33, 0xC9, 0xC7, 0x00, 0x3C, 0x8D, 0xDA, 0x00 }, -1, 6, true, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_Construct), KeepMask(&D_CMediaStreamReaderCallback_Construct) };
u32 __fastcall D_CMediaStreamReaderCallback_Construct(void* self, void*) {
    if (Count(S_CMediaStreamReaderCallback_Construct)) {
        ShadowWrite<0xC>(S_CMediaStreamReaderCallback_Construct, self, [&](void* copy) { game::CMediaStreamReaderCallback::Construct(copy, CMediaStreamReaderCallbackDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CMediaStreamReaderCallback_Construct.trampoline)(self, nullptr); });
        return abi::Address(self);
    }
    return abi::Address(game::CMediaStreamReaderCallback::Construct(self, CMediaStreamReaderCallbackDeps()));
}

void __fastcall D_CMediaStreamReaderCallback_Destruct(void* self, void*);
Site S_CMediaStreamReaderCallback_Destruct = { "CMediaStreamReaderCallback", "Destruct", 0x00B4D280, 6, { 0xC7, 0x01, 0x3C, 0x8D, 0xDA, 0x00 }, -1, 2, true, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_Destruct), KeepMask(&D_CMediaStreamReaderCallback_Destruct) };
void __fastcall D_CMediaStreamReaderCallback_Destruct(void* self, void*) {
    if (Count(S_CMediaStreamReaderCallback_Destruct)) {
        ShadowWrite<0x4>(S_CMediaStreamReaderCallback_Destruct, self, [&](void* copy) { game::CMediaStreamReaderCallback::Destruct(copy, CMediaStreamReaderCallbackDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CMediaStreamReaderCallback_Destruct.trampoline)(self, nullptr); });
        return;
    }
    game::CMediaStreamReaderCallback::Destruct(self, CMediaStreamReaderCallbackDeps());
}

u32 __stdcall D_CMediaStreamReaderCallback_QueryInterface(void* self, u32 a0, u32 a1);
Site S_CMediaStreamReaderCallback_QueryInterface = { "CMediaStreamReaderCallback", "QueryInterface", 0x00B4D290, 9, { 0x8B, 0x44, 0x24, 0x08, 0x68, 0xB0, 0xE5, 0xE9, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_QueryInterface), KeepMask(&D_CMediaStreamReaderCallback_QueryInterface) };
u32 __stdcall D_CMediaStreamReaderCallback_QueryInterface(void* self, u32 a0, u32 a1) {
    Count(S_CMediaStreamReaderCallback_QueryInterface);
    return game::CMediaStreamReaderCallback::QueryInterface(self, abi::Pointer(a0), static_cast<void**>(abi::Pointer(a1)), CMediaStreamReaderCallbackDeps());
}

u32 __stdcall D_CMediaStreamReaderCallback_AddRef(void* self);
Site S_CMediaStreamReaderCallback_AddRef = { "CMediaStreamReaderCallback", "AddRef", 0x00B4D2E0, 7, { 0x8B, 0x44, 0x24, 0x04, 0x83, 0xC0, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_AddRef), KeepMask(&D_CMediaStreamReaderCallback_AddRef) };
u32 __stdcall D_CMediaStreamReaderCallback_AddRef(void* self) {
    Count(S_CMediaStreamReaderCallback_AddRef);
    return game::CMediaStreamReaderCallback::AddRef(self, CMediaStreamReaderCallbackDeps());
}

u32 __stdcall D_CMediaStreamReaderCallback_Release(void* self);
Site S_CMediaStreamReaderCallback_Release = { "CMediaStreamReaderCallback", "Release", 0x00B4DC30, 5, { 0x56, 0x8B, 0x74, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_Release), KeepMask(&D_CMediaStreamReaderCallback_Release) };
u32 __stdcall D_CMediaStreamReaderCallback_Release(void* self) {
    Count(S_CMediaStreamReaderCallback_Release);
    return game::CMediaStreamReaderCallback::Release(self, CMediaStreamReaderCallbackDeps());
}

u32 __stdcall D_CMediaStreamReaderCallback_OnStatus(void* self, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
Site S_CMediaStreamReaderCallback_OnStatus = { "CMediaStreamReaderCallback", "OnStatus", 0x00B4DC70, 7, { 0x8B, 0x44, 0x24, 0x08, 0x83, 0xE8, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_OnStatus), KeepMask(&D_CMediaStreamReaderCallback_OnStatus) };
u32 __stdcall D_CMediaStreamReaderCallback_OnStatus(void* self, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    Count(S_CMediaStreamReaderCallback_OnStatus);
    return game::CMediaStreamReaderCallback::OnStatus(self, a0, static_cast<std::int32_t>(a1), a2, abi::Pointer(a3), abi::Pointer(a4), CMediaStreamReaderCallbackDeps());
}

u32 __stdcall D_CMediaStreamReaderCallback_OnSample(void* self, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
Site S_CMediaStreamReaderCallback_OnSample = { "CMediaStreamReaderCallback", "OnSample", 0x00B4E310, 7, { 0x64, 0x8B, 0x0D, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CMediaStreamReaderCallback_OnSample), KeepMask(&D_CMediaStreamReaderCallback_OnSample) };
u32 __stdcall D_CMediaStreamReaderCallback_OnSample(void* self, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    const u32 arguments[7] = { a0, a1, a2, a3, a4, a5, a6 };
    Count(S_CMediaStreamReaderCallback_OnSample);
    return game::CMediaStreamReaderCallback::OnSample(self, arguments, abi::Pointer(a7), CMediaStreamReaderCallbackDeps());
}

}  // namespace

extern Site* const Batch1Sites[] = {
    &S_ptxTimeLine_GetGlobal18A857C,
    &S_ptxTimeLine_ScalarDeletingDestructor,
    &S_ptxTimeLine_Destruct,
    &S_rageShaderMaterialGroup_GetGlobal18A879C,
    &S_rageShaderMaterialGroup_ScalarDeletingDestructor,
    &S_rageShaderMaterialGroup_Destruct,
    &S_ExpressionFilter_ScalarDeletingDestructor,
    &S_ExpressionFilter_Slot3,
    &S_ExpressionFilter_Slot4,
    &S_crWeightSet_Construct,
    &S_crWeightSet_ScalarDeletingDestructor,
    &S_crWeightSet_ConstructFrom,
    &S_crWeightSet_Destruct,
    &S_crWeightSet_Reset,
    &S_crmtMotionTree_Construct,
    &S_crmtMotionTree_ScalarDeletingDestructor,
    &S_crmtMotionTree_Destruct,
    &S_crmtMotionTree_Reset,
    &S_AgentComponentsManager_ScalarDeletingDestructor,
    &S_AgentComponentsManager_Slot1,
    &S_AgentComponentsManager_Slot2,
    &S_AssetManager_ScalarDeletingDestructor,
    &S_AssetManager_Destruct,
    &S_AssetManager_Slot1,
    &S_AssetManager_Slot2,
    &S_crmtFrameBufferDynamic_ScalarDeletingDestructor,
    &S_crmtFrameBufferDynamic_Destroy,
    &S_crmtFrameBufferDynamic_Slot1,
    &S_crmtFrameBufferDynamic_Slot2,
    &S_CMediaStreamReaderCallback_Construct,
    &S_CMediaStreamReaderCallback_Destruct,
    &S_CMediaStreamReaderCallback_QueryInterface,
    &S_CMediaStreamReaderCallback_AddRef,
    &S_CMediaStreamReaderCallback_Release,
    &S_CMediaStreamReaderCallback_OnStatus,
    &S_CMediaStreamReaderCallback_OnSample,
};
extern const std::size_t Batch1SiteCount = 36;

}  // namespace reiv::hooks
