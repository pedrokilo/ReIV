// Detours de audRandomizedSound, audMultitrackSound, sysTimeManager y grcVertexBufferD3D. ABI nativa de la
// original; las de registros van por manejador (Bridge.h). No guardan estado propio.
#include "Replacements.h"
#include "ReplacementsBatch12.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
const rage::audRandomizedSoundDependencies& RandomizedSoundDeps() {
    static const rage::audRandomizedSoundDependencies deps = MakeaudRandomizedSoundDependencies();
    return deps;
}
const rage::audMultitrackSoundDependencies& MultitrackSoundDeps() {
    static const rage::audMultitrackSoundDependencies deps = MakeaudMultitrackSoundDependencies();
    return deps;
}
const rage::sysTimeManagerDependencies& TimeManagerDeps() {
    static const rage::sysTimeManagerDependencies deps = MakesysTimeManagerDependencies();
    return deps;
}
const rage::grcVertexBufferD3DDependencies& VertexBufferDeps() {
    static const rage::grcVertexBufferD3DDependencies deps = MakegrcVertexBufferD3DDependencies();
    return deps;
}

u32 __fastcall D_audRandomizedSound_Constructor(void* self, void*);
Site S_audRandomizedSound_Constructor = { "audRandomizedSound", "Constructor", 0x00CF2E00, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xF8, 0xDC, 0xFE, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_Constructor), KeepMask(&D_audRandomizedSound_Constructor) };
u32 __fastcall D_audRandomizedSound_Constructor(void* self, void*) {
    Count(S_audRandomizedSound_Constructor);
    return abi::Address(rage::audRandomizedSound::Constructor(self, RandomizedSoundDeps()));
}

void __fastcall D_audRandomizedSound_Destructor(void* self, void*);
Site S_audRandomizedSound_Destructor = { "audRandomizedSound", "Destructor", 0x00CF2E40, 7, { 0x56, 0x8B, 0xF1, 0xF6, 0x46, 0x39, 0x40 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_Destructor), KeepMask(&D_audRandomizedSound_Destructor) };
void __fastcall D_audRandomizedSound_Destructor(void* self, void*) {
    Count(S_audRandomizedSound_Destructor);
    rage::audRandomizedSound::Destructor(self, RandomizedSoundDeps());
}

u32 __fastcall D_audRandomizedSound_Play(void* self, void*, u32 a0);
Site S_audRandomizedSound_Play = { "audRandomizedSound", "Play", 0x00CF2EA0, 7, { 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x48 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_Play), KeepMask(&D_audRandomizedSound_Play) };
u32 __fastcall D_audRandomizedSound_Play(void* self, void*, u32 a0) {
    Count(S_audRandomizedSound_Play);
    return rage::audRandomizedSound::Play(self, a0, RandomizedSoundDeps());
}

bool __fastcall D_audRandomizedSound_Prepare(void* self, void*, u32 a0);
Site S_audRandomizedSound_Prepare = { "audRandomizedSound", "Prepare", 0x00CF2F40, 9, { 0x0F, 0xB6, 0x41, 0x48, 0x3D, 0xFF, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_Prepare), KeepMask(&D_audRandomizedSound_Prepare) };
bool __fastcall D_audRandomizedSound_Prepare(void* self, void*, u32 a0) {
    Count(S_audRandomizedSound_Prepare);
    return rage::audRandomizedSound::Prepare(self, a0, RandomizedSoundDeps());
}

u32 __fastcall D_audRandomizedSound_ChooseVariation(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_audRandomizedSound_ChooseVariation = { "audRandomizedSound", "ChooseVariation", 0x00CF2F90, 6, { 0x83, 0xEC, 0x08, 0x0F, 0x57, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_ChooseVariation), KeepMask(&D_audRandomizedSound_ChooseVariation) };
u32 __fastcall D_audRandomizedSound_ChooseVariation(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_audRandomizedSound_ChooseVariation);
    return rage::audRandomizedSound::ChooseVariation(abi::Pointer(a0), a1, abi::Pointer(a2), RandomizedSoundDeps());
}

u32 __fastcall D_audRandomizedSound_DeletingDestructor(void* self, void*, u32 a0);
Site S_audRandomizedSound_DeletingDestructor = { "audRandomizedSound", "DeletingDestructor", 0x00CF30B0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0xFD, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_DeletingDestructor), KeepMask(&D_audRandomizedSound_DeletingDestructor) };
u32 __fastcall D_audRandomizedSound_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_audRandomizedSound_DeletingDestructor);
    return abi::Address(rage::audRandomizedSound::DeletingDestructor(self, a0, RandomizedSoundDeps()));
}

