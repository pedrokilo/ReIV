// Detours de las ranuras de CPed (incluidas las que CPlayerPed hereda: mismo cuerpo,
// un solo hook). Cada uno tiene la ABI nativa de la original (ECX = objeto, RET n).
#include "Replacements.h"

namespace reiv::hooks {
namespace {
using game::CPed;
using u32 = std::uint32_t;
using u8 = std::uint8_t;
const game::PedSlotDependencies& PedDeps() {
    static const game::PedSlotDependencies deps = MakePedSlotDependencies();
    return deps;
}

const game::PedMethodDependencies& PedMethodDeps() {
    static const game::PedMethodDependencies deps = MakePedMethodDependencies();
    return deps;
}

std::uint8_t __fastcall D_CPed_ReturnFalseSlot9(void* self, void*);
Site S_CPed_ReturnFalseSlot9 = { "CPed", "ReturnFalseSlot9", 0x005FDCD0, 5, { 0x32, 0xC0, 0xC3, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnFalseSlot9), KeepMask(&D_CPed_ReturnFalseSlot9) };
std::uint8_t __fastcall D_CPed_ReturnFalseSlot9(void* self, void*) {
    if (Count(S_CPed_ReturnFalseSlot9))
        return ShadowRead<std::uint8_t>(S_CPed_ReturnFalseSlot9, [&] { return CPed::ReturnFalseSlot9(); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(S_CPed_ReturnFalseSlot9.trampoline)(self, nullptr); });
    return CPed::ReturnFalseSlot9();
}

void __fastcall D_CPed_SetFlag24Bit5AndForward(void* self, void*, std::uint32_t argument);
Site S_CPed_SetFlag24Bit5AndForward = { "CPed", "SetFlag24Bit5AndForward", 0x0089E4B0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetFlag24Bit5AndForward), KeepMask(&D_CPed_SetFlag24Bit5AndForward) };
void __fastcall D_CPed_SetFlag24Bit5AndForward(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_SetFlag24Bit5AndForward);
    CPed::SetFlag24Bit5AndForward(self, argument);
}

void __fastcall D_CPed_ForwardToObjects7C0(void* self, void*, std::uint32_t argument);
Site S_CPed_ForwardToObjects7C0 = { "CPed", "ForwardToObjects7C0", 0x0089C560, 10, { 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0xC0, 0x07, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardToObjects7C0), KeepMask(&D_CPed_ForwardToObjects7C0) };
void __fastcall D_CPed_ForwardToObjects7C0(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_ForwardToObjects7C0);
    CPed::ForwardToObjects7C0(self, argument);
}

float __fastcall D_CPed_GetHeightWithOffsetFC(void* self, void*);
Site S_CPed_GetHeightWithOffsetFC = { "CPed", "GetHeightWithOffsetFC", 0x009E0490, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetHeightWithOffsetFC), KeepMask(&D_CPed_GetHeightWithOffsetFC) };
float __fastcall D_CPed_GetHeightWithOffsetFC(void* self, void*) {
    Count(S_CPed_GetHeightWithOffsetFC);
    return CPed::GetHeightWithOffsetFC(self, PedDeps());
}

const void* __fastcall D_CPed_GetMatrixRow20(void* self, void*);
Site S_CPed_GetMatrixRow20 = { "CPed", "GetMatrixRow20", 0x009E0660, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetMatrixRow20), KeepMask(&D_CPed_GetMatrixRow20) };
const void* __fastcall D_CPed_GetMatrixRow20(void* self, void*) {
    Count(S_CPed_GetMatrixRow20);
    return CPed::GetMatrixRow20(self, PedDeps());
}

const void* __fastcall D_CPed_GetMatrixRow10(void* self, void*);
Site S_CPed_GetMatrixRow10 = { "CPed", "GetMatrixRow10", 0x009E0690, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetMatrixRow10), KeepMask(&D_CPed_GetMatrixRow10) };
const void* __fastcall D_CPed_GetMatrixRow10(void* self, void*) {
    Count(S_CPed_GetMatrixRow10);
    return CPed::GetMatrixRow10(self, PedDeps());
}

std::uint8_t __fastcall D_CPed_ReturnTrueSlot28(void* self, void*);
Site S_CPed_ReturnTrueSlot28 = { "CPed", "ReturnTrueSlot28", 0x00707920, 5, { 0xB0, 0x01, 0xC3, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnTrueSlot28), KeepMask(&D_CPed_ReturnTrueSlot28) };
std::uint8_t __fastcall D_CPed_ReturnTrueSlot28(void* self, void*) {
    if (Count(S_CPed_ReturnTrueSlot28))
        return ShadowRead<std::uint8_t>(S_CPed_ReturnTrueSlot28, [&] { return CPed::ReturnTrueSlot28(); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(S_CPed_ReturnTrueSlot28.trampoline)(self, nullptr); });
    return CPed::ReturnTrueSlot28();
}

std::uint8_t __fastcall D_CPed_ReturnFalseSlot30(void* self, void*, u32 unused0, u32 unused1, u32 unused2);
Site S_CPed_ReturnFalseSlot30 = { "CPed", "ReturnFalseSlot30", 0x00447970, 5, { 0x32, 0xC0, 0xC2, 0x0C, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnFalseSlot30), KeepMask(&D_CPed_ReturnFalseSlot30) };
std::uint8_t __fastcall D_CPed_ReturnFalseSlot30(void* self, void*, u32 unused0, u32 unused1, u32 unused2) {
    if (Count(S_CPed_ReturnFalseSlot30))
        return ShadowRead<std::uint8_t>(S_CPed_ReturnFalseSlot30, [&] { return CPed::ReturnFalseSlot30(); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*, u32, u32, u32)>(S_CPed_ReturnFalseSlot30.trampoline)(self, nullptr, unused0, unused1, unused2); });
    return CPed::ReturnFalseSlot30();
}

void __fastcall D_CPed_EmptySlot37(void* self, void*, u32 unused0);
Site S_CPed_EmptySlot37 = { "CPed", "EmptySlot37", 0x00550FF0, 5, { 0xC2, 0x04, 0x00, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_EmptySlot37), KeepMask(&D_CPed_EmptySlot37) };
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
    reinterpret_cast<void*>(&D_CPed_GetField7C4), KeepMask(&D_CPed_GetField7C4) };
std::uint32_t __fastcall D_CPed_GetField7C4(void* self, void*) {
    if (Count(S_CPed_GetField7C4))
        return ShadowRead<std::uint32_t>(S_CPed_GetField7C4, [&] { return CPed::GetField7C4(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetField7C4.trampoline)(self, nullptr); });
    return CPed::GetField7C4(self);
}

std::uint32_t __fastcall D_CPed_GetField7BC(void* self, void*);
Site S_CPed_GetField7BC = { "CPed", "GetField7BC", 0x00447C00, 6, { 0x8B, 0x81, 0xBC, 0x07, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetField7BC), KeepMask(&D_CPed_GetField7BC) };
std::uint32_t __fastcall D_CPed_GetField7BC(void* self, void*) {
    if (Count(S_CPed_GetField7BC))
        return ShadowRead<std::uint32_t>(S_CPed_GetField7BC, [&] { return CPed::GetField7BC(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetField7BC.trampoline)(self, nullptr); });
    return CPed::GetField7BC(self);
}

void __fastcall D_CPed_EmptySlot49(void* self, void*);
Site S_CPed_EmptySlot49 = { "CPed", "EmptySlot49", 0x00549100, 5, { 0xC3, 0xCC, 0xCC, 0xCC, 0xCC }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_EmptySlot49), KeepMask(&D_CPed_EmptySlot49) };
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
    reinterpret_cast<void*>(&D_CPed_GetField21C), KeepMask(&D_CPed_GetField21C) };
std::uint32_t __fastcall D_CPed_GetField21C(void* self, void*) {
    if (Count(S_CPed_GetField21C))
        return ShadowRead<std::uint32_t>(S_CPed_GetField21C, [&] { return CPed::GetField21C(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetField21C.trampoline)(self, nullptr); });
    return CPed::GetField21C(self);
}

