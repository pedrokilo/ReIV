// Detours de crFrame, rmPtfxShader, grmShaderPreset, ptxRulePropList, crCreatureComponentExtraDofs
// y la familia crmtRequest. Cada uno tiene la ABI nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch3.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::crFrameDependencies& crFrameDeps() {
    static const rage::crFrameDependencies deps = MakecrFrameDependencies();
    return deps;
}
const rage::rmPtfxShaderDependencies& rmPtfxShaderDeps() {
    static const rage::rmPtfxShaderDependencies deps = MakermPtfxShaderDependencies();
    return deps;
}
const rage::grmShaderPresetDependencies& grmShaderPresetDeps() {
    static const rage::grmShaderPresetDependencies deps = MakegrmShaderPresetDependencies();
    return deps;
}
const rage::ptxRulePropListDependencies& ptxRulePropListDeps() {
    static const rage::ptxRulePropListDependencies deps = MakeptxRulePropListDependencies();
    return deps;
}
const rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies& ExtraDofsDeps() {
    static const rage::crCreatureComponentExtraDofsTypes::ExtraDofsDependencies deps = MakeExtraDofsDependencies();
    return deps;
}
const rage::crmtRequestDependencies& crmtRequestDeps() {
    static const rage::crmtRequestDependencies deps = MakecrmtRequestDependencies();
    return deps;
}
const rage::crmtRequestExtrapolateDependencies& crmtRequestExtrapolateDeps() {
    static const rage::crmtRequestExtrapolateDependencies deps = MakecrmtRequestExtrapolateDependencies();
    return deps;
}
const rage::crmtRequestFrameDependencies& crmtRequestFrameDeps() {
    static const rage::crmtRequestFrameDependencies deps = MakecrmtRequestFrameDependencies();
    return deps;
}

u32 __fastcall D_crFrame_Construct(void* self, void*);
Site S_crFrame_Construct = { "crFrame", "Construct", 0x0058C850, 10, { 0x8B, 0xC1, 0x33, 0xC9, 0xC7, 0x00, 0xD4, 0x94, 0xEB, 0x00 }, -1, 6, true, nullptr,
    reinterpret_cast<void*>(&D_crFrame_Construct), KeepMask(&D_crFrame_Construct) };
u32 __fastcall D_crFrame_Construct(void* self, void*) {
    if (Count(S_crFrame_Construct)) {
        u32 theirs = 0;
        ShadowWrite<0x14>(S_crFrame_Construct, self, [&](void* copy) { rage::crFrame::Construct(copy, crFrameDeps()); },
            [&] { theirs = reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_crFrame_Construct.trampoline)(self, nullptr); });
        return theirs;
    }
    return abi::Address(rage::crFrame::Construct(self, crFrameDeps()));
}

u32 __fastcall D_crFrame_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crFrame_ScalarDeletingDestructor = { "crFrame", "ScalarDeletingDestructor", 0x0058C870, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0x01, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crFrame_ScalarDeletingDestructor), KeepMask(&D_crFrame_ScalarDeletingDestructor) };
u32 __fastcall D_crFrame_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crFrame_ScalarDeletingDestructor);
    return abi::Address(rage::crFrame::ScalarDeletingDestructor(self, a0, crFrameDeps()));
}

u32 __fastcall D_crFrame_Destruct(void* self, void*);
Site S_crFrame_Destruct = { "crFrame", "Destruct", 0x0058C9C0, 6, { 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crFrame_Destruct), KeepMask(&D_crFrame_Destruct) };
u32 __fastcall D_crFrame_Destruct(void* self, void*) {
    Count(S_crFrame_Destruct);
    return rage::crFrame::Destruct(self, crFrameDeps());
}

u32 __fastcall D_crFrame_Slot1(void* self, void*, u32 a0);
Site S_crFrame_Slot1 = { "crFrame", "Slot1", 0x0058DA30, 9, { 0x8A, 0x44, 0x24, 0x04, 0xE8, 0x27, 0xEC, 0xFF, 0xFF }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crFrame_Slot1), KeepMask(&D_crFrame_Slot1) };
u32 __fastcall D_crFrame_Slot1(void* self, void*, u32 a0) {
    Count(S_crFrame_Slot1);
    return abi::Address(rage::crFrame::Slot1(a0, crFrameDeps()));
}

