// Detours de CPostFX, crmtComposerOptimizedData, CombiningFilter y crmtObserverFunctor.
// Cada uno tiene la ABI nativa de la original. CombiningFilter::Slot3 devuelve bool: solo AL.
#include "Replacements.h"
#include "ReplacementsBatch2.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
const rage::CPostFXDependencies& CPostFXDeps() {
    static const rage::CPostFXDependencies deps = MakeCPostFXDependencies();
    return deps;
}
const rage::crmtComposerOptimizedDataDependencies& crmtComposerOptimizedDataDeps() {
    static const rage::crmtComposerOptimizedDataDependencies deps = MakecrmtComposerOptimizedDataDependencies();
    return deps;
}
const rage::crmtComposerOptimizedTypes::CombiningFilterDependencies& CombiningFilterDeps() {
    static const rage::crmtComposerOptimizedTypes::CombiningFilterDependencies deps = MakeCombiningFilterDependencies();
    return deps;
}
const rage::crmtObserverFunctorDependencies& crmtObserverFunctorDeps() {
    static const rage::crmtObserverFunctorDependencies deps = MakecrmtObserverFunctorDependencies();
    return deps;
}

void __fastcall D_CPostFX_Destruct(void* self, void*);
Site S_CPostFX_Destruct = { "CPostFX", "Destruct", 0x00882590, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x60 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPostFX_Destruct), KeepMask(&D_CPostFX_Destruct) };
void __fastcall D_CPostFX_Destruct(void* self, void*) {
    Count(S_CPostFX_Destruct);
    rage::CPostFX::Destruct(self, CPostFXDeps());
}

u32 __fastcall D_CPostFX_Construct(void* self, void*);
Site S_CPostFX_Construct = { "CPostFX", "Construct", 0x00882B70, 5, { 0x53, 0x56, 0x8B, 0xF1, 0x57 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPostFX_Construct), KeepMask(&D_CPostFX_Construct) };
u32 __fastcall D_CPostFX_Construct(void* self, void*) {
    Count(S_CPostFX_Construct);
    return abi::Address(rage::CPostFX::Construct(self, CPostFXDeps()));
}

u32 __fastcall D_CPostFX_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CPostFX_ScalarDeletingDestructor = { "CPostFX", "ScalarDeletingDestructor", 0x00882C70, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0xF9, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPostFX_ScalarDeletingDestructor), KeepMask(&D_CPostFX_ScalarDeletingDestructor) };
u32 __fastcall D_CPostFX_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CPostFX_ScalarDeletingDestructor);
    return abi::Address(rage::CPostFX::ScalarDeletingDestructor(self, a0, CPostFXDeps()));
}

u32 __cdecl H_crmtComposerOptimizedData_Construct(Frame& f);
Site S_crmtComposerOptimizedData_Construct = { "crmtComposerOptimizedData", "Construct", 0x00509A60, 8, { 0x53, 0x55, 0x57, 0x68, 0x40, 0xA6, 0x50, 0x00 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&H_crmtComposerOptimizedData_Construct), 0, true };
u32 __cdecl H_crmtComposerOptimizedData_Construct(Frame& f) {
    Count(S_crmtComposerOptimizedData_Construct);
    f.eax = U32(rage::crmtComposerOptimizedData::Construct(Ptr(f.esi), crmtComposerOptimizedDataDeps()));
    return 0;
}

u32 __fastcall D_crmtComposerOptimizedData_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtComposerOptimizedData_ScalarDeletingDestructor = { "crmtComposerOptimizedData", "ScalarDeletingDestructor", 0x00509AF0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtComposerOptimizedData_ScalarDeletingDestructor), KeepMask(&D_crmtComposerOptimizedData_ScalarDeletingDestructor) };
u32 __fastcall D_crmtComposerOptimizedData_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtComposerOptimizedData_ScalarDeletingDestructor);
    return abi::Address(rage::crmtComposerOptimizedData::ScalarDeletingDestructor(self, a0, crmtComposerOptimizedDataDeps()));
}

u32 __fastcall D_crmtComposerOptimizedData_Destruct(void* self, void*);
Site S_crmtComposerOptimizedData_Destruct = { "crmtComposerOptimizedData", "Destruct", 0x00509B20, 10, { 0x56, 0x8B, 0xF1, 0x57, 0xC7, 0x06, 0x88, 0x6B, 0xEB, 0x00 }, -1, 6, false, nullptr,
    reinterpret_cast<void*>(&D_crmtComposerOptimizedData_Destruct), KeepMask(&D_crmtComposerOptimizedData_Destruct) };