std::uint32_t __fastcall D_CPed_DispatchByByte6C(void* self, void*);
Site S_CPed_DispatchByByte6C = { "CPed", "DispatchByByte6C", 0x008AC520, 5, { 0x8B, 0x41, 0x6C, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DispatchByByte6C), KeepMask(&D_CPed_DispatchByByte6C) };
std::uint32_t __fastcall D_CPed_DispatchByByte6C(void* self, void*) {
    Count(S_CPed_DispatchByByte6C);
    return CPed::DispatchByByte6C(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_GetInvertedBit3Field118(void* self, void*);
Site S_CPed_GetInvertedBit3Field118 = { "CPed", "GetInvertedBit3Field118", 0x00447B20, 6, { 0x8B, 0x81, 0x18, 0x01, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetInvertedBit3Field118), KeepMask(&D_CPed_GetInvertedBit3Field118) };
std::uint32_t __fastcall D_CPed_GetInvertedBit3Field118(void* self, void*) {
    if (Count(S_CPed_GetInvertedBit3Field118))
        return ShadowRead<std::uint32_t>(S_CPed_GetInvertedBit3Field118, [&] { return CPed::GetInvertedBit3Field118(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetInvertedBit3Field118.trampoline)(self, nullptr); });
    return CPed::GetInvertedBit3Field118(self);
}

void __fastcall D_CPed_SetVectorSlot2(void* self, void*, const void* input, std::uint8_t skipNotify, std::uint32_t argument);
Site S_CPed_SetVectorSlot2 = { "CPed", "SetVectorSlot2", 0x00A48E40, 5, { 0x8B, 0x41, 0x20, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetVectorSlot2), KeepMask(&D_CPed_SetVectorSlot2) };
void __fastcall D_CPed_SetVectorSlot2(void* self, void*, const void* input, std::uint8_t skipNotify, std::uint32_t argument) {
    Count(S_CPed_SetVectorSlot2);
    CPed::SetVectorSlot2(self, input, skipNotify, argument);
}

void* __fastcall D_CPed_GetVectorSlot59(void* self, void*, void* output);
Site S_CPed_GetVectorSlot59 = { "CPed", "GetVectorSlot59", 0x00A477F0, 5, { 0xE8, 0x8B, 0xF8, 0xF9, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetVectorSlot59), KeepMask(&D_CPed_GetVectorSlot59) };
void* __fastcall D_CPed_GetVectorSlot59(void* self, void*, void* output) {
    Count(S_CPed_GetVectorSlot59);
    return CPed::GetVectorSlot59(self, output, PedDeps());
}

std::uint32_t __fastcall D_CPed_ReturnOneSlot66(void* self, void*, u32 unused0, u32 unused1);
Site S_CPed_ReturnOneSlot66 = { "CPed", "ReturnOneSlot66", 0x00447B40, 5, { 0xB8, 0x01, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnOneSlot66), KeepMask(&D_CPed_ReturnOneSlot66) };
std::uint32_t __fastcall D_CPed_ReturnOneSlot66(void* self, void*, u32 unused0, u32 unused1) {
    if (Count(S_CPed_ReturnOneSlot66))
        return ShadowRead<std::uint32_t>(S_CPed_ReturnOneSlot66, [&] { return CPed::ReturnOneSlot66(); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, u32, u32)>(S_CPed_ReturnOneSlot66.trampoline)(self, nullptr, unused0, unused1); });
    return CPed::ReturnOneSlot66();
}

void __fastcall D_CPed_CopyBlock200(void* self, void*, const void* input);
Site S_CPed_CopyBlock200 = { "CPed", "CopyBlock200", 0x00447B50, 6, { 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_CopyBlock200), KeepMask(&D_CPed_CopyBlock200) };
void __fastcall D_CPed_CopyBlock200(void* self, void*, const void* input) {
    if (Count(S_CPed_CopyBlock200)) {
        ShadowWrite<0x210>(S_CPed_CopyBlock200, self, [&](void* copy) { CPed::CopyBlock200(copy, input); }, [&] { reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(S_CPed_CopyBlock200.trampoline)(self, nullptr, input); });
        return;
    }
    CPed::CopyBlock200(self, input);
}

void __fastcall D_CPed_SyncFlagsFromObjectB40(void* self, void*);
Site S_CPed_SyncFlagsFromObjectB40 = { "CPed", "SyncFlagsFromObjectB40", 0x0089DCE0, 7, { 0xF6, 0x81, 0x6C, 0x02, 0x00, 0x00, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SyncFlagsFromObjectB40), KeepMask(&D_CPed_SyncFlagsFromObjectB40) };
void __fastcall D_CPed_SyncFlagsFromObjectB40(void* self, void*) {
    Count(S_CPed_SyncFlagsFromObjectB40);
    CPed::SyncFlagsFromObjectB40(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot13(void* self, void*);
Site S_CPed_ForwardSlot13 = { "CPed", "ForwardSlot13", 0x00447BA0, 9, { 0x6A, 0x01, 0x6A, 0x00, 0xE8, 0x47, 0xB8, 0x45, 0x00 }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot13), KeepMask(&D_CPed_ForwardSlot13) };
std::uint32_t __fastcall D_CPed_ForwardSlot13(void* self, void*) {
    Count(S_CPed_ForwardSlot13);
    return CPed::ForwardSlot13(self, PedDeps());
}

std::uint8_t __fastcall D_CPed_RunDrawableCallsSlot16(void* self, void*);
Site S_CPed_RunDrawableCallsSlot16 = { "CPed", "RunDrawableCallsSlot16", 0x0089C520, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xC8, 0xB7, 0x14, 0x00 }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_RunDrawableCallsSlot16), KeepMask(&D_CPed_RunDrawableCallsSlot16) };
std::uint8_t __fastcall D_CPed_RunDrawableCallsSlot16(void* self, void*) {
    Count(S_CPed_RunDrawableCallsSlot16);
    return CPed::RunDrawableCallsSlot16(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot17(void* self, void*);
Site S_CPed_ForwardSlot17 = { "CPed", "ForwardSlot17", 0x0089C5A0, 5, { 0xE9, 0xDB, 0xA4, 0x14, 0x00 }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot17), KeepMask(&D_CPed_ForwardSlot17) };
std::uint32_t __fastcall D_CPed_ForwardSlot17(void* self, void*) {
    Count(S_CPed_ForwardSlot17);
    return CPed::ForwardSlot17(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_RefreshObject224Slot32(void* self, void*);
Site S_CPed_RefreshObject224Slot32 = { "CPed", "RefreshObject224Slot32", 0x0089D360, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x24, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_RefreshObject224Slot32), KeepMask(&D_CPed_RefreshObject224Slot32) };
std::uint32_t __fastcall D_CPed_RefreshObject224Slot32(void* self, void*) {
    Count(S_CPed_RefreshObject224Slot32);
    return CPed::RefreshObject224Slot32(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot38(void* self, void*);
Site S_CPed_ForwardSlot38 = { "CPed", "ForwardSlot38", 0x008A3EC0, 7, { 0x6A, 0x01, 0xE8, 0x29, 0x9A, 0xFF, 0xFF }, 3, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot38), KeepMask(&D_CPed_ForwardSlot38) };
std::uint32_t __fastcall D_CPed_ForwardSlot38(void* self, void*) {
    Count(S_CPed_ForwardSlot38);
    return CPed::ForwardSlot38(self, PedDeps());
}

void __fastcall D_CPed_ResetAndForwardSlot69(void* self, void*, std::uint32_t argument);
Site S_CPed_ResetAndForwardSlot69 = { "CPed", "ResetAndForwardSlot69", 0x008A9070, 8, { 0x0F, 0x57, 0xC0, 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ResetAndForwardSlot69), KeepMask(&D_CPed_ResetAndForwardSlot69) };
void __fastcall D_CPed_ResetAndForwardSlot69(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_ResetAndForwardSlot69);
    CPed::ResetAndForwardSlot69(self, argument, PedDeps());
}

std::uint32_t __fastcall D_CPed_DispatchRelatedSlot44(void* self, void*);
Site S_CPed_DispatchRelatedSlot44 = { "CPed", "DispatchRelatedSlot44", 0x008AAC30, 5, { 0x8B, 0x41, 0x38, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DispatchRelatedSlot44), KeepMask(&D_CPed_DispatchRelatedSlot44) };
std::uint32_t __fastcall D_CPed_DispatchRelatedSlot44(void* self, void*) {
    Count(S_CPed_DispatchRelatedSlot44);
    return CPed::DispatchRelatedSlot44(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot72(void* self, void*);
Site S_CPed_ForwardSlot72 = { "CPed", "ForwardSlot72", 0x009BE780, 5, { 0xE9, 0x1B, 0x21, 0xEE, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot72), KeepMask(&D_CPed_ForwardSlot72) };
std::uint32_t __fastcall D_CPed_ForwardSlot72(void* self, void*) {
    Count(S_CPed_ForwardSlot72);
    return CPed::ForwardSlot72(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_LookupIndex48Slot7(void* self, void*);
Site S_CPed_LookupIndex48Slot7 = { "CPed", "LookupIndex48Slot7", 0x009E0410, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x48 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_LookupIndex48Slot7), KeepMask(&D_CPed_LookupIndex48Slot7) };
std::uint32_t __fastcall D_CPed_LookupIndex48Slot7(void* self, void*) {
    Count(S_CPed_LookupIndex48Slot7);
    return CPed::LookupIndex48Slot7(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ReleaseIndex48Slot8(void* self, void*);
Site S_CPed_ReleaseIndex48Slot8 = { "CPed", "ReleaseIndex48Slot8", 0x009E0440, 7, { 0x53, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x48 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseIndex48Slot8), KeepMask(&D_CPed_ReleaseIndex48Slot8) };
std::uint32_t __fastcall D_CPed_ReleaseIndex48Slot8(void* self, void*) {
    Count(S_CPed_ReleaseIndex48Slot8);
    return CPed::ReleaseIndex48Slot8(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_TransformSlot20(void* self, void*, void* output);
Site S_CPed_TransformSlot20 = { "CPed", "TransformSlot20", 0x009E05C0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TransformSlot20), KeepMask(&D_CPed_TransformSlot20) };
std::uint32_t __fastcall D_CPed_TransformSlot20(void* self, void*, void* output) {
    Count(S_CPed_TransformSlot20);
    return CPed::TransformSlot20(self, output, PedDeps());
}

float __fastcall D_CPed_TransformAndHeightSlot23(void* self, void*, void* output);
Site S_CPed_TransformAndHeightSlot23 = { "CPed", "TransformAndHeightSlot23", 0x009E0610, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TransformAndHeightSlot23), KeepMask(&D_CPed_TransformAndHeightSlot23) };
float __fastcall D_CPed_TransformAndHeightSlot23(void* self, void*, void* output) {
    Count(S_CPed_TransformAndHeightSlot23);
    return CPed::TransformAndHeightSlot23(self, output, PedDeps());
}

std::uint32_t __fastcall D_CPed_FilterArgumentSlot15(void* self, void*, std::uint32_t argument);
Site S_CPed_FilterArgumentSlot15 = { "CPed", "FilterArgumentSlot15", 0x009E69E0, 5, { 0x56, 0x8D, 0x44, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_FilterArgumentSlot15), KeepMask(&D_CPed_FilterArgumentSlot15) };
std::uint32_t __fastcall D_CPed_FilterArgumentSlot15(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_FilterArgumentSlot15);
    return CPed::FilterArgumentSlot15(self, argument, PedDeps());
}

void __fastcall D_CPed_DetachObject1BCSlot68(void* self, void*);
Site S_CPed_DetachObject1BCSlot68 = { "CPed", "DetachObject1BCSlot68", 0x00A48550, 10, { 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x8F, 0xBC, 0x01, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DetachObject1BCSlot68), KeepMask(&D_CPed_DetachObject1BCSlot68) };
void __fastcall D_CPed_DetachObject1BCSlot68(void* self, void*) {
    Count(S_CPed_DetachObject1BCSlot68);
    CPed::DetachObject1BCSlot68(self, PedDeps());
}

void __fastcall D_CPed_NotifyObject38Slot43(void* self, void*);
Site S_CPed_NotifyObject38Slot43 = { "CPed", "NotifyObject38Slot43", 0x0089C100, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x38 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_NotifyObject38Slot43), KeepMask(&D_CPed_NotifyObject38Slot43) };
void __fastcall D_CPed_NotifyObject38Slot43(void* self, void*) {
    Count(S_CPed_NotifyObject38Slot43);
    CPed::NotifyObject38Slot43(self, PedDeps());
}

void __fastcall D_CPed_CollectRelatedSlot46(void* self, void*, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra);
Site S_CPed_CollectRelatedSlot46 = { "CPed", "CollectRelatedSlot46", 0x0089C200, 5, { 0x8B, 0x44, 0x24, 0x10, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CollectRelatedSlot46), KeepMask(&D_CPed_CollectRelatedSlot46) };
void __fastcall D_CPed_CollectRelatedSlot46(void* self, void*, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra) {
    Count(S_CPed_CollectRelatedSlot46);
    CPed::CollectRelatedSlot46(self, array, count, limit, extra, PedDeps());
}

void __fastcall D_CPed_CheckObject7C4Slot57(void* self, void*, std::uint32_t first, std::uint32_t second);
Site S_CPed_CheckObject7C4Slot57 = { "CPed", "CheckObject7C4Slot57", 0x0089EFE0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CheckObject7C4Slot57), KeepMask(&D_CPed_CheckObject7C4Slot57) };
void __fastcall D_CPed_CheckObject7C4Slot57(void* self, void*, std::uint32_t first, std::uint32_t second) {
    Count(S_CPed_CheckObject7C4Slot57);
    CPed::CheckObject7C4Slot57(self, first, second, PedDeps());
}

void __fastcall D_CPed_CheckDistance7C4Slot45(void* self, void*, std::uint32_t reset);
Site S_CPed_CheckDistance7C4Slot45 = { "CPed", "CheckDistance7C4Slot45", 0x0089F050, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CheckDistance7C4Slot45), KeepMask(&D_CPed_CheckDistance7C4Slot45) };
void __fastcall D_CPed_CheckDistance7C4Slot45(void* self, void*, std::uint32_t reset) {
    Count(S_CPed_CheckDistance7C4Slot45);
    CPed::CheckDistance7C4Slot45(self, reset, PedDeps());
}

std::uint32_t __fastcall D_CPed_UpdateMember80Slot54(void* self, void*);
Site S_CPed_UpdateMember80Slot54 = { "CPed", "UpdateMember80Slot54", 0x008A3250, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateMember80Slot54), KeepMask(&D_CPed_UpdateMember80Slot54) };
std::uint32_t __fastcall D_CPed_UpdateMember80Slot54(void* self, void*) {
    Count(S_CPed_UpdateMember80Slot54);
    return CPed::UpdateMember80Slot54(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_PreUpdateSlot33(void* self, void*);
Site S_CPed_PreUpdateSlot33 = { "CPed", "PreUpdateSlot33", 0x008A3850, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0x0B, 0xBA, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_PreUpdateSlot33), KeepMask(&D_CPed_PreUpdateSlot33) };
std::uint32_t __fastcall D_CPed_PreUpdateSlot33(void* self, void*) {
    Count(S_CPed_PreUpdateSlot33);
    return CPed::PreUpdateSlot33(self, PedDeps());
}

void* __fastcall D_CPed_TransformPointSlot21(void* self, void*, void* output);
Site S_CPed_TransformPointSlot21 = { "CPed", "TransformPointSlot21", 0x009E04D0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TransformPointSlot21), KeepMask(&D_CPed_TransformPointSlot21) };
void* __fastcall D_CPed_TransformPointSlot21(void* self, void*, void* output) {
    Count(S_CPed_TransformPointSlot21);
    return CPed::TransformPointSlot21(self, output, PedDeps());
}

void __fastcall D_CPed_CollectFromMembersSlot18(void* self, void*, void* argument);
Site S_CPed_CollectFromMembersSlot18 = { "CPed", "CollectFromMembersSlot18", 0x009E18A0, 6, { 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CollectFromMembersSlot18), KeepMask(&D_CPed_CollectFromMembersSlot18) };
void __fastcall D_CPed_CollectFromMembersSlot18(void* self, void*, void* argument) {
    Count(S_CPed_CollectFromMembersSlot18);
    CPed::CollectFromMembersSlot18(self, argument, PedDeps());
}

void __fastcall D_CPed_ReleaseList70Slot6(void* self, void*);
Site S_CPed_ReleaseList70Slot6 = { "CPed", "ReleaseList70Slot6", 0x009E1ED0, 6, { 0x57, 0x8B, 0xF9, 0x8B, 0x47, 0x28 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseList70Slot6), KeepMask(&D_CPed_ReleaseList70Slot6) };
void __fastcall D_CPed_ReleaseList70Slot6(void* self, void*) {
    Count(S_CPed_ReleaseList70Slot6);
    CPed::ReleaseList70Slot6(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_SetMatrixSlot1(void* self, void*, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument);
Site S_CPed_SetMatrixSlot1 = { "CPed", "SetMatrixSlot1", 0x00A48EB0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetMatrixSlot1), KeepMask(&D_CPed_SetMatrixSlot1) };
std::uint32_t __fastcall D_CPed_SetMatrixSlot1(void* self, void*, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument) {
    Count(S_CPed_SetMatrixSlot1);
    return CPed::SetMatrixSlot1(self, matrix, skipNotify, argument, PedDeps());
}

std::uint32_t __fastcall D_CPed_UpdateFlags118Slot64(void* self, void*);
Site S_CPed_UpdateFlags118Slot64 = { "CPed", "UpdateFlags118Slot64", 0x00A49650, 9, { 0x51, 0x56, 0x8B, 0xF1, 0xC6, 0x44, 0x24, 0x04, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateFlags118Slot64), KeepMask(&D_CPed_UpdateFlags118Slot64) };
std::uint32_t __fastcall D_CPed_UpdateFlags118Slot64(void* self, void*) {
    Count(S_CPed_UpdateFlags118Slot64);
    return CPed::UpdateFlags118Slot64(self, PedDeps());
}

void* __fastcall D_CPed_DeletingSlot0(void* self, void*, std::uint32_t flags);
Site S_CPed_DeletingSlot0 = { "CPed", "DeletingSlot0", 0x008ACAC0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0xF7, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DeletingSlot0), KeepMask(&D_CPed_DeletingSlot0) };
void* __fastcall D_CPed_DeletingSlot0(void* self, void*, std::uint32_t flags) {
    Count(S_CPed_DeletingSlot0);
    return CPed::DeletingSlot0(self, flags, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardSlot14(void* self, void*, std::uint32_t argument);
Site S_CPed_ForwardSlot14 = { "CPed", "ForwardSlot14", 0x008AC500, 6, { 0x8B, 0x44, 0x24, 0x04, 0x6A, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardSlot14), KeepMask(&D_CPed_ForwardSlot14) };
std::uint32_t __fastcall D_CPed_ForwardSlot14(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_ForwardSlot14);
    return CPed::ForwardSlot14(self, argument, PedDeps());
}

void __fastcall D_CPed_ResetBlockE0Slot34(void* self, void*);
Site S_CPed_ResetBlockE0Slot34 = { "CPed", "ResetBlockE0Slot34", 0x009E1B70, 10, { 0x51, 0x56, 0x8B, 0xF1, 0x8A, 0x86, 0xF4, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ResetBlockE0Slot34), KeepMask(&D_CPed_ResetBlockE0Slot34) };
void __fastcall D_CPed_ResetBlockE0Slot34(void* self, void*) {
    Count(S_CPed_ResetBlockE0Slot34);
    CPed::ResetBlockE0Slot34(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_CreateObject6CSlot47(void* self, void*, std::uint32_t first, std::uint32_t second, std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth);
Site S_CPed_CreateObject6CSlot47 = { "CPed", "CreateObject6CSlot47", 0x00447BB0, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x9C, 0x83, 0x8A, 0x01 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CreateObject6CSlot47), KeepMask(&D_CPed_CreateObject6CSlot47) };
std::uint32_t __fastcall D_CPed_CreateObject6CSlot47(void* self, void*, std::uint32_t first, std::uint32_t second, std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth) {
    Count(S_CPed_CreateObject6CSlot47);
    return CPed::CreateObject6CSlot47(self, first, second, third, fourth, fifth, PedDeps());
}

std::uint32_t __fastcall D_CPed_ReturnOneSlot48(void* self, void*);
Site S_CPed_ReturnOneSlot48 = { "CPed", "ReturnOneSlot48", 0x0074BEB0, 5, { 0xB8, 0x01, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReturnOneSlot48), KeepMask(&D_CPed_ReturnOneSlot48) };
std::uint32_t __fastcall D_CPed_ReturnOneSlot48(void* self, void*) {
    if (Count(S_CPed_ReturnOneSlot48))
        return ShadowRead<std::uint32_t>(S_CPed_ReturnOneSlot48, [&] { return CPed::ReturnOneSlot48(); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_ReturnOneSlot48.trampoline)(self, nullptr); });
    return CPed::ReturnOneSlot48();
}

std::uint32_t __fastcall D_CPed_ForwardFloatSlot60(void* self, void*, u32 value);
Site S_CPed_ForwardFloatSlot60 = { "CPed", "ForwardFloatSlot60", 0x008AC150, 5, { 0xD9, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardFloatSlot60), KeepMask(&D_CPed_ForwardFloatSlot60) };
std::uint32_t __fastcall D_CPed_ForwardFloatSlot60(void* self, void*, u32 value) {
    Count(S_CPed_ForwardFloatSlot60);
    return CPed::ForwardFloatSlot60(self, reinterpret_cast<const float&>(value), PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardFloatSlot61(void* self, void*, u32 value, std::uint32_t argument);
Site S_CPed_ForwardFloatSlot61 = { "CPed", "ForwardFloatSlot61", 0x008AC180, 8, { 0x8B, 0x44, 0x24, 0x08, 0xD9, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardFloatSlot61), KeepMask(&D_CPed_ForwardFloatSlot61) };
std::uint32_t __fastcall D_CPed_ForwardFloatSlot61(void* self, void*, u32 value, std::uint32_t argument) {
    Count(S_CPed_ForwardFloatSlot61);
    return CPed::ForwardFloatSlot61(self, reinterpret_cast<const float&>(value), argument, PedDeps());
}

std::uint32_t __fastcall D_CPed_ForwardFloatSlot62(void* self, void*, u32 value);
Site S_CPed_ForwardFloatSlot62 = { "CPed", "ForwardFloatSlot62", 0x008AC1B0, 5, { 0xD9, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ForwardFloatSlot62), KeepMask(&D_CPed_ForwardFloatSlot62) };
std::uint32_t __fastcall D_CPed_ForwardFloatSlot62(void* self, void*, u32 value) {
    Count(S_CPed_ForwardFloatSlot62);
    return CPed::ForwardFloatSlot62(self, reinterpret_cast<const float&>(value), PedDeps());
}

float __fastcall D_CPed_GetField1F0(void* self, void*);
Site S_CPed_GetField1F0 = { "CPed", "GetField1F0", 0x00447B30, 6, { 0xD9, 0x81, 0xF0, 0x01, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetField1F0), KeepMask(&D_CPed_GetField1F0) };
float __fastcall D_CPed_GetField1F0(void* self, void*) {
    if (Count(S_CPed_GetField1F0))
        return ShadowRead<float>(S_CPed_GetField1F0, [&] { return CPed::GetField1F0(self); }, [&] { return reinterpret_cast<float(__fastcall*)(void*, void*)>(S_CPed_GetField1F0.trampoline)(self, nullptr); });
    return CPed::GetField1F0(self);
}

void __fastcall D_CPed_UpdateMembersSlot73(void* self, void*);
Site S_CPed_UpdateMembersSlot73 = { "CPed", "UpdateMembersSlot73", 0x008A3990, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0x09, 0xBA, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateMembersSlot73), KeepMask(&D_CPed_UpdateMembersSlot73) };
void __fastcall D_CPed_UpdateMembersSlot73(void* self, void*) {
    Count(S_CPed_UpdateMembersSlot73);
    CPed::UpdateMembersSlot73(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_GetGlobalSlot75(void* self, void*);
Site S_CPed_GetGlobalSlot75 = { "CPed", "GetGlobalSlot75", 0x00447C20, 5, { 0xA1, 0xB0, 0x08, 0x23, 0x01 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetGlobalSlot75), KeepMask(&D_CPed_GetGlobalSlot75) };
std::uint32_t __fastcall D_CPed_GetGlobalSlot75(void* self, void*) {
    if (Count(S_CPed_GetGlobalSlot75))
        return ShadowRead<std::uint32_t>(S_CPed_GetGlobalSlot75, [&] { return CPed::GetGlobalSlot75(PedDeps()); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetGlobalSlot75.trampoline)(self, nullptr); });
    return CPed::GetGlobalSlot75(PedDeps());
}

const void* __fastcall D_CPed_GetAddressSlot76(void* self, void*);
Site S_CPed_GetAddressSlot76 = { "CPed", "GetAddressSlot76", 0x00447C30, 5, { 0xB8, 0x10, 0x1F, 0xF2, 0x00 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetAddressSlot76), KeepMask(&D_CPed_GetAddressSlot76) };
const void* __fastcall D_CPed_GetAddressSlot76(void* self, void*) {
    if (Count(S_CPed_GetAddressSlot76))
        return ShadowRead<const void*>(S_CPed_GetAddressSlot76, [&] { return CPed::GetAddressSlot76(PedDeps()); }, [&] { return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(S_CPed_GetAddressSlot76.trampoline)(self, nullptr); });
    return CPed::GetAddressSlot76(PedDeps());
}

const void* __fastcall D_CPed_GetAddressSlot77(void* self, void*);
Site S_CPed_GetAddressSlot77 = { "CPed", "GetAddressSlot77", 0x00447C40, 5, { 0xB8, 0x20, 0x1F, 0xF2, 0x00 }, -1, 1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetAddressSlot77), KeepMask(&D_CPed_GetAddressSlot77) };
const void* __fastcall D_CPed_GetAddressSlot77(void* self, void*) {
    if (Count(S_CPed_GetAddressSlot77))
        return ShadowRead<const void*>(S_CPed_GetAddressSlot77, [&] { return CPed::GetAddressSlot77(PedDeps()); }, [&] { return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(S_CPed_GetAddressSlot77.trampoline)(self, nullptr); });
    return CPed::GetAddressSlot77(PedDeps());
}

void __fastcall D_CPed_SetHeadingSlot3(void* self, void*, u32 heading);
Site S_CPed_SetHeadingSlot3 = { "CPed", "SetHeadingSlot3", 0x0089ED00, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetHeadingSlot3), KeepMask(&D_CPed_SetHeadingSlot3) };
void __fastcall D_CPed_SetHeadingSlot3(void* self, void*, u32 heading) {
    Count(S_CPed_SetHeadingSlot3);
    CPed::SetHeadingSlot3(self, reinterpret_cast<const float&>(heading), PedDeps());
}

void __fastcall D_CPed_AddToSectorsSlot5(void* self, void*, const float* rect);
Site S_CPed_AddToSectorsSlot5 = { "CPed", "AddToSectorsSlot5", 0x009E9E10, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_AddToSectorsSlot5), KeepMask(&D_CPed_AddToSectorsSlot5) };
void __fastcall D_CPed_AddToSectorsSlot5(void* self, void*, const float* rect) {
    Count(S_CPed_AddToSectorsSlot5);
    CPed::AddToSectorsSlot5(self, rect, PedDeps());
}

float* __fastcall D_CPed_ComputeRectSlot26(void* self, void*, float* rect);
Site S_CPed_ComputeRectSlot26 = { "CPed", "ComputeRectSlot26", 0x009E06C0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ComputeRectSlot26), KeepMask(&D_CPed_ComputeRectSlot26) };
float* __fastcall D_CPed_ComputeRectSlot26(void* self, void*, float* rect) {
    Count(S_CPed_ComputeRectSlot26);
    return CPed::ComputeRectSlot26(self, rect, PedDeps());
}

std::uint8_t __fastcall D_CPed_UpdateSlot29(void* self, void*);
Site S_CPed_UpdateSlot29 = { "CPed", "UpdateSlot29", 0x008AADC0, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0xA8, 0xBB, 0xB9, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateSlot29), KeepMask(&D_CPed_UpdateSlot29) };
std::uint8_t __fastcall D_CPed_UpdateSlot29(void* self, void*) {
    Count(S_CPed_UpdateSlot29);
    return CPed::UpdateSlot29(self, PedDeps());
}