u32 __fastcall D_crFrame_Slot2(void* self, void*, u32 a0);
Site S_crFrame_Slot2 = { "crFrame", "Slot2", 0x0058DA40, 6, { 0x8B, 0x4C, 0x24, 0x04, 0x85, 0xC9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crFrame_Slot2), KeepMask(&D_crFrame_Slot2) };
u32 __fastcall D_crFrame_Slot2(void* self, void*, u32 a0) {
    Count(S_crFrame_Slot2);
    return rage::crFrame::Slot2(abi::Pointer(a0));
}

u32 __cdecl H_crFrame_ReleaseDofs(Frame& f);
Site S_crFrame_ReleaseDofs = { "crFrame", "ReleaseDofs", 0x0058CA20, 5, { 0x53, 0x0F, 0xB7, 0x5E, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crFrame_ReleaseDofs), 0, true };
u32 __cdecl H_crFrame_ReleaseDofs(Frame& f) {
    Count(S_crFrame_ReleaseDofs);
    f.eax = static_cast<u32>(rage::crFrame::ReleaseDofs(Ptr(f.esi)));
    return 0;
}

u32 __cdecl H_crFrame_CreateDof(Frame& f);
Site S_crFrame_CreateDof = { "crFrame", "CreateDof", 0x0058C660, 6, { 0x0F, 0xB6, 0xC0, 0x83, 0xF8, 0x03 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crFrame_CreateDof), 0, true };
u32 __cdecl H_crFrame_CreateDof(Frame& f) {
    Count(S_crFrame_CreateDof);
    f.eax = U32(rage::crFrame::CreateDof(f.eax, crFrameDeps()));
    return 0;
}

void __fastcall D_rmPtfxShader_Destruct(void* self, void*);
Site S_rmPtfxShader_Destruct = { "rmPtfxShader", "Destruct", 0x00554B30, 6, { 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rmPtfxShader_Destruct), KeepMask(&D_rmPtfxShader_Destruct) };
void __fastcall D_rmPtfxShader_Destruct(void* self, void*) {
    Count(S_rmPtfxShader_Destruct);
    rage::rmPtfxShader::Destruct(self, rmPtfxShaderDeps());
}

u32 __fastcall D_rmPtfxShader_Slot1(void* self, void*);
Site S_rmPtfxShader_Slot1 = { "rmPtfxShader", "Slot1", 0x00554BC0, 5, { 0xA1, 0x7C, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_rmPtfxShader_Slot1), KeepMask(&D_rmPtfxShader_Slot1) };
u32 __fastcall D_rmPtfxShader_Slot1(void* self, void*) {
    if (Count(S_rmPtfxShader_Slot1)) {
        return ShadowRead<u32>(S_rmPtfxShader_Slot1, [&] { return rage::rmPtfxShader::Slot1(rmPtfxShaderDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_rmPtfxShader_Slot1.trampoline)(self, nullptr); });
    }
    return rage::rmPtfxShader::Slot1(rmPtfxShaderDeps());
}

u32 __fastcall D_rmPtfxShader_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_rmPtfxShader_ScalarDeletingDestructor = { "rmPtfxShader", "ScalarDeletingDestructor", 0x00554BD0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x58, 0xFF, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rmPtfxShader_ScalarDeletingDestructor), KeepMask(&D_rmPtfxShader_ScalarDeletingDestructor) };
u32 __fastcall D_rmPtfxShader_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_rmPtfxShader_ScalarDeletingDestructor);
    return abi::Address(rage::rmPtfxShader::ScalarDeletingDestructor(self, a0, rmPtfxShaderDeps()));
}

u32 __fastcall D_rmPtfxShader_Create(void* self, void*);
Site S_rmPtfxShader_Create = { "rmPtfxShader", "Create", 0x00556740, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rmPtfxShader_Create), KeepMask(&D_rmPtfxShader_Create) };
u32 __fastcall D_rmPtfxShader_Create(void* self, void*) {
    Count(S_rmPtfxShader_Create);
    return abi::Address(rage::rmPtfxShader::Create(rmPtfxShaderDeps()));
}

