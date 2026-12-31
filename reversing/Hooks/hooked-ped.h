#pragma once
// Misma interfaz que CPed, pero cada llamada entra por una copia de los primeros bytes
// de la original con el hook instalado en Replace: salto -> detour -> dependencias de
// ReplacementDepsPed (resueltas por el banco) -> reconstrucción. Las dependencias que
// pasa el banco se ignoran.
#include "hooked-copy.h"

namespace reiv::game {
struct HookedCPed {
    static std::uint8_t ReturnFalseSlot9() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReturnFalseSlot9");
        return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static void SetFlag24Bit5AndForward(void* object, std::uint32_t argument) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "SetFlag24Bit5AndForward");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, argument);
    }
    static void ForwardToObjects7C0(void* object, std::uint32_t argument) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardToObjects7C0");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, argument);
    }
    static float GetHeightWithOffsetFC(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetHeightWithOffsetFC");
        return reinterpret_cast<float(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static const void* GetMatrixRow20(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetMatrixRow20");
        return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static const void* GetMatrixRow10(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetMatrixRow10");
        return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint8_t ReturnTrueSlot28() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReturnTrueSlot28");
        return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static std::uint8_t ReturnFalseSlot30() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReturnFalseSlot30");
        return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t)>(entry)(nullptr, nullptr, 0u, 0u, 0u);
    }
    static void EmptySlot37() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "EmptySlot37");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(entry)(nullptr, nullptr, 0u);
    }
    static std::uint32_t GetField7C4(const void* object) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetField7C4");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t GetField7BC(const void* object) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetField7BC");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void EmptySlot49() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "EmptySlot49");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static std::uint32_t GetField21C(const void* object) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetField21C");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t DispatchByByte6C(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "DispatchByByte6C");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t GetInvertedBit3Field118(const void* object) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetInvertedBit3Field118");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void SetVectorSlot2(void* object, const void* input, std::uint8_t skipNotify, std::uint32_t argument) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "SetVectorSlot2");
        reinterpret_cast<void(__fastcall*)(void*, void*, const void*, std::uint8_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, input, skipNotify, argument);
    }
    static void* GetVectorSlot59(void* object, void* output, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetVectorSlot59");
        return reinterpret_cast<void*(__fastcall*)(void*, void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, output);
    }
    static std::uint32_t ReturnOneSlot66() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReturnOneSlot66");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t)>(entry)(nullptr, nullptr, 0u, 0u);
    }
    static void CopyBlock200(void* object, const void* input) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CopyBlock200");
        reinterpret_cast<void(__fastcall*)(void*, void*, const void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, input);
    }
    static void SyncFlagsFromObjectB40(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "SyncFlagsFromObjectB40");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t ForwardSlot13(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardSlot13");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint8_t RunDrawableCallsSlot16(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "RunDrawableCallsSlot16");
        return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t ForwardSlot17(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardSlot17");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t RefreshObject224Slot32(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "RefreshObject224Slot32");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t ForwardSlot38(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardSlot38");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void ResetAndForwardSlot69(void* object, std::uint32_t argument, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ResetAndForwardSlot69");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, argument);
    }
    static std::uint32_t DispatchRelatedSlot44(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "DispatchRelatedSlot44");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t ForwardSlot72(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardSlot72");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t LookupIndex48Slot7(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "LookupIndex48Slot7");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t ReleaseIndex48Slot8(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReleaseIndex48Slot8");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t TransformSlot20(void* object, void* output, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "TransformSlot20");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, output);
    }
    static float TransformAndHeightSlot23(void* object, void* output, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "TransformAndHeightSlot23");
        return reinterpret_cast<float(__fastcall*)(void*, void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, output);
    }
    static std::uint32_t FilterArgumentSlot15(void* object, std::uint32_t argument, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "FilterArgumentSlot15");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, argument);
    }
    static void DetachObject1BCSlot68(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "DetachObject1BCSlot68");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void NotifyObject38Slot43(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "NotifyObject38Slot43");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void CollectRelatedSlot46(void* object, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CollectRelatedSlot46");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t*, std::int32_t*, std::int32_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, array, count, limit, extra);
    }
    static void CheckObject7C4Slot57(void* object, std::uint32_t first, std::uint32_t second, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CheckObject7C4Slot57");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, first, second);
    }
    static void CheckDistance7C4Slot45(void* object, std::uint32_t reset, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CheckDistance7C4Slot45");
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, reset);
    }
    static std::uint32_t UpdateMember80Slot54(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateMember80Slot54");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t PreUpdateSlot33(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "PreUpdateSlot33");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void* TransformPointSlot21(void* object, void* output, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "TransformPointSlot21");
        return reinterpret_cast<void*(__fastcall*)(void*, void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, output);
    }
    static void CollectFromMembersSlot18(void* object, void* argument, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CollectFromMembersSlot18");
        reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, argument);
    }
    static void ReleaseList70Slot6(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReleaseList70Slot6");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t SetMatrixSlot1(void* object, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "SetMatrixSlot1");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, const void*, std::uint8_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, matrix, skipNotify, argument);
    }
    static std::uint32_t UpdateFlags118Slot64(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateFlags118Slot64");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void* DeletingSlot0(void* object, std::uint32_t flags, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "DeletingSlot0");
        return reinterpret_cast<void*(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, flags);
    }
    static std::uint32_t ForwardSlot14(void* object, std::uint32_t argument, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardSlot14");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, argument);
    }
    static void ResetBlockE0Slot34(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ResetBlockE0Slot34");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t CreateObject6CSlot47(void* object, std::uint32_t first, std::uint32_t second, std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CreateObject6CSlot47");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, first, second, third, fourth, fifth);
    }
    static std::uint32_t ReturnOneSlot48() {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ReturnOneSlot48");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static std::uint32_t ForwardFloatSlot60(void* object, const float& value, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardFloatSlot60"); std::uint32_t valueBits; std::memcpy(&valueBits, &value, 4);
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, valueBits);
    }
    static std::uint32_t ForwardFloatSlot61(void* object, const float& value, std::uint32_t argument, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardFloatSlot61"); std::uint32_t valueBits; std::memcpy(&valueBits, &value, 4);
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, valueBits, argument);
    }
    static std::uint32_t ForwardFloatSlot62(void* object, const float& value, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ForwardFloatSlot62"); std::uint32_t valueBits; std::memcpy(&valueBits, &value, 4);
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, valueBits);
    }
    static float GetField1F0(const void* object) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetField1F0");
        return reinterpret_cast<float(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void UpdateMembersSlot73(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateMembersSlot73");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t GetGlobalSlot75(const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetGlobalSlot75");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static const void* GetAddressSlot76(const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetAddressSlot76");
        return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static const void* GetAddressSlot77(const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetAddressSlot77");
        return reinterpret_cast<const void*(__fastcall*)(void*, void*)>(entry)(nullptr, nullptr);
    }
    static void SetHeadingSlot3(void* object, const float& heading, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "SetHeadingSlot3"); std::uint32_t headingBits; std::memcpy(&headingBits, &heading, 4);
        reinterpret_cast<void(__fastcall*)(void*, void*, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, headingBits);
    }
    static void AddToSectorsSlot5(void* object, const float* rect, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "AddToSectorsSlot5");
        reinterpret_cast<void(__fastcall*)(void*, void*, const float*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, rect);
    }
    static float* ComputeRectSlot26(void* object, float* rect, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ComputeRectSlot26");
        return reinterpret_cast<float*(__fastcall*)(void*, void*, float*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, rect);
    }
    static std::uint8_t UpdateSlot29(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateSlot29");
        return reinterpret_cast<std::uint8_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void AddToSectorsSlot4(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "AddToSectorsSlot4");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t CreateEffectsSlot35(void* object, std::uint32_t mode, std::uint32_t second, std::uint32_t third, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CreateEffectsSlot35");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, mode, second, third, 0u);
    }
    static float* GetPositionSlot39(void* object, float* output, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "GetPositionSlot39");
        return reinterpret_cast<float*(__fastcall*)(void*, void*, float*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, output);
    }
    static std::uint32_t CreateMembers7BCSlot42(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "CreateMembers7BCSlot42");
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static float* ComputeBoundingBoxSlot27(void* object, float* output, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ComputeBoundingBoxSlot27");
        return reinterpret_cast<float*(__fastcall*)(void*, void*, float*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, output);
    }
    static void ResetAtPositionSlot31(void* object, const float* position, std::uint8_t keepTarget, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ResetAtPositionSlot31");
        reinterpret_cast<void(__fastcall*)(void*, void*, const float*, std::uint8_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, position, keepTarget, 0u);
    }
    static void UpdateAttachmentSlot70(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateAttachmentSlot70");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static std::uint32_t ProcessSlot65(void* object, float step, std::uint8_t skipWhenAttached, std::uint32_t frame, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "ProcessSlot65"); std::uint32_t stepBits; std::memcpy(&stepBits, &step, 4);
        return reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint8_t, std::uint32_t)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, stepBits, skipWhenAttached, frame);
    }
    static void UpdateEffectsSlot51(void* object, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateEffectsSlot51");
        reinterpret_cast<void(__fastcall*)(void*, void*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr);
    }
    static void UpdateGroundSlot58(void* object, const float* matrix, const PedSlotDependencies&) {
        static void* const entry = reiv::hooks::HookedCopy("CPed", "UpdateGroundSlot58");
        reinterpret_cast<void(__fastcall*)(void*, void*, const float*)>(entry)(const_cast<void*>(static_cast<const void*>(object)), nullptr, matrix);
    }
};
}  // namespace reiv::game