void __fastcall D_CPed_AddToSectorsSlot4(void* self, void*);
Site S_CPed_AddToSectorsSlot4 = { "CPed", "AddToSectorsSlot4", 0x009E1960, 6, { 0x83, 0xEC, 0x18, 0x57, 0x8B, 0xF9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_AddToSectorsSlot4), KeepMask(&D_CPed_AddToSectorsSlot4) };
void __fastcall D_CPed_AddToSectorsSlot4(void* self, void*) {
    Count(S_CPed_AddToSectorsSlot4);
    CPed::AddToSectorsSlot4(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_CreateEffectsSlot35(void* self, void*, std::uint32_t mode, std::uint32_t second, std::uint32_t third, u32 unused3);
Site S_CPed_CreateEffectsSlot35 = { "CPed", "CreateEffectsSlot35", 0x008A3B30, 8, { 0x83, 0xEC, 0x14, 0x55, 0x8B, 0x6C, 0x24, 0x1C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CreateEffectsSlot35), KeepMask(&D_CPed_CreateEffectsSlot35) };
std::uint32_t __fastcall D_CPed_CreateEffectsSlot35(void* self, void*, std::uint32_t mode, std::uint32_t second, std::uint32_t third, u32 unused3) {
    Count(S_CPed_CreateEffectsSlot35);
    return CPed::CreateEffectsSlot35(self, mode, second, third, PedDeps());
}

float* __fastcall D_CPed_GetPositionSlot39(void* self, void*, float* output);
Site S_CPed_GetPositionSlot39 = { "CPed", "GetPositionSlot39", 0x008A5060, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetPositionSlot39), KeepMask(&D_CPed_GetPositionSlot39) };
float* __fastcall D_CPed_GetPositionSlot39(void* self, void*, float* output) {
    Count(S_CPed_GetPositionSlot39);
    return CPed::GetPositionSlot39(self, output, PedDeps());
}

std::uint32_t __fastcall D_CPed_CreateMembers7BCSlot42(void* self, void*);
Site S_CPed_CreateMembers7BCSlot42 = { "CPed", "CreateMembers7BCSlot42", 0x008A6780, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CreateMembers7BCSlot42), KeepMask(&D_CPed_CreateMembers7BCSlot42) };
std::uint32_t __fastcall D_CPed_CreateMembers7BCSlot42(void* self, void*) {
    Count(S_CPed_CreateMembers7BCSlot42);
    return CPed::CreateMembers7BCSlot42(self, PedDeps());
}