u32 __fastcall D_grmShaderPreset_Construct(void* self, void*);
Site S_grmShaderPreset_Construct = { "grmShaderPreset", "Construct", 0x006422D0, 10, { 0x8B, 0xC1, 0x33, 0xC9, 0xC7, 0x00, 0xF4, 0xB2, 0xEB, 0x00 }, -1, 6, true, nullptr,
    reinterpret_cast<void*>(&D_grmShaderPreset_Construct), KeepMask(&D_grmShaderPreset_Construct) };
u32 __fastcall D_grmShaderPreset_Construct(void* self, void*) {
    if (Count(S_grmShaderPreset_Construct)) {
        u32 theirs = 0;
        ShadowWrite<0x1C>(S_grmShaderPreset_Construct, self, [&](void* copy) { rage::grmShaderPreset::Construct(copy, grmShaderPresetDeps()); },
            [&] { theirs = reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_grmShaderPreset_Construct.trampoline)(self, nullptr); });
        return theirs;
    }
    return abi::Address(rage::grmShaderPreset::Construct(self, grmShaderPresetDeps()));
}

u32 __fastcall D_grmShaderPreset_Destruct(void* self, void*);
Site S_grmShaderPreset_Destruct = { "grmShaderPreset", "Destruct", 0x006422F0, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grmShaderPreset_Destruct), KeepMask(&D_grmShaderPreset_Destruct) };
u32 __fastcall D_grmShaderPreset_Destruct(void* self, void*) {
    Count(S_grmShaderPreset_Destruct);
    return rage::grmShaderPreset::Destruct(self, grmShaderPresetDeps());
}

u32 __fastcall D_grmShaderPreset_DeletingDestructor(void* self, void*, u32 a0);
Site S_grmShaderPreset_DeletingDestructor = { "grmShaderPreset", "DeletingDestructor", 0x00642830, 5, { 0x53, 0x8A, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grmShaderPreset_DeletingDestructor), KeepMask(&D_grmShaderPreset_DeletingDestructor) };
u32 __fastcall D_grmShaderPreset_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_grmShaderPreset_DeletingDestructor);
    return abi::Address(rage::grmShaderPreset::DeletingDestructor(self, a0, grmShaderPresetDeps()));
}

u32 __fastcall D_ptxRulePropList_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_ptxRulePropList_ScalarDeletingDestructor = { "ptxRulePropList", "ScalarDeletingDestructor", 0x0055D660, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0xF7, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxRulePropList_ScalarDeletingDestructor), KeepMask(&D_ptxRulePropList_ScalarDeletingDestructor) };
u32 __fastcall D_ptxRulePropList_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_ptxRulePropList_ScalarDeletingDestructor);
    return abi::Address(rage::ptxRulePropList::ScalarDeletingDestructor(self, a0, ptxRulePropListDeps()));
}

void __fastcall D_ptxRulePropList_Slot1(void* self, void*);
Site S_ptxRulePropList_Slot1 = { "ptxRulePropList", "Slot1", 0x0055CEF0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x08, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxRulePropList_Slot1), KeepMask(&D_ptxRulePropList_Slot1) };
void __fastcall D_ptxRulePropList_Slot1(void* self, void*) {
    Count(S_ptxRulePropList_Slot1);
    rage::ptxRulePropList::Slot1(self, ptxRulePropListDeps());
}

u32 __fastcall D_ptxRulePropList_Slot2(void* self, void*);
Site S_ptxRulePropList_Slot2 = { "ptxRulePropList", "Slot2", 0x0055D650, 5, { 0xA1, 0x70, 0x85, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxRulePropList_Slot2), KeepMask(&D_ptxRulePropList_Slot2) };
u32 __fastcall D_ptxRulePropList_Slot2(void* self, void*) {
    if (Count(S_ptxRulePropList_Slot2)) {
        return ShadowRead<u32>(S_ptxRulePropList_Slot2, [&] { return rage::ptxRulePropList::Slot2(ptxRulePropListDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxRulePropList_Slot2.trampoline)(self, nullptr); });
    }
    return rage::ptxRulePropList::Slot2(ptxRulePropListDeps());
}

