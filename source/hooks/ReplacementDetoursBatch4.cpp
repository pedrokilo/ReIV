// Detours de rageShaderMaterialTemplate, CHtmlNode, crmtRequestAddSubtract, crmtRequestSource2,
// crmtRequestBlend, crmtRequestAnimation y SkyDome. Cada uno tiene la ABI nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch4.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::rageShaderMaterialTemplateDependencies& MaterialTemplateDeps() {
    static const rage::rageShaderMaterialTemplateDependencies deps = MakeMaterialTemplateDependencies();
    return deps;
}
const game::CHtmlNodeDependencies& HtmlNodeDeps() {
    static const game::CHtmlNodeDependencies deps = MakeHtmlNodeDependencies();
    return deps;
}
const rage::crmtRequestAddSubtractDependencies& AddSubtractDeps() {
    static const rage::crmtRequestAddSubtractDependencies deps = MakecrmtRequestAddSubtractDependencies();
    return deps;
}
const rage::crmtRequestBlendDependencies& BlendDeps() {
    static const rage::crmtRequestBlendDependencies deps = MakecrmtRequestBlendDependencies();
    return deps;
}
const rage::crmtRequestAnimationDependencies& AnimationDeps() {
    static const rage::crmtRequestAnimationDependencies deps = MakecrmtRequestAnimationDependencies();
    return deps;
}
const rage::SkyDomeDependencies& SkyDomeDeps() {
    static const rage::SkyDomeDependencies deps = MakeSkyDomeDependencies();
    return deps;
}

u32 __fastcall D_rageShaderMaterialTemplate_Destruct(void* self, void*);
Site S_rageShaderMaterialTemplate_Destruct = { "rageShaderMaterialTemplate", "Destruct", 0x00653A20, 6, { 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x68 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterialTemplate_Destruct), KeepMask(&D_rageShaderMaterialTemplate_Destruct) };
u32 __fastcall D_rageShaderMaterialTemplate_Destruct(void* self, void*) {
    Count(S_rageShaderMaterialTemplate_Destruct);
    return rage::rageShaderMaterialTemplate::Destruct(self, MaterialTemplateDeps());
}

u32 __fastcall D_rageShaderMaterialTemplate_DeletingDestructor(void* self, void*, u32 a0);
Site S_rageShaderMaterialTemplate_DeletingDestructor = { "rageShaderMaterialTemplate", "DeletingDestructor", 0x00652A40, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0x0F, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterialTemplate_DeletingDestructor), KeepMask(&D_rageShaderMaterialTemplate_DeletingDestructor) };
u32 __fastcall D_rageShaderMaterialTemplate_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_rageShaderMaterialTemplate_DeletingDestructor);
    return abi::Address(rage::rageShaderMaterialTemplate::DeletingDestructor(self, a0, MaterialTemplateDeps()));
}

u32 __fastcall D_rageShaderMaterialTemplate_Slot1(void* self, void*);
Site S_rageShaderMaterialTemplate_Slot1 = { "rageShaderMaterialTemplate", "Slot1", 0x00652A30, 5, { 0xA1, 0x4C, 0x87, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterialTemplate_Slot1), KeepMask(&D_rageShaderMaterialTemplate_Slot1) };
u32 __fastcall D_rageShaderMaterialTemplate_Slot1(void* self, void*) {
    if (Count(S_rageShaderMaterialTemplate_Slot1)) {
        return ShadowRead<u32>(S_rageShaderMaterialTemplate_Slot1, [&] { return rage::rageShaderMaterialTemplate::Slot1(MaterialTemplateDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_rageShaderMaterialTemplate_Slot1.trampoline)(self, nullptr); });
    }
    return rage::rageShaderMaterialTemplate::Slot1(MaterialTemplateDeps());
}

u32 __fastcall D_CHtmlNode_Construct(void* self, void*, u32 a0);
Site S_CHtmlNode_Construct = { "CHtmlNode", "Construct", 0x0043B780, 9, { 0x53, 0x8B, 0xD9, 0xC7, 0x03, 0x78, 0xEC, 0xE9, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_CHtmlNode_Construct), KeepMask(&D_CHtmlNode_Construct) };
u32 __fastcall D_CHtmlNode_Construct(void* self, void*, u32 a0) {
    Count(S_CHtmlNode_Construct);
    return abi::Address(game::CHtmlNode::Construct(self, abi::Pointer(a0), HtmlNodeDeps()));
}