float* __fastcall D_CPed_ComputeBoundingBoxSlot27(void* self, void*, float* output);
Site S_CPed_ComputeBoundingBoxSlot27 = { "CPed", "ComputeBoundingBoxSlot27", 0x009E0BD0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ComputeBoundingBoxSlot27), KeepMask(&D_CPed_ComputeBoundingBoxSlot27) };
float* __fastcall D_CPed_ComputeBoundingBoxSlot27(void* self, void*, float* output) {
    Count(S_CPed_ComputeBoundingBoxSlot27);
    return CPed::ComputeBoundingBoxSlot27(self, output, PedDeps());
}

void __fastcall D_CPed_ResetAtPositionSlot31(void* self, void*, const float* position, std::uint8_t keepTarget, u32 unused2);
Site S_CPed_ResetAtPositionSlot31 = { "CPed", "ResetAtPositionSlot31", 0x008A8CC0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ResetAtPositionSlot31), KeepMask(&D_CPed_ResetAtPositionSlot31) };
void __fastcall D_CPed_ResetAtPositionSlot31(void* self, void*, const float* position, std::uint8_t keepTarget, u32 unused2) {
    Count(S_CPed_ResetAtPositionSlot31);
    CPed::ResetAtPositionSlot31(self, position, keepTarget, PedDeps());
}

