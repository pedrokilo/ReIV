#pragma once
// Las mismas interfaces que usan los bancos de CPlayerPed y de los comandos de dibujo,
// entrando por una copia del prólogo original con el hook en Replace. Las dependencias
// que pasa cada banco se ignoran: el detour usa las de ReplacementDeps, resueltas por
// BankMap hacia los mismos stubs.
#include "hooked-copy.h"

#define ENTRY(owner, name) static void* const entry = reiv::hooks::HookedCopy(owner, name)

namespace reiv::hooked {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
template <class R, class... A>
R Enter(void* entry, const void* self, A... arguments) {
    return reinterpret_cast<R(__fastcall*)(void*, void*, A...)>(entry)(const_cast<void*>(self), nullptr, arguments...);
}
inline u32 Raw(float value) {
    u32 bits;
    std::memcpy(&bits, &value, 4);
    return bits;
}
}

namespace reiv::game {
struct HookedDestruction {
    static void Destroy(void* o, const PlayerPedDestructionDependencies&) {
        ENTRY("CPlayerPed", "Destroy"); reiv::hooked::Enter<void>(entry, o);
    }
    static void* DestroyDeleting(void* o, std::uint32_t flags, const PlayerPedDestructionDependencies&) {
        ENTRY("CPlayerPed", "DestroyDeleting"); return reiv::hooked::Enter<void*>(entry, o, flags);
    }
};
struct HookedControl {
    static std::uint32_t ApplyModel(void* o, std::uint32_t model, const PlayerPedControlDependencies&) {
        ENTRY("CPlayerPed", "ApplyModel"); return reiv::hooked::Enter<std::uint32_t>(entry, o, model);
    }
    static void* CreateControl(void* o, std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t e,
                               std::uint32_t n, const PlayerPedControlDependencies&) {
        ENTRY("CPlayerPed", "CreateControl"); return reiv::hooked::Enter<void*>(entry, o, a, b, c, e, n);
    }
};
struct HookedCounter {
    static void Update(void* o, const PlayerPedCounterDependencies&) {
        ENTRY("CPlayerPed", "UpdateCounter"); reiv::hooked::Enter<void>(entry, o);
    }
    static void UpdateSlot73(void* o, const PlayerPedCounterDependencies&) {
        ENTRY("CPlayerPed", "UpdateSlot73"); reiv::hooked::Enter<void>(entry, o);
    }
};
struct HookedConstruction {
    static std::uint32_t RandomOffset(std::uint32_t r, std::uint32_t s, std::uint32_t range) {
        return PlayerPedConstruction::RandomOffset(r, s, range);
    }
    static void* Construct(void* o, std::uint32_t a, std::uint32_t b, std::uint32_t c,
                           const PlayerPedConstructionDependencies&) {
        ENTRY("CPlayerPed", "Construct"); return reiv::hooked::Enter<void*>(entry, o, a, b, c);
    }
};
struct HookedNonvirtual {
    static void* ResolveIfPlayerFlags(const void* o, const PlayerPedNonvirtualDependencies&) {
        ENTRY("CPlayerPed", "ResolveIfPlayerFlags"); return reiv::hooked::Enter<void*>(entry, o);
    }
    static void CallBlockIfPlayerFlags(void* o, const PlayerPedNonvirtualDependencies&) {
        ENTRY("CPlayerPed", "CallBlockIfPlayerFlags"); reiv::hooked::Enter<void>(entry, o);
    }
    static void InitializeRelations(void* o, const PlayerPedInitializationDependencies&) {
        ENTRY("CPlayerPed", "InitializeRelations"); reiv::hooked::Enter<void>(entry, o);
    }
};
struct HookedModelReset {
    static void Reset(void* o, std::uint8_t argument, const PlayerPedModelResetDependencies&) {
        ENTRY("CPlayerPed", "ResetModelState"); reiv::hooked::Enter<void>(entry, o, static_cast<std::uint32_t>(argument));
    }
};
struct HookedReferenceClear {
    static void ClearFieldE74(void* o, const PlayerPedReferenceClearDependencies&) {
        ENTRY("CPlayerPed", "ClearReferenceE74"); reiv::hooked::Enter<void>(entry, o);
    }
};
struct HookedRelatedFlags {
    static std::uint32_t UpdateRaw(void* o, const PlayerPedRelatedFlagDependencies&) {
        ENTRY("CPlayerPed", "UpdateRelatedFlagsRaw"); return reiv::hooked::Enter<std::uint32_t>(entry, o);
    }
};

// Estas estructuras las arman los bancos con variables locales: se capturan sus
// punteros para que BankMap pueda devolverlos.
inline const void* captured[4];
struct CapturedAccumulation {
    CapturedAccumulation(const std::uint32_t* a, const std::uint32_t* b, const std::uint32_t* c, const std::uint32_t* d) {
        captured[0] = a; captured[1] = b; captured[2] = c; captured[3] = d;
    }
};
struct HookedAccumulation {
    static void AdvanceFieldEE0(void* o, const CapturedAccumulation&) {
        ENTRY("CPlayerPed", "AdvanceFieldEE0"); reiv::hooked::Enter<void>(entry, o);
    }
};
struct CapturedExtraFields {
    CapturedExtraFields(const std::uint32_t* a, const std::uint32_t* b) { captured[0] = a; captured[1] = b; }
};
struct HookedExtraFields {
    static std::uint8_t TestFieldEE4(const void* o, const CapturedExtraFields&) {
        ENTRY("CPlayerPed", "TestFieldEE4"); return reiv::hooked::Enter<std::uint8_t>(entry, o);
    }
    static void ResetFieldEEC(void* o, const CapturedExtraFields&) {
        ENTRY("CPlayerPed", "ResetFieldEEC"); reiv::hooked::Enter<void>(entry, o);
    }
};

struct HookedRectDC : CDrawRectDC {
    HookedRectDC* Construct(const DrawRectBounds* rect, std::uint32_t color, const DrawRectDependencies&) {
        ENTRY("CDrawRectDC", "Construct"); return reiv::hooked::Enter<HookedRectDC*>(entry, this, rect, color);
    }
    void* DeletingDestructor(std::uint32_t flags, const DrawRectDependencies&) {
        ENTRY("CDrawRectDC", "DeletingDestructor"); return reiv::hooked::Enter<void*>(entry, this, flags);
    }
    void Draw(const DrawRectDependencies&) { ENTRY("CDrawRectDC", "Draw"); reiv::hooked::Enter<void>(entry, this); }
    void Add() { ENTRY("CBaseDC", "Add"); reiv::hooked::Enter<void>(entry, this); }
    static std::int32_t GetSize() { ENTRY("CDrawRectDC", "GetSize"); return reiv::hooked::Enter<std::int32_t>(entry, nullptr); }
    static std::int32_t GetSlot5Value() {
        ENTRY("CDrawRectDC", "GetSlot5Value"); return reiv::hooked::Enter<std::int32_t>(entry, nullptr);
    }
};
struct HookedSpriteDC : CDrawSpriteDC {
    HookedSpriteDC* Construct(const DrawSpriteVertex* bl, const DrawSpriteVertex* tl, const DrawSpriteVertex* br,
                              const DrawSpriteVertex* tr, std::uint32_t color, std::uint32_t texture,
                              const DrawSpriteDependencies&) {
        ENTRY("CDrawSpriteDC", "Construct");
        return reiv::hooked::Enter<HookedSpriteDC*>(entry, this, bl, tl, br, tr, color, texture);
    }
    // Cuerpo compartido con CDrawRectDC: un solo sitio.
    void* DeletingDestructor(std::uint32_t flags, const DrawSpriteDependencies&) {
        ENTRY("CDrawRectDC", "DeletingDestructor"); return reiv::hooked::Enter<void*>(entry, this, flags);
    }
    void Draw(const DrawSpriteDependencies&) { ENTRY("CDrawSpriteDC", "Draw"); reiv::hooked::Enter<void>(entry, this); }
    static std::int32_t GetSize() { ENTRY("CDrawSpriteDC", "GetSize"); return reiv::hooked::Enter<std::int32_t>(entry, nullptr); }
    static std::int32_t GetSlot5Value() {
        ENTRY("CDrawSpriteDC", "GetSlot5Value"); return reiv::hooked::Enter<std::int32_t>(entry, nullptr);
    }
};
struct HookedBaseDC {
    static bool ReturnFalse() { ENTRY("CPed", "ReturnFalseSlot9"); return reiv::hooked::Enter<bool>(entry, nullptr); }
    static void* OperatorNew(std::uint32_t size, std::uint32_t argument, const DrawCommandDependencies&) {
        ENTRY("CBaseDC", "OperatorNew");
        return reinterpret_cast<void*(__cdecl*)(std::uint32_t, std::uint32_t)>(entry)(size, argument);
    }
};
}  // namespace reiv::game

