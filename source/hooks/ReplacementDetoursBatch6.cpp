// Detours de rageShaderMaterial, parStreamOutXml (y parStream), CReplayButton (y CReplayWidget),
// ptxDomainVortex/Sphere y crCreatureComponentBlendShapes. Cada uno tiene la ABI nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch6.h"
#include "Bridge.h"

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
    reinterpret_cast<void*>(&D_rageShaderMaterial_Destruct), KeepMask(&D_rageShaderMaterial_Destruct) };
u32 __fastcall D_rageShaderMaterial_Destruct(void* self, void*) {
    Count(S_rageShaderMaterial_Destruct);
    return rage::rageShaderMaterial::Destruct(self, ShaderMaterialDeps());
}

u32 __fastcall D_rageShaderMaterial_DeletingDestructor(void* self, void*, u32 a0);
Site S_rageShaderMaterial_DeletingDestructor = { "rageShaderMaterial", "DeletingDestructor", 0x006504A0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0x04, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterial_DeletingDestructor), KeepMask(&D_rageShaderMaterial_DeletingDestructor) };
u32 __fastcall D_rageShaderMaterial_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_rageShaderMaterial_DeletingDestructor);
    return abi::Address(rage::rageShaderMaterial::DeletingDestructor(self, a0, ShaderMaterialDeps()));
}

u32 __fastcall D_rageShaderMaterial_Slot1(void* self, void*);
Site S_rageShaderMaterial_Slot1 = { "rageShaderMaterial", "Slot1", 0x00650490, 5, { 0xA1, 0x44, 0x87, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_rageShaderMaterial_Slot1), KeepMask(&D_rageShaderMaterial_Slot1) };
u32 __fastcall D_rageShaderMaterial_Slot1(void* self, void*) {
    if (Count(S_rageShaderMaterial_Slot1)) {
        return ShadowRead<u32>(S_rageShaderMaterial_Slot1, [&] { return rage::rageShaderMaterial::Slot1(ShaderMaterialDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_rageShaderMaterial_Slot1.trampoline)(self, nullptr); });
    }
    return rage::rageShaderMaterial::Slot1(ShaderMaterialDeps());
}

u32 __cdecl H_rageShaderMaterial_Reset(Frame& f);
Site S_rageShaderMaterial_Reset = { "rageShaderMaterial", "Reset", 0x00650EE0, 6, { 0x8B, 0x46, 0x10, 0x53, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_rageShaderMaterial_Reset), 0, true };
u32 __cdecl H_rageShaderMaterial_Reset(Frame& f) {
    Count(S_rageShaderMaterial_Reset);
    f.eax = static_cast<u32>(rage::rageShaderMaterial::Reset(Ptr(f.esi), ShaderMaterialDeps()));
    return 0;
}

u32 __fastcall D_parStream_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_parStream_ScalarDeletingDestructor = { "parStream", "ScalarDeletingDestructor", 0x005B5630, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStream_ScalarDeletingDestructor), KeepMask(&D_parStream_ScalarDeletingDestructor) };
u32 __fastcall D_parStream_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_parStream_ScalarDeletingDestructor);
    return abi::Address(rage::parStreamOutXml::ParentScalarDeletingDestructor(self, a0, ParStreamOutXmlDeps()));
}

u32 __cdecl D_parStreamOutXml_Create(u32 a0);
Site S_parStreamOutXml_Create = { "parStreamOutXml", "Create", 0x005ACDD0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_Create), KeepMask(&D_parStreamOutXml_Create) };
u32 __cdecl D_parStreamOutXml_Create(u32 a0) {
    Count(S_parStreamOutXml_Create);
    return abi::Address(rage::parStreamOutXml::Create(abi::Pointer(a0), ParStreamOutXmlDeps()));
}

u32 __cdecl H_parStreamOutXml_WriteHeader(Frame& f);
Site S_parStreamOutXml_WriteHeader = { "parStreamOutXml", "WriteHeader", 0x005B7E60, 6, { 0x80, 0x79, 0x24, 0x00, 0x74, 0x11 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteHeader), 0, true };
u32 __cdecl H_parStreamOutXml_WriteHeader(Frame& f) {
    Count(S_parStreamOutXml_WriteHeader);
    rage::parStreamOutXml::WriteHeader(Ptr(f.ecx), ParStreamOutXmlDeps());
    return 4;
}