void __fastcall D_CPed_UpdateAttachmentSlot70(void* self, void*);
Site S_CPed_UpdateAttachmentSlot70 = { "CPed", "UpdateAttachmentSlot70", 0x008AC540, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateAttachmentSlot70), KeepMask(&D_CPed_UpdateAttachmentSlot70) };
void __fastcall D_CPed_UpdateAttachmentSlot70(void* self, void*) {
    Count(S_CPed_UpdateAttachmentSlot70);
    CPed::UpdateAttachmentSlot70(self, PedDeps());
}

std::uint32_t __fastcall D_CPed_ProcessSlot65(void* self, void*, u32 step, std::uint8_t skipWhenAttached, std::uint32_t frame);
Site S_CPed_ProcessSlot65 = { "CPed", "ProcessSlot65", 0x008A7D70, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ProcessSlot65), KeepMask(&D_CPed_ProcessSlot65) };
std::uint32_t __fastcall D_CPed_ProcessSlot65(void* self, void*, u32 step, std::uint8_t skipWhenAttached, std::uint32_t frame) {
    float stepValue;
    std::memcpy(&stepValue, &step, 4);
    Count(S_CPed_ProcessSlot65);
    return CPed::ProcessSlot65(self, stepValue, skipWhenAttached, frame, PedDeps());
}