u32 __cdecl H_ptxRulePropList_SetupProperties(Frame& f);
Site S_ptxRulePropList_SetupProperties = { "ptxRulePropList", "SetupProperties", 0x0055CF00, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxRulePropList_SetupProperties), 0, true };
u32 __cdecl H_ptxRulePropList_SetupProperties(Frame& f) {
    Count(S_ptxRulePropList_SetupProperties);
    rage::ptxRulePropList::SetupProperties(Ptr(f.esi), ptxRulePropListDeps());
    return 0;
}

u32 __cdecl H_ptxRulePropList_Destruct(Frame& f);
Site S_ptxRulePropList_Destruct = { "ptxRulePropList", "Destruct", 0x0055CE20, 10, { 0x56, 0x57, 0x8B, 0xF9, 0x8D, 0xB7, 0xE8, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxRulePropList_Destruct), 0, true };
u32 __cdecl H_ptxRulePropList_Destruct(Frame& f) {
    Count(S_ptxRulePropList_Destruct);
    rage::ptxRulePropList::Destruct(Ptr(f.ecx), ptxRulePropListDeps());
    return 0;
}

u32 __cdecl H_ptxRulePropList_Construct(Frame& f);
Site S_ptxRulePropList_Construct = { "ptxRulePropList", "Construct", 0x0055CD60, 8, { 0x33, 0xC0, 0xC7, 0x07, 0x50, 0x87, 0xEB, 0x00 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&H_ptxRulePropList_Construct), 0, true };
u32 __cdecl H_ptxRulePropList_Construct(Frame& f) {
    Count(S_ptxRulePropList_Construct);
    f.eax = U32(rage::ptxRulePropList::Construct(Ptr(f.edi), ptxRulePropListDeps()));
    return 0;
}

u32 __cdecl H_ptxRulePropList_ResourceConstruct(Frame& f);
Site S_ptxRulePropList_ResourceConstruct = { "ptxRulePropList", "ResourceConstruct", 0x00584660, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxRulePropList_ResourceConstruct), 0, true };
u32 __cdecl H_ptxRulePropList_ResourceConstruct(Frame& f) {
    Count(S_ptxRulePropList_ResourceConstruct);
    f.eax = U32(rage::ptxRulePropList::ResourceConstruct(Ptr(f.esi), Ptr(f.args[0]), ptxRulePropListDeps()));
    return 4;
}

u32 __fastcall D_crCreatureComponentExtraDofs_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crCreatureComponentExtraDofs_ScalarDeletingDestructor = { "crCreatureComponentExtraDofs", "ScalarDeletingDestructor", 0x0059B620, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentExtraDofs_ScalarDeletingDestructor), KeepMask(&D_crCreatureComponentExtraDofs_ScalarDeletingDestructor) };
u32 __fastcall D_crCreatureComponentExtraDofs_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crCreatureComponentExtraDofs_ScalarDeletingDestructor);
    return abi::Address(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::ScalarDeletingDestructor(self, a0, ExtraDofsDeps()));
}

u32 __cdecl H_crCreatureComponentExtraDofs_Create(Frame& f);
Site S_crCreatureComponentExtraDofs_Create = { "crCreatureComponentExtraDofs", "Create", 0x0059B680, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Create), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Create(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Create);
    f.eax = U32(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Create(ExtraDofsDeps()));
    return 0;
}

u32 __cdecl H_crCreatureComponentExtraDofs_PlacementConstruct(Frame& f);
Site S_crCreatureComponentExtraDofs_PlacementConstruct = { "crCreatureComponentExtraDofs", "PlacementConstruct", 0x0059B6D0, 5, { 0x56, 0x8B, 0x74, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_PlacementConstruct), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_PlacementConstruct(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_PlacementConstruct);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::PlacementConstruct(Ptr(f.args[1]), ExtraDofsDeps()));
    return 0;
}

