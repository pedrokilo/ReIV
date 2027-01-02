// Detours de pgBasicScheduler, grcIndexBufferD3D y ProceduralTextureVerletWater. Cada uno tiene la
// ABI nativa de la original; las de registros van por manejador (Bridge.h).
#include "Replacements.h"
#include "ReplacementsBatch8.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::pgBasicSchedulerDependencies& SchedulerDeps() {
    static const rage::pgBasicSchedulerDependencies deps = MakepgBasicSchedulerDependencies();
    return deps;
}
const rage::grcIndexBufferD3DDependencies& IndexBufferDeps() {
    static const rage::grcIndexBufferD3DDependencies deps = MakegrcIndexBufferD3DDependencies();
    return deps;
}
const rage::ProceduralTextureVerletWaterDependencies& WaterDeps() {
    static const rage::ProceduralTextureVerletWaterDependencies deps = MakeProceduralTextureVerletWaterDependencies();
    return deps;
}

u32 __fastcall D_pgBasicScheduler_DeletingDestructor(void* self, void*, u32 a0);
Site S_pgBasicScheduler_DeletingDestructor = { "pgBasicScheduler", "DeletingDestructor", 0x005C95C0, 9, { 0x56, 0x8B, 0xF1, 0x39, 0x35, 0x0C, 0x86, 0x8A, 0x01 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_DeletingDestructor), KeepMask(&D_pgBasicScheduler_DeletingDestructor) };
u32 __fastcall D_pgBasicScheduler_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_pgBasicScheduler_DeletingDestructor);
    return abi::Address(rage::pgBasicScheduler::DeletingDestructor(self, a0, SchedulerDeps()));
}

u32 __fastcall D_pgBasicScheduler_Slot1(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
Site S_pgBasicScheduler_Slot1 = { "pgBasicScheduler", "Slot1", 0x005C9600, 11, { 0x8B, 0x54, 0x24, 0x04, 0xF7, 0x42, 0x08, 0x00, 0x00, 0x00, 0x30 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot1), KeepMask(&D_pgBasicScheduler_Slot1) };
u32 __fastcall D_pgBasicScheduler_Slot1(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    Count(S_pgBasicScheduler_Slot1);
    return rage::pgBasicScheduler::Slot1(self, abi::Pointer(a0), AsFloat(a1), a2, a3, a4, a5);
}

u32 __fastcall D_pgBasicScheduler_Slot2(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_pgBasicScheduler_Slot2 = { "pgBasicScheduler", "Slot2", 0x005C96A0, 7, { 0x8B, 0x41, 0x0C, 0x3B, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot2), KeepMask(&D_pgBasicScheduler_Slot2) };
u32 __fastcall D_pgBasicScheduler_Slot2(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_pgBasicScheduler_Slot2);
    return rage::pgBasicScheduler::Slot2(self, a0, SchedulerDeps());
}

u32 __fastcall D_pgBasicScheduler_Slot3(void* self, void*, u32 a0);
Site S_pgBasicScheduler_Slot3 = { "pgBasicScheduler", "Slot3", 0x005C9680, 5, { 0x33, 0xC0, 0x39, 0x41, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot3), KeepMask(&D_pgBasicScheduler_Slot3) };
u32 __fastcall D_pgBasicScheduler_Slot3(void* self, void*, u32 a0) {
    Count(S_pgBasicScheduler_Slot3);
    return rage::pgBasicScheduler::Slot3(self);
}

u32 __fastcall D_pgBasicScheduler_Slot4(void* self, void*, u32 a0);
Site S_pgBasicScheduler_Slot4 = { "pgBasicScheduler", "Slot4", 0x005C97C0, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x30, 0x0C, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot4), KeepMask(&D_pgBasicScheduler_Slot4) };
u32 __fastcall D_pgBasicScheduler_Slot4(void* self, void*, u32 a0) {
    Count(S_pgBasicScheduler_Slot4);
    return rage::pgBasicScheduler::Slot4(self, abi::Pointer(a0), SchedulerDeps());
}

u32 __fastcall D_pgBasicScheduler_Slot5(void* self, void*);
Site S_pgBasicScheduler_Slot5 = { "pgBasicScheduler", "Slot5", 0x005C9720, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot5), KeepMask(&D_pgBasicScheduler_Slot5) };
u32 __fastcall D_pgBasicScheduler_Slot5(void* self, void*) {
    Count(S_pgBasicScheduler_Slot5);
    return rage::pgBasicScheduler::Slot5(self, SchedulerDeps());
}