u32 __fastcall D_CHtmlNode_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CHtmlNode_ScalarDeletingDestructor = { "CHtmlNode", "ScalarDeletingDestructor", 0x0043B7E0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xC8, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CHtmlNode_ScalarDeletingDestructor), KeepMask(&D_CHtmlNode_ScalarDeletingDestructor) };
u32 __fastcall D_CHtmlNode_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CHtmlNode_ScalarDeletingDestructor);
    return abi::Address(game::CHtmlNode::ScalarDeletingDestructor(self, a0, HtmlNodeDeps()));
}

void __fastcall D_CHtmlNode_Destruct(void* self, void*);
Site S_CHtmlNode_Destruct = { "CHtmlNode", "Destruct", 0x0043B8B0, 6, { 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CHtmlNode_Destruct), KeepMask(&D_CHtmlNode_Destruct) };
void __fastcall D_CHtmlNode_Destruct(void* self, void*) {
    Count(S_CHtmlNode_Destruct);
    game::CHtmlNode::Destruct(self, HtmlNodeDeps());
}

u32 __fastcall D_crmtRequestAddSubtract_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtRequestAddSubtract_ScalarDeletingDestructor = { "crmtRequestAddSubtract", "ScalarDeletingDestructor", 0x005118E0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x78, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAddSubtract_ScalarDeletingDestructor), KeepMask(&D_crmtRequestAddSubtract_ScalarDeletingDestructor) };
u32 __fastcall D_crmtRequestAddSubtract_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtRequestAddSubtract_ScalarDeletingDestructor);
    return abi::Address(rage::crmtRequestAddSubtract::ScalarDeletingDestructor(self, a0, AddSubtractDeps()));
}

u32 __fastcall D_crmtRequestAddSubtract_Construct(void* self, void*, u32 a0, u32 a1);
Site S_crmtRequestAddSubtract_Construct = { "crmtRequestAddSubtract", "Construct", 0x00511910, 6, { 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAddSubtract_Construct), KeepMask(&D_crmtRequestAddSubtract_Construct) };
u32 __fastcall D_crmtRequestAddSubtract_Construct(void* self, void*, u32 a0, u32 a1) {
    Count(S_crmtRequestAddSubtract_Construct);
    return abi::Address(rage::crmtRequestAddSubtract::Construct(self, a0, a1, AddSubtractDeps()));
}

u32 __fastcall D_crmtRequestAddSubtract_Destruct(void* self, void*);
Site S_crmtRequestAddSubtract_Destruct = { "crmtRequestAddSubtract", "Destruct", 0x00511960, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x20 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAddSubtract_Destruct), KeepMask(&D_crmtRequestAddSubtract_Destruct) };
u32 __fastcall D_crmtRequestAddSubtract_Destruct(void* self, void*) {
    Count(S_crmtRequestAddSubtract_Destruct);
    return rage::crmtRequestAddSubtract::Destruct(self, AddSubtractDeps());
}

void __fastcall D_crmtRequestAddSubtract_Slot1(void* self, void*);
Site S_crmtRequestAddSubtract_Slot1 = { "crmtRequestAddSubtract", "Slot1", 0x005119C0, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x20 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAddSubtract_Slot1), KeepMask(&D_crmtRequestAddSubtract_Slot1) };
void __fastcall D_crmtRequestAddSubtract_Slot1(void* self, void*) {
    Count(S_crmtRequestAddSubtract_Slot1);
    rage::crmtRequestAddSubtract::Slot1(self);
}

void __fastcall D_crmtRequestAddSubtract_SetField1C(void* self, void*, u32 a0);
Site S_crmtRequestAddSubtract_SetField1C = { "crmtRequestAddSubtract", "SetField1C", 0x005119F0, 6, { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAddSubtract_SetField1C), KeepMask(&D_crmtRequestAddSubtract_SetField1C) };
void __fastcall D_crmtRequestAddSubtract_SetField1C(void* self, void*, u32 a0) {
    if (Count(S_crmtRequestAddSubtract_SetField1C)) {
        ShadowWrite<0x20>(S_crmtRequestAddSubtract_SetField1C, self, [&](void* copy) { rage::crmtRequestAddSubtract::SetField1C(copy, a0); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(S_crmtRequestAddSubtract_SetField1C.trampoline)(self, nullptr, a0); });
        return;
    }
    rage::crmtRequestAddSubtract::SetField1C(self, a0);
}

