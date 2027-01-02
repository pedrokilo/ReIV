// Detours de audWrapperSound, audVariableCurveSound, fragDrawable, CVehicleFactoryNY y CAnimPlayer. ABI
// nativa de la original; la de registros va por manejador (Bridge.h). No guardan estado propio.
// Slot1/Slot2 de CAnimPlayer devuelven double: el resultado x87 queda en ST0 sin redondear a simple.
#include "Replacements.h"
#include "ReplacementsBatch11.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::audWrapperSoundDependencies& WrapperSoundDeps() {
    static const rage::audWrapperSoundDependencies deps = MakeaudWrapperSoundDependencies();
    return deps;
}
const rage::audVariableCurveSoundDependencies& CurveSoundDeps() {
    static const rage::audVariableCurveSoundDependencies deps = MakeaudVariableCurveSoundDependencies();
    return deps;
}
const rage::fragDrawableDependencies& FragDeps() {
    static const rage::fragDrawableDependencies deps = MakefragDrawableDependencies();
    return deps;
}
const game::CVehicleFactoryNYDependencies& VehicleFactoryDeps() {
    static const game::CVehicleFactoryNYDependencies deps = MakeCVehicleFactoryNYDependencies();
    return deps;
}
const game::CAnimPlayerDependencies& AnimPlayerDeps() {
    static const game::CAnimPlayerDependencies deps = MakeCAnimPlayerDependencies();
    return deps;
}

u32 __fastcall D_audWrapperSound_Constructor(void* self, void*);
Site S_audWrapperSound_Constructor = { "audWrapperSound", "Constructor", 0x00D02AB0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0xE0, 0xFD, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audWrapperSound_Constructor), KeepMask(&D_audWrapperSound_Constructor) };
u32 __fastcall D_audWrapperSound_Constructor(void* self, void*) {
    Count(S_audWrapperSound_Constructor);
    return abi::Address(rage::audWrapperSound::Constructor(self, WrapperSoundDeps()));
}

void __fastcall D_audWrapperSound_Destructor(void* self, void*);
Site S_audWrapperSound_Destructor = { "audWrapperSound", "Destructor", 0x00D02AD0, 7, { 0x56, 0x8B, 0xF1, 0xF6, 0x46, 0x39, 0x40 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audWrapperSound_Destructor), KeepMask(&D_audWrapperSound_Destructor) };
void __fastcall D_audWrapperSound_Destructor(void* self, void*) {
    Count(S_audWrapperSound_Destructor);
    rage::audWrapperSound::Destructor(self, WrapperSoundDeps());
}

bool __fastcall D_audWrapperSound_Initialise(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_audWrapperSound_Initialise = { "audWrapperSound", "Initialise", 0x00D02B30, 5, { 0x8B, 0x44, 0x24, 0x04, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audWrapperSound_Initialise), KeepMask(&D_audWrapperSound_Initialise) };
bool __fastcall D_audWrapperSound_Initialise(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_audWrapperSound_Initialise);
    return rage::audWrapperSound::Initialise(self, a0, a1, a2, WrapperSoundDeps());
}

u32 __fastcall D_audWrapperSound_DeletingDestructor(void* self, void*, u32 a0);
Site S_audWrapperSound_DeletingDestructor = { "audWrapperSound", "DeletingDestructor", 0x00D02D40, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0xFD, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audWrapperSound_DeletingDestructor), KeepMask(&D_audWrapperSound_DeletingDestructor) };
u32 __fastcall D_audWrapperSound_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_audWrapperSound_DeletingDestructor);
    return abi::Address(rage::audWrapperSound::DeletingDestructor(self, a0, WrapperSoundDeps()));
}

u32 __fastcall D_audVariableCurveSound_Construct(void* self, void*);
Site S_audVariableCurveSound_Construct = { "audVariableCurveSound", "Construct", 0x00CFDE20, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0x2C, 0xFE, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audVariableCurveSound_Construct), KeepMask(&D_audVariableCurveSound_Construct) };
u32 __fastcall D_audVariableCurveSound_Construct(void* self, void*) {
    Count(S_audVariableCurveSound_Construct);
    return abi::Address(rage::audVariableCurveSound::Construct(self, CurveSoundDeps()));
}