u32 __fastcall D_pgBasicScheduler_Slot6(void* self, void*);
Site S_pgBasicScheduler_Slot6 = { "pgBasicScheduler", "Slot6", 0x005C96D0, 6, { 0x8B, 0x91, 0x34, 0x0C, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot6), KeepMask(&D_pgBasicScheduler_Slot6) };
u32 __fastcall D_pgBasicScheduler_Slot6(void* self, void*) {
    Count(S_pgBasicScheduler_Slot6);
    return rage::pgBasicScheduler::Slot6(self);
}

u32 __fastcall D_pgBasicScheduler_Slot7(void* self, void*);
Site S_pgBasicScheduler_Slot7 = { "pgBasicScheduler", "Slot7", 0x005C9700, 6, { 0x83, 0x79, 0x04, 0x00, 0x75, 0x12 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot7), KeepMask(&D_pgBasicScheduler_Slot7) };
u32 __fastcall D_pgBasicScheduler_Slot7(void* self, void*) {
    Count(S_pgBasicScheduler_Slot7);
    return rage::pgBasicScheduler::Slot7(self);
}

void __fastcall D_pgBasicScheduler_Slot8(void* self, void*, u32 a0);
Site S_pgBasicScheduler_Slot8 = { "pgBasicScheduler", "Slot8", 0x005C9830, 6, { 0x8B, 0x44, 0x24, 0x04, 0x33, 0xD2 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBasicScheduler_Slot8), KeepMask(&D_pgBasicScheduler_Slot8) };
void __fastcall D_pgBasicScheduler_Slot8(void* self, void*, u32 a0) {
    Count(S_pgBasicScheduler_Slot8);
    rage::pgBasicScheduler::Slot8(self, a0);
}

u32 __fastcall D_grcIndexBufferD3D_DeletingDestructor(void* self, void*, u32 a0);
Site S_grcIndexBufferD3D_DeletingDestructor = { "grcIndexBufferD3D", "DeletingDestructor", 0x0064F030, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0x01, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_DeletingDestructor), KeepMask(&D_grcIndexBufferD3D_DeletingDestructor) };
u32 __fastcall D_grcIndexBufferD3D_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_grcIndexBufferD3D_DeletingDestructor);
    return abi::Address(rage::grcIndexBufferD3D::DeletingDestructor(self, a0, IndexBufferDeps()));
}

u32 __fastcall D_grcIndexBufferD3D_LockReadOnly(void* self, void*);
Site S_grcIndexBufferD3D_LockReadOnly = { "grcIndexBufferD3D", "LockReadOnly", 0x0064F380, 6, { 0x56, 0xB8, 0x10, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_LockReadOnly), KeepMask(&D_grcIndexBufferD3D_LockReadOnly) };
u32 __fastcall D_grcIndexBufferD3D_LockReadOnly(void* self, void*) {
    Count(S_grcIndexBufferD3D_LockReadOnly);
    return abi::Address(rage::grcIndexBufferD3D::LockReadOnly(self, IndexBufferDeps()));
}

u32 __fastcall D_grcIndexBufferD3D_LockWrite(void* self, void*);
Site S_grcIndexBufferD3D_LockWrite = { "grcIndexBufferD3D", "LockWrite", 0x0064F390, 5, { 0x56, 0x33, 0xC0, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_LockWrite), KeepMask(&D_grcIndexBufferD3D_LockWrite) };
u32 __fastcall D_grcIndexBufferD3D_LockWrite(void* self, void*) {
    Count(S_grcIndexBufferD3D_LockWrite);
    return abi::Address(rage::grcIndexBufferD3D::LockWrite(self, IndexBufferDeps()));
}

void __fastcall D_grcIndexBufferD3D_Unlock(void* self, void*);
Site S_grcIndexBufferD3D_Unlock = { "grcIndexBufferD3D", "Unlock", 0x0064F3A0, 8, { 0x51, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x0C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_Unlock), KeepMask(&D_grcIndexBufferD3D_Unlock) };
void __fastcall D_grcIndexBufferD3D_Unlock(void* self, void*) {
    Count(S_grcIndexBufferD3D_Unlock);
    rage::grcIndexBufferD3D::Unlock(self, IndexBufferDeps());
}

