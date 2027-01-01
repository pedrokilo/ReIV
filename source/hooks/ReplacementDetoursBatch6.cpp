// Detours de rageShaderMaterial, parStreamOutXml (y parStream), CReplayButton (y CReplayWidget),
// ptxDomainVortex/Sphere y crCreatureComponentBlendShapes. Cada uno tiene la ABI nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch6.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::rageShaderMaterialDependencies& ShaderMaterialDeps() {
    static const rage::rageShaderMaterialDependencies deps = MakeShaderMaterialDependencies();
    return deps;
}
const rage::parStreamOutXmlDependencies& ParStreamOutXmlDeps() {
    static const rage::parStreamOutXmlDependencies deps = MakeparStreamOutXmlDependencies();
    return deps;
}
const game::CReplayButtonDependencies& ReplayButtonDeps() {
    static const game::CReplayButtonDependencies deps = MakeCReplayButtonDependencies();
    return deps;
}
const rage::ptxDomainChildDependencies& DomainChildDeps() {
    static const rage::ptxDomainChildDependencies deps = MakeptxDomainChildDependencies();
    return deps;
}
const rage::crCreatureComponentBlendShapesTypes::BlendShapesDependencies& BlendShapesDeps() {
    static const rage::crCreatureComponentBlendShapesTypes::BlendShapesDependencies deps = MakeBlendShapesDependencies();
    return deps;
}

u32 __fastcall D_rageShaderMaterial_Destruct(void* self, void*);
Site S_rageShaderMaterial_Destruct = { "rageShaderMaterial", "Destruct", 0x006508F0, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x14, 0xB5, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterial_Destruct) };
u32 __fastcall D_rageShaderMaterial_Destruct(void* self, void*) {
    Count(S_rageShaderMaterial_Destruct);
    return rage::rageShaderMaterial::Destruct(self, ShaderMaterialDeps());
}

u32 __fastcall D_rageShaderMaterial_DeletingDestructor(void* self, void*, u32 a0);
Site S_rageShaderMaterial_DeletingDestructor = { "rageShaderMaterial", "DeletingDestructor", 0x006504A0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0x04, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterial_DeletingDestructor) };
u32 __fastcall D_rageShaderMaterial_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_rageShaderMaterial_DeletingDestructor);
    return abi::Address(rage::rageShaderMaterial::DeletingDestructor(self, a0, ShaderMaterialDeps()));
}

u32 __fastcall D_rageShaderMaterial_Slot1(void* self, void*);
Site S_rageShaderMaterial_Slot1 = { "rageShaderMaterial", "Slot1", 0x00650490, 5, { 0xA1, 0x44, 0x87, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterial_Slot1) };
u32 __fastcall D_rageShaderMaterial_Slot1(void* self, void*) {
    if (Count(S_rageShaderMaterial_Slot1)) {
        return ShadowRead<u32>(S_rageShaderMaterial_Slot1, [&] { return rage::rageShaderMaterial::Slot1(ShaderMaterialDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_rageShaderMaterial_Slot1.trampoline)(self, nullptr); });
    }
    return rage::rageShaderMaterial::Slot1(ShaderMaterialDeps());
}

Site S_rageShaderMaterial_Reset = { "rageShaderMaterial", "Reset", 0x00650EE0, 6, { 0x8B, 0x46, 0x10, 0x53, 0x33, 0xDB }, -1, -1, false, "la original recibe this en ESI",
    nullptr };

u32 __fastcall D_parStream_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_parStream_ScalarDeletingDestructor = { "parStream", "ScalarDeletingDestructor", 0x005B5630, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStream_ScalarDeletingDestructor) };
u32 __fastcall D_parStream_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_parStream_ScalarDeletingDestructor);
    return abi::Address(rage::parStreamOutXml::ParentScalarDeletingDestructor(self, a0, ParStreamOutXmlDeps()));
}

u32 __cdecl D_parStreamOutXml_Create(u32 a0);
Site S_parStreamOutXml_Create = { "parStreamOutXml", "Create", 0x005ACDD0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_Create) };
u32 __cdecl D_parStreamOutXml_Create(u32 a0) {
    Count(S_parStreamOutXml_Create);
    return abi::Address(rage::parStreamOutXml::Create(abi::Pointer(a0), ParStreamOutXmlDeps()));
}

