// Detours de phSleep, phRopeContact, parStreamOutRbf y parStreamInXml. Cada uno tiene la ABI
// nativa de la original.
#include "Replacements.h"
#include "ReplacementsBatch7.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::phSleepDependencies& SleepDeps() {
    static const rage::phSleepDependencies deps = MakephSleepDependencies();
    return deps;
}
const rage::phRopeContactDependencies& RopeDeps() {
    static const rage::phRopeContactDependencies deps = MakephRopeContactDependencies();
    return deps;
}
const rage::parStreamOutRbfDependencies& RbfDeps() {
    static const rage::parStreamOutRbfDependencies deps = MakeparStreamOutRbfDependencies();
    return deps;
}
const rage::parStreamInXmlDependencies& InXmlDeps() {
    static const rage::parStreamInXmlDependencies deps = MakeparStreamInXmlDependencies();
    return deps;
}

u32 __fastcall D_phSleep_DeletingDestructor(void* self, void*, u32 a0);
Site S_phSleep_DeletingDestructor = { "phSleep", "DeletingDestructor", 0x00697E40, 5, { 0x53, 0x8A, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phSleep_DeletingDestructor) };
u32 __fastcall D_phSleep_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_phSleep_DeletingDestructor);
    return abi::Address(rage::phSleep::DeletingDestructor(self, a0, SleepDeps()));
}

void __fastcall D_phSleep_Destructor(void* self, void*);
Site S_phSleep_Destructor = { "phSleep", "Destructor", 0x006975C0, 6, { 0xC7, 0x01, 0xE0, 0xBC, 0xEB, 0x00 }, -1, 2, true, nullptr,
    reinterpret_cast<void*>(&D_phSleep_Destructor) };
void __fastcall D_phSleep_Destructor(void* self, void*) {
    if (Count(S_phSleep_Destructor)) {
        ShadowWrite<0x4>(S_phSleep_Destructor, self, [](void* copy) { rage::phSleep::Destructor(copy, SleepDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_phSleep_Destructor.trampoline)(self, nullptr); });
        return;
    }
    rage::phSleep::Destructor(self, SleepDeps());
}

void __fastcall D_phSleep_DefaultConstructor(void* self, void*);
Site S_phSleep_DefaultConstructor = { "phSleep", "DefaultConstructor", 0x00697EB0, 6, { 0xC7, 0x01, 0xE0, 0xBC, 0xEB, 0x00 }, -1, 2, true, nullptr,
    reinterpret_cast<void*>(&D_phSleep_DefaultConstructor) };
void __fastcall D_phSleep_DefaultConstructor(void* self, void*) {
    if (Count(S_phSleep_DefaultConstructor)) {
        ShadowWrite<0x20>(S_phSleep_DefaultConstructor, self, [](void* copy) { rage::phSleep::DefaultConstructor(copy, SleepDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_phSleep_DefaultConstructor.trampoline)(self, nullptr); });
        return;
    }
    rage::phSleep::DefaultConstructor(self, SleepDeps());
}

u32 __fastcall D_phSleep_Constructor(void* self, void*, u32 a0);
Site S_phSleep_Constructor = { "phSleep", "Constructor", 0x0069AD80, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phSleep_Constructor) };
u32 __fastcall D_phSleep_Constructor(void* self, void*, u32 a0) {
    Count(S_phSleep_Constructor);
    return abi::Address(rage::phSleep::Constructor(self, a0, SleepDeps()));
}

void __fastcall D_phSleep_Slot1(void* self, void*);
Site S_phSleep_Slot1 = { "phSleep", "Slot1", 0x0069AE90, 7, { 0xC7, 0x41, 0x18, 0x01, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_phSleep_Slot1) };
void __fastcall D_phSleep_Slot1(void* self, void*) {
    if (Count(S_phSleep_Slot1)) {
        ShadowWrite<0x1C>(S_phSleep_Slot1, self, [](void* copy) { rage::phSleep::Slot1(copy); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_phSleep_Slot1.trampoline)(self, nullptr); });
        return;
    }
    rage::phSleep::Slot1(self);
}