bool __fastcall D_audVariableCurveSound_Slot7(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_audVariableCurveSound_Slot7 = { "audVariableCurveSound", "Slot7", 0x00CFDE40, 5, { 0x8B, 0x44, 0x24, 0x04, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audVariableCurveSound_Slot7), KeepMask(&D_audVariableCurveSound_Slot7) };
bool __fastcall D_audVariableCurveSound_Slot7(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_audVariableCurveSound_Slot7);
    return rage::audVariableCurveSound::Slot7(self, a0, a1, a2, CurveSoundDeps());
}

u32 __fastcall D_audVariableCurveSound_DeletingDestructor(void* self, void*, u32 a0);
Site S_audVariableCurveSound_DeletingDestructor = { "audVariableCurveSound", "DeletingDestructor", 0x00CFE1B0, 7, { 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x48 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_audVariableCurveSound_DeletingDestructor), KeepMask(&D_audVariableCurveSound_DeletingDestructor) };
u32 __fastcall D_audVariableCurveSound_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_audVariableCurveSound_DeletingDestructor);
    return abi::Address(rage::audVariableCurveSound::DeletingDestructor(self, a0, CurveSoundDeps()));
}

u32 __fastcall D_fragDrawable_DeletingDestructor(void* self, void*, u32 a0);
Site S_fragDrawable_DeletingDestructor = { "fragDrawable", "DeletingDestructor", 0x00552200, 8, { 0x57, 0x8B, 0xF9, 0xE8, 0x28, 0x00, 0x00, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fragDrawable_DeletingDestructor), KeepMask(&D_fragDrawable_DeletingDestructor) };
u32 __fastcall D_fragDrawable_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_fragDrawable_DeletingDestructor);
    return abi::Address(rage::fragDrawable::DeletingDestructor(self, a0, FragDeps()));
}

u32 __fastcall D_fragDrawable_FindByName(void* self, void*, u32 a0);
Site S_fragDrawable_FindByName = { "fragDrawable", "FindByName", 0x005524E0, 8, { 0x8B, 0x44, 0x24, 0x04, 0x89, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fragDrawable_FindByName), KeepMask(&D_fragDrawable_FindByName) };
u32 __fastcall D_fragDrawable_FindByName(void* self, void*, u32 a0) {
    Count(S_fragDrawable_FindByName);
    return rage::fragDrawable::FindByName(self, a0, FragDeps());
}

u32 __fastcall D_fragDrawable_Load(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_fragDrawable_Load = { "fragDrawable", "Load", 0x00552E80, 5, { 0xE9, 0x7B, 0x26, 0x0E, 0x00 }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fragDrawable_Load), KeepMask(&D_fragDrawable_Load) };
u32 __fastcall D_fragDrawable_Load(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_fragDrawable_Load);
    return rage::fragDrawable::Load(self, a0, a1, a2, FragDeps());
}

u32 __cdecl H_fragDrawable_ResourceConstructor(Frame& f);
Site S_fragDrawable_ResourceConstructor = { "fragDrawable", "ResourceConstructor", 0x00552F20, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_fragDrawable_ResourceConstructor), 0, true };
u32 __cdecl H_fragDrawable_ResourceConstructor(Frame& f) {
    Count(S_fragDrawable_ResourceConstructor);
    // this en ECX, argumento en EAX y datResource en EDI; devuelve this.
    f.eax = U32(rage::fragDrawable::ResourceConstructor(Ptr(f.ecx), f.eax, Ptr<const void>(f.edi), FragDeps()));
    return 0;
}

u32 __fastcall D_CVehicleFactoryNY_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CVehicleFactoryNY_ScalarDeletingDestructor = { "CVehicleFactoryNY", "ScalarDeletingDestructor", 0x00443D30, 9, { 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x50, 0xED, 0xE9, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_CVehicleFactoryNY_ScalarDeletingDestructor), KeepMask(&D_CVehicleFactoryNY_ScalarDeletingDestructor) };
u32 __fastcall D_CVehicleFactoryNY_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CVehicleFactoryNY_ScalarDeletingDestructor);
    return abi::Address(game::CVehicleFactoryNY::ScalarDeletingDestructor(self, a0, VehicleFactoryDeps()));
}