bool __fastcall D_grcIndexBufferD3D_Release(void* self, void*);
Site S_grcIndexBufferD3D_Release = { "grcIndexBufferD3D", "Release", 0x0064F410, 7, { 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x0C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_Release), KeepMask(&D_grcIndexBufferD3D_Release) };
bool __fastcall D_grcIndexBufferD3D_Release(void* self, void*) {
    Count(S_grcIndexBufferD3D_Release);
    return rage::grcIndexBufferD3D::Release(self, IndexBufferDeps());
}

bool __fastcall D_grcIndexBufferD3D_Restore(void* self, void*);
Site S_grcIndexBufferD3D_Restore = { "grcIndexBufferD3D", "Restore", 0x0064F480, 7, { 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x0C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_Restore), KeepMask(&D_grcIndexBufferD3D_Restore) };
bool __fastcall D_grcIndexBufferD3D_Restore(void* self, void*) {
    Count(S_grcIndexBufferD3D_Restore);
    return rage::grcIndexBufferD3D::Restore(self, IndexBufferDeps());
}

u32 __fastcall D_grcIndexBufferD3D_ParentDeletingDestructor(void* self, void*, u32 a0);
Site S_grcIndexBufferD3D_ParentDeletingDestructor = { "grcIndexBufferD3D", "ParentDeletingDestructor", 0x00646030, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcIndexBufferD3D_ParentDeletingDestructor), KeepMask(&D_grcIndexBufferD3D_ParentDeletingDestructor) };
u32 __fastcall D_grcIndexBufferD3D_ParentDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_grcIndexBufferD3D_ParentDeletingDestructor);
    return abi::Address(rage::grcIndexBufferD3D::ParentDeletingDestructor(self, a0, IndexBufferDeps()));
}

u32 __cdecl H_grcIndexBufferD3D_Create(Frame& f);
Site S_grcIndexBufferD3D_Create = { "grcIndexBufferD3D", "Create", 0x0064F060, 10, { 0x53, 0x56, 0x33, 0xC9, 0x38, 0x0D, 0x27, 0x86, 0x8A, 0x01 }, -1, 6, false, nullptr,
    reinterpret_cast<void*>(&H_grcIndexBufferD3D_Create), 0, true };
u32 __cdecl H_grcIndexBufferD3D_Create(Frame& f) {
    Count(S_grcIndexBufferD3D_Create);
    rage::grcIndexBufferD3D::Create(Ptr(f.eax), IndexBufferDeps());
    return 0;
}

u32 __cdecl H_grcIndexBufferD3D_Destructor(Frame& f);
Site S_grcIndexBufferD3D_Destructor = { "grcIndexBufferD3D", "Destructor", 0x0064F210, 9, { 0x57, 0x8B, 0xFE, 0xC7, 0x06, 0xD4, 0xB4, 0xEB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&H_grcIndexBufferD3D_Destructor), 0, true };
u32 __cdecl H_grcIndexBufferD3D_Destructor(Frame& f) {
    Count(S_grcIndexBufferD3D_Destructor);
    rage::grcIndexBufferD3D::Destructor(Ptr(f.esi), IndexBufferDeps());
    return 0;
}

u32 __cdecl H_grcIndexBufferD3D_Lock(Frame& f);
Site S_grcIndexBufferD3D_Lock = { "grcIndexBufferD3D", "Lock", 0x0064F2F0, 5, { 0x51, 0x83, 0x7E, 0x0C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcIndexBufferD3D_Lock), 0, true };
u32 __cdecl H_grcIndexBufferD3D_Lock(Frame& f) {
    Count(S_grcIndexBufferD3D_Lock);
    f.eax = U32(rage::grcIndexBufferD3D::Lock(Ptr(f.esi), f.eax, IndexBufferDeps()));
    return 0;
}

u32 __cdecl H_grcIndexBufferD3D_Upload(Frame& f);
Site S_grcIndexBufferD3D_Upload = { "grcIndexBufferD3D", "Upload", 0x0064F4A0, 8, { 0x51, 0x56, 0x8B, 0xF0, 0x83, 0x7E, 0x0C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcIndexBufferD3D_Upload), 0, true };
u32 __cdecl H_grcIndexBufferD3D_Upload(Frame& f) {
    Count(S_grcIndexBufferD3D_Upload);
    rage::grcIndexBufferD3D::Upload(Ptr(f.eax), IndexBufferDeps());
    return 0;
}

