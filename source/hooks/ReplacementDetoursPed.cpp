// Detours de las ranuras de CPed (incluidas las que CPlayerPed hereda: mismo cuerpo,
// un solo hook). Cada uno tiene la ABI nativa de la original (ECX = objeto, RET n).
#include "Replacements.h"

namespace reiv::hooks {
namespace {
using game::CPed;
using u32 = std::uint32_t;
const game::PedSlotDependencies& PedDeps() {
    static const game::PedSlotDependencies deps = MakePedSlotDependencies();
    return deps;
}

std::uint8_t __fastcall D_CPed_ReturnFalseSlot9(void* self, void*);
Site S_CPed_ReturnFalseSlot9 = { "CPed", "ReturnFalseSlot9", 0x005FDCD0, 5, { 0x32, 0xC0, 0xC3, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnFalseSlot9) };
std::uint8_t __fastcall D_CPed_ReturnFalseSlot9(void* self, void*) {
    if (Count(S_CPed_ReturnFalseSlot9))
        return ShadowRead<std::uint8_t>(S_CPed_ReturnFalseSlot9, [&] { return CPed::ReturnFalseSlot9(); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(S_CPed_ReturnFalseSlot9.trampoline)(self, nullptr); });
    return CPed::ReturnFalseSlot9();
}

void __fastcall D_CPed_SetFlag24Bit5AndForward(void* self, void*, std::uint32_t argument);
Site S_CPed_SetFlag24Bit5AndForward = { "CPed", "SetFlag24Bit5AndForward", 0x0089E4B0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetFlag24Bit5AndForward) };
void __fastcall D_CPed_SetFlag24Bit5AndForward(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_SetFlag24Bit5AndForward);
    CPed::SetFlag24Bit5AndForward(self, argument);
}

void __fastcall D_CPed_ForwardToObjects7C0(void* self, void*, std::uint32_t argument);
Site S_CPed_ForwardToObjects7C0 = { "CPed", "ForwardToObjects7C0", 0x0089C560, 10, { 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0xC0, 0x07, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardToObjects7C0) };
void __fastcall D_CPed_ForwardToObjects7C0(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_ForwardToObjects7C0);
    CPed::ForwardToObjects7C0(self, argument);
}

float __fastcall D_CPed_GetHeightWithOffsetFC(void* self, void*);
Site S_CPed_GetHeightWithOffsetFC = { "CPed", "GetHeightWithOffsetFC", 0x009E0490, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetHeightWithOffsetFC) };
float __fastcall D_CPed_GetHeightWithOffsetFC(void* self, void*) {
    Count(S_CPed_GetHeightWithOffsetFC);
    return CPed::GetHeightWithOffsetFC(self, PedDeps());
}

const void* __fastcall D_CPed_GetMatrixRow20(void* self, void*);
Site S_CPed_GetMatrixRow20 = { "CPed", "GetMatrixRow20", 0x009E0660, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetMatrixRow20) };
const void* __fastcall D_CPed_GetMatrixRow20(void* self, void*) {
    Count(S_CPed_GetMatrixRow20);
    return CPed::GetMatrixRow20(self, PedDeps());
}

const void* __fastcall D_CPed_GetMatrixRow10(void* self, void*);
Site S_CPed_GetMatrixRow10 = { "CPed", "GetMatrixRow10", 0x009E0690, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetMatrixRow10) };
const void* __fastcall D_CPed_GetMatrixRow10(void* self, void*) {
    Count(S_CPed_GetMatrixRow10);
    return CPed::GetMatrixRow10(self, PedDeps());
}

std::uint8_t __fastcall D_CPed_ReturnTrueSlot28(void* self, void*);
Site S_CPed_ReturnTrueSlot28 = { "CPed", "ReturnTrueSlot28", 0x00707920, 5, { 0xB0, 0x01, 0xC3, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnTrueSlot28) };
std::uint8_t __fastcall D_CPed_ReturnTrueSlot28(void* self, void*) {
    if (Count(S_CPed_ReturnTrueSlot28))
        return ShadowRead<std::uint8_t>(S_CPed_ReturnTrueSlot28, [&] { return CPed::ReturnTrueSlot28(); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(S_CPed_ReturnTrueSlot28.trampoline)(self, nullptr); });
    return CPed::ReturnTrueSlot28();
}

std::uint8_t __fastcall D_CPed_ReturnFalseSlot30(void* self, void*, u32 unused0, u32 unused1, u32 unused2);
Site S_CPed_ReturnFalseSlot30 = { "CPed", "ReturnFalseSlot30", 0x00447970, 5, { 0x32, 0xC0, 0xC2, 0x0C, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnFalseSlot30) };
std::uint8_t __fastcall D_CPed_ReturnFalseSlot30(void* self, void*, u32 unused0, u32 unused1, u32 unused2) {
    if (Count(S_CPed_ReturnFalseSlot30))
        return ShadowRead<std::uint8_t>(S_CPed_ReturnFalseSlot30, [&] { return CPed::ReturnFalseSlot30(); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*, u32, u32, u32)>(S_CPed_ReturnFalseSlot30.trampoline)(self, nullptr, unused0, unused1, unused2); });
    return CPed::ReturnFalseSlot30();
}