u32 __fastcall D_CVehicleFactoryNY_CreateVehicle(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3);
Site S_CVehicleFactoryNY_CreateVehicle = { "CVehicleFactoryNY", "CreateVehicle", 0x00443D60, 6, { 0x55, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CVehicleFactoryNY_CreateVehicle), KeepMask(&D_CVehicleFactoryNY_CreateVehicle) };
u32 __fastcall D_CVehicleFactoryNY_CreateVehicle(void* self, void*, u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_CVehicleFactoryNY_CreateVehicle);
    return abi::Address(game::CVehicleFactoryNY::CreateVehicle(self, a0, a1, abi::Pointer(a2), a3, VehicleFactoryDeps()));
}

u32 __fastcall D_CVehicleFactoryNY_Slot3(void* self, void*, u32 a0);
Site S_CVehicleFactoryNY_Slot3 = { "CVehicleFactoryNY", "Slot3", 0x00443F50, 5, { 0xA1, 0x10, 0xE0, 0x08, 0x01 }, -1, 1, false, nullptr,
    reinterpret_cast<void*>(&D_CVehicleFactoryNY_Slot3), KeepMask(&D_CVehicleFactoryNY_Slot3) };
u32 __fastcall D_CVehicleFactoryNY_Slot3(void* self, void*, u32 a0) {
    Count(S_CVehicleFactoryNY_Slot3);
    return game::CVehicleFactoryNY::Slot3(a0, VehicleFactoryDeps());
}

u32 __fastcall D_CVehicleFactoryNY_Slot4(void* self, void*, u32 a0);
Site S_CVehicleFactoryNY_Slot4 = { "CVehicleFactoryNY", "Slot4", 0x00443F60, 11, { 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x04, 0x85, 0x10, 0xE0, 0x08, 0x01 }, -1, 7, false, nullptr,
    reinterpret_cast<void*>(&D_CVehicleFactoryNY_Slot4), KeepMask(&D_CVehicleFactoryNY_Slot4) };
u32 __fastcall D_CVehicleFactoryNY_Slot4(void* self, void*, u32 a0) {
    Count(S_CVehicleFactoryNY_Slot4);
    return game::CVehicleFactoryNY::Slot4(a0, VehicleFactoryDeps());
}

u32 __fastcall D_CVehicleFactoryNY_Slot5(void* self, void*, u32 a0, u32 a1, u32 a2);
Site S_CVehicleFactoryNY_Slot5 = { "CVehicleFactoryNY", "Slot5", 0x00443F70, 5, { 0x8B, 0x54, 0x24, 0x04, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CVehicleFactoryNY_Slot5), KeepMask(&D_CVehicleFactoryNY_Slot5) };
u32 __fastcall D_CVehicleFactoryNY_Slot5(void* self, void*, u32 a0, u32 a1, u32 a2) {
    Count(S_CVehicleFactoryNY_Slot5);
    return game::CVehicleFactoryNY::Slot5(self, static_cast<const char*>(abi::Pointer(a0)), static_cast<u32*>(abi::Pointer(a1)), static_cast<u32*>(abi::Pointer(a2)), VehicleFactoryDeps());
}

u32 __fastcall D_CAnimPlayer_Reset(void* self, void*);
Site S_CAnimPlayer_Reset = { "CAnimPlayer", "Reset", 0x00A4C280, 8, { 0xF3, 0x0F, 0x10, 0x05, 0xD4, 0xDE, 0xEB, 0x00 }, -1, 4, false, nullptr,
    reinterpret_cast<void*>(&D_CAnimPlayer_Reset), KeepMask(&D_CAnimPlayer_Reset) };
u32 __fastcall D_CAnimPlayer_Reset(void* self, void*) {
    Count(S_CAnimPlayer_Reset);
    return game::CAnimPlayer::Reset(self, AnimPlayerDeps());
}

double __fastcall D_CAnimPlayer_Slot1(void* self, void*);
Site S_CAnimPlayer_Slot1 = { "CAnimPlayer", "Slot1", 0x00A4C3B0, 6, { 0x51, 0xF3, 0x0F, 0x10, 0x41, 0x2C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CAnimPlayer_Slot1), KeepMask(&D_CAnimPlayer_Slot1) };
double __fastcall D_CAnimPlayer_Slot1(void* self, void*) {
    Count(S_CAnimPlayer_Slot1);
    return game::CAnimPlayer::Slot1(self, AnimPlayerDeps());
}