void __fastcall D_parStreamOutXml_WriteComment(void* self, void*, u32 a0);
Site S_parStreamOutXml_WriteComment = { "parStreamOutXml", "WriteComment", 0x005B7E80, 7, { 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_WriteComment), KeepMask(&D_parStreamOutXml_WriteComment) };
void __fastcall D_parStreamOutXml_WriteComment(void* self, void*, u32 a0) {
    Count(S_parStreamOutXml_WriteComment);
    rage::parStreamOutXml::WriteComment(self, static_cast<const char*>(abi::Pointer(a0)), ParStreamOutXmlDeps());
}

void __fastcall D_parStreamOutXml_WriteData(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_parStreamOutXml_WriteData = { "parStreamOutXml", "WriteData", 0x005B82B0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_WriteData), KeepMask(&D_parStreamOutXml_WriteData) };
void __fastcall D_parStreamOutXml_WriteData(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_parStreamOutXml_WriteData);
    rage::parStreamOutXml::WriteData(self, abi::Pointer(a0), a1, a3, ParStreamOutXmlDeps());
}

void __fastcall D_parStreamOutXml_EndElement(void* self, void*, u32 a0);
Site S_parStreamOutXml_EndElement = { "parStreamOutXml", "EndElement", 0x005B81E0, 5, { 0x51, 0x56, 0x57, 0x8B, 0xF9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutXml_EndElement), KeepMask(&D_parStreamOutXml_EndElement) };
void __fastcall D_parStreamOutXml_EndElement(void* self, void*, u32 a0) {
    Count(S_parStreamOutXml_EndElement);
    rage::parStreamOutXml::EndElement(self, abi::Pointer(a0), ParStreamOutXmlDeps());
}

u32 __cdecl H_parStreamOutXml_Slot3(Frame& f);
Site S_parStreamOutXml_Slot3 = { "parStreamOutXml", "Slot3", 0x005B81D0, 6, { 0x8B, 0x44, 0x24, 0x04, 0x6A, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_Slot3), 0, true };
u32 __cdecl H_parStreamOutXml_Slot3(Frame& f) {
    Count(S_parStreamOutXml_Slot3);
    rage::parStreamOutXml::Slot3(Ptr(f.ecx), Ptr(f.args[0]), ParStreamOutXmlDeps());
    return 4;
}

u32 __cdecl H_parStreamOutXml_Slot4(Frame& f);
Site S_parStreamOutXml_Slot4 = { "parStreamOutXml", "Slot4", 0x005B8290, 5, { 0x8B, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_Slot4), 0, true };
u32 __cdecl H_parStreamOutXml_Slot4(Frame& f) {
    Count(S_parStreamOutXml_Slot4);
    rage::parStreamOutXml::Slot4(Ptr(f.ecx), Ptr(f.args[0]), ParStreamOutXmlDeps());
    return 4;
}

u32 __cdecl H_parStreamOutXml_BeginElement(Frame& f);
Site S_parStreamOutXml_BeginElement = { "parStreamOutXml", "BeginElement", 0x005B7EE0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_BeginElement), 0, true };
u32 __cdecl H_parStreamOutXml_BeginElement(Frame& f) {
    Count(S_parStreamOutXml_BeginElement);
    rage::parStreamOutXml::BeginElement(Ptr(f.args[0]), Ptr(f.args[1]), (f.args[2] & 0xFFu) != 0, ParStreamOutXmlDeps());
    return 12;
}

u32 __cdecl H_parStreamOutXml_EscapeChar(Frame& f);
Site S_parStreamOutXml_EscapeChar = { "parStreamOutXml", "EscapeChar", 0x005B74F0, 6, { 0x0F, 0xBE, 0xC8, 0x83, 0xC1, 0xDE }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_EscapeChar), 0, true };
u32 __cdecl H_parStreamOutXml_EscapeChar(Frame& f) {
    Count(S_parStreamOutXml_EscapeChar);
    rage::parStreamOutXml::EscapeChar(static_cast<char>(f.eax), Ptr(f.edx), (f.args[0] & 0xFFu) != 0, ParStreamOutXmlDeps());
    return 4;
}

u32 __cdecl H_parStreamOutXml_WriteString(Frame& f);
Site S_parStreamOutXml_WriteString = { "parStreamOutXml", "WriteString", 0x005B75F0, 5, { 0x83, 0x7C, 0x24, 0x08, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteString), 0, true };
u32 __cdecl H_parStreamOutXml_WriteString(Frame& f) {
    Count(S_parStreamOutXml_WriteString);
    rage::parStreamOutXml::WriteString(static_cast<std::int32_t>(f.eax), Ptr(f.args[0]), Ptr<const char>(f.args[1]), (f.args[2] & 0xFFu) != 0, ParStreamOutXmlDeps());
    return 12;
}