u32 __fastcall D_crmtComposerOptimizedData_Destruct(void* self, void*) {
    Count(S_crmtComposerOptimizedData_Destruct);
    return rage::crmtComposerOptimizedData::Destruct(self, crmtComposerOptimizedDataDeps());
}

u32 __fastcall D_crmtComposerOptimizedData_Slot2(void* self, void*);
Site S_crmtComposerOptimizedData_Slot2 = { "crmtComposerOptimizedData", "Slot2", 0x00509BD0, 7, { 0x56, 0x57, 0x8B, 0xF9, 0x8D, 0x77, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtComposerOptimizedData_Slot2), KeepMask(&D_crmtComposerOptimizedData_Slot2) };
u32 __fastcall D_crmtComposerOptimizedData_Slot2(void* self, void*) {
    Count(S_crmtComposerOptimizedData_Slot2);
    return rage::crmtComposerOptimizedData::Slot2(self);
}

u32 __fastcall D_crmtComposerData_Destruct(void* self, void*);
Site S_crmtComposerData_Destruct = { "crmtComposerData", "Destruct", 0x005099D0, 10, { 0x56, 0x8B, 0xF1, 0x57, 0xC7, 0x06, 0x78, 0x6B, 0xEB, 0x00 }, -1, 6, false, nullptr,
    reinterpret_cast<void*>(&D_crmtComposerData_Destruct), KeepMask(&D_crmtComposerData_Destruct) };
u32 __fastcall D_crmtComposerData_Destruct(void* self, void*) {
    Count(S_crmtComposerData_Destruct);
    return rage::crmtComposerOptimizedData::ParentDestruct(self, crmtComposerOptimizedDataDeps());
}

u32 __cdecl H_crmtComposerOptimizedData_ReleaseEntries00514500(Frame& f);
Site S_crmtComposerOptimizedData_ReleaseEntries00514500 = { "crmtComposerOptimizedData", "ReleaseEntries00514500", 0x00514500, 6, { 0x55, 0x33, 0xED, 0x39, 0x6E, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtComposerOptimizedData_ReleaseEntries00514500), 0, true };
u32 __cdecl H_crmtComposerOptimizedData_ReleaseEntries00514500(Frame& f) {
    Count(S_crmtComposerOptimizedData_ReleaseEntries00514500);
    rage::crmtComposerOptimizedData::ReleaseEntries00514500(Ptr(f.esi));
    return 0;
}

u32 __fastcall D_CombiningFilter_Construct(void* self, void*);
Site S_CombiningFilter_Construct = { "CombiningFilter", "Construct", 0x00512990, 8, { 0x53, 0x56, 0x57, 0x68, 0xF0, 0x33, 0x51, 0x00 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&D_CombiningFilter_Construct), KeepMask(&D_CombiningFilter_Construct) };
u32 __fastcall D_CombiningFilter_Construct(void* self, void*) {
    Count(S_CombiningFilter_Construct);
    return abi::Address(rage::crmtComposerOptimizedTypes::CombiningFilter::Construct(self, CombiningFilterDeps()));
}

u32 __fastcall D_CombiningFilter_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CombiningFilter_ScalarDeletingDestructor = { "CombiningFilter", "ScalarDeletingDestructor", 0x005129D0, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CombiningFilter_ScalarDeletingDestructor), KeepMask(&D_CombiningFilter_ScalarDeletingDestructor) };
u32 __fastcall D_CombiningFilter_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CombiningFilter_ScalarDeletingDestructor);
    return abi::Address(rage::crmtComposerOptimizedTypes::CombiningFilter::ScalarDeletingDestructor(self, a0, CombiningFilterDeps()));
}

u8 __fastcall D_CombiningFilter_Slot3(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_CombiningFilter_Slot3 = { "CombiningFilter", "Slot3", 0x00512A00, 5, { 0x51, 0x53, 0x55, 0x8B, 0xC1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CombiningFilter_Slot3), KeepMask(&D_CombiningFilter_Slot3) };
u8 __fastcall D_CombiningFilter_Slot3(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_CombiningFilter_Slot3);
    return static_cast<u8>(rage::crmtComposerOptimizedTypes::CombiningFilter::Slot3(self, a0, a1, a2));
}