bool __fastcall D_audRandomizedSound_Initialise(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_audRandomizedSound_Initialise = { "audRandomizedSound", "Initialise", 0x00CF30E0, 8, { 0x8B, 0x44, 0x24, 0x0C, 0x8B, 0x54, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audRandomizedSound_Initialise), KeepMask(&D_audRandomizedSound_Initialise) };
bool __fastcall D_audRandomizedSound_Initialise(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_audRandomizedSound_Initialise);
    return rage::audRandomizedSound::Initialise(self, a0, a1, a2, RandomizedSoundDeps());
}

u32 __fastcall D_audMultitrackSound_Constructor(void* self, void*);
Site S_audMultitrackSound_Constructor = { "audMultitrackSound", "Constructor", 0x00CFE890, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x68, 0x22, 0xFE, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audMultitrackSound_Constructor), KeepMask(&D_audMultitrackSound_Constructor) };
u32 __fastcall D_audMultitrackSound_Constructor(void* self, void*) {
    Count(S_audMultitrackSound_Constructor);
    return abi::Address(rage::audMultitrackSound::Constructor(self, MultitrackSoundDeps()));
}

void __fastcall D_audMultitrackSound_Destructor(void* self, void*);
Site S_audMultitrackSound_Destructor = { "audMultitrackSound", "Destructor", 0x00CFE8D0, 6, { 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audMultitrackSound_Destructor), KeepMask(&D_audMultitrackSound_Destructor) };
void __fastcall D_audMultitrackSound_Destructor(void* self, void*) {
    Count(S_audMultitrackSound_Destructor);
    rage::audMultitrackSound::Destructor(self, MultitrackSoundDeps());
}

u32 __fastcall D_audMultitrackSound_DeletingDestructor(void* self, void*, u32 a0);
Site S_audMultitrackSound_DeletingDestructor = { "audMultitrackSound", "DeletingDestructor", 0x00CFF030, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x98, 0xF8, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audMultitrackSound_DeletingDestructor), KeepMask(&D_audMultitrackSound_DeletingDestructor) };
u32 __fastcall D_audMultitrackSound_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_audMultitrackSound_DeletingDestructor);
    return abi::Address(rage::audMultitrackSound::DeletingDestructor(self, a0, MultitrackSoundDeps()));
}

u32 __cdecl D_sysTimeManager_ConstructStaticInstance();
Site S_sysTimeManager_ConstructStaticInstance = { "sysTimeManager", "ConstructStaticInstance", 0x005C12D0, 8, { 0xF3, 0x0F, 0x10, 0x05, 0x00, 0x03, 0x0C, 0x01 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&D_sysTimeManager_ConstructStaticInstance), KeepMask(&D_sysTimeManager_ConstructStaticInstance) };
u32 __cdecl D_sysTimeManager_ConstructStaticInstance() {
    Count(S_sysTimeManager_ConstructStaticInstance);
    return abi::Address(rage::sysTimeManager::ConstructStaticInstance(TimeManagerDeps()));
}

u32 __fastcall D_sysTimeManager_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_sysTimeManager_ScalarDeletingDestructor = { "sysTimeManager", "ScalarDeletingDestructor", 0x005C13C0, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_sysTimeManager_ScalarDeletingDestructor), KeepMask(&D_sysTimeManager_ScalarDeletingDestructor) };
u32 __fastcall D_sysTimeManager_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_sysTimeManager_ScalarDeletingDestructor);
    return abi::Address(rage::sysTimeManager::ScalarDeletingDestructor(self, a0, TimeManagerDeps()));
}

void __fastcall D_sysTimeManager_Reset(void* self, void*);
Site S_sysTimeManager_Reset = { "sysTimeManager", "Reset", 0x005C13F0, 8, { 0xF3, 0x0F, 0x10, 0x05, 0x00, 0x03, 0x0C, 0x01 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&D_sysTimeManager_Reset), KeepMask(&D_sysTimeManager_Reset) };
void __fastcall D_sysTimeManager_Reset(void* self, void*) {
    Count(S_sysTimeManager_Reset);
    rage::sysTimeManager::Reset(self, TimeManagerDeps());
}