u32 __cdecl H_parStreamOutXml_WriteWideString(Frame& f);
Site S_parStreamOutXml_WriteWideString = { "parStreamOutXml", "WriteWideString", 0x005B7640, 5, { 0x83, 0xEC, 0x0C, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteWideString), 0, true };
u32 __cdecl H_parStreamOutXml_WriteWideString(Frame& f) {
    Count(S_parStreamOutXml_WriteWideString);
    rage::parStreamOutXml::WriteWideString(static_cast<std::int32_t>(f.eax), Ptr(f.esi), Ptr(f.args[0]), ParStreamOutXmlDeps());
    return 4;
}

u32 __cdecl H_parStreamOutXml_WriteFloats(Frame& f);
Site S_parStreamOutXml_WriteFloats = { "parStreamOutXml", "WriteFloats", 0x005B7760, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteFloats), 0, true };
u32 __cdecl H_parStreamOutXml_WriteFloats(Frame& f) {
    Count(S_parStreamOutXml_WriteFloats);
    rage::parStreamOutXml::WriteFloats(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteVector2s(Frame& f);
Site S_parStreamOutXml_WriteVector2s = { "parStreamOutXml", "WriteVector2s", 0x005B7840, 6, { 0x51, 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteVector2s), 0, true };
u32 __cdecl H_parStreamOutXml_WriteVector2s(Frame& f) {
    Count(S_parStreamOutXml_WriteVector2s);
    rage::parStreamOutXml::WriteVector2s(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteVector3s(Frame& f);
Site S_parStreamOutXml_WriteVector3s = { "parStreamOutXml", "WriteVector3s", 0x005B7930, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteVector3s), 0, true };
u32 __cdecl H_parStreamOutXml_WriteVector3s(Frame& f) {
    Count(S_parStreamOutXml_WriteVector3s);
    rage::parStreamOutXml::WriteVector3s(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteVector4s(Frame& f);
Site S_parStreamOutXml_WriteVector4s = { "parStreamOutXml", "WriteVector4s", 0x005B7A30, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteVector4s), 0, true };
u32 __cdecl H_parStreamOutXml_WriteVector4s(Frame& f) {
    Count(S_parStreamOutXml_WriteVector4s);
    rage::parStreamOutXml::WriteVector4s(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteInts(Frame& f);
Site S_parStreamOutXml_WriteInts = { "parStreamOutXml", "WriteInts", 0x005B87C0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteInts), 0, true };
u32 __cdecl H_parStreamOutXml_WriteInts(Frame& f) {
    Count(S_parStreamOutXml_WriteInts);
    rage::parStreamOutXml::WriteInts(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteChars(Frame& f);
Site S_parStreamOutXml_WriteChars = { "parStreamOutXml", "WriteChars", 0x005B88A0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteChars), 0, true };
u32 __cdecl H_parStreamOutXml_WriteChars(Frame& f) {
    Count(S_parStreamOutXml_WriteChars);
    rage::parStreamOutXml::WriteChars(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteShorts(Frame& f);
Site S_parStreamOutXml_WriteShorts = { "parStreamOutXml", "WriteShorts", 0x005B8980, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteShorts), 0, true };
u32 __cdecl H_parStreamOutXml_WriteShorts(Frame& f) {
    Count(S_parStreamOutXml_WriteShorts);
    rage::parStreamOutXml::WriteShorts(Ptr(f.eax), static_cast<std::int32_t>(f.args[0]), Ptr(f.args[1]), static_cast<std::int32_t>(f.args[2]), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_WriteBase64(Frame& f);
Site S_parStreamOutXml_WriteBase64 = { "parStreamOutXml", "WriteBase64", 0x005B7B40, 5, { 0x51, 0x53, 0x55, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_WriteBase64), 0, true };
u32 __cdecl H_parStreamOutXml_WriteBase64(Frame& f) {
    Count(S_parStreamOutXml_WriteBase64);
    rage::parStreamOutXml::WriteBase64(Ptr(f.esi), Ptr(f.args[0]), static_cast<std::int32_t>(f.args[1]), ParStreamOutXmlDeps());
    return 8;
}

u32 __cdecl H_parStreamOutXml_FlushBase64(Frame& f);
Site S_parStreamOutXml_FlushBase64 = { "parStreamOutXml", "FlushBase64", 0x005B7D40, 7, { 0x51, 0x8B, 0x46, 0x18, 0x83, 0xE8, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_FlushBase64), 0, true };
u32 __cdecl H_parStreamOutXml_FlushBase64(Frame& f) {
    Count(S_parStreamOutXml_FlushBase64);
    rage::parStreamOutXml::FlushBase64(Ptr(f.esi), ParStreamOutXmlDeps());
    return 0;
}

u32 __cdecl H_parStreamOutXml_Indent(Frame& f);
Site S_parStreamOutXml_Indent = { "parStreamOutXml", "Indent", 0x005B7EA0, 5, { 0x51, 0x85, 0xC0, 0x7E, 0x37 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_parStreamOutXml_Indent), 0, true };
u32 __cdecl H_parStreamOutXml_Indent(Frame& f) {
    Count(S_parStreamOutXml_Indent);
    rage::parStreamOutXml::Indent(Ptr(f.esi), static_cast<std::int32_t>(f.eax), ParStreamOutXmlDeps());
    return 0;
}

u32 __fastcall D_CReplayWidget_ConstructWidget(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
Site S_CReplayWidget_ConstructWidget = { "CReplayWidget", "ConstructWidget", 0x00CD77E0, 6, { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayWidget_ConstructWidget), KeepMask(&D_CReplayWidget_ConstructWidget) };
u32 __fastcall D_CReplayWidget_ConstructWidget(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    Count(S_CReplayWidget_ConstructWidget);
    return abi::Address(game::CReplayButton::ConstructWidget(self, a0, a1, a2, a3, a4, ReplayButtonDeps()));
}

u32 __fastcall D_CReplayButton_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
Site S_CReplayButton_Construct = { "CReplayButton", "Construct", 0x00C3A6E0, 5, { 0x8B, 0x44, 0x24, 0x20, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Construct), KeepMask(&D_CReplayButton_Construct) };
u32 __fastcall D_CReplayButton_Construct(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    Count(S_CReplayButton_Construct);
    return abi::Address(game::CReplayButton::Construct(self, abi::Pointer(a0), abi::Pointer(a1), abi::Pointer(a2), abi::Pointer(a3), a4, a5, a6, a7, ReplayButtonDeps()));
}

void __fastcall D_CReplayButton_Destruct(void* self, void*);
Site S_CReplayButton_Destruct = { "CReplayButton", "Destruct", 0x00C3A7F0, 7, { 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7E, 0x1C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Destruct), KeepMask(&D_CReplayButton_Destruct) };
void __fastcall D_CReplayButton_Destruct(void* self, void*) {
    Count(S_CReplayButton_Destruct);
    game::CReplayButton::Destruct(self, ReplayButtonDeps());
}

u32 __fastcall D_CReplayButton_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CReplayButton_ScalarDeletingDestructor = { "CReplayButton", "ScalarDeletingDestructor", 0x00C3AA10, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0xFD, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_ScalarDeletingDestructor), KeepMask(&D_CReplayButton_ScalarDeletingDestructor) };
u32 __fastcall D_CReplayButton_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CReplayButton_ScalarDeletingDestructor);
    return abi::Address(game::CReplayButton::ScalarDeletingDestructor(self, a0, ReplayButtonDeps()));
}

void __fastcall D_CReplayButton_UpdateField48(void* self, void*);
Site S_CReplayButton_UpdateField48 = { "CReplayButton", "UpdateField48", 0x00C3A560, 6, { 0x8B, 0x41, 0x44, 0x83, 0xC0, 0xFC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_UpdateField48), KeepMask(&D_CReplayButton_UpdateField48) };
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
    reinterpret_cast<void*>(&D_CReplayButton_SetTexture), KeepMask(&D_CReplayButton_SetTexture) };
void __fastcall D_CReplayButton_SetTexture(void* self, void*, u32 a0) {
    Count(S_CReplayButton_SetTexture);
    game::CReplayButton::SetTexture(self, abi::Pointer(a0), ReplayButtonDeps());
}

void __fastcall D_CReplayButton_Slot1(void* self, void*);
Site S_CReplayButton_Slot1 = { "CReplayButton", "Slot1", 0x00C3A5E0, 7, { 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x21, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Slot1), KeepMask(&D_CReplayButton_Slot1) };
void __fastcall D_CReplayButton_Slot1(void* self, void*) {
    Count(S_CReplayButton_Slot1);
    game::CReplayButton::Slot1(self, ReplayButtonDeps());
}

void __fastcall D_CReplayButton_Slot2(void* self, void*);
Site S_CReplayButton_Slot2 = { "CReplayButton", "Slot2", 0x00C3A850, 11, { 0x83, 0xEC, 0x1C, 0xF3, 0x0F, 0x10, 0x05, 0x30, 0xE0, 0xEB, 0x00 }, -1, 7, false, nullptr,
    reinterpret_cast<void*>(&D_CReplayButton_Slot2), KeepMask(&D_CReplayButton_Slot2) };
void __fastcall D_CReplayButton_Slot2(void* self, void*) {
    Count(S_CReplayButton_Slot2);
    game::CReplayButton::Slot2(self, ReplayButtonDeps());
}

u32 __cdecl H_ptxDomainVortex_Construct(Frame& f);
Site S_ptxDomainVortex_Construct = { "ptxDomainVortex", "Construct", 0x00558CC0, 5, { 0x56, 0x6A, 0x03, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxDomainVortex_Construct), 0, true };
u32 __cdecl H_ptxDomainVortex_Construct(Frame& f) {
    Count(S_ptxDomainVortex_Construct);
    f.eax = U32(rage::ptxDomainVortex::Construct(Ptr(f.ecx), f.eax, DomainChildDeps()));
    return 0;
}

u32 __fastcall D_ptxDomainVortex_Slot4(void* self, void*, u32 a0, u32 a1);
Site S_ptxDomainVortex_Slot4 = { "ptxDomainVortex", "Slot4", 0x005591D0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainVortex_Slot4), KeepMask(&D_ptxDomainVortex_Slot4) };
u32 __fastcall D_ptxDomainVortex_Slot4(void* self, void*, u32 a0, u32 a1) {
    Count(S_ptxDomainVortex_Slot4);
    return abi::Address(rage::ptxDomainVortex::Slot4(self, static_cast<float*>(abi::Pointer(a0)), static_cast<const float*>(abi::Pointer(a1)), DomainChildDeps()));
}

u32 __cdecl H_ptxDomainVortex_Slot5(Frame& f);
Site S_ptxDomainVortex_Slot5 = { "ptxDomainVortex", "Slot5", 0x00558D90, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxDomainVortex_Slot5), 0, true };
u32 __cdecl H_ptxDomainVortex_Slot5(Frame& f) {
    Count(S_ptxDomainVortex_Slot5);
    f.eax = static_cast<u32>(rage::ptxDomainVortex::Slot5(Ptr(f.ecx), AsFloat(f.args[0]), Ptr(f.args[1]), DomainChildDeps()));
    return 8;
}

u32 __fastcall D_ptxDomainVortex_Slot6(void* self, void*);
Site S_ptxDomainVortex_Slot6 = { "ptxDomainVortex", "Slot6", 0x005574E0, 5, { 0xA1, 0x8C, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainVortex_Slot6), KeepMask(&D_ptxDomainVortex_Slot6) };
u32 __fastcall D_ptxDomainVortex_Slot6(void* self, void*) {
    if (Count(S_ptxDomainVortex_Slot6)) {
        return ShadowRead<u32>(S_ptxDomainVortex_Slot6, [&] { return rage::ptxDomainVortex::Slot6(DomainChildDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxDomainVortex_Slot6.trampoline)(self, nullptr); });
    }
    return rage::ptxDomainVortex::Slot6(DomainChildDeps());
}

u32 __cdecl H_ptxDomainSphere_Construct(Frame& f);
Site S_ptxDomainSphere_Construct = { "ptxDomainSphere", "Construct", 0x005592B0, 5, { 0x56, 0x6A, 0x01, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxDomainSphere_Construct), 0, true };
u32 __cdecl H_ptxDomainSphere_Construct(Frame& f) {
    Count(S_ptxDomainSphere_Construct);
    f.eax = U32(rage::ptxDomainSphere::Construct(Ptr(f.ecx), f.eax, DomainChildDeps()));
    return 0;
}

u32 __fastcall D_ptxDomainSphere_Slot4(void* self, void*, u32 a0, u32 a1);
Site S_ptxDomainSphere_Slot4 = { "ptxDomainSphere", "Slot4", 0x00559720, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainSphere_Slot4), KeepMask(&D_ptxDomainSphere_Slot4) };
u32 __fastcall D_ptxDomainSphere_Slot4(void* self, void*, u32 a0, u32 a1) {
    Count(S_ptxDomainSphere_Slot4);
    return abi::Address(rage::ptxDomainSphere::Slot4(self, static_cast<float*>(abi::Pointer(a0)), static_cast<const float*>(abi::Pointer(a1)), DomainChildDeps()));
}

u32 __cdecl H_ptxDomainSphere_Slot5(Frame& f);
Site S_ptxDomainSphere_Slot5 = { "ptxDomainSphere", "Slot5", 0x00559380, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ptxDomainSphere_Slot5), 0, true };
u32 __cdecl H_ptxDomainSphere_Slot5(Frame& f) {
    Count(S_ptxDomainSphere_Slot5);
    f.eax = static_cast<u32>(rage::ptxDomainSphere::Slot5(Ptr(f.ecx), AsFloat(f.args[0]), Ptr(f.args[1]), DomainChildDeps()));
    return 8;
}

u32 __fastcall D_ptxDomainSphere_Slot6(void* self, void*);
Site S_ptxDomainSphere_Slot6 = { "ptxDomainSphere", "Slot6", 0x00557560, 5, { 0xA1, 0x90, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ptxDomainSphere_Slot6), KeepMask(&D_ptxDomainSphere_Slot6) };
u32 __fastcall D_ptxDomainSphere_Slot6(void* self, void*) {
    if (Count(S_ptxDomainSphere_Slot6)) {
        return ShadowRead<u32>(S_ptxDomainSphere_Slot6, [&] { return rage::ptxDomainSphere::Slot6(DomainChildDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ptxDomainSphere_Slot6.trampoline)(self, nullptr); });
    }
    return rage::ptxDomainSphere::Slot6(DomainChildDeps());
}

u32 __cdecl H_crCreatureComponentBlendShapes_DefaultConstruct(Frame& f);
Site S_crCreatureComponentBlendShapes_DefaultConstruct = { "crCreatureComponentBlendShapes", "DefaultConstruct", 0x0059AB10, 7, { 0x53, 0x55, 0x33, 0xED, 0x89, 0x6E, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_DefaultConstruct), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_DefaultConstruct(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_DefaultConstruct);
    rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::DefaultConstruct(Ptr(f.esi), BlendShapesDeps());
    f.eax = f.esi;  // la original deja this en EAX
    return 0;
}

u32 __fastcall D_crCreatureComponentBlendShapes_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crCreatureComponentBlendShapes_ScalarDeletingDestructor = { "crCreatureComponentBlendShapes", "ScalarDeletingDestructor", 0x0059ABC0, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x1C, 0x95, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_ScalarDeletingDestructor), KeepMask(&D_crCreatureComponentBlendShapes_ScalarDeletingDestructor) };
u32 __fastcall D_crCreatureComponentBlendShapes_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crCreatureComponentBlendShapes_ScalarDeletingDestructor);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::ScalarDeletingDestructor(self, a0, BlendShapesDeps()));
}