Site S_phSleep_Slot2 = { "phSleep", "Slot2", 0x0069B1F0, 7, { 0xD9, 0x44, 0x24, 0x08, 0x83, 0xEC, 0x0C }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

u32 __fastcall D_phRopeContact_DeletingDestructor(void* self, void*, u32 a0);
Site S_phRopeContact_DeletingDestructor = { "phRopeContact", "DeletingDestructor", 0x0070BB60, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_DeletingDestructor) };
u32 __fastcall D_phRopeContact_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_phRopeContact_DeletingDestructor);
    return abi::Address(rage::phRopeContact::DeletingDestructor(self, a0, RopeDeps()));
}

u32 __fastcall D_phRopeContact_Reset(void* self, void*);
Site S_phRopeContact_Reset = { "phRopeContact", "Reset", 0x0070D5A0, 10, { 0xC7, 0x81, 0x40, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_Reset) };
u32 __fastcall D_phRopeContact_Reset(void* self, void*) {
    Count(S_phRopeContact_Reset);
    return rage::phRopeContact::Reset(self);
}

u32 __fastcall D_phRopeContact_GetIndex(void* self, void*, u32 a0);
Site S_phRopeContact_GetIndex = { "phRopeContact", "GetIndex", 0x0070D5C0, 7, { 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x02 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetIndex) };
u32 __fastcall D_phRopeContact_GetIndex(void* self, void*, u32 a0) {
    Count(S_phRopeContact_GetIndex);
    return rage::phRopeContact::GetIndex(self, static_cast<std::int32_t>(a0));
}

u32 __fastcall D_phRopeContact_GetVector60(void* self, void*, u32 a0);
Site S_phRopeContact_GetVector60 = { "phRopeContact", "GetVector60", 0x0070D5F0, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetVector60) };
u32 __fastcall D_phRopeContact_GetVector60(void* self, void*, u32 a0) {
    Count(S_phRopeContact_GetVector60);
    return rage::phRopeContact::GetVector60(self, static_cast<std::int32_t>(a0));
}

u32 __fastcall D_phRopeContact_GetVector40(void* self, void*, u32 a0);
Site S_phRopeContact_GetVector40 = { "phRopeContact", "GetVector40", 0x0070D620, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetVector40) };
u32 __fastcall D_phRopeContact_GetVector40(void* self, void*, u32 a0) {
    Count(S_phRopeContact_GetVector40);
    return rage::phRopeContact::GetVector40(self, static_cast<std::int32_t>(a0));
}

u32 __fastcall D_phRopeContact_FindObject(void* self, void*, u32 a0, u32 a1);
Site S_phRopeContact_FindObject = { "phRopeContact", "FindObject", 0x0070D650, 7, { 0x8B, 0x54, 0x24, 0x08, 0x83, 0xFA, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_FindObject) };
u32 __fastcall D_phRopeContact_FindObject(void* self, void*, u32 a0, u32 a1) {
    Count(S_phRopeContact_FindObject);
    return static_cast<u32>(rage::phRopeContact::FindObject(self, a0, static_cast<std::int32_t>(a1)));
}

void __fastcall D_phRopeContact_ApplyForce(void* self, void*);
Site S_phRopeContact_ApplyForce = { "phRopeContact", "ApplyForce", 0x0070D6F0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_ApplyForce) };
void __fastcall D_phRopeContact_ApplyForce(void* self, void*) {
    Count(S_phRopeContact_ApplyForce);
    rage::phRopeContact::ApplyForce(self, RopeDeps());
}

void __fastcall D_phRopeContact_ApplyForceWith(void* self, void*, u32 a0, u32 a1);
Site S_phRopeContact_ApplyForceWith = { "phRopeContact", "ApplyForceWith", 0x0070D8A0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_ApplyForceWith) };
void __fastcall D_phRopeContact_ApplyForceWith(void* self, void*, u32 a0, u32 a1) {
    Count(S_phRopeContact_ApplyForceWith);
    rage::phRopeContact::ApplyForceWith(self, a0, static_cast<float*>(abi::Pointer(a1)), RopeDeps());
}

