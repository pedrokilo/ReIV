// Enlaces de CPlayerPed y de los comandos de dibujo (CPed: ReplacementDepsPed.cpp).
#include "Replacements.h"

namespace reiv::hooks {

Resolver Map = nullptr;

namespace {
using u32 = std::uint32_t;
using u8 = std::uint8_t;
template <class F> F At(u32 va) { return reinterpret_cast<F>(Map(va)); }
template <class T> T* Data(u32 va) { return static_cast<T*>(Map(va)); }
u32 Bits(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }
u32 Load(u32 va) { return *Data<const volatile u32>(va); }
void* Pointer(u32 va) { return *Data<void* const>(va); }

// Ranura virtual del objeto (ECX = objeto).
template <class F> F Slot(void* object, unsigned index) {
    return reinterpret_cast<F>((*static_cast<void***>(object))[index]);
}
}  // namespace

game::PlayerPedDestructionDependencies MakeDestructionDependencies() {
    return { nullptr, Bits(Map(0x00D819C4)),
        [](void*, void* p) { At<void(__thiscall*)(void*)>(0x8DD270)(p); },
        [](void*, void* p) { At<void(__thiscall*)(void*)>(0x8DD8B0)(p); },
        [](void*, void* p) { At<void(__cdecl*)(void*)>(0x5B1C10)(p); },
        [](void*) -> void* { return Pointer(0x1548F88); },
        [](void*, void* p, u32 v) -> u32 { return At<u32(__thiscall*)(void*, u32)>(0x92F4D0)(p, v); },
        [](void*, u32 v) -> u32 { return At<u32(__cdecl*)(u32)>(0x8631E0)(v); },
        [](void*, u32 v) { At<void(__cdecl*)(u32)>(0x9C0A70)(v); },
        [](void*, void* p, u32 v) { At<void(__thiscall*)(void*, u32)>(0x920CD0)(p, v); },
        [](void*, void* p) { At<void(__thiscall*)(void*)>(0x4475F0)(p); },
        [](void*, void* p) { At<void(__thiscall*)(void*)>(0x8AC1E0)(p); },
        [](void*) -> void* { return Pointer(0x18A82AC); },
        [](void*, void* pool, void* p) { At<void(__thiscall*)(void*, void*)>(0x448300)(pool, p); } };
}

game::PlayerPedControlDependencies MakeControlDependencies() {
    return { nullptr,
        [](void*, u32 id) -> const void* { return Data<const void* const>(0x15F73B0)[id]; },
        [](void*, void* p, u32 id) -> u32 { return At<u32(__thiscall*)(void*, u32)>(0x8AC500)(p, id); },
        [](void*, u32 id) { At<void(__cdecl*)(u32)>(0x8DB2B0)(id); },
        [](void*, void* p, u8 flag) { At<void(__thiscall*)(void*, u32)>(0x9BF660)(p, flag); },
        [](void*, void* p, u32 v) -> u32 { return At<u32(__cdecl*)(void*, u32)>(0x8DD530)(p, v); },
        [](void*) -> void* { return Pointer(0x18A839C); },
        [](void*, void* p) -> void* { return At<void*(__thiscall*)(void*)>(0x439CB0)(p); },
        [](void*, void* p, void* o, u32 z, u32 a, u32 b, u32 c, u32 e) -> void* {
            return At<void*(__thiscall*)(void*, void*, u32, u32, u32, u32, u32)>(0x4F4D20)(p, o, z, a, b, c, e); },
        [](void*, void* p, u32 n) { At<void(__thiscall*)(void*, u32)>(0x49F330)(p, n); } };
}

game::PlayerPedCounterDependencies MakeCounterDependencies() {
    return {
        [](void* p, u32 id, u32 a) -> u8 { return At<u8(__thiscall*)(void*, u32, u32)>(0x426910)(p, id, a); },
        [](void* p) -> void* { return At<void*(__thiscall*)(void*)>(0x9BE5D0)(p); },
        [](void* p, u32* v, u8* f) -> u8 { return At<u8(__thiscall*)(void*, u32*, u8*)>(0x9C2720)(p, v, f); },
        []() -> u32 { return At<u32(__cdecl*)()>(0x448330)(); },
        [](void* p) { At<void(__thiscall*)(void*)>(0x8A3990)(p); },
        Data<const volatile u8>(0xF2F067) };
}

game::player_detail::ProtectedCallbacks MakeProtectedCallbacks() {
    // Los dos thunks del juego hacia los ordinales 5021 y 5020 de xlive.
    return { At<game::player_detail::ProtectedSetCallback>(0xD30318),
             At<game::player_detail::ProtectedGetCallback>(0xD3031E) };
}

game::PlayerPedConstructionDependencies MakeConstructionDependencies() {
    return {
        [](u32 va) -> u32 { return Load(va); },
        [](u32 va, u32 value) { *Data<volatile u32>(va) = value; },
        [](u32 va, u8 value) { *Data<volatile u8>(va) = value; },
        [](u32 va) -> u32 { return Bits(Map(va)); },
        [](void* p, u32 a, u32 b) { At<void(__thiscall*)(void*, u32, u32)>(0x8ABF10)(p, a, b); },
        [](void* p) { At<void(__thiscall*)(void*)>(0xC68B50)(p); },
        [](void* p) { At<void(__thiscall*)(void*)>(0x4475C0)(p); },
        [](void* p, u32 a) { At<void(__thiscall*)(void*, u32)>(0xB2A8F0)(p, a); },
        [](void* p) { At<void(__cdecl*)(void*)>(0xB29E50)(p); },
        [](u32 a) -> void* { return At<void*(__cdecl*)(u32)>(0x817F20)(a); },
        [](void* p, void* q) { At<void(__thiscall*)(void*, void*)>(0x920CD0)(p, q); },
        [](void* p) { At<void(__thiscall*)(void*)>(0x921050)(p); },
        [](void* p) { At<void(__thiscall*)(void*)>(0x9BE4C0)(p); },
        []() -> u32 { return At<u32(__cdecl*)()>(0xD0D21A)(); },
        [](u32 p) -> u32 { return At<u32(__cdecl*)(u32)>(0x8631E0)(p); },
        [](void* p, u32 bits) { At<void(__thiscall*)(void*, u32)>(0x447610)(p, bits); },
        [](void* p, u32 bits) { At<void(__thiscall*)(void*, u32)>(0x89E5A0)(p, bits); },
        [](void* p) { At<void(__thiscall*)(void*)>(0x9720E0)(p); },
        []() -> u32 { return At<u32(__cdecl*)()>(0x797D70)(); },
        // La original llama a SendMessageA a través de su tabla de importación.
        [](u32 a, u32 b, u32 c, u32 e) {
            (*Data<void(__stdcall* const)(u32, u32, u32, u32)>(0xD4D4B8))(a, b, c, e); },
        [](u32 size) -> void* { return At<void*(__cdecl*)(u32)>(0x4011D0)(size); },
        [](void* p) -> void* { return At<void*(__thiscall*)(void*)>(0x8DA9A0)(p); },
        [](void* p) -> u8 { return At<u8(__thiscall*)(void*)>(0x878A00)(p); } };
}

game::PlayerPedNonvirtualDependencies MakeNonvirtualDependencies() {
    return { []() -> void* { return At<void*(__cdecl*)()>(0x7C3900)(); },
             [](void* p, u32 a) { At<void(__thiscall*)(void*, u32)>(0x9A9EF0)(p, a); } };
}

game::PlayerPedInitializationDependencies MakeInitializationDependencies() {
    return { Bits(Map(0x1662170)),
        [](void* p, u32 a, u32 b) { At<void(__thiscall*)(void*, u32, u32)>(0xA677D0)(p, a, b); },
        [](void* p) -> u32 { return At<u32(__cdecl*)(void*)>(0xA66F20)(p); },
        [](void* p, void* q) { At<void(__thiscall*)(void*, void*)>(0xA67AA0)(p, q); },
        [](void* p) { At<void(__thiscall*)(void*)>(0xA67D70)(p); } };
}

game::PlayerPedAccumulationGlobals MakeAccumulationGlobals() {
    return { Data<const u32>(0x11DDE7C), Data<const u32>(0xDCC5EC), Data<const u32>(0xD81948), Data<const u32>(0xD81950) };
}

game::PlayerPedExtraFieldsGlobals MakeExtraFieldsGlobals() {
    return { Data<const u32>(0xDECD60), Data<const u32>(0xD81958) };
}

game::PlayerPedModelResetDependencies MakeModelResetDependencies() {
    return { Data<const volatile u32>(0xD50398), Data<volatile u32>(0xF1D9D8),
        [](void* p, u32 a) { At<void(__thiscall*)(void*, u32)>(0x8A92C0)(p, a); },
        [](void* p, u32 a) { At<void(__thiscall*)(void*, u32)>(0x8A07E0)(p, a); },
        [](void* p, u32 a, u32 b) { At<void(__thiscall*)(void*, u32, u32)>(0x8A70C0)(p, a, b); },
        [](void* p, u32 a) { At<void(__thiscall*)(void*, u32)>(0x89C8B0)(p, a); },
        [](void* p) { Slot<void(__thiscall*)(void*)>(p, 68)(p); },
        [](void* p, u32 a, u32 b, u32 c) { At<void(__thiscall*)(void*, u32, u32, u32)>(0x9BF0D0)(p, a, b, c); },
        [](void* p) { At<void(__thiscall*)(void*)>(0x8793F0)(p); } };
}

game::PlayerPedReferenceClearDependencies MakeReferenceClearDependencies() {
    return { [](void* p, u32* field) { At<void(__thiscall*)(void*, u32*)>(0x9E6580)(p, field); } };
}

game::player_detail::StateHelperDependencies MakeStateHelperDependencies() {
    return { Data<const volatile u32>(0xD50398), Data<volatile u32>(0xF1D9D8),
             At<game::player_detail::StateQueryCallback>(0x962B20) };
}

game::PlayerPedRelatedFlagDependencies MakeRelatedFlagDependencies() {
    return {
        [](void* p) -> const void* { return At<const void*(__thiscall*)(void*)>(0x4389D0)(p); },
        [](u32 receiver, u32 index) -> void* {
            return At<void*(__thiscall*)(u32, u32)>(0xA66B70)(receiver, index); },
        [](void* p, u32 a) { Slot<void(__thiscall*)(void*, u32)>(p, 12)(p, a); },
        Bits(Map(0x1662178)), Data<const u8>(0x16180E0) };
}

game::DrawRectDependencies MakeDrawRectDependencies() {
    return { Bits(Map(0x00D50380)), Bits(Map(0x00D55AB8)), Data<u32>(0x00F1023C),
             Data<const float>(0x00EBE030), Data<const float>(0x00EBE02C),
             At<void(__cdecl*)(void*)>(0x5B1C10),
             At<void(__cdecl*)(const game::DrawRectBounds*, const u32*)>(0x853210) };
}

game::DrawSpriteDependencies MakeDrawSpriteDependencies() {
    return { Bits(Map(0x00D50380)), Bits(Map(0x00D55A64)), Data<u32>(0x00F1023C),
             At<void(__cdecl*)(void*)>(0x5B1C10), At<void(__cdecl*)(u32)>(0x627FB0), At<void(__cdecl*)()>(0x852540),
             At<void(__cdecl*)(const game::DrawSpriteVertex*, const game::DrawSpriteVertex*,
                               const game::DrawSpriteVertex*, const game::DrawSpriteVertex*, const u32*)>(0x852590),
             At<void(__cdecl*)()>(0x852570) };
}

game::DrawCommandDependencies MakeDrawCommandDependencies() {
    return { Data<unsigned char>(0x010FAF88), At<void(__thiscall*)(void*, u32, u32)>(0x7BDD50) };
}

void BindReceiverHelpers() {
    namespace h = game::player_receiver_helpers;
    h::call0089DFB0 = Map(0x89DFB0);
    h::call008A3390 = Map(0x8A3390);
    h::call00921320 = Map(0x921320);
    h::call00921E00 = Map(0x921E00);
    h::call00922020 = Map(0x922020);
    h::call00924E80 = Map(0x924E80);
}

}  // namespace reiv::hooks