u32 __cdecl H_crCreatureComponentBlendShapes_Construct(Frame& f);
Site S_crCreatureComponentBlendShapes_Construct = { "crCreatureComponentBlendShapes", "Construct", 0x0059AC20, 5, { 0x53, 0x55, 0x33, 0xED, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Construct), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Construct(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Construct);
    f.eax = U32(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Construct(Ptr(f.ecx), f.args[0], f.args[1], Ptr(f.args[2]), BlendShapesDeps()));
    return 12;
}

u32 __cdecl H_crCreatureComponentBlendShapes_ResourceConstruct(Frame& f);
Site S_crCreatureComponentBlendShapes_ResourceConstruct = { "crCreatureComponentBlendShapes", "ResourceConstruct", 0x0059ACF0, 5, { 0x53, 0x56, 0x57, 0x8B, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_ResourceConstruct), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_ResourceConstruct(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_ResourceConstruct);
    f.eax = U32(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::ResourceConstruct(Ptr(f.eax), Ptr(f.args[0]), BlendShapesDeps()));
    return 4;
}

u32 __cdecl D_crCreatureComponentBlendShapes_Create();
Site S_crCreatureComponentBlendShapes_Create = { "crCreatureComponentBlendShapes", "Create", 0x0059ADA0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Create), KeepMask(&D_crCreatureComponentBlendShapes_Create) };
u32 __cdecl D_crCreatureComponentBlendShapes_Create() {
    Count(S_crCreatureComponentBlendShapes_Create);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Create(BlendShapesDeps()));
}