u32 __fastcall D_CombiningFilter_Slot4(void* self, void*);
Site S_CombiningFilter_Slot4 = { "CombiningFilter", "Slot4", 0x00512A90, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0x09, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CombiningFilter_Slot4), KeepMask(&D_CombiningFilter_Slot4) };
u32 __fastcall D_CombiningFilter_Slot4(void* self, void*) {
    Count(S_CombiningFilter_Slot4);
    return rage::crmtComposerOptimizedTypes::CombiningFilter::Slot4(self);
}

u32 __fastcall D_crFrameFilters80_Slot4(void* self, void*);
Site S_crFrameFilters80_Slot4 = { "crFrameFilters80", "Slot4", 0x005133B0, 5, { 0x53, 0x55, 0x8B, 0x69, 0x2C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crFrameFilters80_Slot4), KeepMask(&D_crFrameFilters80_Slot4) };
u32 __fastcall D_crFrameFilters80_Slot4(void* self, void*) {
    Count(S_crFrameFilters80_Slot4);
    return rage::crmtComposerOptimizedTypes::CombiningFilter::CrFrameFilters80Slot4(self);
}

u32 __fastcall D_crmtObserverFunctor_Construct(void* self, void*);
Site S_crmtObserverFunctor_Construct = { "crmtObserverFunctor", "Construct", 0x0050B7F0, 7, { 0x8B, 0xC1, 0x33, 0xC9, 0x89, 0x48, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_crmtObserverFunctor_Construct), KeepMask(&D_crmtObserverFunctor_Construct) };
u32 __fastcall D_crmtObserverFunctor_Construct(void* self, void*) {
    if (Count(S_crmtObserverFunctor_Construct)) {
        ShadowWrite<0x18>(S_crmtObserverFunctor_Construct, self, [&](void* copy) { rage::crmtObserverFunctor::Construct(copy, crmtObserverFunctorDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_crmtObserverFunctor_Construct.trampoline)(self, nullptr); });
        return abi::Address(self);
    }
    return abi::Address(rage::crmtObserverFunctor::Construct(self, crmtObserverFunctorDeps()));
}

u32 __fastcall D_crmtObserverFunctor_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_crmtObserverFunctor_ScalarDeletingDestructor = { "crmtObserverFunctor", "ScalarDeletingDestructor", 0x0050B810, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtObserverFunctor_ScalarDeletingDestructor), KeepMask(&D_crmtObserverFunctor_ScalarDeletingDestructor) };
u32 __fastcall D_crmtObserverFunctor_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_crmtObserverFunctor_ScalarDeletingDestructor);
    return abi::Address(rage::crmtObserverFunctor::ScalarDeletingDestructor(self, a0, crmtObserverFunctorDeps()));
}

u32 __fastcall D_crmtObserverFunctor_Destruct(void* self, void*);
Site S_crmtObserverFunctor_Destruct = { "crmtObserverFunctor", "Destruct", 0x0050B840, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0xAC, 0x6B, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_crmtObserverFunctor_Destruct), KeepMask(&D_crmtObserverFunctor_Destruct) };
u32 __fastcall D_crmtObserverFunctor_Destruct(void* self, void*) {
    Count(S_crmtObserverFunctor_Destruct);
    return rage::crmtObserverFunctor::Destruct(self, crmtObserverFunctorDeps());
}

u32 __fastcall D_crmtObserverFunctor_Slot3(void* self, void*, u32 a0);
Site S_crmtObserverFunctor_Slot3 = { "crmtObserverFunctor", "Slot3", 0x0050B8C0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtObserverFunctor_Slot3), KeepMask(&D_crmtObserverFunctor_Slot3) };
u32 __fastcall D_crmtObserverFunctor_Slot3(void* self, void*, u32 a0) {
    Count(S_crmtObserverFunctor_Slot3);
    return rage::crmtObserverFunctor::Slot3(self, abi::Pointer(a0));
}