void __fastcall D_CPed_UpdateEffectsSlot51(void* self, void*);
Site S_CPed_UpdateEffectsSlot51 = { "CPed", "UpdateEffectsSlot51", 0x008A8340, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateEffectsSlot51), KeepMask(&D_CPed_UpdateEffectsSlot51) };
void __fastcall D_CPed_UpdateEffectsSlot51(void* self, void*) {
    Count(S_CPed_UpdateEffectsSlot51);
    CPed::UpdateEffectsSlot51(self, PedDeps());
}

void __fastcall D_CPed_UpdateGroundSlot58(void* self, void*, const float* matrix);
Site S_CPed_UpdateGroundSlot58 = { "CPed", "UpdateGroundSlot58", 0x008A15E0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateGroundSlot58), KeepMask(&D_CPed_UpdateGroundSlot58) };
void __fastcall D_CPed_UpdateGroundSlot58(void* self, void*, const float* matrix) {
    Count(S_CPed_UpdateGroundSlot58);
    CPed::UpdateGroundSlot58(self, matrix, PedDeps());
}

std::uint8_t __fastcall D_CPed_GetByteA71(void* self, void*);
Site S_CPed_GetByteA71 = { "CPed", "GetByteA71", 0x0089C0F0, 6, { 0x8A, 0x81, 0x71, 0x0A, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetByteA71), KeepMask(&D_CPed_GetByteA71) };
std::uint8_t __fastcall D_CPed_GetByteA71(void* self, void*) {
    if (Count(S_CPed_GetByteA71))
        return ShadowRead<std::uint8_t>(S_CPed_GetByteA71, [&] { return CPed::GetByteA71(self); }, [&] { return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(S_CPed_GetByteA71.trampoline)(self, nullptr); });
    return CPed::GetByteA71(self);
}

void __fastcall D_CPed_SetByteA71(void* self, void*, std::uint32_t value);
Site S_CPed_SetByteA71 = { "CPed", "SetByteA71", 0x0089C0E0, 10, { 0x8A, 0x44, 0x24, 0x04, 0x88, 0x81, 0x71, 0x0A, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetByteA71), KeepMask(&D_CPed_SetByteA71) };
void __fastcall D_CPed_SetByteA71(void* self, void*, std::uint32_t value) {
    if (Count(S_CPed_SetByteA71)) {
        ShadowWrite<0xA74>(S_CPed_SetByteA71, self, [&](void* copy) { CPed::SetByteA71(copy, static_cast<u8>(value)); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(S_CPed_SetByteA71.trampoline)(self, nullptr, value); });
        return;
    }
    CPed::SetByteA71(self, static_cast<u8>(value));
}

void __fastcall D_CPed_SetFieldBB0To1B6(void* self, void*);
Site S_CPed_SetFieldBB0To1B6 = { "CPed", "SetFieldBB0To1B6", 0x0089CE20, 10, { 0xC7, 0x81, 0xB0, 0x0B, 0x00, 0x00, 0xB6, 0x01, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetFieldBB0To1B6), KeepMask(&D_CPed_SetFieldBB0To1B6) };
void __fastcall D_CPed_SetFieldBB0To1B6(void* self, void*) {
    if (Count(S_CPed_SetFieldBB0To1B6)) {
        ShadowWrite<0xBB4>(S_CPed_SetFieldBB0To1B6, self, [&](void* copy) { CPed::SetFieldBB0To1B6(copy); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*)>(S_CPed_SetFieldBB0To1B6.trampoline)(self, nullptr); });
        return;
    }
    CPed::SetFieldBB0To1B6(self);
}

std::uint32_t __fastcall D_CPed_GetBlock60Of228(void* self, void*);
Site S_CPed_GetBlock60Of228 = { "CPed", "GetBlock60Of228", 0x004389D0, 6, { 0x8B, 0x81, 0x28, 0x02, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetBlock60Of228), KeepMask(&D_CPed_GetBlock60Of228) };
std::uint32_t __fastcall D_CPed_GetBlock60Of228(void* self, void*) {
    if (Count(S_CPed_GetBlock60Of228))
        return ShadowRead<std::uint32_t>(S_CPed_GetBlock60Of228, [&] { return CPed::GetBlock60Of228(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetBlock60Of228.trampoline)(self, nullptr); });
    return CPed::GetBlock60Of228(self);
}

void __fastcall D_CPed_SetFloatAB0(void* self, void*, std::uint32_t bits);
Site S_CPed_SetFloatAB0 = { "CPed", "SetFloatAB0", 0x0089D0F0, 6, { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetFloatAB0), KeepMask(&D_CPed_SetFloatAB0) };
void __fastcall D_CPed_SetFloatAB0(void* self, void*, std::uint32_t bits) {
    if (Count(S_CPed_SetFloatAB0)) {
        ShadowWrite<0xAB8>(S_CPed_SetFloatAB0, self, [&](void* copy) { CPed::SetFloatAB0(copy, reinterpret_cast<const float&>(bits)); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(S_CPed_SetFloatAB0.trampoline)(self, nullptr, bits); });
        return;
    }
    CPed::SetFloatAB0(self, reinterpret_cast<const float&>(bits));
}

void __fastcall D_CPed_SetFloatAB4(void* self, void*, std::uint32_t bits);
Site S_CPed_SetFloatAB4 = { "CPed", "SetFloatAB4", 0x0089D110, 6, { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetFloatAB4), KeepMask(&D_CPed_SetFloatAB4) };
void __fastcall D_CPed_SetFloatAB4(void* self, void*, std::uint32_t bits) {
    if (Count(S_CPed_SetFloatAB4)) {
        ShadowWrite<0xAB8>(S_CPed_SetFloatAB4, self, [&](void* copy) { CPed::SetFloatAB4(copy, reinterpret_cast<const float&>(bits)); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(S_CPed_SetFloatAB4.trampoline)(self, nullptr, bits); });
        return;
    }
    CPed::SetFloatAB4(self, reinterpret_cast<const float&>(bits));
}

std::uint32_t __fastcall D_CPed_GetFieldB40IfFlag26C(void* self, void*);
Site S_CPed_GetFieldB40IfFlag26C = { "CPed", "GetFieldB40IfFlag26C", 0x00426AB0, 7, { 0xF6, 0x81, 0x6C, 0x02, 0x00, 0x00, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_GetFieldB40IfFlag26C), KeepMask(&D_CPed_GetFieldB40IfFlag26C) };
std::uint32_t __fastcall D_CPed_GetFieldB40IfFlag26C(void* self, void*) {
    if (Count(S_CPed_GetFieldB40IfFlag26C))
        return ShadowRead<std::uint32_t>(S_CPed_GetFieldB40IfFlag26C, [&] { return CPed::GetFieldB40IfFlag26C(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_GetFieldB40IfFlag26C.trampoline)(self, nullptr); });
    return CPed::GetFieldB40IfFlag26C(self);
}

void __fastcall D_CPed_SetState7C8(void* self, void*, std::uint32_t value, std::uint32_t unused);
Site S_CPed_SetState7C8 = { "CPed", "SetState7C8", 0x0089C390, 10, { 0x8B, 0x44, 0x24, 0x04, 0x89, 0x81, 0xC8, 0x07, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetState7C8), KeepMask(&D_CPed_SetState7C8) };
void __fastcall D_CPed_SetState7C8(void* self, void*, std::uint32_t value, std::uint32_t unused) {
    if (Count(S_CPed_SetState7C8)) {
        ShadowWrite<0x7D0>(S_CPed_SetState7C8, self, [&](void* copy) { CPed::SetState7C8(copy, value, PedMethodDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t)>(S_CPed_SetState7C8.trampoline)(self, nullptr, value, unused); });
        return;
    }
    CPed::SetState7C8(self, value, PedMethodDeps());
}

void __fastcall D_CPed_AttachMember7C0(void* self, void*, void* member);
Site S_CPed_AttachMember7C0 = { "CPed", "AttachMember7C0", 0x0089C350, 10, { 0x8B, 0x44, 0x24, 0x04, 0x89, 0x81, 0xC0, 0x07, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_AttachMember7C0), KeepMask(&D_CPed_AttachMember7C0) };
void __fastcall D_CPed_AttachMember7C0(void* self, void*, void* member) {
    Count(S_CPed_AttachMember7C0);
    CPed::AttachMember7C0(self, member, PedMethodDeps());
}