u32 __cdecl D_crCreatureComponentBlendShapes_PlacementConstruct(u32 a0, u32 a1);
Site S_crCreatureComponentBlendShapes_PlacementConstruct = { "crCreatureComponentBlendShapes", "PlacementConstruct", 0x0059ADD0, 6, { 0x8B, 0x44, 0x24, 0x08, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_PlacementConstruct), KeepMask(&D_crCreatureComponentBlendShapes_PlacementConstruct) };
u32 __cdecl D_crCreatureComponentBlendShapes_PlacementConstruct(u32 a0, u32 a1) {
    Count(S_crCreatureComponentBlendShapes_PlacementConstruct);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::PlacementConstruct(abi::Pointer(a0), abi::Pointer(a1), BlendShapesDeps()));
}

u32 __fastcall D_crCreatureComponentBlendShapes_Clone(void* self, void*);
Site S_crCreatureComponentBlendShapes_Clone = { "crCreatureComponentBlendShapes", "Clone", 0x0059ADF0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Clone), KeepMask(&D_crCreatureComponentBlendShapes_Clone) };
u32 __fastcall D_crCreatureComponentBlendShapes_Clone(void* self, void*) {
    Count(S_crCreatureComponentBlendShapes_Clone);
    return abi::Address(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Clone(self, BlendShapesDeps()));
}