void __fastcall D_CPed_EmptySlot37(void* self, void*, u32 unused0);
Site S_CPed_EmptySlot37 = { "CPed", "EmptySlot37", 0x00550FF0, 5, { 0xC2, 0x04, 0x00, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_EmptySlot37) };
void __fastcall D_CPed_EmptySlot37(void* self, void*, u32 unused0) {
    if (Count(S_CPed_EmptySlot37)) {
        InterlockedIncrement(&S_CPed_EmptySlot37.comparisons);
        reinterpret_cast<void(__fastcall*)(void*, void*, u32)>(S_CPed_EmptySlot37.trampoline)(self, nullptr, unused0);
        return;
    }
    CPed::EmptySlot37();
}

std::uint32_t __fastcall D_CPed_GetField7C4(void* self, void*);
Site S_CPed_GetField7C4 = { "CPed", "GetField7C4", 0x00447C10, 6, { 0x8B, 0x81, 0xC4, 0x07, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetField7C4) };
std::uint32_t __fastcall D_CPed_GetField7C4(void* self, void*) {
    if (Count(S_CPed_GetField7C4))
        return ShadowRead<std::uint32_t>(S_CPed_GetField7C4, [&] { return CPed::GetField7C4(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetField7C4.trampoline)(self, nullptr); });
    return CPed::GetField7C4(self);
}

std::uint32_t __fastcall D_CPed_GetField7BC(void* self, void*);
Site S_CPed_GetField7BC = { "CPed", "GetField7BC", 0x00447C00, 6, { 0x8B, 0x81, 0xBC, 0x07, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetField7BC) };
std::uint32_t __fastcall D_CPed_GetField7BC(void* self, void*) {
    if (Count(S_CPed_GetField7BC))
        return ShadowRead<std::uint32_t>(S_CPed_GetField7BC, [&] { return CPed::GetField7BC(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetField7BC.trampoline)(self, nullptr); });
    return CPed::GetField7BC(self);
}

void __fastcall D_CPed_EmptySlot49(void* self, void*);
Site S_CPed_EmptySlot49 = { "CPed", "EmptySlot49", 0x00549100, 5, { 0xC3, 0xCC, 0xCC, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_EmptySlot49) };
void __fastcall D_CPed_EmptySlot49(void* self, void*) {
    if (Count(S_CPed_EmptySlot49)) {
        InterlockedIncrement(&S_CPed_EmptySlot49.comparisons);
        reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CPed_EmptySlot49.trampoline)(self, nullptr);
        return;
    }
    CPed::EmptySlot49();
}

std::uint32_t __fastcall D_CPed_GetField21C(void* self, void*);
Site S_CPed_GetField21C = { "CPed", "GetField21C", 0x00447B90, 6, { 0x8B, 0x81, 0x1C, 0x02, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetField21C) };
std::uint32_t __fastcall D_CPed_GetField21C(void* self, void*) {
    if (Count(S_CPed_GetField21C))
        return ShadowRead<std::uint32_t>(S_CPed_GetField21C, [&] { return CPed::GetField21C(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetField21C.trampoline)(self, nullptr); });
    return CPed::GetField21C(self);
}