u32 __fastcall D_crCreatureComponentExtraDofs_Clone(void* self, void*);
Site S_crCreatureComponentExtraDofs_Clone = { "crCreatureComponentExtraDofs", "Clone", 0x0059B700, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentExtraDofs_Clone), KeepMask(&D_crCreatureComponentExtraDofs_Clone) };
u32 __fastcall D_crCreatureComponentExtraDofs_Clone(void* self, void*) {
    Count(S_crCreatureComponentExtraDofs_Clone);
    return abi::Address(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Clone(self, ExtraDofsDeps()));
}

u32 __fastcall D_crCreatureComponentExtraDofs_Slot10(void* self, void*);
Site S_crCreatureComponentExtraDofs_Slot10 = { "crCreatureComponentExtraDofs", "Slot10", 0x0059B750, 5, { 0xB8, 0xBC, 0x9F, 0x08, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentExtraDofs_Slot10), KeepMask(&D_crCreatureComponentExtraDofs_Slot10) };
u32 __fastcall D_crCreatureComponentExtraDofs_Slot10(void* self, void*) {
    if (Count(S_crCreatureComponentExtraDofs_Slot10)) {
        return ShadowRead<u32>(S_crCreatureComponentExtraDofs_Slot10, [&] { return rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot10(ExtraDofsDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_crCreatureComponentExtraDofs_Slot10.trampoline)(self, nullptr); });
    }
    return rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot10(ExtraDofsDeps());
}

u32 __cdecl H_crCreatureComponentExtraDofs_Initialize(Frame& f);
Site S_crCreatureComponentExtraDofs_Initialize = { "crCreatureComponentExtraDofs", "Initialize", 0x0059B760, 5, { 0x53, 0x55, 0x56, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Initialize), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Initialize(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Initialize);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Initialize(Ptr(f.ecx), f.args[0], Ptr(f.args[1]), ExtraDofsDeps()));
    return 8;
}

u32 __fastcall D_crCreatureComponentExtraDofs_Release(void* self, void*);
Site S_crCreatureComponentExtraDofs_Release = { "crCreatureComponentExtraDofs", "Release", 0x0059B870, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentExtraDofs_Release), KeepMask(&D_crCreatureComponentExtraDofs_Release) };
u32 __fastcall D_crCreatureComponentExtraDofs_Release(void* self, void*) {
    Count(S_crCreatureComponentExtraDofs_Release);
    return rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Release(self);
}