u32 __cdecl H_crCreatureComponentBlendShapes_CopyConstruct(Frame& f);
Site S_crCreatureComponentBlendShapes_CopyConstruct = { "crCreatureComponentBlendShapes", "CopyConstruct", 0x0059AE20, 6, { 0xC7, 0x06, 0xEC, 0x94, 0xEB, 0x00 }, -1, 2, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_CopyConstruct), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_CopyConstruct(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_CopyConstruct);
    f.eax = U32(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::CopyConstruct(Ptr(f.esi), Ptr(f.args[0]), BlendShapesDeps()));
    return 4;
}

u32 __fastcall D_crCreatureComponentBlendShapes_Slot10(void* self, void*);
Site S_crCreatureComponentBlendShapes_Slot10 = { "crCreatureComponentBlendShapes", "Slot10", 0x0059AEC0, 5, { 0xB8, 0xAC, 0x9F, 0x08, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Slot10), KeepMask(&D_crCreatureComponentBlendShapes_Slot10) };
u32 __fastcall D_crCreatureComponentBlendShapes_Slot10(void* self, void*) {
    if (Count(S_crCreatureComponentBlendShapes_Slot10)) {
        return ShadowRead<u32>(S_crCreatureComponentBlendShapes_Slot10, [&] { return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot10(BlendShapesDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_crCreatureComponentBlendShapes_Slot10.trampoline)(self, nullptr); });
    }
    return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot10(BlendShapesDeps());
}