float __fastcall D_phRopeContact_SumVelocity6955F0(void* self, void*, float a0);
Site S_phRopeContact_SumVelocity6955F0 = { "phRopeContact", "SumVelocity6955F0", 0x0070DB60, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_SumVelocity6955F0) };
float __fastcall D_phRopeContact_SumVelocity6955F0(void* self, void*, float a0) {
    Count(S_phRopeContact_SumVelocity6955F0);
    return rage::phRopeContact::SumVelocity6955F0(self, a0);
}

float __fastcall D_phRopeContact_SumVelocity6956B0(void* self, void*, float a0);
Site S_phRopeContact_SumVelocity6956B0 = { "phRopeContact", "SumVelocity6956B0", 0x0070DC20, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_SumVelocity6956B0) };
float __fastcall D_phRopeContact_SumVelocity6956B0(void* self, void*, float a0) {
    Count(S_phRopeContact_SumVelocity6956B0);
    return rage::phRopeContact::SumVelocity6956B0(self, a0);
}

u32 __fastcall D_phRopeContact_GetCount(void* self, void*);
Site S_phRopeContact_GetCount = { "phRopeContact", "GetCount", 0x0070DD40, 6, { 0x8B, 0x81, 0x40, 0x09, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetCount) };
u32 __fastcall D_phRopeContact_GetCount(void* self, void*) {
    if (Count(S_phRopeContact_GetCount)) {
        return ShadowRead<u32>(S_phRopeContact_GetCount, [&] { return static_cast<u32>(rage::phRopeContact::GetCount(self)); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_phRopeContact_GetCount.trampoline)(self, nullptr); });
    }
    return static_cast<u32>(rage::phRopeContact::GetCount(self));
}

u32 __fastcall D_phRopeContact_GetEndObject(void* self, void*, u32 a0);
Site S_phRopeContact_GetEndObject = { "phRopeContact", "GetEndObject", 0x0070DD50, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetEndObject) };
u32 __fastcall D_phRopeContact_GetEndObject(void* self, void*, u32 a0) {
    Count(S_phRopeContact_GetEndObject);
    return rage::phRopeContact::GetEndObject(self, static_cast<std::int32_t>(a0));
}