Site S_parStreamOutXml_WriteHeader = { "parStreamOutXml", "WriteHeader", 0x005B7E60, 6, { 0x80, 0x79, 0x24, 0x00, 0x74, 0x11 }, -1, -1, false, "la entrada tiene un salto corto dentro del prólogo y el motor no puede moverlo",
    nullptr };

void __fastcall D_parStreamOutXml_WriteComment(void* self, void*, u32 a0);
Site S_parStreamOutXml_WriteComment = { "parStreamOutXml", "WriteComment", 0x005B7E80, 7, { 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_WriteComment) };
void __fastcall D_parStreamOutXml_WriteComment(void* self, void*, u32 a0) {
    Count(S_parStreamOutXml_WriteComment);
    rage::parStreamOutXml::WriteComment(self, static_cast<const char*>(abi::Pointer(a0)), ParStreamOutXmlDeps());
}

void __fastcall D_parStreamOutXml_WriteData(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_parStreamOutXml_WriteData = { "parStreamOutXml", "WriteData", 0x005B82B0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_WriteData) };
void __fastcall D_parStreamOutXml_WriteData(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_parStreamOutXml_WriteData);
    rage::parStreamOutXml::WriteData(self, abi::Pointer(a0), a1, a3, ParStreamOutXmlDeps());
}

void __fastcall D_parStreamOutXml_EndElement(void* self, void*, u32 a0);
Site S_parStreamOutXml_EndElement = { "parStreamOutXml", "EndElement", 0x005B81E0, 5, { 0x51, 0x56, 0x57, 0x8B, 0xF9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_EndElement) };
void __fastcall D_parStreamOutXml_EndElement(void* self, void*, u32 a0) {
    Count(S_parStreamOutXml_EndElement);
    rage::parStreamOutXml::EndElement(self, abi::Pointer(a0), ParStreamOutXmlDeps());
}