u32 __cdecl H_crmtRequestAddSubtract_Slot2(Frame& f);
Site S_crmtRequestAddSubtract_Slot2 = { "crmtRequestAddSubtract", "Slot2", 0x00511A00, 7, { 0x57, 0x8B, 0xF9, 0x83, 0x7F, 0x14, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestAddSubtract_Slot2), 0, true };
u32 __cdecl H_crmtRequestAddSubtract_Slot2(Frame& f) {
    Count(S_crmtRequestAddSubtract_Slot2);
    f.eax = U32(rage::crmtRequestAddSubtract::Slot2(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), AddSubtractDeps()));
    return 8;
}

u32 __cdecl H_crmtRequestSource2_GenerateSources(Frame& f);
Site S_crmtRequestSource2_GenerateSources = { "crmtRequestSource2", "GenerateSources", 0x00511810, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestSource2_GenerateSources), 0, true };
u32 __cdecl H_crmtRequestSource2_GenerateSources(Frame& f) {
    Count(S_crmtRequestSource2_GenerateSources);
    rage::crmtRequestSource2::GenerateSources(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), Ptr(f.eax), BlendDeps().source);
    return 8;
}

u32 __cdecl H_crmtRequestSource2_AddChild(Frame& f);
Site S_crmtRequestSource2_AddChild = { "crmtRequestSource2", "AddChild", 0x00511280, 5, { 0x66, 0x83, 0x46, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestSource2_AddChild), 0, true };
u32 __cdecl H_crmtRequestSource2_AddChild(Frame& f) {
    Count(S_crmtRequestSource2_AddChild);
    rage::crmtRequestSource2::AddChild(Ptr(f.esi), Ptr(f.edi), f.args[0], BlendDeps().source);
    return 4;
}

u32 __fastcall D_crmtRequestBlend_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtRequestBlend_ScalarDeletingDestructor = { "crmtRequestBlend", "ScalarDeletingDestructor", 0x005115C0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xC8, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestBlend_ScalarDeletingDestructor), KeepMask(&D_crmtRequestBlend_ScalarDeletingDestructor) };
u32 __fastcall D_crmtRequestBlend_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtRequestBlend_ScalarDeletingDestructor);
    return abi::Address(rage::crmtRequestBlend::ScalarDeletingDestructor(self, a0, BlendDeps()));
}

u32 __fastcall D_crmtRequestBlend_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_crmtRequestBlend_Construct = { "crmtRequestBlend", "Construct", 0x005115F0, 7, { 0x53, 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestBlend_Construct), KeepMask(&D_crmtRequestBlend_Construct) };
u32 __fastcall D_crmtRequestBlend_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_crmtRequestBlend_Construct);
    return abi::Address(rage::crmtRequestBlend::Construct(self, a0, a1, a2, a3, BlendDeps()));
}

u32 __fastcall D_crmtRequestBlend_Destruct(void* self, void*);
Site S_crmtRequestBlend_Destruct = { "crmtRequestBlend", "Destruct", 0x00511690, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x28 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestBlend_Destruct), KeepMask(&D_crmtRequestBlend_Destruct) };
u32 __fastcall D_crmtRequestBlend_Destruct(void* self, void*) {
    Count(S_crmtRequestBlend_Destruct);
    return rage::crmtRequestBlend::Destruct(self, BlendDeps());
}

void __fastcall D_crmtRequestBlend_Slot1(void* self, void*);
Site S_crmtRequestBlend_Slot1 = { "crmtRequestBlend", "Slot1", 0x00511700, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x28 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestBlend_Slot1), KeepMask(&D_crmtRequestBlend_Slot1) };
void __fastcall D_crmtRequestBlend_Slot1(void* self, void*) {
    Count(S_crmtRequestBlend_Slot1);
    rage::crmtRequestBlend::Slot1(self);
}

void __fastcall D_crmtRequestBlend_SetField1C(void* self, void*, u32 a0);
Site S_crmtRequestBlend_SetField1C = { "crmtRequestBlend", "SetField1C", 0x00511740, 9, { 0x0F, 0x57, 0xC9, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestBlend_SetField1C), KeepMask(&D_crmtRequestBlend_SetField1C) };
void __fastcall D_crmtRequestBlend_SetField1C(void* self, void*, u32 a0) {
    if (Count(S_crmtRequestBlend_SetField1C)) {
        ShadowWrite<0x20>(S_crmtRequestBlend_SetField1C, self, [&](void* copy) { rage::crmtRequestBlend::SetField1C(copy, a0); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(S_crmtRequestBlend_SetField1C.trampoline)(self, nullptr, a0); });
        return;
    }
    rage::crmtRequestBlend::SetField1C(self, a0);
}