u32 __cdecl H_crCreatureComponentBlendShapes_Initialize(Frame& f);
Site S_crCreatureComponentBlendShapes_Initialize = { "crCreatureComponentBlendShapes", "Initialize", 0x0059AED0, 5, { 0x8B, 0x06, 0x8B, 0x50, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Initialize), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Initialize(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Initialize);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Initialize(Ptr(f.esi), f.ecx, f.args[0], Ptr(f.args[1]), BlendShapesDeps()));
    return 8;
}

u32 __fastcall D_crCreatureComponentBlendShapes_Release(void* self, void*);
Site S_crCreatureComponentBlendShapes_Release = { "crCreatureComponentBlendShapes", "Release", 0x0059B030, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Release), KeepMask(&D_crCreatureComponentBlendShapes_Release) };
u32 __fastcall D_crCreatureComponentBlendShapes_Release(void* self, void*) {
    Count(S_crCreatureComponentBlendShapes_Release);
    return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Release(self, BlendShapesDeps());
}

u32 __cdecl H_crCreatureComponentBlendShapes_Slot3(Frame& f);
Site S_crCreatureComponentBlendShapes_Slot3 = { "crCreatureComponentBlendShapes", "Slot3", 0x0059B080, 5, { 0x83, 0xEC, 0x28, 0x53, 0x55 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Slot3), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Slot3(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Slot3);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot3(Ptr(f.ecx), BlendShapesDeps()));
    return 4;
}