void __fastcall D_sysTimeManager_Update(void* self, void*, u32 a0);
Site S_sysTimeManager_Update = { "sysTimeManager", "Update", 0x005C1430, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_sysTimeManager_Update), KeepMask(&D_sysTimeManager_Update) };
void __fastcall D_sysTimeManager_Update(void* self, void*, u32 a0) {
    Count(S_sysTimeManager_Update);
    rage::sysTimeManager::Update(self, AsFloat(a0), TimeManagerDeps());
}

bool __cdecl D_grcVertexBufferD3D_RestoreAll();
Site S_grcVertexBufferD3D_RestoreAll = { "grcVertexBufferD3D", "RestoreAll", 0x0064F5B0, 7, { 0x56, 0x8B, 0x35, 0x6C, 0x6C, 0x89, 0x01 }, -1, 3, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_RestoreAll), KeepMask(&D_grcVertexBufferD3D_RestoreAll) };
bool __cdecl D_grcVertexBufferD3D_RestoreAll() {
    Count(S_grcVertexBufferD3D_RestoreAll);
    return rage::grcVertexBufferD3D::RestoreAll(VertexBufferDeps());
}

u32 __cdecl H_grcVertexBufferD3D_Constructor(Frame& f);
Site S_grcVertexBufferD3D_Constructor = { "grcVertexBufferD3D", "Constructor", 0x0064F5E0, 5, { 0x51, 0x8B, 0x54, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_Constructor), 0, true };
u32 __cdecl H_grcVertexBufferD3D_Constructor(Frame& f) {
    Count(S_grcVertexBufferD3D_Constructor);
    // this y número en la pila (ret 8); formato en ECX y dinámico en EAX; devuelve this.
    f.eax = U32(rage::grcVertexBufferD3D::Constructor(Ptr(f.args[0]), f.args[1], f.ecx, f.eax, VertexBufferDeps()));
    return 8;
}

u32 __fastcall D_grcVertexBufferD3D_DeletingDestructor(void* self, void*, u32 a0);
Site S_grcVertexBufferD3D_DeletingDestructor = { "grcVertexBufferD3D", "DeletingDestructor", 0x0064F670, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0xC6 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_DeletingDestructor), KeepMask(&D_grcVertexBufferD3D_DeletingDestructor) };
u32 __fastcall D_grcVertexBufferD3D_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_grcVertexBufferD3D_DeletingDestructor);
    return abi::Address(rage::grcVertexBufferD3D::DeletingDestructor(self, a0, VertexBufferDeps()));
}

u32 __cdecl H_grcVertexBufferD3D_ResourceConstructor(Frame& f);
Site S_grcVertexBufferD3D_ResourceConstructor = { "grcVertexBufferD3D", "ResourceConstructor", 0x0064F6A0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_ResourceConstructor), 0, true };
u32 __cdecl H_grcVertexBufferD3D_ResourceConstructor(Frame& f) {
    Count(S_grcVertexBufferD3D_ResourceConstructor);
    // this en EAX; devuelve this.
    f.eax = U32(rage::grcVertexBufferD3D::ResourceConstructor(Ptr(f.eax), VertexBufferDeps()));
    return 0;
}

u32 __cdecl H_grcVertexBufferD3D_Destructor(Frame& f);
Site S_grcVertexBufferD3D_Destructor = { "grcVertexBufferD3D", "Destructor", 0x0064F760, 7, { 0x56, 0x8B, 0xF0, 0x80, 0x7E, 0x06, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_Destructor), 0, true };
u32 __cdecl H_grcVertexBufferD3D_Destructor(Frame& f) {
    Count(S_grcVertexBufferD3D_Destructor);
    // this en EAX.
    rage::grcVertexBufferD3D::Destructor(Ptr(f.eax), VertexBufferDeps());
    return 0;
}

void __fastcall D_grcVertexBufferD3D_ReleaseBuffer(void* self, void*);
Site S_grcVertexBufferD3D_ReleaseBuffer = { "grcVertexBufferD3D", "ReleaseBuffer", 0x0064F830, 7, { 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x1C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_ReleaseBuffer), KeepMask(&D_grcVertexBufferD3D_ReleaseBuffer) };
void __fastcall D_grcVertexBufferD3D_ReleaseBuffer(void* self, void*) {
    Count(S_grcVertexBufferD3D_ReleaseBuffer);
    rage::grcVertexBufferD3D::ReleaseBuffer(self, VertexBufferDeps());
}

u32 __cdecl H_grcVertexBufferD3D_Create(Frame& f);
Site S_grcVertexBufferD3D_Create = { "grcVertexBufferD3D", "Create", 0x0064F870, 6, { 0x53, 0x56, 0x33, 0xC9, 0x8B, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_Create), 0, true };
u32 __cdecl H_grcVertexBufferD3D_Create(Frame& f) {
    Count(S_grcVertexBufferD3D_Create);
    // this en EAX.
    rage::grcVertexBufferD3D::Create(Ptr(f.eax), VertexBufferDeps());
    return 0;
}