void __fastcall D_phRopeContact_GetEnd(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
Site S_phRopeContact_GetEnd = { "phRopeContact", "GetEnd", 0x0070DD80, 7, { 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x02 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetEnd) };
void __fastcall D_phRopeContact_GetEnd(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    Count(S_phRopeContact_GetEnd);
    rage::phRopeContact::GetEnd(self, static_cast<std::int32_t>(a0), static_cast<u32*>(abi::Pointer(a1)), static_cast<u32*>(abi::Pointer(a2)), static_cast<u32*>(abi::Pointer(a3)), static_cast<float*>(abi::Pointer(a4)));
}

float __fastcall D_phRopeContact_GetScale(void* self, void*, u32 a0);
Site S_phRopeContact_GetScale = { "phRopeContact", "GetScale", 0x0070DDF0, 7, { 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x02 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_GetScale) };
float __fastcall D_phRopeContact_GetScale(void* self, void*, u32 a0) {
    Count(S_phRopeContact_GetScale);
    return rage::phRopeContact::GetScale(self, static_cast<std::int32_t>(a0));
}

Site S_phRopeContact_ParentReset = { "phRopeContact", "ParentReset", 0x00694780, 10, { 0x0F, 0x57, 0xC0, 0x80, 0x88, 0xA5, 0x00, 0x00, 0x00, 0x03 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

void __fastcall D_phRopeContact_ParentGetEnd(u32 ecx, u32 edx, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_phRopeContact_ParentGetEnd = { "phRopeContact", "ParentGetEnd", 0x00695770, 5, { 0x83, 0x7C, 0x24, 0x08, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_ParentGetEnd) };
void __fastcall D_phRopeContact_ParentGetEnd(u32 ecx, u32 edx, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_phRopeContact_ParentGetEnd);
    rage::phRopeContact::ParentGetEnd(abi::Pointer(a0), static_cast<std::int32_t>(a1), static_cast<u32*>(abi::Pointer(a2)), static_cast<u32*>(abi::Pointer(a3)), static_cast<u32*>(abi::Pointer(edx)), static_cast<float*>(abi::Pointer(ecx)));
}

void __fastcall D_phRopeContact_ParentApply(u32 ecx, u32 edx, u32 a0, u32 a1, u32 a2);
Site S_phRopeContact_ParentApply = { "phRopeContact", "ParentApply", 0x00695080, 10, { 0x8B, 0x44, 0x24, 0x04, 0x8A, 0x80, 0xA4, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_phRopeContact_ParentApply) };
void __fastcall D_phRopeContact_ParentApply(u32 ecx, u32 edx, u32 a0, u32 a1, u32 a2) {
    Count(S_phRopeContact_ParentApply);
    rage::phRopeContact::ParentApply(abi::Pointer(a0), abi::Pointer(ecx), static_cast<float*>(abi::Pointer(edx)), static_cast<float*>(abi::Pointer(a1)), a2);
}

Site S_phRopeContact_ParentApplyWith = { "phRopeContact", "ParentApplyWith", 0x006950D0, 8, { 0x85, 0xC9, 0x74, 0x2C, 0x8B, 0x54, 0x24, 0x04 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_phRopeContact_ParentVelocity6954C0 = { "phRopeContact", "ParentVelocity6954C0", 0x006954C0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_phRopeContact_ParentVelocity695570 = { "phRopeContact", "ParentVelocity695570", 0x00695570, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_phRopeContact_ParentNormalVelocity6955F0 = { "phRopeContact", "ParentNormalVelocity6955F0", 0x006955F0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, "la original devuelve el resultado en XMM0",
    nullptr };

Site S_phRopeContact_ParentNormalVelocity6956B0 = { "phRopeContact", "ParentNormalVelocity6956B0", 0x006956B0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, "la original devuelve el resultado en XMM0",
    nullptr };

u32 __cdecl D_parStreamOutRbf_Create(u32 a0);
Site S_parStreamOutRbf_Create = { "parStreamOutRbf", "Create", 0x005ADDB0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_Create) };
u32 __cdecl D_parStreamOutRbf_Create(u32 a0) {
    Count(S_parStreamOutRbf_Create);
    return abi::Address(rage::parStreamOutRbf::Create(abi::Pointer(a0), RbfDeps()));
}

u32 __fastcall D_parStreamOutRbf_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_parStreamOutRbf_ScalarDeletingDestructor = { "parStreamOutRbf", "ScalarDeletingDestructor", 0x005CF1A0, 6, { 0x56, 0x8B, 0xF1, 0x8D, 0x46, 0x1C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_ScalarDeletingDestructor) };
u32 __fastcall D_parStreamOutRbf_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_parStreamOutRbf_ScalarDeletingDestructor);
    return abi::Address(rage::parStreamOutRbf::ScalarDeletingDestructor(self, a0, RbfDeps()));
}

void __fastcall D_parStreamOutRbf_WriteHeader(void* self, void*, u32 a0);
Site S_parStreamOutRbf_WriteHeader = { "parStreamOutRbf", "WriteHeader", 0x005CF1E0, 5, { 0x8B, 0x49, 0x04, 0x6A, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_WriteHeader) };
void __fastcall D_parStreamOutRbf_WriteHeader(void* self, void*, u32 a0) {
    Count(S_parStreamOutRbf_WriteHeader);
    rage::parStreamOutRbf::WriteHeader(self, RbfDeps());
}

void __fastcall D_parStreamOutRbf_WriteComment(void* self, void*, u32 a0);
Site S_parStreamOutRbf_WriteComment = { "parStreamOutRbf", "WriteComment", 0x005CF200, 5, { 0x83, 0xEC, 0x08, 0x56, 0x57 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_WriteComment) };
void __fastcall D_parStreamOutRbf_WriteComment(void* self, void*, u32 a0) {
    Count(S_parStreamOutRbf_WriteComment);
    rage::parStreamOutRbf::WriteComment(self, static_cast<const char*>(abi::Pointer(a0)), RbfDeps());
}

void __stdcall D_parStreamOutRbf_FlushData(u32 a0);
Site S_parStreamOutRbf_FlushData = { "parStreamOutRbf", "FlushData", 0x005CF270, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_FlushData) };
void __stdcall D_parStreamOutRbf_FlushData(u32 a0) {
    Count(S_parStreamOutRbf_FlushData);
    rage::parStreamOutRbf::FlushData(abi::Pointer(a0), RbfDeps());
}

Site S_parStreamOutRbf_WriteEncoded = { "parStreamOutRbf", "WriteEncoded", 0x005CF2F0, 6, { 0x85, 0xD2, 0x8B, 0x4C, 0x24, 0x04 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

void __fastcall D_parStreamOutRbf_WriteData(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_parStreamOutRbf_WriteData = { "parStreamOutRbf", "WriteData", 0x005CF3A0, 6, { 0x53, 0x56, 0x8B, 0x74, 0x24, 0x18 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_WriteData) };
void __fastcall D_parStreamOutRbf_WriteData(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_parStreamOutRbf_WriteData);
    rage::parStreamOutRbf::WriteData(self, abi::Pointer(a0), static_cast<std::int32_t>(a1), (a2 & 0xFF) != 0, a3, RbfDeps());
}

Site S_parStreamOutRbf_WriteTag = { "parStreamOutRbf", "WriteTag", 0x005CF4D0, 5, { 0x83, 0xEC, 0x08, 0x53, 0x55 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamOutRbf_BeginElement = { "parStreamOutRbf", "BeginElement", 0x005CF5B0, 5, { 0x83, 0xEC, 0x20, 0x53, 0x55 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

void __fastcall D_parStreamOutRbf_EndElement(void* self, void*, u32 a0);
Site S_parStreamOutRbf_EndElement = { "parStreamOutRbf", "EndElement", 0x005CF780, 5, { 0x51, 0x56, 0x8B, 0xF1, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamOutRbf_EndElement) };
void __fastcall D_parStreamOutRbf_EndElement(void* self, void*, u32 a0) {
    Count(S_parStreamOutRbf_EndElement);
    rage::parStreamOutRbf::EndElement(self, RbfDeps());
}

Site S_parStreamOutRbf_LeafElement = { "parStreamOutRbf", "LeafElement", 0x005CF7B0, 5, { 0x83, 0xEC, 0x0C, 0x53, 0x55 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

void __fastcall D_parStreamInXml_PushBackWord(void* self, void*, u32 a0);
Site S_parStreamInXml_PushBackWord = { "parStreamInXml", "PushBackWord", 0x005B57B0, 6, { 0x56, 0xBE, 0x03, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_PushBackWord) };
void __fastcall D_parStreamInXml_PushBackWord(void* self, void*, u32 a0) {
    Count(S_parStreamInXml_PushBackWord);
    rage::parStreamInXml::PushBackWord(self, a0);
}

bool __fastcall D_parStreamInXml_ReadBeginElement(void* self, void*, u32 a0);
Site S_parStreamInXml_ReadBeginElement = { "parStreamInXml", "ReadBeginElement", 0x005B6EF0, 10, { 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0x60, 0x04, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_ReadBeginElement) };
bool __fastcall D_parStreamInXml_ReadBeginElement(void* self, void*, u32 a0) {
    Count(S_parStreamInXml_ReadBeginElement);
    return rage::parStreamInXml::ReadBeginElement(self, abi::Pointer(a0), InXmlDeps());
}

u32 __fastcall D_parStreamInXml_ReadEndElement(void* self, void*, u32 a0);
Site S_parStreamInXml_ReadEndElement = { "parStreamInXml", "ReadEndElement", 0x005B6F30, 7, { 0x8B, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x40 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_ReadEndElement) };
u32 __fastcall D_parStreamInXml_ReadEndElement(void* self, void*, u32 a0) {
    Count(S_parStreamInXml_ReadEndElement);
    return rage::parStreamInXml::ReadEndElement(self, abi::Pointer(a0), InXmlDeps());
}

Site S_parStreamInXml_ReadData = { "parStreamInXml", "ReadData", 0x005B7000, 10, { 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0x4C, 0x04, 0x00, 0x00, 0x00 }, -1, -1, false, "llama externos sin reconstruir que reciben argumentos en registro",
    nullptr };

void __fastcall D_parStreamInXml_Slot6(void* self, void*);
Site S_parStreamInXml_Slot6 = { "parStreamInXml", "Slot6", 0x005B6FE0, 5, { 0x8B, 0x01, 0x8B, 0x40, 0x24 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_Slot6) };
void __fastcall D_parStreamInXml_Slot6(void* self, void*) {
    Count(S_parStreamInXml_Slot6);
    rage::parStreamInXml::Slot6(self);
}

void __fastcall D_parStreamInXml_SkipElement(void* self, void*);
Site S_parStreamInXml_SkipElement = { "parStreamInXml", "SkipElement", 0x005B7070, 11, { 0x51, 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0x4C, 0x04, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_SkipElement) };
void __fastcall D_parStreamInXml_SkipElement(void* self, void*) {
    Count(S_parStreamInXml_SkipElement);
    rage::parStreamInXml::SkipElement(self, InXmlDeps());
}

std::uint8_t __fastcall D_parStreamInXml_Get_field_44F(void* self, void*);
Site S_parStreamInXml_Get_field_44F = { "parStreamInXml", "Get_field_44F", 0x005B57A0, 6, { 0x8A, 0x81, 0x4F, 0x04, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_Get_field_44F) };
std::uint8_t __fastcall D_parStreamInXml_Get_field_44F(void* self, void*) {
    if (Count(S_parStreamInXml_Get_field_44F)) {
        return ShadowRead<std::uint8_t>(S_parStreamInXml_Get_field_44F, [&] { return rage::parStreamInXml::Get_field_44F(self); },
            [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(S_parStreamInXml_Get_field_44F.trampoline)(self, nullptr); });
    }
    return rage::parStreamInXml::Get_field_44F(self);
}

void __fastcall D_parStreamInXml_Slot9(void* self, void*, u32 a0);
Site S_parStreamInXml_Slot9 = { "parStreamInXml", "Slot9", 0x005B6F90, 6, { 0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_parStreamInXml_Slot9) };
void __fastcall D_parStreamInXml_Slot9(void* self, void*, u32 a0) {
    Count(S_parStreamInXml_Slot9);
    rage::parStreamInXml::Slot9(self, static_cast<char*>(abi::Pointer(a0)), InXmlDeps());
}

Site S_parStreamInXml_Construct = { "parStreamInXml", "Construct", 0x005B5730, 5, { 0x89, 0x48, 0x04, 0x33, 0xC9 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_GetChar = { "parStreamInXml", "GetChar", 0x00450620, 8, { 0x51, 0x83, 0xB8, 0x48, 0x04, 0x00, 0x00, 0x00 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_PushBack = { "parStreamInXml", "PushBack", 0x004505D0, 6, { 0x85, 0xC0, 0x7D, 0x17, 0x8B, 0xC7 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_Match = { "parStreamInXml", "Match", 0x005B5A70, 6, { 0x51, 0x53, 0x56, 0x57, 0x8B, 0xF8 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_Expect = { "parStreamInXml", "Expect", 0x005B5B20, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_ReadName = { "parStreamInXml", "ReadName", 0x005B5B80, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_SkipUntil = { "parStreamInXml", "SkipUntil", 0x005B5C50, 5, { 0x51, 0x8A, 0x08, 0x53, 0x55 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_SkipWhitespace = { "parStreamInXml", "SkipWhitespace", 0x005B5CE0, 8, { 0x51, 0x83, 0xBE, 0x48, 0x04, 0x00, 0x00, 0x00 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_ReadText = { "parStreamInXml", "ReadText", 0x005B5D70, 5, { 0x83, 0xEC, 0x08, 0x53, 0x56 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_ReadDecodedChar = { "parStreamInXml", "ReadDecodedChar", 0x005B57E0, 6, { 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF0 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_PushBackDecoded = { "parStreamInXml", "PushBackDecoded", 0x005B5910, 6, { 0x8D, 0x8A, 0xDE, 0xFE, 0xFF, 0xFF }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

Site S_parStreamInXml_SkipProlog = { "parStreamInXml", "SkipProlog", 0x005B71C0, 5, { 0x83, 0xEC, 0x40, 0x8B, 0xC6 }, -1, -1, false, "la original recibe argumentos en registro",
    nullptr };

}  // namespace

extern Site* const Batch7Sites[] = {
    &S_phSleep_DeletingDestructor,
    &S_phSleep_Destructor,
    &S_phSleep_DefaultConstructor,
    &S_phSleep_Constructor,
    &S_phSleep_Slot1,
    &S_phSleep_Slot2,
    &S_phRopeContact_DeletingDestructor,
    &S_phRopeContact_Reset,
    &S_phRopeContact_GetIndex,
    &S_phRopeContact_GetVector60,
    &S_phRopeContact_GetVector40,
    &S_phRopeContact_FindObject,
    &S_phRopeContact_ApplyForce,
    &S_phRopeContact_ApplyForceWith,
    &S_phRopeContact_SumVelocity6955F0,
    &S_phRopeContact_SumVelocity6956B0,
    &S_phRopeContact_GetCount,
    &S_phRopeContact_GetEndObject,
    &S_phRopeContact_GetEnd,
    &S_phRopeContact_GetScale,
    &S_phRopeContact_ParentReset,
    &S_phRopeContact_ParentGetEnd,
    &S_phRopeContact_ParentApply,
    &S_phRopeContact_ParentApplyWith,
    &S_phRopeContact_ParentVelocity6954C0,
    &S_phRopeContact_ParentVelocity695570,
    &S_phRopeContact_ParentNormalVelocity6955F0,
    &S_phRopeContact_ParentNormalVelocity6956B0,
    &S_parStreamOutRbf_Create,
    &S_parStreamOutRbf_ScalarDeletingDestructor,
    &S_parStreamOutRbf_WriteHeader,
    &S_parStreamOutRbf_WriteComment,
    &S_parStreamOutRbf_FlushData,
    &S_parStreamOutRbf_WriteEncoded,
    &S_parStreamOutRbf_WriteData,
    &S_parStreamOutRbf_WriteTag,
    &S_parStreamOutRbf_BeginElement,
    &S_parStreamOutRbf_EndElement,
    &S_parStreamOutRbf_LeafElement,
    &S_parStreamInXml_PushBackWord,
    &S_parStreamInXml_ReadBeginElement,
    &S_parStreamInXml_ReadEndElement,
    &S_parStreamInXml_ReadData,
    &S_parStreamInXml_Slot6,
    &S_parStreamInXml_SkipElement,
    &S_parStreamInXml_Get_field_44F,
    &S_parStreamInXml_Slot9,
    &S_parStreamInXml_Construct,
    &S_parStreamInXml_GetChar,
    &S_parStreamInXml_PushBack,
    &S_parStreamInXml_Match,
    &S_parStreamInXml_Expect,
    &S_parStreamInXml_ReadName,
    &S_parStreamInXml_SkipUntil,
    &S_parStreamInXml_SkipWhitespace,
    &S_parStreamInXml_ReadText,
    &S_parStreamInXml_ReadDecodedChar,
    &S_parStreamInXml_PushBackDecoded,
    &S_parStreamInXml_SkipProlog,
};
extern const std::size_t Batch7SiteCount = 59;

}  // namespace reiv::hooks