u32 __cdecl H_crCreatureComponentExtraDofs_Slot4(Frame& f);
Site S_crCreatureComponentExtraDofs_Slot4 = { "crCreatureComponentExtraDofs", "Slot4", 0x0059B8B0, 8, { 0x51, 0x8B, 0x41, 0x10, 0x8B, 0x4C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Slot4), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Slot4(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Slot4);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot4(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), ExtraDofsDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentExtraDofs_Slot5(Frame& f);
Site S_crCreatureComponentExtraDofs_Slot5 = { "crCreatureComponentExtraDofs", "Slot5", 0x0059B8E0, 7, { 0x8B, 0x49, 0x10, 0x8B, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Slot5), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Slot5(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Slot5);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot5(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), ExtraDofsDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentExtraDofs_Slot6(Frame& f);
Site S_crCreatureComponentExtraDofs_Slot6 = { "crCreatureComponentExtraDofs", "Slot6", 0x0059B900, 7, { 0x8B, 0x44, 0x24, 0x08, 0x8B, 0x49, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Slot6), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Slot6(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Slot6);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot6(Ptr(f.ecx), Ptr(f.args[0]), f.args[1], ExtraDofsDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentExtraDofs_Slot7(Frame& f);
Site S_crCreatureComponentExtraDofs_Slot7 = { "crCreatureComponentExtraDofs", "Slot7", 0x0059B920, 7, { 0x8B, 0x49, 0x0C, 0x8B, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Slot7), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Slot7(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Slot7);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot7(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), ExtraDofsDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentExtraDofs_Slot8(Frame& f);
Site S_crCreatureComponentExtraDofs_Slot8 = { "crCreatureComponentExtraDofs", "Slot8", 0x0059B940, 7, { 0x51, 0x8B, 0x41, 0x0C, 0x8B, 0x49, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentExtraDofs_Slot8), 0, true };
u32 __cdecl H_crCreatureComponentExtraDofs_Slot8(Frame& f) {
    Count(S_crCreatureComponentExtraDofs_Slot8);
    f.eax = static_cast<u32>(rage::crCreatureComponentExtraDofsTypes::crCreatureComponentExtraDofs::Slot8(Ptr(f.ecx), ExtraDofsDeps()));
    return 0;
}

u32 __fastcall D_crmtRequest_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtRequest_ScalarDeletingDestructor = { "crmtRequest", "ScalarDeletingDestructor", 0x0050FE40, 7, { 0x56, 0x57, 0x8B, 0xF9, 0x8D, 0x77, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequest_ScalarDeletingDestructor), KeepMask(&D_crmtRequest_ScalarDeletingDestructor) };
u32 __fastcall D_crmtRequest_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtRequest_ScalarDeletingDestructor);
    return abi::Address(rage::crmtRequest::ScalarDeletingDestructor(self, a0, crmtRequestDeps()));
}

u32 __fastcall D_crmtRequest_Slot1(void* self, void*);
Site S_crmtRequest_Slot1 = { "crmtRequest", "Slot1", 0x0050FEA0, 6, { 0x8B, 0x41, 0x0C, 0x83, 0xC1, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequest_Slot1), KeepMask(&D_crmtRequest_Slot1) };
u32 __fastcall D_crmtRequest_Slot1(void* self, void*) {
    Count(S_crmtRequest_Slot1);
    return rage::crmtRequest::Slot1(self);
}

u32 __cdecl H_crmtRequest_GenerateNode(Frame& f);
Site S_crmtRequest_GenerateNode = { "crmtRequest", "GenerateNode", 0x0050FEB0, 5, { 0x56, 0x8B, 0x74, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequest_GenerateNode), 0, true };
u32 __cdecl H_crmtRequest_GenerateNode(Frame& f) {
    Count(S_crmtRequest_GenerateNode);
    f.eax = U32(rage::crmtRequest::GenerateNode(Ptr(f.ecx), Ptr(f.edx), Ptr(f.args[0]), crmtRequestDeps()));
    return 4;
}

u32 __cdecl H_crmtRequestSource1_GenerateSource(Frame& f);
Site S_crmtRequestSource1_GenerateSource = { "crmtRequestSource1", "GenerateSource", 0x005103F0, 5, { 0x8B, 0x40, 0x14, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestSource1_GenerateSource), 0, true };
u32 __cdecl H_crmtRequestSource1_GenerateSource(Frame& f) {
    Count(S_crmtRequestSource1_GenerateSource);
    rage::crmtRequestSource1::GenerateSource(Ptr(f.eax), Ptr(f.edx), Ptr(f.args[0]), Ptr(f.args[1]), crmtRequestExtrapolateDeps().source);
    return 8;
}

u32 __fastcall D_crmtRequestExtrapolate_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtRequestExtrapolate_ScalarDeletingDestructor = { "crmtRequestExtrapolate", "ScalarDeletingDestructor", 0x00511A70, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestExtrapolate_ScalarDeletingDestructor), KeepMask(&D_crmtRequestExtrapolate_ScalarDeletingDestructor) };
u32 __fastcall D_crmtRequestExtrapolate_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtRequestExtrapolate_ScalarDeletingDestructor);
    return abi::Address(rage::crmtRequestExtrapolate::ScalarDeletingDestructor(self, a0, crmtRequestExtrapolateDeps()));
}

u32 __fastcall D_crmtRequestExtrapolate_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
Site S_crmtRequestExtrapolate_Construct = { "crmtRequestExtrapolate", "Construct", 0x00511AA0, 6, { 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestExtrapolate_Construct), KeepMask(&D_crmtRequestExtrapolate_Construct) };
u32 __fastcall D_crmtRequestExtrapolate_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    Count(S_crmtRequestExtrapolate_Construct);
    return abi::Address(rage::crmtRequestExtrapolate::Construct(self, a0, a1, a2, a3, a4, crmtRequestExtrapolateDeps()));
}