u32 __cdecl H_ProceduralTextureVerletWater_Construct(Frame& f);
Site S_ProceduralTextureVerletWater_Construct = { "ProceduralTextureVerletWater", "Construct", 0x00549690, 6, { 0x83, 0xEC, 0x14, 0x0F, 0x57, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ProceduralTextureVerletWater_Construct), 0, true };
u32 __cdecl H_ProceduralTextureVerletWater_Construct(Frame& f) {
    Count(S_ProceduralTextureVerletWater_Construct);
    f.eax = U32(rage::ProceduralTextureVerletWater::Construct(Ptr(f.eax), WaterDeps()));
    return 0;
}

u32 __cdecl H_ProceduralTextureVerletWater_Destruct(Frame& f);
Site S_ProceduralTextureVerletWater_Destruct = { "ProceduralTextureVerletWater", "Destruct", 0x00549810, 6, { 0x8B, 0x8E, 0x84, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ProceduralTextureVerletWater_Destruct), 0, true };
u32 __cdecl H_ProceduralTextureVerletWater_Destruct(Frame& f) {
    Count(S_ProceduralTextureVerletWater_Destruct);
    rage::ProceduralTextureVerletWater::Destruct(Ptr(f.esi), WaterDeps());
    return 0;
}

u32 __fastcall D_ProceduralTextureVerletWater_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_ProceduralTextureVerletWater_ScalarDeletingDestructor = { "ProceduralTextureVerletWater", "ScalarDeletingDestructor", 0x005497E0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_ScalarDeletingDestructor), KeepMask(&D_ProceduralTextureVerletWater_ScalarDeletingDestructor) };
u32 __fastcall D_ProceduralTextureVerletWater_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_ProceduralTextureVerletWater_ScalarDeletingDestructor);
    return abi::Address(rage::ProceduralTextureVerletWater::ScalarDeletingDestructor(self, a0, WaterDeps()));
}

void __fastcall D_ProceduralTextureVerletWater_Slot1(void* self, void*);
Site S_ProceduralTextureVerletWater_Slot1 = { "ProceduralTextureVerletWater", "Slot1", 0x00549860, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_Slot1), KeepMask(&D_ProceduralTextureVerletWater_Slot1) };
void __fastcall D_ProceduralTextureVerletWater_Slot1(void* self, void*) {
    Count(S_ProceduralTextureVerletWater_Slot1);
    rage::ProceduralTextureVerletWater::Slot1(self, WaterDeps());
}

bool __fastcall D_ProceduralTextureVerletWater_Slot2(void* self, void*);
Site S_ProceduralTextureVerletWater_Slot2 = { "ProceduralTextureVerletWater", "Slot2", 0x00549A80, 5, { 0x83, 0xEC, 0x20, 0x56, 0x57 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_Slot2), KeepMask(&D_ProceduralTextureVerletWater_Slot2) };
bool __fastcall D_ProceduralTextureVerletWater_Slot2(void* self, void*) {
    Count(S_ProceduralTextureVerletWater_Slot2);
    return rage::ProceduralTextureVerletWater::Slot2(self, WaterDeps());
}

void __fastcall D_ProceduralTextureVerletWater_Slot3(void* self, void*);
Site S_ProceduralTextureVerletWater_Slot3 = { "ProceduralTextureVerletWater", "Slot3", 0x00549AF0, 6, { 0x8B, 0x81, 0x8C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_Slot3), KeepMask(&D_ProceduralTextureVerletWater_Slot3) };
void __fastcall D_ProceduralTextureVerletWater_Slot3(void* self, void*) {
    Count(S_ProceduralTextureVerletWater_Slot3);
    rage::ProceduralTextureVerletWater::Slot3(self);
}

void __fastcall D_ProceduralTextureVerletWater_Slot4(void* self, void*);
Site S_ProceduralTextureVerletWater_Slot4 = { "ProceduralTextureVerletWater", "Slot4", 0x00549B50, 6, { 0x51, 0xE8, 0x0A, 0x00, 0x00, 0x00 }, 2, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_Slot4), KeepMask(&D_ProceduralTextureVerletWater_Slot4) };
void __fastcall D_ProceduralTextureVerletWater_Slot4(void* self, void*) {
    Count(S_ProceduralTextureVerletWater_Slot4);
    rage::ProceduralTextureVerletWater::Slot4(self, WaterDeps());
}