double __fastcall D_CAnimPlayer_Slot2(void* self, void*);
Site S_CAnimPlayer_Slot2 = { "CAnimPlayer", "Slot2", 0x00A4D670, 6, { 0x51, 0xF3, 0x0F, 0x10, 0x41, 0x30 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CAnimPlayer_Slot2), KeepMask(&D_CAnimPlayer_Slot2) };
double __fastcall D_CAnimPlayer_Slot2(void* self, void*) {
    Count(S_CAnimPlayer_Slot2);
    return game::CAnimPlayer::Slot2(self, AnimPlayerDeps());
}

u32 __fastcall D_CAnimPlayer_Construct(void* self, void*);
Site S_CAnimPlayer_Construct = { "CAnimPlayer", "Construct", 0x00A4D920, 10, { 0x56, 0x57, 0x8B, 0xF9, 0xC7, 0x07, 0xB8, 0xAC, 0xD8, 0x00 }, -1, 6, false, nullptr,
    reinterpret_cast<void*>(&D_CAnimPlayer_Construct), KeepMask(&D_CAnimPlayer_Construct) };
u32 __fastcall D_CAnimPlayer_Construct(void* self, void*) {
    Count(S_CAnimPlayer_Construct);
    return abi::Address(game::CAnimPlayer::Construct(self, AnimPlayerDeps()));
}

u32 __fastcall D_CAnimPlayer_Destruct(void* self, void*);
Site S_CAnimPlayer_Destruct = { "CAnimPlayer", "Destruct", 0x00A4D980, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CAnimPlayer_Destruct), KeepMask(&D_CAnimPlayer_Destruct) };
u32 __fastcall D_CAnimPlayer_Destruct(void* self, void*) {
    Count(S_CAnimPlayer_Destruct);
    return game::CAnimPlayer::Destruct(self, AnimPlayerDeps());
}

u32 __fastcall D_CAnimPlayer_ScalarDeletingDestructor(void* self, void*, u32 a0);
Site S_CAnimPlayer_ScalarDeletingDestructor = { "CAnimPlayer", "ScalarDeletingDestructor", 0x00A4DC50, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0xFD, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CAnimPlayer_ScalarDeletingDestructor), KeepMask(&D_CAnimPlayer_ScalarDeletingDestructor) };
u32 __fastcall D_CAnimPlayer_ScalarDeletingDestructor(void* self, void*, u32 a0) {
    Count(S_CAnimPlayer_ScalarDeletingDestructor);
    return abi::Address(game::CAnimPlayer::ScalarDeletingDestructor(self, a0, AnimPlayerDeps()));
}

}  // namespace

extern Site* const Batch11Sites[] = {
    &S_audWrapperSound_Constructor,
    &S_audWrapperSound_Destructor,
    &S_audWrapperSound_Initialise,
    &S_audWrapperSound_DeletingDestructor,
    &S_audVariableCurveSound_Construct,
    &S_audVariableCurveSound_Slot7,
    &S_audVariableCurveSound_DeletingDestructor,
    &S_fragDrawable_DeletingDestructor,
    &S_fragDrawable_FindByName,
    &S_fragDrawable_Load,
    &S_fragDrawable_ResourceConstructor,
    &S_CVehicleFactoryNY_ScalarDeletingDestructor,
    &S_CVehicleFactoryNY_CreateVehicle,
    &S_CVehicleFactoryNY_Slot3,
    &S_CVehicleFactoryNY_Slot4,
    &S_CVehicleFactoryNY_Slot5,
    &S_CAnimPlayer_Reset,
    &S_CAnimPlayer_Slot1,
    &S_CAnimPlayer_Slot2,
    &S_CAnimPlayer_Construct,
    &S_CAnimPlayer_Destruct,
    &S_CAnimPlayer_ScalarDeletingDestructor,
};
extern const std::size_t Batch11SiteCount = 22;

}  // namespace reiv::hooks