u32 __cdecl H_crCreatureComponentBlendShapes_Slot4(Frame& f);
Site S_crCreatureComponentBlendShapes_Slot4 = { "crCreatureComponentBlendShapes", "Slot4", 0x0059B3A0, 6, { 0x53, 0x57, 0x8B, 0xF9, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Slot4), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Slot4(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Slot4);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot4(Ptr(f.ecx), Ptr(f.args[0]), BlendShapesDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentBlendShapes_Slot5(Frame& f);
Site S_crCreatureComponentBlendShapes_Slot5 = { "crCreatureComponentBlendShapes", "Slot5", 0x0059B3F0, 6, { 0x53, 0x57, 0x8B, 0xF9, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Slot5), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Slot5(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Slot5);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot5(Ptr(f.ecx), Ptr(f.args[0]), BlendShapesDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentBlendShapes_Slot6(Frame& f);
Site S_crCreatureComponentBlendShapes_Slot6 = { "crCreatureComponentBlendShapes", "Slot6", 0x0059B440, 6, { 0x83, 0xEC, 0x08, 0x53, 0x33, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Slot6), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Slot6(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Slot6);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot6(Ptr(f.ecx), Ptr(f.args[0]), BlendShapesDeps()));
    return 8;
}

u32 __cdecl H_crCreatureComponentBlendShapes_Slot7(Frame& f);
Site S_crCreatureComponentBlendShapes_Slot7 = { "crCreatureComponentBlendShapes", "Slot7", 0x0059B4D0, 6, { 0x55, 0x56, 0x8B, 0xF1, 0x33, 0xED }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_Slot7), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_Slot7(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_Slot7);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot7(Ptr(f.ecx), Ptr(f.args[0]), BlendShapesDeps()));
    return 8;
}

u32 __fastcall D_crCreatureComponentBlendShapes_Slot8(void* self, void*);
Site S_crCreatureComponentBlendShapes_Slot8 = { "crCreatureComponentBlendShapes", "Slot8", 0x0059B520, 6, { 0x33, 0xC0, 0x66, 0x39, 0x41, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crCreatureComponentBlendShapes_Slot8), KeepMask(&D_crCreatureComponentBlendShapes_Slot8) };
u32 __fastcall D_crCreatureComponentBlendShapes_Slot8(void* self, void*) {
    Count(S_crCreatureComponentBlendShapes_Slot8);
    return rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::Slot8(self);
}

u32 __cdecl H_crCreatureComponentBlendShapes_AllocateEntries(Frame& f);
Site S_crCreatureComponentBlendShapes_AllocateEntries = { "crCreatureComponentBlendShapes", "AllocateEntries", 0x0059B550, 9, { 0x56, 0x8B, 0xF0, 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_AllocateEntries), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_AllocateEntries(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_AllocateEntries);
    f.eax = U32(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::AllocateEntries(f.eax, BlendShapesDeps()));
    return 0;
}

u32 __cdecl H_crCreatureComponentBlendShapes_CopyEntries(Frame& f);
Site S_crCreatureComponentBlendShapes_CopyEntries = { "crCreatureComponentBlendShapes", "CopyEntries", 0x0059B5B0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponentBlendShapes_CopyEntries), 0, true };
u32 __cdecl H_crCreatureComponentBlendShapes_CopyEntries(Frame& f) {
    Count(S_crCreatureComponentBlendShapes_CopyEntries);
    f.eax = static_cast<u32>(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::CopyEntries(Ptr(f.edi), Ptr(f.args[0]), BlendShapesDeps()));
    return 4;
}

u32 __cdecl H_crCreatureComponent_BaseResourceConstruct(Frame& f);
Site S_crCreatureComponent_BaseResourceConstruct = { "crCreatureComponent", "BaseResourceConstruct", 0x0059B970, 6, { 0xC7, 0x07, 0xEC, 0x94, 0xEB, 0x00 }, -1, 2, false, nullptr,
    reinterpret_cast<void*>(&H_crCreatureComponent_BaseResourceConstruct), 0, true };
u32 __cdecl H_crCreatureComponent_BaseResourceConstruct(Frame& f) {
    Count(S_crCreatureComponent_BaseResourceConstruct);
    f.eax = U32(rage::crCreatureComponentBlendShapesTypes::crCreatureComponentBlendShapes::BaseResourceConstruct(Ptr(f.edi), BlendShapesDeps()));
    return 0;
}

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