u32 __fastcall D_ProceduralTextureVerletWater_Slot5(void* self, void*);
Site S_ProceduralTextureVerletWater_Slot5 = { "ProceduralTextureVerletWater", "Slot5", 0x00548B40, 5, { 0xA1, 0x54, 0x84, 0x8A, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_Slot5), KeepMask(&D_ProceduralTextureVerletWater_Slot5) };
u32 __fastcall D_ProceduralTextureVerletWater_Slot5(void* self, void*) {
    if (Count(S_ProceduralTextureVerletWater_Slot5)) {
        return ShadowRead<u32>(S_ProceduralTextureVerletWater_Slot5, [&] { return rage::ProceduralTextureVerletWater::Slot5(WaterDeps()); },
            [&] { return reinterpret_cast<u32(__fastcall*)(void*, void*)>(S_ProceduralTextureVerletWater_Slot5.trampoline)(self, nullptr); });
    }
    return rage::ProceduralTextureVerletWater::Slot5(WaterDeps());
}

void __fastcall D_ProceduralTextureVerletWater_ParentDestruct(void* self, void*);
Site S_ProceduralTextureVerletWater_ParentDestruct = { "ProceduralTextureVerletWater", "ParentDestruct", 0x00575C00, 6, { 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ProceduralTextureVerletWater_ParentDestruct), KeepMask(&D_ProceduralTextureVerletWater_ParentDestruct) };
void __fastcall D_ProceduralTextureVerletWater_ParentDestruct(void* self, void*) {
    Count(S_ProceduralTextureVerletWater_ParentDestruct);
    rage::ProceduralTextureVerletWater::ParentDestruct(self, WaterDeps());
}

u32 __cdecl H_ProceduralTextureVerletWater_ParentLoad(Frame& f);
Site S_ProceduralTextureVerletWater_ParentLoad = { "ProceduralTextureVerletWater", "ParentLoad", 0x00575E00, 7, { 0x57, 0x33, 0xFF, 0x66, 0x39, 0x7E, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_ProceduralTextureVerletWater_ParentLoad), 0, true };
u32 __cdecl H_ProceduralTextureVerletWater_ParentLoad(Frame& f) {
    Count(S_ProceduralTextureVerletWater_ParentLoad);
    rage::ProceduralTextureVerletWater::ParentLoad(Ptr(f.esi), WaterDeps());
    return 0;
}

}  // namespace

extern Site* const Batch8Sites[] = {
    &S_pgBasicScheduler_DeletingDestructor,
    &S_pgBasicScheduler_Slot1,
    &S_pgBasicScheduler_Slot2,
    &S_pgBasicScheduler_Slot3,
    &S_pgBasicScheduler_Slot4,
    &S_pgBasicScheduler_Slot5,
    &S_pgBasicScheduler_Slot6,
    &S_pgBasicScheduler_Slot7,
    &S_pgBasicScheduler_Slot8,
    &S_grcIndexBufferD3D_DeletingDestructor,
    &S_grcIndexBufferD3D_LockReadOnly,
    &S_grcIndexBufferD3D_LockWrite,
    &S_grcIndexBufferD3D_Unlock,
    &S_grcIndexBufferD3D_Release,
    &S_grcIndexBufferD3D_Restore,
    &S_grcIndexBufferD3D_ParentDeletingDestructor,
    &S_grcIndexBufferD3D_Create,
    &S_grcIndexBufferD3D_Destructor,
    &S_grcIndexBufferD3D_Lock,
    &S_grcIndexBufferD3D_Upload,
    &S_ProceduralTextureVerletWater_Construct,
    &S_ProceduralTextureVerletWater_Destruct,
    &S_ProceduralTextureVerletWater_ScalarDeletingDestructor,
    &S_ProceduralTextureVerletWater_Slot1,
    &S_ProceduralTextureVerletWater_Slot2,
    &S_ProceduralTextureVerletWater_Slot3,
    &S_ProceduralTextureVerletWater_Slot4,
    &S_ProceduralTextureVerletWater_Slot5,
    &S_ProceduralTextureVerletWater_ParentDestruct,
    &S_ProceduralTextureVerletWater_ParentLoad,
};
extern const std::size_t Batch8SiteCount = 30;

}  // namespace reiv::hooks