u32 __cdecl H_grcVertexBufferD3D_CreateShadow(Frame& f);
Site S_grcVertexBufferD3D_CreateShadow = { "grcVertexBufferD3D", "CreateShadow", 0x0064F900, 5, { 0x51, 0x80, 0x7E, 0x07, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_CreateShadow), 0, true };
u32 __cdecl H_grcVertexBufferD3D_CreateShadow(Frame& f) {
    Count(S_grcVertexBufferD3D_CreateShadow);
    // this en ESI.
    rage::grcVertexBufferD3D::CreateShadow(Ptr(f.esi), VertexBufferDeps());
    return 0;
}

u32 __cdecl H_grcVertexBufferD3D_FreeShadow(Frame& f);
Site S_grcVertexBufferD3D_FreeShadow = { "grcVertexBufferD3D", "FreeShadow", 0x0064F950, 6, { 0x83, 0x7F, 0x20, 0x00, 0x74, 0x6A }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_FreeShadow), 0, true };
u32 __cdecl H_grcVertexBufferD3D_FreeShadow(Frame& f) {
    Count(S_grcVertexBufferD3D_FreeShadow);
    // this en EDI.
    rage::grcVertexBufferD3D::FreeShadow(Ptr(f.edi), VertexBufferDeps());
    return 0;
}

u8 __fastcall D_grcVertexBufferD3D_Lock(void* self, void*);
Site S_grcVertexBufferD3D_Lock = { "grcVertexBufferD3D", "Lock", 0x0064F9D0, 7, { 0x53, 0x8B, 0x1D, 0x68, 0xD2, 0xD4, 0x00 }, -1, 3, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_Lock), KeepMask(&D_grcVertexBufferD3D_Lock) };
u8 __fastcall D_grcVertexBufferD3D_Lock(void* self, void*) {
    Count(S_grcVertexBufferD3D_Lock);
    return rage::grcVertexBufferD3D::Lock(self, VertexBufferDeps());
}

u8 __fastcall D_grcVertexBufferD3D_LockReadOnly(void* self, void*);
Site S_grcVertexBufferD3D_LockReadOnly = { "grcVertexBufferD3D", "LockReadOnly", 0x0064FAC0, 7, { 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x06, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_LockReadOnly), KeepMask(&D_grcVertexBufferD3D_LockReadOnly) };
u8 __fastcall D_grcVertexBufferD3D_LockReadOnly(void* self, void*) {
    Count(S_grcVertexBufferD3D_LockReadOnly);
    return rage::grcVertexBufferD3D::LockReadOnly(self, VertexBufferDeps());
}

u8 __fastcall D_grcVertexBufferD3D_LockNoWait(void* self, void*);
Site S_grcVertexBufferD3D_LockNoWait = { "grcVertexBufferD3D", "LockNoWait", 0x0064FB70, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_LockNoWait), KeepMask(&D_grcVertexBufferD3D_LockNoWait) };
u8 __fastcall D_grcVertexBufferD3D_LockNoWait(void* self, void*) {
    Count(S_grcVertexBufferD3D_LockNoWait);
    return rage::grcVertexBufferD3D::LockNoWait(self, VertexBufferDeps());
}

bool __fastcall D_grcVertexBufferD3D_Unlock(void* self, void*);
Site S_grcVertexBufferD3D_Unlock = { "grcVertexBufferD3D", "Unlock", 0x0064FC00, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_Unlock), KeepMask(&D_grcVertexBufferD3D_Unlock) };
bool __fastcall D_grcVertexBufferD3D_Unlock(void* self, void*) {
    Count(S_grcVertexBufferD3D_Unlock);
    return rage::grcVertexBufferD3D::Unlock(self, VertexBufferDeps());
}

bool __fastcall D_grcVertexBufferD3D_Release(void* self, void*);
Site S_grcVertexBufferD3D_Release = { "grcVertexBufferD3D", "Release", 0x0064FD30, 7, { 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x1C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_Release), KeepMask(&D_grcVertexBufferD3D_Release) };
bool __fastcall D_grcVertexBufferD3D_Release(void* self, void*) {
    Count(S_grcVertexBufferD3D_Release);
    return rage::grcVertexBufferD3D::Release(self, VertexBufferDeps());
}