u32 __fastcall D_crmtRequestExtrapolate_Destruct(void* self, void*);
Site S_crmtRequestExtrapolate_Destruct = { "crmtRequestExtrapolate", "Destruct", 0x00511B00, 7, { 0xC7, 0x41, 0x1C, 0x00, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestExtrapolate_Destruct), KeepMask(&D_crmtRequestExtrapolate_Destruct) };
u32 __fastcall D_crmtRequestExtrapolate_Destruct(void* self, void*) {
    Count(S_crmtRequestExtrapolate_Destruct);
    return rage::crmtRequestExtrapolate::Destruct(self, crmtRequestExtrapolateDeps());
}

u32 __fastcall D_crmtRequestExtrapolate_Slot1(void* self, void*);
Site S_crmtRequestExtrapolate_Slot1 = { "crmtRequestExtrapolate", "Slot1", 0x00511B50, 5, { 0x33, 0xC0, 0x89, 0x41, 0x1C }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestExtrapolate_Slot1), KeepMask(&D_crmtRequestExtrapolate_Slot1) };
u32 __fastcall D_crmtRequestExtrapolate_Slot1(void* self, void*) {
    if (Count(S_crmtRequestExtrapolate_Slot1)) {
        u32 theirs = 0;
        ShadowWrite<0x24>(S_crmtRequestExtrapolate_Slot1, self, [&](void* copy) { rage::crmtRequestExtrapolate::Slot1(copy); },
            [&] { theirs = reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_crmtRequestExtrapolate_Slot1.trampoline)(self, nullptr); });
        return theirs;
    }
    return rage::crmtRequestExtrapolate::Slot1(self);
}

u32 __cdecl H_crmtRequestExtrapolate_Slot2(Frame& f);
Site S_crmtRequestExtrapolate_Slot2 = { "crmtRequestExtrapolate", "Slot2", 0x00511B60, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestExtrapolate_Slot2), 0, true };
u32 __cdecl H_crmtRequestExtrapolate_Slot2(Frame& f) {
    Count(S_crmtRequestExtrapolate_Slot2);
    f.eax = U32(rage::crmtRequestExtrapolate::Slot2(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), crmtRequestExtrapolateDeps()));
    return 8;
}

u32 __fastcall D_crmtRequestFrame_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtRequestFrame_ScalarDeletingDestructor = { "crmtRequestFrame", "ScalarDeletingDestructor", 0x00511BB0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x68, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestFrame_ScalarDeletingDestructor), KeepMask(&D_crmtRequestFrame_ScalarDeletingDestructor) };
u32 __fastcall D_crmtRequestFrame_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtRequestFrame_ScalarDeletingDestructor);
    return abi::Address(rage::crmtRequestFrame::ScalarDeletingDestructor(self, a0, crmtRequestFrameDeps()));
}

u32 __fastcall D_crmtRequestFrame_Construct(void* self, void*, u32 a0, u32 a1);
Site S_crmtRequestFrame_Construct = { "crmtRequestFrame", "Construct", 0x00511BE0, 6, { 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestFrame_Construct), KeepMask(&D_crmtRequestFrame_Construct) };
u32 __fastcall D_crmtRequestFrame_Construct(void* self, void*, u32 a0, u32 a1) {
    Count(S_crmtRequestFrame_Construct);
    return abi::Address(rage::crmtRequestFrame::Construct(self, a0, a1, crmtRequestFrameDeps()));
}

u32 __fastcall D_crmtRequestFrame_Destruct(void* self, void*);
Site S_crmtRequestFrame_Destruct = { "crmtRequestFrame", "Destruct", 0x00511C20, 7, { 0x56, 0x57, 0x8B, 0xF9, 0x8D, 0x77, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestFrame_Destruct), KeepMask(&D_crmtRequestFrame_Destruct) };
u32 __fastcall D_crmtRequestFrame_Destruct(void* self, void*) {
    Count(S_crmtRequestFrame_Destruct);
    return rage::crmtRequestFrame::Destruct(self, crmtRequestFrameDeps());
}