namespace reiv::game::hooked_detail {
using namespace reiv::game::player_detail;
struct CapturedState {
    CapturedState(const volatile std::uint32_t* source, volatile std::uint32_t* destination,
                  player_detail::StateQueryCallback query) {
        captured[0] = const_cast<const std::uint32_t*>(source);
        captured[1] = const_cast<const std::uint32_t*>(destination);
        captured[2] = reinterpret_cast<const void*>(query);
    }
};
inline void ClearState3D8(void* o, const CapturedState&) {
    ENTRY("CPlayerPed", "ClearState3D8"); reiv::hooked::Enter<void>(entry, o);
}
inline void StoreQuery7(void* o, const CapturedState*) {
    ENTRY("CPlayerPed", "StoreQuery7"); reiv::hooked::Enter<void>(entry, o);
}
inline void StoreQuery8AndClearFlag(void* o, const CapturedState*) {
    ENTRY("CPlayerPed", "StoreQuery8AndClearFlag"); reiv::hooked::Enter<void>(entry, o);
}
}  // namespace reiv::game::hooked_detail

namespace reiv::game::hooked_protected {
using namespace reiv::game::player_detail;
inline void SetProtectedAndFlags(void* o, const ProtectedCallbacks*, float value) {
    ENTRY("CPlayerPed", "SetProtectedAndFlags"); reiv::hooked::Enter<void>(entry, o, reiv::hooked::Raw(value));
}
inline void SetProtectedAndFlagsWithUnused(void* o, const ProtectedCallbacks*, float value, std::uint32_t unused) {
    ENTRY("CPlayerPed", "SetProtectedAndFlagsWithUnused");
    reiv::hooked::Enter<void>(entry, o, reiv::hooked::Raw(value), unused);
}
inline void AddProtectedAndFlags(void* o, const ProtectedCallbacks*, float value) {
    ENTRY("CPlayerPed", "AddProtectedAndFlags"); reiv::hooked::Enter<void>(entry, o, reiv::hooked::Raw(value));
}
inline float GetPlayerProtected(void* o, const ProtectedCallbacks*) {
    ENTRY("CPlayerPed", "GetPlayerProtected"); return reiv::hooked::Enter<float>(entry, o);
}
}  // namespace reiv::game::hooked_protected