std::uint32_t __fastcall D_CPed_DispatchByByte6C(void* self, void*);
Site S_CPed_DispatchByByte6C = { "CPed", "DispatchByByte6C", 0x008AC520, 5, { 0x8B, 0x41, 0x6C, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DispatchByByte6C) };
std::uint32_t __fastcall D_CPed_DispatchByByte6C(void* self, void*) {
    Count(S_CPed_DispatchByByte6C);
    return CPed::DispatchByByte6C(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_GetInvertedBit3Field118(void* self, void*);
Site S_CPed_GetInvertedBit3Field118 = { "CPed", "GetInvertedBit3Field118", 0x00447B20, 6, { 0x8B, 0x81, 0x18, 0x01, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetInvertedBit3Field118) };
std::uint32_t __fastcall D_CPed_GetInvertedBit3Field118(void* self, void*) {
    if (Count(S_CPed_GetInvertedBit3Field118))
        return ShadowRead<std::uint32_t>(S_CPed_GetInvertedBit3Field118, [&] { return CPed::GetInvertedBit3Field118(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetInvertedBit3Field118.trampoline)(self, nullptr); });
    return CPed::GetInvertedBit3Field118(self);
}

void __fastcall D_CPed_SetVectorSlot2(void* self, void*, const void* input, std::uint8_t skipNotify, std::uint32_t argument);
Site S_CPed_SetVectorSlot2 = { "CPed", "SetVectorSlot2", 0x00A48E40, 5, { 0x8B, 0x41, 0x20, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetVectorSlot2) };
void __fastcall D_CPed_SetVectorSlot2(void* self, void*, const void* input, std::uint8_t skipNotify, std::uint32_t argument) {
    Count(S_CPed_SetVectorSlot2);
    CPed::SetVectorSlot2(self, input, skipNotify, argument);
}

void* __fastcall D_CPed_GetVectorSlot59(void* self, void*, void* output);
Site S_CPed_GetVectorSlot59 = { "CPed", "GetVectorSlot59", 0x00A477F0, 5, { 0xE8, 0x8B, 0xF8, 0xF9, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetVectorSlot59) };
void* __fastcall D_CPed_GetVectorSlot59(void* self, void*, void* output) {
    Count(S_CPed_GetVectorSlot59);
    return CPed::GetVectorSlot59(self, output, PedDeps());
}

std::uint32_t __fastcall D_CPed_ReturnOneSlot66(void* self, void*, u32 unused0, u32 unused1);
Site S_CPed_ReturnOneSlot66 = { "CPed", "ReturnOneSlot66", 0x00447B40, 5, { 0xB8, 0x01, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnOneSlot66) };
std::uint32_t __fastcall D_CPed_ReturnOneSlot66(void* self, void*, u32 unused0, u32 unused1) {
    if (Count(S_CPed_ReturnOneSlot66))
        return ShadowRead<std::uint32_t>(S_CPed_ReturnOneSlot66, [&] { return CPed::ReturnOneSlot66(); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, u32, u32)>(S_CPed_ReturnOneSlot66.trampoline)(self, nullptr, unused0, unused1); });
    return CPed::ReturnOneSlot66();
}

void __fastcall D_CPed_CopyBlock200(void* self, void*, const void* input);
Site S_CPed_CopyBlock200 = { "CPed", "CopyBlock200", 0x00447B50, 6, { 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_CopyBlock200) };
void __fastcall D_CPed_CopyBlock200(void* self, void*, const void* input) {
    if (Count(S_CPed_CopyBlock200)) {
        ShadowWrite<0x210>(S_CPed_CopyBlock200, self, [&](void* copy) { CPed::CopyBlock200(copy, input); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(S_CPed_CopyBlock200.trampoline)(self, nullptr, input); });
        return;
    }
    CPed::CopyBlock200(self, input);
}

void __fastcall D_CPed_SyncFlagsFromObjectB40(void* self, void*);
Site S_CPed_SyncFlagsFromObjectB40 = { "CPed", "SyncFlagsFromObjectB40", 0x0089DCE0, 7, { 0xF6, 0x81, 0x6C, 0x02, 0x00, 0x00, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SyncFlagsFromObjectB40) };
void __fastcall D_CPed_SyncFlagsFromObjectB40(void* self, void*) {
    Count(S_CPed_SyncFlagsFromObjectB40);
    CPed::SyncFlagsFromObjectB40(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot13(void* self, void*);
Site S_CPed_ForwardSlot13 = { "CPed", "ForwardSlot13", 0x00447BA0, 9, { 0x6A, 0x01, 0x6A, 0x00, 0xE8, 0x47, 0xB8, 0x45, 0x00 }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot13) };
std::uint32_t __fastcall D_CPed_ForwardSlot13(void* self, void*) {
    Count(S_CPed_ForwardSlot13);
    return CPed::ForwardSlot13(self, PedDeps());
}

std::uint8_t __fastcall D_CPed_RunDrawableCallsSlot16(void* self, void*);
Site S_CPed_RunDrawableCallsSlot16 = { "CPed", "RunDrawableCallsSlot16", 0x0089C520, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xC8, 0xB7, 0x14, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_RunDrawableCallsSlot16) };
std::uint8_t __fastcall D_CPed_RunDrawableCallsSlot16(void* self, void*) {
    Count(S_CPed_RunDrawableCallsSlot16);
    return CPed::RunDrawableCallsSlot16(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot17(void* self, void*);
Site S_CPed_ForwardSlot17 = { "CPed", "ForwardSlot17", 0x0089C5A0, 5, { 0xE9, 0xDB, 0xA4, 0x14, 0x00 }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot17) };
std::uint32_t __fastcall D_CPed_ForwardSlot17(void* self, void*) {
    Count(S_CPed_ForwardSlot17);
    return CPed::ForwardSlot17(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_RefreshObject224Slot32(void* self, void*);
Site S_CPed_RefreshObject224Slot32 = { "CPed", "RefreshObject224Slot32", 0x0089D360, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x24, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_RefreshObject224Slot32) };
std::uint32_t __fastcall D_CPed_RefreshObject224Slot32(void* self, void*) {
    Count(S_CPed_RefreshObject224Slot32);
    return CPed::RefreshObject224Slot32(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot38(void* self, void*);
Site S_CPed_ForwardSlot38 = { "CPed", "ForwardSlot38", 0x008A3EC0, 7, { 0x6A, 0x01, 0xE8, 0x29, 0x9A, 0xFF, 0xFF }, 3, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot38) };
std::uint32_t __fastcall D_CPed_ForwardSlot38(void* self, void*) {
    Count(S_CPed_ForwardSlot38);
    return CPed::ForwardSlot38(self, PedDeps());
}

void __fastcall D_CPed_ResetAndForwardSlot69(void* self, void*, std::uint32_t argument);
Site S_CPed_ResetAndForwardSlot69 = { "CPed", "ResetAndForwardSlot69", 0x008A9070, 8, { 0x0F, 0x57, 0xC0, 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ResetAndForwardSlot69) };
void __fastcall D_CPed_ResetAndForwardSlot69(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_ResetAndForwardSlot69);
    CPed::ResetAndForwardSlot69(self, argument, PedDeps());
}

std::uint32_t __fastcall D_CPed_DispatchRelatedSlot44(void* self, void*);
Site S_CPed_DispatchRelatedSlot44 = { "CPed", "DispatchRelatedSlot44", 0x008AAC30, 5, { 0x8B, 0x41, 0x38, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DispatchRelatedSlot44) };
std::uint32_t __fastcall D_CPed_DispatchRelatedSlot44(void* self, void*) {
    Count(S_CPed_DispatchRelatedSlot44);
    return CPed::DispatchRelatedSlot44(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot72(void* self, void*);
Site S_CPed_ForwardSlot72 = { "CPed", "ForwardSlot72", 0x009BE780, 5, { 0xE9, 0x1B, 0x21, 0xEE, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot72) };
std::uint32_t __fastcall D_CPed_ForwardSlot72(void* self, void*) {
    Count(S_CPed_ForwardSlot72);
    return CPed::ForwardSlot72(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_LookupIndex48Slot7(void* self, void*);
Site S_CPed_LookupIndex48Slot7 = { "CPed", "LookupIndex48Slot7", 0x009E0410, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x48 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_LookupIndex48Slot7) };
std::uint32_t __fastcall D_CPed_LookupIndex48Slot7(void* self, void*) {
    Count(S_CPed_LookupIndex48Slot7);
    return CPed::LookupIndex48Slot7(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ReleaseIndex48Slot8(void* self, void*);
Site S_CPed_ReleaseIndex48Slot8 = { "CPed", "ReleaseIndex48Slot8", 0x009E0440, 7, { 0x53, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x48 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseIndex48Slot8) };
std::uint32_t __fastcall D_CPed_ReleaseIndex48Slot8(void* self, void*) {
    Count(S_CPed_ReleaseIndex48Slot8);
    return CPed::ReleaseIndex48Slot8(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_TransformSlot20(void* self, void*, void* output);
Site S_CPed_TransformSlot20 = { "CPed", "TransformSlot20", 0x009E05C0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TransformSlot20) };
std::uint32_t __fastcall D_CPed_TransformSlot20(void* self, void*, void* output) {
    Count(S_CPed_TransformSlot20);
    return CPed::TransformSlot20(self, output, PedDeps());
}

float __fastcall D_CPed_TransformAndHeightSlot23(void* self, void*, void* output);
Site S_CPed_TransformAndHeightSlot23 = { "CPed", "TransformAndHeightSlot23", 0x009E0610, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TransformAndHeightSlot23) };
float __fastcall D_CPed_TransformAndHeightSlot23(void* self, void*, void* output) {
    Count(S_CPed_TransformAndHeightSlot23);
    return CPed::TransformAndHeightSlot23(self, output, PedDeps());
}

std::uint32_t __fastcall D_CPed_FilterArgumentSlot15(void* self, void*, std::uint32_t argument);
Site S_CPed_FilterArgumentSlot15 = { "CPed", "FilterArgumentSlot15", 0x009E69E0, 5, { 0x56, 0x8D, 0x44, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_FilterArgumentSlot15) };
std::uint32_t __fastcall D_CPed_FilterArgumentSlot15(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_FilterArgumentSlot15);
    return CPed::FilterArgumentSlot15(self, argument, PedDeps());
}

void __fastcall D_CPed_DetachObject1BCSlot68(void* self, void*);
Site S_CPed_DetachObject1BCSlot68 = { "CPed", "DetachObject1BCSlot68", 0x00A48550, 10, { 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x8F, 0xBC, 0x01, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DetachObject1BCSlot68) };
void __fastcall D_CPed_DetachObject1BCSlot68(void* self, void*) {
    Count(S_CPed_DetachObject1BCSlot68);
    CPed::DetachObject1BCSlot68(self, PedDeps());
}

void __fastcall D_CPed_NotifyObject38Slot43(void* self, void*);
Site S_CPed_NotifyObject38Slot43 = { "CPed", "NotifyObject38Slot43", 0x0089C100, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x38 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_NotifyObject38Slot43) };
void __fastcall D_CPed_NotifyObject38Slot43(void* self, void*) {
    Count(S_CPed_NotifyObject38Slot43);
    CPed::NotifyObject38Slot43(self, PedDeps());
}

void __fastcall D_CPed_CollectRelatedSlot46(void* self, void*, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra);
Site S_CPed_CollectRelatedSlot46 = { "CPed", "CollectRelatedSlot46", 0x0089C200, 5, { 0x8B, 0x44, 0x24, 0x10, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CollectRelatedSlot46) };
void __fastcall D_CPed_CollectRelatedSlot46(void* self, void*, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra) {
    Count(S_CPed_CollectRelatedSlot46);
    CPed::CollectRelatedSlot46(self, array, count, limit, extra, PedDeps());
}

void __fastcall D_CPed_CheckObject7C4Slot57(void* self, void*, std::uint32_t first, std::uint32_t second);
Site S_CPed_CheckObject7C4Slot57 = { "CPed", "CheckObject7C4Slot57", 0x0089EFE0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CheckObject7C4Slot57) };
void __fastcall D_CPed_CheckObject7C4Slot57(void* self, void*, std::uint32_t first, std::uint32_t second) {
    Count(S_CPed_CheckObject7C4Slot57);
    CPed::CheckObject7C4Slot57(self, first, second, PedDeps());
}

void __fastcall D_CPed_CheckDistance7C4Slot45(void* self, void*, std::uint32_t reset);
Site S_CPed_CheckDistance7C4Slot45 = { "CPed", "CheckDistance7C4Slot45", 0x0089F050, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CheckDistance7C4Slot45) };
void __fastcall D_CPed_CheckDistance7C4Slot45(void* self, void*, std::uint32_t reset) {
    Count(S_CPed_CheckDistance7C4Slot45);
    CPed::CheckDistance7C4Slot45(self, reset, PedDeps());
}

std::uint32_t __fastcall D_CPed_UpdateMember80Slot54(void* self, void*);
Site S_CPed_UpdateMember80Slot54 = { "CPed", "UpdateMember80Slot54", 0x008A3250, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateMember80Slot54) };
std::uint32_t __fastcall D_CPed_UpdateMember80Slot54(void* self, void*) {
    Count(S_CPed_UpdateMember80Slot54);
    return CPed::UpdateMember80Slot54(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_PreUpdateSlot33(void* self, void*);
Site S_CPed_PreUpdateSlot33 = { "CPed", "PreUpdateSlot33", 0x008A3850, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0x0B, 0xBA, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_PreUpdateSlot33) };
std::uint32_t __fastcall D_CPed_PreUpdateSlot33(void* self, void*) {
    Count(S_CPed_PreUpdateSlot33);
    return CPed::PreUpdateSlot33(self, PedDeps());
}

void* __fastcall D_CPed_TransformPointSlot21(void* self, void*, void* output);
Site S_CPed_TransformPointSlot21 = { "CPed", "TransformPointSlot21", 0x009E04D0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TransformPointSlot21) };
void* __fastcall D_CPed_TransformPointSlot21(void* self, void*, void* output) {
    Count(S_CPed_TransformPointSlot21);
    return CPed::TransformPointSlot21(self, output, PedDeps());
}

void __fastcall D_CPed_CollectFromMembersSlot18(void* self, void*, void* argument);
Site S_CPed_CollectFromMembersSlot18 = { "CPed", "CollectFromMembersSlot18", 0x009E18A0, 6, { 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CollectFromMembersSlot18) };
void __fastcall D_CPed_CollectFromMembersSlot18(void* self, void*, void* argument) {
    Count(S_CPed_CollectFromMembersSlot18);
    CPed::CollectFromMembersSlot18(self, argument, PedDeps());
}

void __fastcall D_CPed_ReleaseList70Slot6(void* self, void*);
Site S_CPed_ReleaseList70Slot6 = { "CPed", "ReleaseList70Slot6", 0x009E1ED0, 6, { 0x57, 0x8B, 0xF9, 0x8B, 0x47, 0x28 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseList70Slot6) };
void __fastcall D_CPed_ReleaseList70Slot6(void* self, void*) {
    Count(S_CPed_ReleaseList70Slot6);
    CPed::ReleaseList70Slot6(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_SetMatrixSlot1(void* self, void*, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument);
Site S_CPed_SetMatrixSlot1 = { "CPed", "SetMatrixSlot1", 0x00A48EB0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetMatrixSlot1) };
std::uint32_t __fastcall D_CPed_SetMatrixSlot1(void* self, void*, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument) {
    Count(S_CPed_SetMatrixSlot1);
    return CPed::SetMatrixSlot1(self, matrix, skipNotify, argument, PedDeps());
}

std::uint32_t __fastcall D_CPed_UpdateFlags118Slot64(void* self, void*);
Site S_CPed_UpdateFlags118Slot64 = { "CPed", "UpdateFlags118Slot64", 0x00A49650, 9, { 0x51, 0x56, 0x8B, 0xF1, 0xC6, 0x44, 0x24, 0x04, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateFlags118Slot64) };
std::uint32_t __fastcall D_CPed_UpdateFlags118Slot64(void* self, void*) {
    Count(S_CPed_UpdateFlags118Slot64);
    return CPed::UpdateFlags118Slot64(self, PedDeps());
}

void* __fastcall D_CPed_DeletingSlot0(void* self, void*, std::uint32_t flags);
Site S_CPed_DeletingSlot0 = { "CPed", "DeletingSlot0", 0x008ACAC0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0xF7, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DeletingSlot0) };
void* __fastcall D_CPed_DeletingSlot0(void* self, void*, std::uint32_t flags) {
    Count(S_CPed_DeletingSlot0);
    return CPed::DeletingSlot0(self, flags, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot14(void* self, void*, std::uint32_t argument);
Site S_CPed_ForwardSlot14 = { "CPed", "ForwardSlot14", 0x008AC500, 6, { 0x8B, 0x44, 0x24, 0x04, 0x6A, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot14) };
std::uint32_t __fastcall D_CPed_ForwardSlot14(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_ForwardSlot14);
    return CPed::ForwardSlot14(self, argument, PedDeps());
}

void __fastcall D_CPed_ResetBlockE0Slot34(void* self, void*);
Site S_CPed_ResetBlockE0Slot34 = { "CPed", "ResetBlockE0Slot34", 0x009E1B70, 10, { 0x51, 0x56, 0x8B, 0xF1, 0x8A, 0x86, 0xF4, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ResetBlockE0Slot34) };
void __fastcall D_CPed_ResetBlockE0Slot34(void* self, void*) {
    Count(S_CPed_ResetBlockE0Slot34);
    CPed::ResetBlockE0Slot34(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_CreateObject6CSlot47(void* self, void*, std::uint32_t first, std::uint32_t second, std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth);
Site S_CPed_CreateObject6CSlot47 = { "CPed", "CreateObject6CSlot47", 0x00447BB0, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x9C, 0x83, 0x8A, 0x01 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CreateObject6CSlot47) };
std::uint32_t __fastcall D_CPed_CreateObject6CSlot47(void* self, void*, std::uint32_t first, std::uint32_t second, std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth) {
    Count(S_CPed_CreateObject6CSlot47);
    return CPed::CreateObject6CSlot47(self, first, second, third, fourth, fifth, PedDeps());
}

std::uint32_t __fastcall D_CPed_ReturnOneSlot48(void* self, void*);
Site S_CPed_ReturnOneSlot48 = { "CPed", "ReturnOneSlot48", 0x0074BEB0, 5, { 0xB8, 0x01, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnOneSlot48) };
std::uint32_t __fastcall D_CPed_ReturnOneSlot48(void* self, void*) {
    if (Count(S_CPed_ReturnOneSlot48))
        return ShadowRead<std::uint32_t>(S_CPed_ReturnOneSlot48, [&] { return CPed::ReturnOneSlot48(); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_ReturnOneSlot48.trampoline)(self, nullptr); });
    return CPed::ReturnOneSlot48();
}

std::uint32_t __fastcall D_CPed_ForwardFloatSlot60(void* self, void*, u32 value);
Site S_CPed_ForwardFloatSlot60 = { "CPed", "ForwardFloatSlot60", 0x008AC150, 5, { 0xD9, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardFloatSlot60) };
std::uint32_t __fastcall D_CPed_ForwardFloatSlot60(void* self, void*, u32 value) {
    Count(S_CPed_ForwardFloatSlot60);
    return CPed::ForwardFloatSlot60(self, reinterpret_cast<const float&>(value), PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardFloatSlot61(void* self, void*, u32 value, std::uint32_t argument);
Site S_CPed_ForwardFloatSlot61 = { "CPed", "ForwardFloatSlot61", 0x008AC180, 8, { 0x8B, 0x44, 0x24, 0x08, 0xD9, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardFloatSlot61) };
std::uint32_t __fastcall D_CPed_ForwardFloatSlot61(void* self, void*, u32 value, std::uint32_t argument) {
    Count(S_CPed_ForwardFloatSlot61);
    return CPed::ForwardFloatSlot61(self, reinterpret_cast<const float&>(value), argument, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardFloatSlot62(void* self, void*, u32 value);
Site S_CPed_ForwardFloatSlot62 = { "CPed", "ForwardFloatSlot62", 0x008AC1B0, 5, { 0xD9, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardFloatSlot62) };
std::uint32_t __fastcall D_CPed_ForwardFloatSlot62(void* self, void*, u32 value) {
    Count(S_CPed_ForwardFloatSlot62);
    return CPed::ForwardFloatSlot62(self, reinterpret_cast<const float&>(value), PedDeps());
}

float __fastcall D_CPed_GetField1F0(void* self, void*);
Site S_CPed_GetField1F0 = { "CPed", "GetField1F0", 0x00447B30, 6, { 0xD9, 0x81, 0xF0, 0x01, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetField1F0) };
float __fastcall D_CPed_GetField1F0(void* self, void*) {
    if (Count(S_CPed_GetField1F0))
        return ShadowRead<float>(S_CPed_GetField1F0, [&] { return CPed::GetField1F0(self); }, [&] { return reinterpret_cast<float(__fastcall*)(void*, void*)>(S_CPed_GetField1F0.trampoline)(self, nullptr); });
    return CPed::GetField1F0(self);
}

void __fastcall D_CPed_UpdateMembersSlot73(void* self, void*);
Site S_CPed_UpdateMembersSlot73 = { "CPed", "UpdateMembersSlot73", 0x008A3990, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0x09, 0xBA, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateMembersSlot73) };
void __fastcall D_CPed_UpdateMembersSlot73(void* self, void*) {
    Count(S_CPed_UpdateMembersSlot73);
    CPed::UpdateMembersSlot73(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_GetGlobalSlot75(void* self, void*);
Site S_CPed_GetGlobalSlot75 = { "CPed", "GetGlobalSlot75", 0x00447C20, 5, { 0xA1, 0xB0, 0x08, 0x23, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetGlobalSlot75) };
std::uint32_t __fastcall D_CPed_GetGlobalSlot75(void* self, void*) {
    if (Count(S_CPed_GetGlobalSlot75))
        return ShadowRead<std::uint32_t>(S_CPed_GetGlobalSlot75, [&] { return CPed::GetGlobalSlot75(PedDeps()); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetGlobalSlot75.trampoline)(self, nullptr); });
    return CPed::GetGlobalSlot75(PedDeps());
}

const void* __fastcall D_CPed_GetAddressSlot76(void* self, void*);
Site S_CPed_GetAddressSlot76 = { "CPed", "GetAddressSlot76", 0x00447C30, 5, { 0xB8, 0x10, 0x1F, 0xF2, 0x00 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetAddressSlot76) };
const void* __fastcall D_CPed_GetAddressSlot76(void* self, void*) {
    if (Count(S_CPed_GetAddressSlot76))
        return ShadowRead<const void*>(S_CPed_GetAddressSlot76, [&] { return CPed::GetAddressSlot76(PedDeps()); }, [&] { return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(S_CPed_GetAddressSlot76.trampoline)(self, nullptr); });
    return CPed::GetAddressSlot76(PedDeps());
}

const void* __fastcall D_CPed_GetAddressSlot77(void* self, void*);
Site S_CPed_GetAddressSlot77 = { "CPed", "GetAddressSlot77", 0x00447C40, 5, { 0xB8, 0x20, 0x1F, 0xF2, 0x00 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetAddressSlot77) };
const void* __fastcall D_CPed_GetAddressSlot77(void* self, void*) {
    if (Count(S_CPed_GetAddressSlot77))
        return ShadowRead<const void*>(S_CPed_GetAddressSlot77, [&] { return CPed::GetAddressSlot77(PedDeps()); }, [&] { return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(S_CPed_GetAddressSlot77.trampoline)(self, nullptr); });
    return CPed::GetAddressSlot77(PedDeps());
}

void __fastcall D_CPed_SetHeadingSlot3(void* self, void*, u32 heading);
Site S_CPed_SetHeadingSlot3 = { "CPed", "SetHeadingSlot3", 0x0089ED00, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetHeadingSlot3) };
void __fastcall D_CPed_SetHeadingSlot3(void* self, void*, u32 heading) {
    Count(S_CPed_SetHeadingSlot3);
    CPed::SetHeadingSlot3(self, reinterpret_cast<const float&>(heading), PedDeps());
}

void __fastcall D_CPed_AddToSectorsSlot5(void* self, void*, const float* rect);
Site S_CPed_AddToSectorsSlot5 = { "CPed", "AddToSectorsSlot5", 0x009E9E10, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_AddToSectorsSlot5) };
void __fastcall D_CPed_AddToSectorsSlot5(void* self, void*, const float* rect) {
    Count(S_CPed_AddToSectorsSlot5);
    CPed::AddToSectorsSlot5(self, rect, PedDeps());
}

float* __fastcall D_CPed_ComputeRectSlot26(void* self, void*, float* rect);
Site S_CPed_ComputeRectSlot26 = { "CPed", "ComputeRectSlot26", 0x009E06C0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ComputeRectSlot26) };
float* __fastcall D_CPed_ComputeRectSlot26(void* self, void*, float* rect) {
    Count(S_CPed_ComputeRectSlot26);
    return CPed::ComputeRectSlot26(self, rect, PedDeps());
}

std::uint8_t __fastcall D_CPed_UpdateSlot29(void* self, void*);
Site S_CPed_UpdateSlot29 = { "CPed", "UpdateSlot29", 0x008AADC0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xA8, 0xBB, 0xB9, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateSlot29) };
std::uint8_t __fastcall D_CPed_UpdateSlot29(void* self, void*) {
    Count(S_CPed_UpdateSlot29);
    return CPed::UpdateSlot29(self, PedDeps());
}

void __fastcall D_CPed_AddToSectorsSlot4(void* self, void*);
Site S_CPed_AddToSectorsSlot4 = { "CPed", "AddToSectorsSlot4", 0x009E1960, 6, { 0x83, 0xEC, 0x18, 0x57, 0x8B, 0xF9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_AddToSectorsSlot4) };
void __fastcall D_CPed_AddToSectorsSlot4(void* self, void*) {
    Count(S_CPed_AddToSectorsSlot4);
    CPed::AddToSectorsSlot4(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_CreateEffectsSlot35(void* self, void*, std::uint32_t mode, std::uint32_t second, std::uint32_t third, u32 unused3);
Site S_CPed_CreateEffectsSlot35 = { "CPed", "CreateEffectsSlot35", 0x008A3B30, 8, { 0x83, 0xEC, 0x14, 0x55, 0x8B, 0x6C, 0x24, 0x1C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CreateEffectsSlot35) };
std::uint32_t __fastcall D_CPed_CreateEffectsSlot35(void* self, void*, std::uint32_t mode, std::uint32_t second, std::uint32_t third, u32 unused3) {
    Count(S_CPed_CreateEffectsSlot35);
    return CPed::CreateEffectsSlot35(self, mode, second, third, PedDeps());
}

float* __fastcall D_CPed_GetPositionSlot39(void* self, void*, float* output);
Site S_CPed_GetPositionSlot39 = { "CPed", "GetPositionSlot39", 0x008A5060, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetPositionSlot39) };
float* __fastcall D_CPed_GetPositionSlot39(void* self, void*, float* output) {
    Count(S_CPed_GetPositionSlot39);
    return CPed::GetPositionSlot39(self, output, PedDeps());
}

std::uint32_t __fastcall D_CPed_CreateMembers7BCSlot42(void* self, void*);
Site S_CPed_CreateMembers7BCSlot42 = { "CPed", "CreateMembers7BCSlot42", 0x008A6780, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CreateMembers7BCSlot42) };
std::uint32_t __fastcall D_CPed_CreateMembers7BCSlot42(void* self, void*) {
    Count(S_CPed_CreateMembers7BCSlot42);
    return CPed::CreateMembers7BCSlot42(self, PedDeps());
}

float* __fastcall D_CPed_ComputeBoundingBoxSlot27(void* self, void*, float* output);
Site S_CPed_ComputeBoundingBoxSlot27 = { "CPed", "ComputeBoundingBoxSlot27", 0x009E0BD0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ComputeBoundingBoxSlot27) };
float* __fastcall D_CPed_ComputeBoundingBoxSlot27(void* self, void*, float* output) {
    Count(S_CPed_ComputeBoundingBoxSlot27);
    return CPed::ComputeBoundingBoxSlot27(self, output, PedDeps());
}

void __fastcall D_CPed_ResetAtPositionSlot31(void* self, void*, const float* position, std::uint8_t keepTarget, u32 unused2);
Site S_CPed_ResetAtPositionSlot31 = { "CPed", "ResetAtPositionSlot31", 0x008A8CC0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ResetAtPositionSlot31) };
void __fastcall D_CPed_ResetAtPositionSlot31(void* self, void*, const float* position, std::uint8_t keepTarget, u32 unused2) {
    Count(S_CPed_ResetAtPositionSlot31);
    CPed::ResetAtPositionSlot31(self, position, keepTarget, PedDeps());
}

void __fastcall D_CPed_UpdateAttachmentSlot70(void* self, void*);
Site S_CPed_UpdateAttachmentSlot70 = { "CPed", "UpdateAttachmentSlot70", 0x008AC540, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateAttachmentSlot70) };
void __fastcall D_CPed_UpdateAttachmentSlot70(void* self, void*) {
    Count(S_CPed_UpdateAttachmentSlot70);
    CPed::UpdateAttachmentSlot70(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ProcessSlot65(void* self, void*, u32 step, std::uint8_t skipWhenAttached, std::uint32_t frame);
Site S_CPed_ProcessSlot65 = { "CPed", "ProcessSlot65", 0x008A7D70, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ProcessSlot65) };
std::uint32_t __fastcall D_CPed_ProcessSlot65(void* self, void*, u32 step, std::uint8_t skipWhenAttached, std::uint32_t frame) {
    float stepValue;
    std::memcpy(&stepValue, &step, 4);
    Count(S_CPed_ProcessSlot65);
    return CPed::ProcessSlot65(self, stepValue, skipWhenAttached, frame, PedDeps());
}

void __fastcall D_CPed_UpdateEffectsSlot51(void* self, void*);
Site S_CPed_UpdateEffectsSlot51 = { "CPed", "UpdateEffectsSlot51", 0x008A8340, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateEffectsSlot51) };
void __fastcall D_CPed_UpdateEffectsSlot51(void* self, void*) {
    Count(S_CPed_UpdateEffectsSlot51);
    CPed::UpdateEffectsSlot51(self, PedDeps());
}

void __fastcall D_CPed_UpdateGroundSlot58(void* self, void*, const float* matrix);
Site S_CPed_UpdateGroundSlot58 = { "CPed", "UpdateGroundSlot58", 0x008A15E0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateGroundSlot58) };
void __fastcall D_CPed_UpdateGroundSlot58(void* self, void*, const float* matrix) {
    Count(S_CPed_UpdateGroundSlot58);
    CPed::UpdateGroundSlot58(self, matrix, PedDeps());
}

}  // namespace