void __fastcall D_crmtRequestBlend_SetField28(void* self, void*, u32 a0);
Site S_crmtRequestBlend_SetField28 = { "crmtRequestBlend", "SetField28", 0x00511770, 6, { 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestBlend_SetField28), KeepMask(&D_crmtRequestBlend_SetField28) };
void __fastcall D_crmtRequestBlend_SetField28(void* self, void*, u32 a0) {
    Count(S_crmtRequestBlend_SetField28);
    rage::crmtRequestBlend::SetField28(self, abi::Pointer(a0));
}

u32 __cdecl H_crmtRequestBlend_Slot2(Frame& f);
Site S_crmtRequestBlend_Slot2 = { "crmtRequestBlend", "Slot2", 0x005117A0, 7, { 0x53, 0x8B, 0xD9, 0x83, 0x7B, 0x14, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestBlend_Slot2), 0, true };
u32 __cdecl H_crmtRequestBlend_Slot2(Frame& f) {
    Count(S_crmtRequestBlend_Slot2);
    f.eax = U32(rage::crmtRequestBlend::Slot2(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), BlendDeps()));
    return 8;
}

u32 __fastcall D_crmtRequestAnimation_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtRequestAnimation_ScalarDeletingDestructor = { "crmtRequestAnimation", "ScalarDeletingDestructor", 0x0050FFF0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xC8, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAnimation_ScalarDeletingDestructor), KeepMask(&D_crmtRequestAnimation_ScalarDeletingDestructor) };
u32 __fastcall D_crmtRequestAnimation_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtRequestAnimation_ScalarDeletingDestructor);
    return abi::Address(rage::crmtRequestAnimation::ScalarDeletingDestructor(self, a0, AnimationDeps()));
}

u32 __fastcall D_crmtRequestAnimation_Construct(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_crmtRequestAnimation_Construct = { "crmtRequestAnimation", "Construct", 0x00510020, 7, { 0x53, 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAnimation_Construct), KeepMask(&D_crmtRequestAnimation_Construct) };
u32 __fastcall D_crmtRequestAnimation_Construct(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_crmtRequestAnimation_Construct);
    return abi::Address(rage::crmtRequestAnimation::Construct(self, abi::Pointer(a0), a1, a2, AnimationDeps()));
}

u32 __fastcall D_crmtRequestAnimation_Destruct(void* self, void*);
Site S_crmtRequestAnimation_Destruct = { "crmtRequestAnimation", "Destruct", 0x005100C0, 7, { 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x4F, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAnimation_Destruct), KeepMask(&D_crmtRequestAnimation_Destruct) };
u32 __fastcall D_crmtRequestAnimation_Destruct(void* self, void*) {
    Count(S_crmtRequestAnimation_Destruct);
    return rage::crmtRequestAnimation::Destruct(self, AnimationDeps());
}

u32 __fastcall D_crmtRequestAnimation_Slot1(void* self, void*);
Site S_crmtRequestAnimation_Slot1 = { "crmtRequestAnimation", "Slot1", 0x00510140, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtRequestAnimation_Slot1), KeepMask(&D_crmtRequestAnimation_Slot1) };
u32 __fastcall D_crmtRequestAnimation_Slot1(void* self, void*) {
    Count(S_crmtRequestAnimation_Slot1);
    return rage::crmtRequestAnimation::Slot1(self);
}

u32 __fastcall D_crmtRequestAnimation_Set20_21(void* self, void*, u32 a0, u32 a1);
Site S_crmtRequestAnimation_Set20_21 = { "crmtRequestAnimation", "Set20_21", 0x00510180, 8, { 0x8A, 0x44, 0x24, 0x04, 0x8A, 0x54, 0x24, 0x08 }, -1, -1, true, nullptr,
    // La original solo escribe AL (mov al, [esp+4]): los bytes altos de EAX son del llamador.
    reinterpret_cast<void*>(&D_crmtRequestAnimation_Set20_21), KeepEaxUpper | KeepEdx };