bool __fastcall D_grcVertexBufferD3D_Restore(void* self, void*);
Site S_grcVertexBufferD3D_Restore = { "grcVertexBufferD3D", "Restore", 0x0064FDA0, 7, { 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x1C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_Restore), KeepMask(&D_grcVertexBufferD3D_Restore) };
bool __fastcall D_grcVertexBufferD3D_Restore(void* self, void*) {
    Count(S_grcVertexBufferD3D_Restore);
    return rage::grcVertexBufferD3D::Restore(self, VertexBufferDeps());
}

u32 __cdecl H_grcVertexBufferD3D_Upload(Frame& f);
Site S_grcVertexBufferD3D_Upload = { "grcVertexBufferD3D", "Upload", 0x0064FDC0, 8, { 0x51, 0x56, 0x8B, 0xF0, 0x83, 0x7E, 0x1C, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_Upload), 0, true };
u32 __cdecl H_grcVertexBufferD3D_Upload(Frame& f) {
    Count(S_grcVertexBufferD3D_Upload);
    // this en EAX.
    rage::grcVertexBufferD3D::Upload(Ptr(f.eax), VertexBufferDeps());
    return 0;
}

u32 __fastcall D_grcVertexBufferD3D_ParentDeletingDestructor(void* self, void*, u32 a0);
Site S_grcVertexBufferD3D_ParentDeletingDestructor = { "grcVertexBufferD3D", "ParentDeletingDestructor", 0x0063C740, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0x01, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_grcVertexBufferD3D_ParentDeletingDestructor), KeepMask(&D_grcVertexBufferD3D_ParentDeletingDestructor) };
u32 __fastcall D_grcVertexBufferD3D_ParentDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_grcVertexBufferD3D_ParentDeletingDestructor);
    return abi::Address(rage::grcVertexBufferD3D::ParentDeletingDestructor(self, a0, VertexBufferDeps()));
}

u32 __cdecl H_grcVertexBufferD3D_ParentDestructor(Frame& f);
Site S_grcVertexBufferD3D_ParentDestructor = { "grcVertexBufferD3D", "ParentDestructor", 0x0063C900, 5, { 0x8B, 0x46, 0x10, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_grcVertexBufferD3D_ParentDestructor), 0, true };
u32 __cdecl H_grcVertexBufferD3D_ParentDestructor(Frame& f) {
    Count(S_grcVertexBufferD3D_ParentDestructor);
    // this en ESI.
    rage::grcVertexBufferD3D::ParentDestructor(Ptr(f.esi), VertexBufferDeps());
    return 0;
}

}  // namespace

extern Site* const Batch12Sites[] = {
    &S_audRandomizedSound_Constructor,
    &S_audRandomizedSound_Destructor,
    &S_audRandomizedSound_Play,
    &S_audRandomizedSound_Prepare,
    &S_audRandomizedSound_ChooseVariation,
    &S_audRandomizedSound_DeletingDestructor,
    &S_audRandomizedSound_Initialise,
    &S_audMultitrackSound_Constructor,
    &S_audMultitrackSound_Destructor,
    &S_audMultitrackSound_DeletingDestructor,
    &S_sysTimeManager_ConstructStaticInstance,
    &S_sysTimeManager_ScalarDeletingDestructor,
    &S_sysTimeManager_Reset,
    &S_sysTimeManager_Update,
    &S_grcVertexBufferD3D_RestoreAll,
    &S_grcVertexBufferD3D_Constructor,
    &S_grcVertexBufferD3D_DeletingDestructor,
    &S_grcVertexBufferD3D_ResourceConstructor,
    &S_grcVertexBufferD3D_Destructor,
    &S_grcVertexBufferD3D_ReleaseBuffer,
    &S_grcVertexBufferD3D_Create,
    &S_grcVertexBufferD3D_CreateShadow,
    &S_grcVertexBufferD3D_FreeShadow,
    &S_grcVertexBufferD3D_Lock,
    &S_grcVertexBufferD3D_LockReadOnly,
    &S_grcVertexBufferD3D_LockNoWait,
    &S_grcVertexBufferD3D_Unlock,
    &S_grcVertexBufferD3D_Release,
    &S_grcVertexBufferD3D_Restore,
    &S_grcVertexBufferD3D_Upload,
    &S_grcVertexBufferD3D_ParentDeletingDestructor,
    &S_grcVertexBufferD3D_ParentDestructor,
};
extern const std::size_t Batch12SiteCount = 32;

}  // namespace reiv::hooks