void __fastcall D_CPed_AttachMember7C4(void* self, void*, void* member);
Site S_CPed_AttachMember7C4 = { "CPed", "AttachMember7C4", 0x0089C370, 10, { 0x8B, 0x44, 0x24, 0x04, 0x89, 0x81, 0xC4, 0x07, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_AttachMember7C4), KeepMask(&D_CPed_AttachMember7C4) };
void __fastcall D_CPed_AttachMember7C4(void* self, void*, void* member) {
    Count(S_CPed_AttachMember7C4);
    CPed::AttachMember7C4(self, member, PedMethodDeps());
}

std::uint8_t __fastcall D_CPed_QueryObjectB40(void* self, void*);
Site S_CPed_QueryObjectB40 = { "CPed", "QueryObjectB40", 0x0089DFB0, 7, { 0xF6, 0x81, 0x6C, 0x02, 0x00, 0x00, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_QueryObjectB40), KeepMask(&D_CPed_QueryObjectB40) };
std::uint8_t __fastcall D_CPed_QueryObjectB40(void* self, void*) {
    Count(S_CPed_QueryObjectB40);
    return CPed::QueryObjectB40(self, PedMethodDeps());
}

void __fastcall D_CPed_SetTimedFloatA74(void* self, void*, std::uint32_t bits);
Site S_CPed_SetTimedFloatA74 = { "CPed", "SetTimedFloatA74", 0x0089D040, 6, { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetTimedFloatA74), KeepMask(&D_CPed_SetTimedFloatA74) };
void __fastcall D_CPed_SetTimedFloatA74(void* self, void*, std::uint32_t bits) {
    if (Count(S_CPed_SetTimedFloatA74)) {
        ShadowWrite<0xA80>(S_CPed_SetTimedFloatA74, self, [&](void* copy) { CPed::SetTimedFloatA74(copy, reinterpret_cast<const float&>(bits), PedMethodDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(S_CPed_SetTimedFloatA74.trampoline)(self, nullptr, bits); });
        return;
    }
    CPed::SetTimedFloatA74(self, reinterpret_cast<const float&>(bits), PedMethodDeps());
}

void __fastcall D_CPed_ReleaseListD68(void* self, void*);
Site S_CPed_ReleaseListD68 = { "CPed", "ReleaseListD68", 0x0089E070, 8, { 0x56, 0x57, 0x8D, 0xB1, 0x68, 0x0D, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseListD68), KeepMask(&D_CPed_ReleaseListD68) };
void __fastcall D_CPed_ReleaseListD68(void* self, void*) {
    Count(S_CPed_ReleaseListD68);
    CPed::ReleaseListD68(self, PedMethodDeps());
}

void __fastcall D_CPed_ExpireState7C8(void* self, void*);
Site S_CPed_ExpireState7C8 = { "CPed", "ExpireState7C8", 0x008AACD0, 7, { 0x83, 0xB9, 0xC8, 0x07, 0x00, 0x00, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ExpireState7C8), KeepMask(&D_CPed_ExpireState7C8) };
void __fastcall D_CPed_ExpireState7C8(void* self, void*) {
    Count(S_CPed_ExpireState7C8);
    CPed::ExpireState7C8(self, PedMethodDeps());
}

std::uint32_t __fastcall D_CPed_TestState210(void* self, void*);
Site S_CPed_TestState210 = { "CPed", "TestState210", 0x00444410, 7, { 0x80, 0xB9, 0x10, 0x02, 0x00, 0x00, 0x00 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_TestState210), KeepMask(&D_CPed_TestState210) };
std::uint32_t __fastcall D_CPed_TestState210(void* self, void*) {
    if (Count(S_CPed_TestState210))
        return ShadowRead<std::uint32_t>(S_CPed_TestState210, [&] { return CPed::TestState210(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_TestState210.trampoline)(self, nullptr); });
    return CPed::TestState210(self);
}

std::uint8_t __fastcall D_CPed_CompareIndex264(void* self, void*);
Site S_CPed_CompareIndex264 = { "CPed", "CompareIndex264", 0x008A5700, 14, { 0x56, 0x57, 0x8B, 0xF9, 0xF7, 0x87, 0x64, 0x02, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CompareIndex264), KeepMask(&D_CPed_CompareIndex264) };
std::uint8_t __fastcall D_CPed_CompareIndex264(void* self, void*) {
    Count(S_CPed_CompareIndex264);
    return CPed::CompareIndex264(self, PedMethodDeps());
}

std::uint32_t __fastcall D_CPed_TestFlags26C(void* self, void*);
Site S_CPed_TestFlags26C = { "CPed", "TestFlags26C", 0x00426A30, 7, { 0xF6, 0x81, 0x6C, 0x02, 0x00, 0x00, 0x04 }, -1, -1, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_TestFlags26C), KeepMask(&D_CPed_TestFlags26C) };
std::uint32_t __fastcall D_CPed_TestFlags26C(void* self, void*) {
    if (Count(S_CPed_TestFlags26C))
        return ShadowRead<std::uint32_t>(S_CPed_TestFlags26C, [&] { return CPed::TestFlags26C(self); }, [&] { return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(S_CPed_TestFlags26C.trampoline)(self, nullptr); });
    return CPed::TestFlags26C(self);
}

void __fastcall D_CPed_ReleaseObjectD78(void* self, void*);
Site S_CPed_ReleaseObjectD78 = { "CPed", "ReleaseObjectD78", 0x0089DC70, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x78, 0x0D, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseObjectD78), KeepMask(&D_CPed_ReleaseObjectD78) };
void __fastcall D_CPed_ReleaseObjectD78(void* self, void*) {
    Count(S_CPed_ReleaseObjectD78);
    CPed::ReleaseObjectD78(self, PedMethodDeps());
}

void __fastcall D_CPed_ReleaseSlotD30(void* self, void*);
Site S_CPed_ReleaseSlotD30 = { "CPed", "ReleaseSlotD30", 0x0089C980, 7, { 0x83, 0xB9, 0x34, 0x0D, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseSlotD30), KeepMask(&D_CPed_ReleaseSlotD30) };
void __fastcall D_CPed_ReleaseSlotD30(void* self, void*) {
    Count(S_CPed_ReleaseSlotD30);
    CPed::ReleaseSlotD30(self, PedMethodDeps());
}

void __fastcall D_CPed_DetachObjectB40(void* self, void*, std::uint32_t argument);
Site S_CPed_DetachObjectB40 = { "CPed", "DetachObjectB40", 0x0089D8F0, 10, { 0x56, 0x8B, 0xF1, 0x81, 0x4E, 0x24, 0x00, 0x04, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DetachObjectB40), KeepMask(&D_CPed_DetachObjectB40) };
void __fastcall D_CPed_DetachObjectB40(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_DetachObjectB40);
    CPed::DetachObjectB40(self, argument, PedMethodDeps());
}

void __fastcall D_CPed_SetThresholdFlags214(void* self, void*, std::uint32_t bits);
Site S_CPed_SetThresholdFlags214 = { "CPed", "SetThresholdFlags214", 0x0089E5A0, 8, { 0xF3, 0x0F, 0x10, 0x0D, 0x38, 0xEA, 0xDC, 0x00 }, -1, 4, true, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetThresholdFlags214), KeepMask(&D_CPed_SetThresholdFlags214) };
void __fastcall D_CPed_SetThresholdFlags214(void* self, void*, std::uint32_t bits) {
    if (Count(S_CPed_SetThresholdFlags214)) {
        ShadowWrite<0x218>(S_CPed_SetThresholdFlags214, self, [&](void* copy) { CPed::SetThresholdFlags214(copy, reinterpret_cast<const float&>(bits), PedMethodDeps()); },
            [&] { reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(S_CPed_SetThresholdFlags214.trampoline)(self, nullptr, bits); });
        return;
    }
    CPed::SetThresholdFlags214(self, reinterpret_cast<const float&>(bits), PedMethodDeps());
}

void __fastcall D_CPed_ReleaseState264(void* self, void*, std::uint32_t immediate);
Site S_CPed_ReleaseState264 = { "CPed", "ReleaseState264", 0x008AA480, 8, { 0x56, 0x8B, 0xF1, 0xE8, 0x78, 0xB2, 0xFF, 0xFF }, 4, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ReleaseState264), KeepMask(&D_CPed_ReleaseState264) };
void __fastcall D_CPed_ReleaseState264(void* self, void*, std::uint32_t immediate) {
    Count(S_CPed_ReleaseState264);
    CPed::ReleaseState264(self, static_cast<u8>(immediate), PedMethodDeps());
}