u32 __fastcall D_crmtRequestAnimation_Set20_21(void* self, void*, u32 a0, u32 a1) {
    if (Count(S_crmtRequestAnimation_Set20_21)) {
        u32 theirs = 0;
        ShadowWrite<0x22>(S_crmtRequestAnimation_Set20_21, self, [&](void* copy) { rage::crmtRequestAnimation::Set20_21(copy, a0, a1); },
            [&] { theirs = reinterpret_cast<u32(__fastcall*)(void*, void*, u32, u32)>(S_crmtRequestAnimation_Set20_21.trampoline)(self, nullptr, a0, a1); });
        return theirs;
    }
    return rage::crmtRequestAnimation::Set20_21(self, a0, a1);
}

u32 __cdecl H_crmtRequestAnimation_Slot2(Frame& f);
Site S_crmtRequestAnimation_Slot2 = { "crmtRequestAnimation", "Slot2", 0x005101B0, 5, { 0x8B, 0x44, 0x24, 0x04, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtRequestAnimation_Slot2), 0, true };
u32 __cdecl H_crmtRequestAnimation_Slot2(Frame& f) {
    Count(S_crmtRequestAnimation_Slot2);
    f.eax = U32(rage::crmtRequestAnimation::Slot2(Ptr(f.ecx), Ptr(f.args[0]), Ptr(f.args[1]), AnimationDeps()));
    return 8;
}

u32 __fastcall D_SkyDome_Construct(void* self, void*);
Site S_SkyDome_Construct = { "SkyDome", "Construct", 0x00C826B0, 6, { 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_SkyDome_Construct), KeepMask(&D_SkyDome_Construct) };
u32 __fastcall D_SkyDome_Construct(void* self, void*) {
    Count(S_SkyDome_Construct);
    return abi::Address(rage::SkyDome::Construct(self, SkyDomeDeps()));
}

u32 __cdecl H_SkyDome_Destruct(Frame& f);
Site S_SkyDome_Destruct = { "SkyDome", "Destruct", 0x0052E6F0, 10, { 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0xB7, 0xCC, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_SkyDome_Destruct), 0, true };
u32 __cdecl H_SkyDome_Destruct(Frame& f) {
    Count(S_SkyDome_Destruct);
    rage::SkyDome::Destruct(Ptr(f.ecx), SkyDomeDeps());
    return 0;
}

u32 __fastcall D_SkyDome_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_SkyDome_ScalarDeletingDestructor = { "SkyDome", "ScalarDeletingDestructor", 0x0052DA30, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0x0C, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_SkyDome_ScalarDeletingDestructor), KeepMask(&D_SkyDome_ScalarDeletingDestructor) };
u32 __fastcall D_SkyDome_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_SkyDome_ScalarDeletingDestructor);
    return abi::Address(rage::SkyDome::ScalarDeletingDestructor(self, a0, SkyDomeDeps()));
}

}  // namespace

extern Site* const Batch4Sites[] = {
    &S_rageShaderMaterialTemplate_Destruct,
    &S_rageShaderMaterialTemplate_DeletingDestructor,
    &S_rageShaderMaterialTemplate_Slot1,
    &S_CHtmlNode_Construct,
    &S_CHtmlNode_ScalarDeletingDestructor,
    &S_CHtmlNode_Destruct,
    &S_crmtRequestAddSubtract_ScalarDeletingDestructor,
    &S_crmtRequestAddSubtract_Construct,
    &S_crmtRequestAddSubtract_Destruct,
    &S_crmtRequestAddSubtract_Slot1,
    &S_crmtRequestAddSubtract_SetField1C,
    &S_crmtRequestAddSubtract_Slot2,
    &S_crmtRequestSource2_GenerateSources,
    &S_crmtRequestSource2_AddChild,
    &S_crmtRequestBlend_ScalarDeletingDestructor,
    &S_crmtRequestBlend_Construct,
    &S_crmtRequestBlend_Destruct,
    &S_crmtRequestBlend_Slot1,
    &S_crmtRequestBlend_SetField1C,
    &S_crmtRequestBlend_SetField28,
    &S_crmtRequestBlend_Slot2,
    &S_crmtRequestAnimation_ScalarDeletingDestructor,
    &S_crmtRequestAnimation_Construct,
    &S_crmtRequestAnimation_Destruct,
    &S_crmtRequestAnimation_Slot1,
    &S_crmtRequestAnimation_Set20_21,
    &S_crmtRequestAnimation_Slot2,
    &S_SkyDome_Construct,
    &S_SkyDome_Destruct,
    &S_SkyDome_ScalarDeletingDestructor,
};
extern const std::size_t Batch4SiteCount = 30;

}  // namespace reiv::hooks