u32 __fastcall D_crmtRequestFrame_Slot1(void* self, void*);
Site S_crmtRequestFrame_Slot1 = { "crmtRequestFrame", "Slot1", 0x00511C80, 7, { 0xC7, 0x41, 0x14, 0x00, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestFrame_Slot1), KeepMask(&D_crmtRequestFrame_Slot1) };
u32 __fastcall D_crmtRequestFrame_Slot1(void* self, void*) {
    Count(S_crmtRequestFrame_Slot1);
    return rage::crmtRequestFrame::Slot1(self);
}

u32 __cdecl H_crmtRequestFrame_Slot2(Frame& f);
Site S_crmtRequestFrame_Slot2 = { "crmtRequestFrame", "Slot2", 0x00511CA0, 5, { 0x8B, 0x44, 0x24, 0x04, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestFrame_Slot2), 0, true };
u32 __cdecl H_crmtRequestFrame_Slot2(Frame& f) {
    Count(S_crmtRequestFrame_Slot2);
    f.eax = U32(rage::crmtRequestFrame::Slot2(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), crmtRequestFrameDeps()));
    return 8;
}

}  // namespace

extern Site* const Batch3Sites[] = {
    &S_crFrame_Construct,
    &S_crFrame_ScalarDeletingDestructor,
    &S_crFrame_Destruct,
    &S_crFrame_Slot1,
    &S_crFrame_Slot2,
    &S_crFrame_ReleaseDofs,
    &S_crFrame_CreateDof,
    &S_rmPtfxShader_Destruct,
    &S_rmPtfxShader_Slot1,
    &S_rmPtfxShader_ScalarDeletingDestructor,
    &S_rmPtfxShader_Create,
    &S_grmShaderPreset_Construct,
    &S_grmShaderPreset_Destruct,
    &S_grmShaderPreset_DeletingDestructor,
    &S_ptxRulePropList_ScalarDeletingDestructor,
    &S_ptxRulePropList_Slot1,
    &S_ptxRulePropList_Slot2,
    &S_ptxRulePropList_SetupProperties,
    &S_ptxRulePropList_Destruct,
    &S_ptxRulePropList_Construct,
    &S_ptxRulePropList_ResourceConstruct,
    &S_crCreatureComponentExtraDofs_ScalarDeletingDestructor,
    &S_crCreatureComponentExtraDofs_Create,
    &S_crCreatureComponentExtraDofs_PlacementConstruct,
    &S_crCreatureComponentExtraDofs_Clone,
    &S_crCreatureComponentExtraDofs_Slot10,
    &S_crCreatureComponentExtraDofs_Initialize,
    &S_crCreatureComponentExtraDofs_Release,
    &S_crCreatureComponentExtraDofs_Slot4,
    &S_crCreatureComponentExtraDofs_Slot5,
    &S_crCreatureComponentExtraDofs_Slot6,
    &S_crCreatureComponentExtraDofs_Slot7,
    &S_crCreatureComponentExtraDofs_Slot8,
    &S_crmtRequest_ScalarDeletingDestructor,
    &S_crmtRequest_Slot1,
    &S_crmtRequest_GenerateNode,
    &S_crmtRequestSource1_GenerateSource,
    &S_crmtRequestExtrapolate_ScalarDeletingDestructor,
    &S_crmtRequestExtrapolate_Construct,
    &S_crmtRequestExtrapolate_Destruct,
    &S_crmtRequestExtrapolate_Slot1,
    &S_crmtRequestExtrapolate_Slot2,
    &S_crmtRequestFrame_ScalarDeletingDestructor,
    &S_crmtRequestFrame_Construct,
    &S_crmtRequestFrame_Destruct,
    &S_crmtRequestFrame_Slot1,
    &S_crmtRequestFrame_Slot2,
};
extern const std::size_t Batch3SiteCount = 47;

}  // namespace reiv::hooks