u32 __fastcall D_crmtObserverFunctor_Add(void* self, void*, u32 a0, u32 a1);
Site S_crmtObserverFunctor_Add = { "crmtObserverFunctor", "Add", 0x0050B900, 9, { 0x56, 0x8D, 0x71, 0x10, 0xE8, 0x67, 0x00, 0x00, 0x00 }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtObserverFunctor_Add), KeepMask(&D_crmtObserverFunctor_Add) };
u32 __fastcall D_crmtObserverFunctor_Add(void* self, void*, u32 a0, u32 a1) {
    Count(S_crmtObserverFunctor_Add);
    return abi::Address(rage::crmtObserverFunctor::Add(self, a0, abi::Pointer(a1), crmtObserverFunctorDeps()));
}

u32 __fastcall D_crmtObserverFunctor_Reset(void* self, void*);
Site S_crmtObserverFunctor_Reset = { "crmtObserverFunctor", "Reset", 0x0050B930, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_crmtObserverFunctor_Reset), KeepMask(&D_crmtObserverFunctor_Reset) };
u32 __fastcall D_crmtObserverFunctor_Reset(void* self, void*) {
    Count(S_crmtObserverFunctor_Reset);
    return rage::crmtObserverFunctor::Reset(self, crmtObserverFunctorDeps());
}

u32 __cdecl H_crmtObserverFunctor_GrowEntries(Frame& f);
Site S_crmtObserverFunctor_GrowEntries = { "crmtObserverFunctor", "GrowEntries", 0x0050B970, 8, { 0x0F, 0xB7, 0x46, 0x06, 0x66, 0x39, 0x46, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtObserverFunctor_GrowEntries), 0, true };
u32 __cdecl H_crmtObserverFunctor_GrowEntries(Frame& f) {
    Count(S_crmtObserverFunctor_GrowEntries);
    f.eax = U32(rage::crmtObserverFunctor::GrowEntries(Ptr(f.esi), crmtObserverFunctorDeps()));
    return 0;
}

u32 __cdecl H_crmtObserverFunctor_AllocateEntries(Frame& f);
Site S_crmtObserverFunctor_AllocateEntries = { "crmtObserverFunctor", "AllocateEntries", 0x0050BA00, 9, { 0x56, 0x8B, 0xF0, 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtObserverFunctor_AllocateEntries), 0, true };
u32 __cdecl H_crmtObserverFunctor_AllocateEntries(Frame& f) {
    Count(S_crmtObserverFunctor_AllocateEntries);
    f.eax = U32(rage::crmtObserverFunctor::AllocateEntries(f.eax, crmtObserverFunctorDeps()));
    return 0;
}

u32 __cdecl H_crmtObserver_ParentDetach(Frame& f);
Site S_crmtObserver_ParentDetach = { "crmtObserver", "ParentDetach", 0x00510E40, 6, { 0x83, 0xEC, 0x0C, 0x39, 0x41, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_crmtObserver_ParentDetach), 0, true };
u32 __cdecl H_crmtObserver_ParentDetach(Frame& f) {
    Count(S_crmtObserver_ParentDetach);
    f.eax = static_cast<u32>(rage::crmtObserverFunctor::ParentDetach(Ptr(f.ecx), Ptr(f.eax)));
    return 0;
}

}  // namespace

extern Site* const Batch2Sites[] = {
    &S_CPostFX_Destruct,
    &S_CPostFX_Construct,
    &S_CPostFX_ScalarDeletingDestructor,
    &S_crmtComposerOptimizedData_Construct,
    &S_crmtComposerOptimizedData_ScalarDeletingDestructor,
    &S_crmtComposerOptimizedData_Destruct,
    &S_crmtComposerOptimizedData_Slot2,
    &S_crmtComposerData_Destruct,
    &S_crmtComposerOptimizedData_ReleaseEntries00514500,
    &S_CombiningFilter_Construct,
    &S_CombiningFilter_ScalarDeletingDestructor,
    &S_CombiningFilter_Slot3,
    &S_CombiningFilter_Slot4,
    &S_crFrameFilters80_Slot4,
    &S_crmtObserverFunctor_Construct,
    &S_crmtObserverFunctor_ScalarDeletingDestructor,
    &S_crmtObserverFunctor_Destruct,
    &S_crmtObserverFunctor_Slot3,
    &S_crmtObserverFunctor_Add,
    &S_crmtObserverFunctor_Reset,
    &S_crmtObserverFunctor_GrowEntries,
    &S_crmtObserverFunctor_AllocateEntries,
    &S_crmtObserver_ParentDetach,
};
extern const std::size_t Batch2SiteCount = 23;

}  // namespace reiv::hooks