Site S_parStreamOutXml_Slot3 = { "parStreamOutXml", "Slot3", 0x005B81D0, 6, { 0x8B, 0x44, 0x24, 0x04, 0x6A, 0x00 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_parStreamOutXml_Slot4 = { "parStreamOutXml", "Slot4", 0x005B8290, 5, { 0x8B, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_parStreamOutXml_BeginElement = { "parStreamOutXml", "BeginElement", 0x005B7EE0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_parStreamOutXml_EscapeChar = { "parStreamOutXml", "EscapeChar", 0x005B74F0, 6, { 0x0F, 0xBE, 0xC8, 0x83, 0xC1, 0xDE }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteString = { "parStreamOutXml", "WriteString", 0x005B75F0, 5, { 0x83, 0x7C, 0x24, 0x08, 0x00 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteWideString = { "parStreamOutXml", "WriteWideString", 0x005B7640, 5, { 0x83, 0xEC, 0x0C, 0x85, 0xC0 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteFloats = { "parStreamOutXml", "WriteFloats", 0x005B7760, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteVector2s = { "parStreamOutXml", "WriteVector2s", 0x005B7840, 6, { 0x51, 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteVector3s = { "parStreamOutXml", "WriteVector3s", 0x005B7930, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteVector4s = { "parStreamOutXml", "WriteVector4s", 0x005B7A30, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteInts = { "parStreamOutXml", "WriteInts", 0x005B87C0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteChars = { "parStreamOutXml", "WriteChars", 0x005B88A0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteShorts = { "parStreamOutXml", "WriteShorts", 0x005B8980, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_WriteBase64 = { "parStreamOutXml", "WriteBase64", 0x005B7B40, 5, { 0x51, 0x53, 0x55, 0x33, 0xDB }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_FlushBase64 = { "parStreamOutXml", "FlushBase64", 0x005B7D40, 7, { 0x51, 0x8B, 0x46, 0x18, 0x83, 0xE8, 0x00 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutXml_Indent = { "parStreamOutXml", "Indent", 0x005B7EA0, 5, { 0x51, 0x85, 0xC0, 0x7E, 0x37 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

u32 __fastcall D_CReplayWidget_ConstructWidget(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
Site S_CReplayWidget_ConstructWidget = { "CReplayWidget", "ConstructWidget", 0x00CD77E0, 6, { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayWidget_ConstructWidget) };
u32 __fastcall D_CReplayWidget_ConstructWidget(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    Count(S_CReplayWidget_ConstructWidget);
    return abi::Address(game::CReplayButton::ConstructWidget(self, a0, a1, a2, a3, a4, ReplayButtonDeps()));
}

u32 __fastcall D_CReplayButton_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
Site S_CReplayButton_Construct = { "CReplayButton", "Construct", 0x00C3A6E0, 5, { 0x8B, 0x44, 0x24, 0x20, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Construct) };
u32 __fastcall D_CReplayButton_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    Count(S_CReplayButton_Construct);
    return abi::Address(game::CReplayButton::Construct(self, abi::Pointer(a0), abi::Pointer(a1), abi::Pointer(a2), abi::Pointer(a3), a4, a5, a6, a7, ReplayButtonDeps()));
}

void __fastcall D_CReplayButton_Destruct(void* self, void*);
Site S_CReplayButton_Destruct = { "CReplayButton", "Destruct", 0x00C3A7F0, 7, { 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7E, 0x1C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Destruct) };
void __fastcall D_CReplayButton_Destruct(void* self, void*) {
    Count(S_CReplayButton_Destruct);
    game::CReplayButton::Destruct(self, ReplayButtonDeps());
}

u32 __fastcall D_CReplayButton_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CReplayButton_ScalarDeletingDestructor = { "CReplayButton", "ScalarDeletingDestructor", 0x00C3AA10, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0xFD, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_ScalarDeletingDestructor) };
u32 __fastcall D_CReplayButton_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CReplayButton_ScalarDeletingDestructor);
    return abi::Address(game::CReplayButton::ScalarDeletingDestructor(self, a0, ReplayButtonDeps()));
}

void __fastcall D_CReplayButton_UpdateField48(void* self, void*);
Site S_CReplayButton_UpdateField48 = { "CReplayButton", "UpdateField48", 0x00C3A560, 6, { 0x8B, 0x41, 0x44, 0x83, 0xC0, 0xFC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_UpdateField48) };
void __fastcall D_CReplayButton_UpdateField48(void* self, void*) {
    if (Count(S_CReplayButton_UpdateField48)) {
        ShadowWrite<0x4C>(S_CReplayButton_UpdateField48, self, [](void* copy) { game::CReplayButton::UpdateField48(copy); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CReplayButton_UpdateField48.trampoline)(self, nullptr); });
        return;
    }
    game::CReplayButton::UpdateField48(self);
}

void __fastcall D_CReplayButton_SetTexture(void* self, void*, u32 a0);
Site S_CReplayButton_SetTexture = { "CReplayButton", "SetTexture", 0x00C3A5C0, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_SetTexture) };
void __fastcall D_CReplayButton_SetTexture(void* self, void*, u32 a0) {
    Count(S_CReplayButton_SetTexture);
    game::CReplayButton::SetTexture(self, abi::Pointer(a0), ReplayButtonDeps());
}

void __fastcall D_CReplayButton_Slot1(void* self, void*);
Site S_CReplayButton_Slot1 = { "CReplayButton", "Slot1", 0x00C3A5E0, 7, { 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x21, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Slot1) };
void __fastcall D_CReplayButton_Slot1(void* self, void*) {
    Count(S_CReplayButton_Slot1);
    game::CReplayButton::Slot1(self, ReplayButtonDeps());
}

void __fastcall D_CReplayButton_Slot2(void* self, void*);
Site S_CReplayButton_Slot2 = { "CReplayButton", "Slot2", 0x00C3A850, 11, { 0x83, 0xEC, 0x1C, 0xF3, 0x0F, 0x10, 0x05, 0x30, 0xE0, 0xEB, 0x00 }, -1, 7, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Slot2) };
void __fastcall D_CReplayButton_Slot2(void* self, void*) {
    Count(S_CReplayButton_Slot2);
    game::CReplayButton::Slot2(self, ReplayButtonDeps());
}

Site S_ptxDomainVortex_Construct = { "ptxDomainVortex", "Construct", 0x00558CC0, 5, { 0x56, 0x6A, 0x03, 0x8B, 0xF1 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

u32 __fastcall D_ptxDomainVortex_Slot4(void* self, void*, u32 a0, u32 a1);
Site S_ptxDomainVortex_Slot4 = { "ptxDomainVortex", "Slot4", 0x005591D0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainVortex_Slot4) };
u32 __fastcall D_ptxDomainVortex_Slot4(void* self, void*, u32 a0, u32 a1) {
    Count(S_ptxDomainVortex_Slot4);
    return abi::Address(rage::ptxDomainVortex::Slot4(self, static_cast<float*>(abi::Pointer(a0)), static_cast<const float*>(abi::Pointer(a1)), DomainChildDeps()));
}

Site S_ptxDomainVortex_Slot5 = { "ptxDomainVortex", "Slot5", 0x00558D90, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

u32 __fastcall D_ptxDomainVortex_Slot6(void* self, void*);
Site S_ptxDomainVortex_Slot6 = { "ptxDomainVortex", "Slot6", 0x005574E0, 5, { 0xA1, 0x8C, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainVortex_Slot6) };
u32 __fastcall D_ptxDomainVortex_Slot6(void* self, void*) {
    if (Count(S_ptxDomainVortex_Slot6)) {
        return ShadowRead<u32>(S_ptxDomainVortex_Slot6, [&] { return rage::ptxDomainVortex::Slot6(DomainChildDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxDomainVortex_Slot6.trampoline)(self, nullptr); });
    }
    return rage::ptxDomainVortex::Slot6(DomainChildDeps());
}

Site S_ptxDomainSphere_Construct = { "ptxDomainSphere", "Construct", 0x005592B0, 5, { 0x56, 0x6A, 0x01, 0x8B, 0xF1 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

u32 __fastcall D_ptxDomainSphere_Slot4(void* self, void*, u32 a0, u32 a1);
Site S_ptxDomainSphere_Slot4 = { "ptxDomainSphere", "Slot4", 0x00559720, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainSphere_Slot4) };
u32 __fastcall D_ptxDomainSphere_Slot4(void* self, void*, u32 a0, u32 a1) {
    Count(S_ptxDomainSphere_Slot4);
    return abi::Address(rage::ptxDomainSphere::Slot4(self, static_cast<float*>(abi::Pointer(a0)), static_cast<const float*>(abi::Pointer(a1)), DomainChildDeps()));
}

Site S_ptxDomainSphere_Slot5 = { "ptxDomainSphere", "Slot5", 0x00559380, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

u32 __fastcall D_ptxDomainSphere_Slot6(void* self, void*);
Site S_ptxDomainSphere_Slot6 = { "ptxDomainSphere", "Slot6", 0x00557560, 5, { 0xA1, 0x90, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainSphere_Slot6) };
u32 __fastcall D_ptxDomainSphere_Slot6(void* self, void*) {
    if (Count(S_ptxDomainSphere_Slot6)) {
        return ShadowRead<u32>(S_ptxDomainSphere_Slot6, [&] { return rage::ptxDomainSphere::Slot6(DomainChildDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxDomainSphere_Slot6.trampoline)(self, nullptr); });
    }
    return rage::ptxDomainSphere::Slot6(DomainChildDeps());
}

Site S_crCreatureComponentBlendShapes_DefaultConstruct = { "crCreatureComponentBlendShapes", "DefaultConstruct", 0x0059AB10, 7, { 0x53, 0x55, 0x33, 0xED, 0x89, 0x6E, 0x08 }, -1, -1, false, "la original recibe this en ESI",
    nullptr };

u32 __fastcall D_crCreatureComponentBlendShapes_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crCreatureComponentBlendShapes_ScalarDeletingDestructor = { "crCreatureComponentBlendShapes", "ScalarDeletingDestructor", 0x0059ABC0, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x1C, 0x95, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_ScalarDeletingDestructor) };
u32 __fastcall D_crCreatureComponentBlendShapes_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crCreatureComponentBlendShapes_ScalarDeletingDestructor);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::ScalarDeletingDestructor(self, a0, BlendShapesDeps()));
}

Site S_crCreatureComponentBlendShapes_Construct = { "crCreatureComponentBlendShapes", "Construct", 0x0059AC20, 5, { 0x53, 0x55, 0x33, 0xED, 0x56 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_crCreatureComponentBlendShapes_ResourceConstruct = { "crCreatureComponentBlendShapes", "ResourceConstruct", 0x0059ACF0, 5, { 0x53, 0x56, 0x57, 0x8B, 0xF8 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

u32 __cdecl D_crCreatureComponentBlendShapes_Create();
Site S_crCreatureComponentBlendShapes_Create = { "crCreatureComponentBlendShapes", "Create", 0x0059ADA0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Create) };
u32 __cdecl D_crCreatureComponentBlendShapes_Create() {
    Count(S_crCreatureComponentBlendShapes_Create);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Create(BlendShapesDeps()));
}

u32 __cdecl D_crCreatureComponentBlendShapes_PlacementConstruct(u32 a0, u32 a1);
Site S_crCreatureComponentBlendShapes_PlacementConstruct = { "crCreatureComponentBlendShapes", "PlacementConstruct", 0x0059ADD0, 6, { 0x8B, 0x44, 0x24, 0x08, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_PlacementConstruct) };
u32 __cdecl D_crCreatureComponentBlendShapes_PlacementConstruct(u32 a0, u32 a1) {
    Count(S_crCreatureComponentBlendShapes_PlacementConstruct);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::PlacementConstruct(abi::Pointer(a0), abi::Pointer(a1), BlendShapesDeps()));
}

u32 __fastcall D_crCreatureComponentBlendShapes_Clone(void* self, void*);
Site S_crCreatureComponentBlendShapes_Clone = { "crCreatureComponentBlendShapes", "Clone", 0x0059ADF0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Clone) };
u32 __fastcall D_crCreatureComponentBlendShapes_Clone(void* self, void*) {
    Count(S_crCreatureComponentBlendShapes_Clone);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Clone(self, BlendShapesDeps()));
}

Site S_crCreatureComponentBlendShapes_CopyConstruct = { "crCreatureComponentBlendShapes", "CopyConstruct", 0x0059AE20, 6, { 0xC7, 0x06, 0xEC, 0x94, 0xEB, 0x00 }, -1, 2, false, "la original recibe this en ESI",
    nullptr };

u32 __fastcall D_crCreatureComponentBlendShapes_Slot10(void* self, void*);
Site S_crCreatureComponentBlendShapes_Slot10 = { "crCreatureComponentBlendShapes", "Slot10", 0x0059AEC0, 5, { 0xB8, 0xAC, 0x9F, 0x08, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Slot10) };
u32 __fastcall D_crCreatureComponentBlendShapes_Slot10(void* self, void*) {
    if (Count(S_crCreatureComponentBlendShapes_Slot10)) {
        return ShadowRead<u32>(S_crCreatureComponentBlendShapes_Slot10, [&] { return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot10(BlendShapesDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_crCreatureComponentBlendShapes_Slot10.trampoline)(self, nullptr); });
    }
    return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot10(BlendShapesDeps());
}

Site S_crCreatureComponentBlendShapes_Initialize = { "crCreatureComponentBlendShapes", "Initialize", 0x0059AED0, 5, { 0x8B, 0x06, 0x8B, 0x50, 0x04 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

u32 __fastcall D_crCreatureComponentBlendShapes_Release(void* self, void*);
Site S_crCreatureComponentBlendShapes_Release = { "crCreatureComponentBlendShapes", "Release", 0x0059B030, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Release) };
u32 __fastcall D_crCreatureComponentBlendShapes_Release(void* self, void*) {
    Count(S_crCreatureComponentBlendShapes_Release);
    return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Release(self, BlendShapesDeps());
}

Site S_crCreatureComponentBlendShapes_Slot3 = { "crCreatureComponentBlendShapes", "Slot3", 0x0059B080, 5, { 0x83, 0xEC, 0x28, 0x53, 0x55 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_crCreatureComponentBlendShapes_Slot4 = { "crCreatureComponentBlendShapes", "Slot4", 0x0059B3A0, 6, { 0x53, 0x57, 0x8B, 0xF9, 0x33, 0xDB }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_crCreatureComponentBlendShapes_Slot5 = { "crCreatureComponentBlendShapes", "Slot5", 0x0059B3F0, 6, { 0x53, 0x57, 0x8B, 0xF9, 0x33, 0xDB }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_crCreatureComponentBlendShapes_Slot6 = { "crCreatureComponentBlendShapes", "Slot6", 0x0059B440, 6, { 0x83, 0xEC, 0x08, 0x53, 0x33, 0xC0 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

Site S_crCreatureComponentBlendShapes_Slot7 = { "crCreatureComponentBlendShapes", "Slot7", 0x0059B4D0, 6, { 0x55, 0x56, 0x8B, 0xF1, 0x33, 0xED }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

u32 __fastcall D_crCreatureComponentBlendShapes_Slot8(void* self, void*);
Site S_crCreatureComponentBlendShapes_Slot8 = { "crCreatureComponentBlendShapes", "Slot8", 0x0059B520, 6, { 0x33, 0xC0, 0x66, 0x39, 0x41, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Slot8) };
u32 __fastcall D_crCreatureComponentBlendShapes_Slot8(void* self, void*) {
    Count(S_crCreatureComponentBlendShapes_Slot8);
    return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot8(self);
}

Site S_crCreatureComponentBlendShapes_AllocateEntries = { "crCreatureComponentBlendShapes", "AllocateEntries", 0x0059B550, 9, { 0x56, 0x8B, 0xF0, 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_crCreatureComponentBlendShapes_CopyEntries = { "crCreatureComponentBlendShapes", "CopyEntries", 0x0059B5B0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_crCreatureComponent_BaseResourceConstruct = { "crCreatureComponent", "BaseResourceConstruct", 0x0059B970, 6, { 0xC7, 0x07, 0xEC, 0x94, 0xEB, 0x00 }, -1, 2, false, "la original recibe this en EDI",
    nullptr };

}  // namespace

extern Site* const Batch6Sites[] = {
    &S_rageShaderMaterial_Destruct,
    &S_rageShaderMaterial_DeletingDestructor,
    &S_rageShaderMaterial_Slot1,
    &S_rageShaderMaterial_Reset,
    &S_parStream_ScalarDeletingDestructor,
    &S_parStreamOutXml_Create,
    &S_parStreamOutXml_WriteHeader,
    &S_parStreamOutXml_WriteComment,
    &S_parStreamOutXml_WriteData,
    &S_parStreamOutXml_EndElement,
    &S_parStreamOutXml_Slot3,
    &S_parStreamOutXml_Slot4,
    &S_parStreamOutXml_BeginElement,
    &S_parStreamOutXml_EscapeChar,
    &S_parStreamOutXml_WriteString,
    &S_parStreamOutXml_WriteWideString,
    &S_parStreamOutXml_WriteFloats,
    &S_parStreamOutXml_WriteVector2s,
    &S_parStreamOutXml_WriteVector3s,
    &S_parStreamOutXml_WriteVector4s,
    &S_parStreamOutXml_WriteInts,
    &S_parStreamOutXml_WriteChars,
    &S_parStreamOutXml_WriteShorts,
    &S_parStreamOutXml_WriteBase64,
    &S_parStreamOutXml_FlushBase64,
    &S_parStreamOutXml_Indent,
    &S_CReplayWidget_ConstructWidget,
    &S_CReplayButton_Construct,
    &S_CReplayButton_Destruct,
    &S_CReplayButton_ScalarDeletingDestructor,
    &S_CReplayButton_UpdateField48,
    &S_CReplayButton_SetTexture,
    &S_CReplayButton_Slot1,
    &S_CReplayButton_Slot2,
    &S_ptxDomainVortex_Construct,
    &S_ptxDomainVortex_Slot4,
    &S_ptxDomainVortex_Slot5,
    &S_ptxDomainVortex_Slot6,
    &S_ptxDomainSphere_Construct,
    &S_ptxDomainSphere_Slot4,
    &S_ptxDomainSphere_Slot5,
    &S_ptxDomainSphere_Slot6,
    &S_crCreatureComponentBlendShapes_DefaultConstruct,
    &S_crCreatureComponentBlendShapes_ScalarDeletingDestructor,
    &S_crCreatureComponentBlendShapes_Construct,
    &S_crCreatureComponentBlendShapes_ResourceConstruct,
    &S_crCreatureComponentBlendShapes_Create,
    &S_crCreatureComponentBlendShapes_PlacementConstruct,
    &S_crCreatureComponentBlendShapes_Clone,
    &S_crCreatureComponentBlendShapes_CopyConstruct,
    &S_crCreatureComponentBlendShapes_Slot10,
    &S_crCreatureComponentBlendShapes_Initialize,
    &S_crCreatureComponentBlendShapes_Release,
    &S_crCreatureComponentBlendShapes_Slot3,
    &S_crCreatureComponentBlendShapes_Slot4,
    &S_crCreatureComponentBlendShapes_Slot5,
    &S_crCreatureComponentBlendShapes_Slot6,
    &S_crCreatureComponentBlendShapes_Slot7,
    &S_crCreatureComponentBlendShapes_Slot8,
    &S_crCreatureComponentBlendShapes_AllocateEntries,
    &S_crCreatureComponentBlendShapes_CopyEntries,
    &S_crCreatureComponent_BaseResourceConstruct,
};
extern const std::size_t Batch6SiteCount = 62;

}  // namespace reiv::hooks