std::uint32_t __fastcall D_CPed_DispatchTask38(void* self, void*);
Site S_CPed_DispatchTask38 = { "CPed", "DispatchTask38", 0x008AAC50, 6, { 0x57, 0x8B, 0xF9, 0x8B, 0x47, 0x38 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_DispatchTask38), KeepMask(&D_CPed_DispatchTask38) };
std::uint32_t __fastcall D_CPed_DispatchTask38(void* self, void*) {
    Count(S_CPed_DispatchTask38);
    return CPed::DispatchTask38(self, PedMethodDeps());
}

void __fastcall D_CPed_UpdateMember7C4(void* self, void*, std::uint32_t release);
Site S_CPed_UpdateMember7C4 = { "CPed", "UpdateMember7C4", 0x0089C2C0, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xC4, 0x07, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateMember7C4), KeepMask(&D_CPed_UpdateMember7C4) };
void __fastcall D_CPed_UpdateMember7C4(void* self, void*, std::uint32_t release) {
    Count(S_CPed_UpdateMember7C4);
    CPed::UpdateMember7C4(self, static_cast<u8>(release), PedMethodDeps());
}

std::uint8_t __fastcall D_CPed_TestAvailability(void* self, void*, std::uint32_t first, std::uint32_t second);
Site S_CPed_TestAvailability = { "CPed", "TestAvailability", 0x008A33F0, 5, { 0x80, 0x7C, 0x24, 0x08, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_TestAvailability), KeepMask(&D_CPed_TestAvailability) };
std::uint8_t __fastcall D_CPed_TestAvailability(void* self, void*, std::uint32_t first, std::uint32_t second) {
    Count(S_CPed_TestAvailability);
    return CPed::TestAvailability(self, static_cast<u8>(first), static_cast<u8>(second), PedMethodDeps());
}

void __fastcall D_CPed_ApplyHeadingAB0(void* self, void*);
Site S_CPed_ApplyHeadingAB0 = { "CPed", "ApplyHeadingAB0", 0x008A28B0, 10, { 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0xC8, 0x07, 0x00, 0x00, 0x03 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ApplyHeadingAB0), KeepMask(&D_CPed_ApplyHeadingAB0) };
void __fastcall D_CPed_ApplyHeadingAB0(void* self, void*) {
    Count(S_CPed_ApplyHeadingAB0);
    CPed::ApplyHeadingAB0(self, PedMethodDeps());
}

const game::PedRoutineDependencies& PedRoutineDeps() {
    static const game::PedRoutineDependencies deps = MakePedRoutineDependencies();
    return deps;
}

const game::PlayerPedScanDependencies& ScanDeps() {
    static const game::PlayerPedScanDependencies deps = MakeScanDependencies();
    return deps;
}

void __fastcall D_CPed_UpdateFloatD38(void* self, void*);
Site S_CPed_UpdateFloatD38 = { "CPed", "UpdateFloatD38", 0x008A0720, 6, { 0x83, 0xEC, 0x08, 0x57, 0x8B, 0xF9 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateFloatD38), KeepMask(&D_CPed_UpdateFloatD38) };
void __fastcall D_CPed_UpdateFloatD38(void* self, void*) {
    Count(S_CPed_UpdateFloatD38);
    CPed::UpdateFloatD38(self, PedRoutineDeps());
}

void __fastcall D_CPed_ApplyScaledVectorA90(void* self, void*, float step);
Site S_CPed_ApplyScaledVectorA90 = { "CPed", "ApplyScaledVectorA90", 0x0089D270, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_ApplyScaledVectorA90), KeepMask(&D_CPed_ApplyScaledVectorA90) };
void __fastcall D_CPed_ApplyScaledVectorA90(void* self, void*, float step) {
    Count(S_CPed_ApplyScaledVectorA90);
    CPed::ApplyScaledVectorA90(self, step, PedRoutineDeps());
}

std::uint8_t __fastcall D_CPed_SetState264(void* self, void*, std::uint32_t argument);
Site S_CPed_SetState264 = { "CPed", "SetState264", 0x008AC9D0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_SetState264), KeepMask(&D_CPed_SetState264) };
std::uint8_t __fastcall D_CPed_SetState264(void* self, void*, std::uint32_t argument) {
    Count(S_CPed_SetState264);
    return CPed::SetState264(self, argument, PedRoutineDeps());
}

std::uint8_t __fastcall D_CPed_CopyMatrix(void* self, void*, void* output, std::uint32_t argument);
Site S_CPed_CopyMatrix = { "CPed", "CopyMatrix", 0x008A4D00, 5, { 0x56, 0x8B, 0xF1, 0x8B, 0x06 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_CopyMatrix), KeepMask(&D_CPed_CopyMatrix) };
std::uint8_t __fastcall D_CPed_CopyMatrix(void* self, void*, void* output, std::uint32_t argument) {
    Count(S_CPed_CopyMatrix);
    return CPed::CopyMatrix(self, output, argument, PedRoutineDeps());
}

void __fastcall D_CPed_UpdateStateB90(void* self, void*);
Site S_CPed_UpdateStateB90 = { "CPed", "UpdateStateB90", 0x008A08A0, 6, { 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateStateB90), KeepMask(&D_CPed_UpdateStateB90) };
void __fastcall D_CPed_UpdateStateB90(void* self, void*) {
    Count(S_CPed_UpdateStateB90);
    CPed::UpdateStateB90(self, PedRoutineDeps());
}

void __fastcall D_CPed_UpdateVectorBE0(void* self, void*);
Site S_CPed_UpdateVectorBE0 = { "CPed", "UpdateVectorBE0", 0x0089FE30, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x78 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateVectorBE0), KeepMask(&D_CPed_UpdateVectorBE0) };
void __fastcall D_CPed_UpdateVectorBE0(void* self, void*) {
    Count(S_CPed_UpdateVectorBE0);
    CPed::UpdateVectorBE0(self, PedRoutineDeps());
}

void __fastcall D_CPed_UpdateHandle7A8(void* self, void*);
Site S_CPed_UpdateHandle7A8 = { "CPed", "UpdateHandle7A8", 0x00446970, 9, { 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x1C, 0x02, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPed_UpdateHandle7A8), KeepMask(&D_CPed_UpdateHandle7A8) };
void __fastcall D_CPed_UpdateHandle7A8(void* self, void*) {
    Count(S_CPed_UpdateHandle7A8);
    CPed::UpdateHandle7A8(self, PedRoutineDeps());
}

void __fastcall D_CPlayerPed_ScanNearbyEntries(void* self, void*);
Site S_CPlayerPed_ScanNearbyEntries = { "CPlayerPed", "ScanNearbyEntries", 0x009BFAF0, 6, { 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPlayerPed_ScanNearbyEntries), KeepMask(&D_CPlayerPed_ScanNearbyEntries) };
void __fastcall D_CPlayerPed_ScanNearbyEntries(void* self, void*) {
    Count(S_CPlayerPed_ScanNearbyEntries);
    game::CPlayerPed::ScanNearbyEntries(self, ScanDeps());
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
    &S_CPed_GetByteA71,
    &S_CPed_SetByteA71,
    &S_CPed_SetFieldBB0To1B6,
    &S_CPed_GetBlock60Of228,
    &S_CPed_SetFloatAB0,
    &S_CPed_SetFloatAB4,
    &S_CPed_GetFieldB40IfFlag26C,
    &S_CPed_SetState7C8,
    &S_CPed_AttachMember7C0,
    &S_CPed_AttachMember7C4,
    &S_CPed_QueryObjectB40,
    &S_CPed_SetTimedFloatA74,
    &S_CPed_ReleaseListD68,
    &S_CPed_ExpireState7C8,
    &S_CPed_TestState210,
    &S_CPed_CompareIndex264,
    &S_CPed_TestFlags26C,
    &S_CPed_ReleaseObjectD78,
    &S_CPed_ReleaseSlotD30,
    &S_CPed_DetachObjectB40,
    &S_CPed_SetThresholdFlags214,
    &S_CPed_ReleaseState264,
    &S_CPed_DispatchTask38,
    &S_CPed_UpdateMember7C4,
    &S_CPed_TestAvailability,
    &S_CPed_ApplyHeadingAB0,
    &S_CPed_UpdateFloatD38,
    &S_CPed_ApplyScaledVectorA90,
    &S_CPed_SetState264,
    &S_CPed_CopyMatrix,
    &S_CPed_UpdateStateB90,
    &S_CPed_UpdateVectorBE0,
    &S_CPed_UpdateHandle7A8,
    &S_CPlayerPed_ScanNearbyEntries,
};
extern const std::size_t PedSiteCount = 106;

}  // namespace reiv::hooks