namespace reiv::game::hooked_receiver {
inline std::uint8_t TestEitherPredicate(void* o, void*) {
    ENTRY("CPlayerPed", "TestEitherPredicate"); return reiv::hooked::Enter<std::uint8_t>(entry, o);
}
inline std::uint32_t SetPairFirstRaw(void* o, void*, std::uint32_t a, std::uint32_t b) {
    ENTRY("CPlayerPed", "DispatchPairFirstRaw"); return reiv::hooked::Enter<std::uint32_t>(entry, o, a, b);
}
inline std::uint32_t SetPairSecondRaw(void* o, void*, std::uint32_t a, std::uint32_t b) {
    ENTRY("CPlayerPed", "DispatchPairSecondRaw"); return reiv::hooked::Enter<std::uint32_t>(entry, o, a, b);
}
inline std::uint32_t GetRelatedRaw(void* o, void*) {
    ENTRY("CPlayerPed", "DispatchRelatedRaw"); return reiv::hooked::Enter<std::uint32_t>(entry, o);
}
inline std::uint8_t TestActionAllowed(void* o, void*, std::uint32_t action, std::uint32_t flag) {
    ENTRY("CPlayerPed", "TestActionAllowed"); return reiv::hooked::Enter<std::uint8_t>(entry, o, action, flag);
}
}  // namespace reiv::game::hooked_receiver
#undef ENTRY