extern Site* const PedSites[] = {
    &S_CPed_ReturnFalseSlot9,
    &S_CPed_SetFlag24Bit5AndForward,
    &S_CPed_ForwardToObjects7C0,
    &S_CPed_GetHeightWithOffsetFC,
    &S_CPed_GetMatrixRow20,
    &S_CPed_GetMatrixRow10,
    &S_CPed_ReturnTrueSlot28,
    &S_CPed_ReturnFalseSlot30,
    &S_CPed_EmptySlot37,
    &S_CPed_GetField7C4,
    &S_CPed_GetField7BC,
    &S_CPed_EmptySlot49,
    &S_CPed_GetField21C,
    &S_CPed_DispatchByByte6C,
    &S_CPed_GetInvertedBit3Field118,
    &S_CPed_SetVectorSlot2,
    &S_CPed_GetVectorSlot59,
    &S_CPed_ReturnOneSlot66,
    &S_CPed_CopyBlock200,
    &S_CPed_SyncFlagsFromObjectB40,
    &S_CPed_ForwardSlot13,
    &S_CPed_RunDrawableCallsSlot16,
    &S_CPed_ForwardSlot17,
    &S_CPed_RefreshObject224Slot32,
    &S_CPed_ForwardSlot38,
    &S_CPed_ResetAndForwardSlot69,
    &S_CPed_DispatchRelatedSlot44,
    &S_CPed_ForwardSlot72,
    &S_CPed_LookupIndex48Slot7,
    &S_CPed_ReleaseIndex48Slot8,
    &S_CPed_TransformSlot20,
    &S_CPed_TransformAndHeightSlot23,
    &S_CPed_FilterArgumentSlot15,
    &S_CPed_DetachObject1BCSlot68,
    &S_CPed_NotifyObject38Slot43,
    &S_CPed_CollectRelatedSlot46,
    &S_CPed_CheckObject7C4Slot57,
    &S_CPed_CheckDistance7C4Slot45,
    &S_CPed_UpdateMember80Slot54,
    &S_CPed_PreUpdateSlot33,
    &S_CPed_TransformPointSlot21,
    &S_CPed_CollectFromMembersSlot18,
    &S_CPed_ReleaseList70Slot6,
    &S_CPed_SetMatrixSlot1,
    &S_CPed_UpdateFlags118Slot64,
    &S_CPed_DeletingSlot0,
    &S_CPed_ForwardSlot14,
    &S_CPed_ResetBlockE0Slot34,
    &S_CPed_CreateObject6CSlot47,
    &S_CPed_ReturnOneSlot48,
    &S_CPed_ForwardFloatSlot60,
    &S_CPed_ForwardFloatSlot61,
    &S_CPed_ForwardFloatSlot62,
    &S_CPed_GetField1F0,
    &S_CPed_UpdateMembersSlot73,
    &S_CPed_GetGlobalSlot75,
    &S_CPed_GetAddressSlot76,
    &S_CPed_GetAddressSlot77,
    &S_CPed_SetHeadingSlot3,
    &S_CPed_AddToSectorsSlot5,
    &S_CPed_ComputeRectSlot26,
    &S_CPed_UpdateSlot29,
    &S_CPed_AddToSectorsSlot4,
    &S_CPed_CreateEffectsSlot35,
    &S_CPed_GetPositionSlot39,
    &S_CPed_CreateMembers7BCSlot42,
    &S_CPed_ComputeBoundingBoxSlot27,
    &S_CPed_ResetAtPositionSlot31,
    &S_CPed_UpdateAttachmentSlot70,
    &S_CPed_ProcessSlot65,
    &S_CPed_UpdateEffectsSlot51,
    &S_CPed_UpdateGroundSlot58,
};
extern const std::size_t PedSiteCount = 72;

}  // namespace reiv::hooks
