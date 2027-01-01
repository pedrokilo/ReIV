#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <type_traits>
#include "core/X87.h"
// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CPlayerPed
// Own caller bodies have scoped reconstruction evidence; complete native layout/inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

// ======================================================================
// FloatCopy
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error CPlayerPed float-copy operations require MSVC x86.
#endif

namespace reiv::game::player_detail {
// VA 0x009C1D90 / slot 79 and VA 0x009C1DD0 / slot 80.
// The original uses x87 loads/stores for components 0 and 3, MOVSS for 1/2.
// Keep that distinction and the late load of component 3: memcpy, or loading
// all four components first, changes signalling NaNs and overlapping inputs.
// Assembly-specific reconstruction; the complete object layout is not inferred.
void CopyBlockEC0(void* object, const void* input);

void CopyBlockED0(void* object, const void* input);
}

// ======================================================================
// Destruction
// ======================================================================
namespace reiv { namespace game {
// Reconstructed control flow, not the implementation of its external callees.
// Callbacks make every dependency explicit and allow isolated trace comparisons.
struct PlayerPedDestructionDependencies {
    void* context;
    std::uint32_t playerVtable; // relocated VA 0x00D819C4
    void (*call8DD270)(void*, void*); // thiscall, no stack arguments
    void (*call8DD8B0)(void*, void*); // thiscall, no stack arguments
    void (*call5B1C10)(void*, void*); // cdecl allocation release
    void* (*load1548F88)(void*); // load at each original call site
    std::uint32_t (*call92F4D0)(void*, void*, std::uint32_t); // thiscall, RET 4
    std::uint32_t (*call8631E0)(void*, std::uint32_t); // cdecl
    void (*call9C0A70)(void*, std::uint32_t); // cdecl
    void (*call920CD0)(void*, void*, std::uint32_t); // thiscall, RET 4
    void (*call4475F0)(void*, void*); // thiscall, embedded member
    void (*call8AC1E0)(void*, void*); // tail call to CPed destructor
    void* (*load18A82AC)(void*);
    void (*call448300)(void*, void*, void*); // thiscall allocator, RET 4
};

class PlayerPedDestruction {    static std::uint32_t Read(const void* p, std::uint32_t offset);    static void Write(void* p, std::uint32_t offset, std::uint32_t value);    static void* Pointer(std::uint32_t value);    static void* Member228(void* object);public:

    // VA 0x009C1E60, complete body ending in JMP 0x008AC1E0.
    // Requires readable [member228 + 0x3E4/0x3E8], as does the original.
    // The EA8 pointer and member228 are deliberately re-read after callbacks.
    static void Destroy(void* object, const PlayerPedDestructionDependencies& d);
    // VA 0x009C2260, scalar deleting-destructor wrapper, RET 4.
    // Return is the original pointer, even when the allocator has released it.
    static void* DestroyDeleting(void* object, std::uint32_t flags, const PlayerPedDestructionDependencies& d);

};
} }

// ======================================================================
// Control
// ======================================================================
namespace reiv { namespace game {
struct PlayerPedControlDependencies {
    void* context;
    const void* (*modelAt15F73B0)(void*, std::uint32_t);
    std::uint32_t (*call8AC500)(void*, void*, std::uint32_t); // thiscall, RET 4
    void (*call8DB2B0)(void*, std::uint32_t); // cdecl
    void (*call9BF660)(void*, void*, std::uint8_t); // thiscall, bool low byte, RET 4
    std::uint32_t (*call8DD530)(void*, void*, std::uint32_t); // cdecl
    void* (*load18A839C)(void*);
    void* (*call439CB0)(void*, void*); // thiscall, no explicit arguments
    void* (*call4F4D20)(void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t); // thiscall, RET 24
    void (*call49F330)(void*, void*, std::uint32_t); // thiscall, RET 4
};
class PlayerPedControl {    static std::uint32_t Read(const void* p, unsigned offset);    static void Write(void* p,unsigned offset,std::uint32_t value);public:

    // VA 0x009C0AA0, slot 14. Raw EAX result; its gameplay meaning is unknown.
    static std::uint32_t ApplyModel(void* object,std::uint32_t model,const PlayerPedControlDependencies& d);
    // VA 0x009C1E10, slot 47, five stack arguments, RET 20.
    static void* CreateControl(void* object,std::uint32_t a,std::uint32_t b,std::uint32_t c,std::uint32_t e,std::uint32_t count,const PlayerPedControlDependencies& d);

};
} }

// ======================================================================
// Counter
// ======================================================================
namespace reiv { namespace game {
// Candidate reconstruction of RVA 0x005BE610 and slot 73 RVA 0x005BE770.
// Dependency callbacks must implement the original contracts; no hooks installed.
// The complete CPlayerPed layout and the dependent methods remain unreconstructed.
struct PlayerPedCounterDependencies {
    std::uint8_t (*query426910)(void* receiver, std::uint32_t id, std::uint32_t argument);
    void* (*resolve9BE5D0)(void* player);
    std::uint8_t (*state9C2720)(void* receiver, std::uint32_t* value, std::uint8_t* flag);
    std::uint32_t (*ticks448330)();
    void (*before8A3990)(void* player);
    const volatile std::uint8_t* thresholdF2F067;
};

class PlayerPedCounter {
public:
    // RVA 0x005BE610. Unsigned arithmetic preserves x86 counter overflow.
    static void Update(void* player, const PlayerPedCounterDependencies& d);
    // RVA 0x005BE770, CPlayerPed virtual slot 73.
    static void UpdateSlot73(void* player, const PlayerPedCounterDependencies& d);
};
} }

// ======================================================================
// ProtectedValue
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Protected player operations require MSVC x86.
#endif
namespace reiv::game::player_detail {
// xlive ordinal 5021/5020 are external dependencies, not reconstructed here.
// The machine bodies pass IEEE-754 bits as a DWORD, not a C++ float argument.
using ProtectedSetCallback = std::uint32_t(__stdcall*)(std::uint32_t handle, std::uint32_t offset, std::uint32_t bits);
using ProtectedGetCallback = std::uint32_t(__stdcall*)(std::uint32_t handle, std::uint32_t offset, std::uint32_t* bits);
struct ProtectedCallbacks { ProtectedSetCallback set; ProtectedGetCallback get; };
inline constexpr float FlagThreshold50 = 50.0f, FlagThreshold100 = 100.0f;

// VA 0x00447610: callback results are ignored; EAX returns the protected field.
void* __fastcall WriteProtected(void* field, const ProtectedCallbacks* callbacks, float value);
// VA 0x00447640: the returned float is callback output, never the handle.
float __fastcall ReadProtected(void* field, const ProtectedCallbacks* callbacks);
// VA 0x0089E5A0, preserved COMISS unordered and DAZ behavior.
void __fastcall UpdateValueFlags(void* object, void*, float value);

// VA 0x009C1CF0 / slot 60 and 0x009C1D20 / slot 61. The second
// argument of slot 61 is discarded, yet its original ABI must clean RET 8.
void __fastcall SetProtectedAndFlags(void* object, const ProtectedCallbacks* callbacks, float value);
void __fastcall SetProtectedAndFlagsWithUnused(void* object, const ProtectedCallbacks* callbacks, float value, std::uint32_t unused);

// VA 0x009C1D50 / slot 62. Both original single-precision FST stores occur:
// first overwrites the argument, then FSTP creates the protected setter argument.
void __fastcall AddProtectedAndFlags(void* object, const ProtectedCallbacks* callbacks, float value);
// VA 0x009C1CE0 / slot 63.
float __fastcall GetPlayerProtected(void* object, const ProtectedCallbacks* callbacks);
}

// ======================================================================
// Construction
// ======================================================================
namespace reiv { namespace game {
// Original RVA 0x005C1910. Algorithm with explicit dependency contracts.
// These callbacks describe used arguments, not complete native subsystem ABIs.
// No live constructor replacement is installed and no sizeof is declared.
// Global/address callbacks are pure memory/address access: they must not alter
// other memory, FP state, or call subsystems. Callee callbacks may mutate state.
struct PlayerPedConstructionDependencies {
    std::uint32_t (*readGlobal32)(std::uint32_t va);
    void (*writeGlobal32)(std::uint32_t va, std::uint32_t value);
    void (*writeGlobal8)(std::uint32_t va, std::uint8_t value);
    std::uint32_t (*address)(std::uint32_t canonicalVa);
    void (*base8ABF10)(void*, std::uint32_t, std::uint32_t);
    void (*embeddedC68B50)(void*);
    void (*embedded4475C0)(void*);
    void (*blockB2A8F0)(void*, std::uint32_t);
    void (*blockB29E50)(void*);
    void* (*resolve817F20)(std::uint32_t);
    void (*link920CD0)(void*, void*);
    void (*link921050)(void*);
    void (*initialize9BE4C0)(void*);
    std::uint32_t (*randomD0D21A)();
    std::uint32_t (*hash8631E0)(std::uint32_t);
    void (*value447610)(void*, std::uint32_t);
    void (*flags89E5A0)(void*, std::uint32_t);
    void (*reset9720E0)(void*);
    std::uint32_t (*index797D70)();
    void (*sendMessageA)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void* (*allocate4011D0)(std::uint32_t);
    void* (*create8DA9A0)(void*);
    std::uint8_t (*flag878A00)(void*);
};

class PlayerPedConstruction {    static std::uint32_t R(const void* p, std::uint32_t off);    static void W(void* p, std::uint32_t off, std::uint32_t value);    static void B(void* p, std::uint32_t off, std::uint8_t value);    static std::uint8_t Byte(const void* p, std::uint32_t off);    static std::uint32_t Bits(const void* p);    static void* P(std::uint32_t bits);    static void* Add(void* p, std::uint32_t off);    static void* LinkReceiver(void* player);
    // FLD/FSTP keeps original single-precision conversion behavior for NaNs.
    static std::uint32_t LoadStoreX87(std::uint32_t bits);public:

    // Exactly the original x87 arithmetic and saved-control-word sequence.
    // Isolated for independent FPU-state comparison; MSVC x86 only.
    static std::uint32_t RandomOffset(std::uint32_t random, std::uint32_t scaleBits, std::uint32_t rangeBits);    static void* Construct(void* player, std::uint32_t a1, std::uint32_t a2, std::uint32_t a3,
                           const PlayerPedConstructionDependencies& d);

};
} }

// ======================================================================
// Nonvirtual
// ======================================================================
namespace reiv { namespace game {
// Nonvirtual routines called with the player receiver by virtual slot 29.
// Names describe machine behavior. Defining original C++ class is not recovered.
// External callbacks are explicit contracts; no native hooks are installed.
struct PlayerPedNonvirtualDependencies {
    void* (*resolve7C3900)();
    void (*call9A9EF0)(void* receiver, std::uint32_t argument);
};
struct PlayerPedInitializationDependencies {
    std::uint32_t table1662170;
    void (*resetA677D0)(void* receiver, std::uint32_t, std::uint32_t);
    std::uint32_t (*createA66F20)(void* player);
    void (*linkA67AA0)(void* receiver, void* player);
    void (*startA67D70)(void* receiver);
};
class PlayerPedNonvirtual {    static std::uint32_t R(const void* p, unsigned off);    static void W(void* p, unsigned off, std::uint32_t value);    static void* Pointer(std::uint32_t bits);    static void* LinkReceiver(void* player);    static bool Enabled(const void* player);public:

    // VA 0x009BE4C0. Captured write destination survives create callback.
    // Null dependent pointers remain invalid, as in the original low-address accesses.
    static void InitializeRelations(void* player, const PlayerPedInitializationDependencies& d);
    // VA 0x009BE5D0; original tail-calls global helper 0x007C3900.
    static void* ResolveIfPlayerFlags(const void* player, const PlayerPedNonvirtualDependencies& d);
    // VA 0x009BEE70; original passes receiver+0x2B0 and one zero argument.
    static void CallBlockIfPlayerFlags(void* player, const PlayerPedNonvirtualDependencies& d);

};
} }

// ======================================================================
// Accumulation
// ======================================================================
namespace reiv { namespace game {
struct PlayerPedAccumulationGlobals {
    const std::uint32_t* value11DDE7C;
    const std::uint32_t* multiplierDCC5EC;
    const std::uint32_t* limitD81948;
    const std::uint32_t* resetD81950;
};
// Player receiver supported by the caller's virtual-slot74 type query.
// Original source class declaration and gameplay names remain unknown.
class PlayerPedAccumulation {public:

    // VA 0x009BF5F0. SSE instructions preserve NaNs, MXCSR, and store order.
    // COMISS runs before the EE0 store; an unmasked comparison exception must
    // therefore occur before that store. Unordered and <= skip the reset.
    static void AdvanceFieldEE0(void* object, const PlayerPedAccumulationGlobals& globals);

};
} }

// ======================================================================
// ExtraFields
// ======================================================================
namespace reiv { namespace game {
struct PlayerPedExtraFieldsGlobals {
    const std::uint32_t* limitDECD60;
    const std::uint32_t* resetD81958;
};
// Player-flag guarded callers pass their preserved player receiver in ECX.
// These names refer to offsets; original defining C++ class names are inferred.
class PlayerPedExtraFields {public:

    // VA 0x009BF5D0. The original defines AL only. Unordered COMISS returns one.
    static std::uint8_t TestFieldEE4(const void* object, const PlayerPedExtraFieldsGlobals& globals);
    // VA 0x009BF640. Ordered zero/negative resets; unordered comparison skips.
    static void ResetFieldEEC(void* object, const PlayerPedExtraFieldsGlobals& globals);

};
} }

// ======================================================================
// Layout
// ======================================================================
namespace reiv::game {
// Flat x86 storage view, not a C++ inheritance reconstruction. All addresses are
// uint32_t values, even when this header is parsed on a 64-bit host. Unknown
// bytes are explicit. Semantic labels correlate the local IV SDK; offsets
// and widths come from canonical bodies. CPed base boundary remains unknown.
// Evidence: reversing/PlayerPedLayout/pool-stride-evidence.json.
struct PlayerPedObservedStorage {
    std::uint32_t vtable_address; // +0x0; ctor009C1930; RTTI vtable
    std::uint8_t unknown_004_020[0x1C];
    std::uint32_t matrix_address; // +0x20; update009C0B00; SDK CEntity+20
    std::uint8_t unknown_024_028[0x4];
    std::uint32_t entity_flags_28; // +0x28; update009C0B00; SDK CEntity+28
    std::uint8_t unknown_02c_063[0x37];
    std::uint8_t alpha_63; // +0x63; ctor009C1BFA; SDK CEntity+63
    std::uint8_t unknown_064_068[0x4];
    std::uint32_t field_68; // +0x68; ctor009C1BB0
    std::uint32_t network_object_address; // +0x6C; slot47 009C1E10; SDK CEntity+6C
    std::uint8_t unknown_070_118[0xA8];
    std::uint32_t physical_flags_118; // +0x118; update009C0B00; SDK CPhysical+118
    std::uint8_t unknown_11c_210[0xF4];
    std::uint8_t dead_flag_210; // +0x210; helper0089E5A0; SDK CPed
    std::uint8_t injured_flag_211; // +0x211; helper0089E5A0; SDK CPed
    std::uint8_t fatal_injury_flag_212; // +0x212; helper0089E5A0; SDK CPed
    std::uint8_t unknown_213_214[0x1];
    std::uint32_t health_bits_214; // +0x214; helper0089E5A0; SDK CPed
    std::uint8_t player_index_218; // +0x218; ctor009C1A5C; SDK CPed
    std::uint8_t is_player_219; // +0x219; ctor009C1A64; SDK CPed
    std::uint8_t unknown_21a_21c[0x2];
    std::uint32_t drawable_info_address; // +0x21C; ctor009C1A50; SDK CPed
    std::uint8_t unknown_220_224[0x4];
    std::uint32_t intelligence_address; // +0x224; ctor009C1B5D; SDK CPed
    std::uint32_t player_info_address; // +0x228; ctor009C19DE; SDK CPed
    std::uint8_t unknown_22c_260[0x34];
    std::uint32_t ped_flags_260; // +0x260; ctor009C1ACC; SDK CPed
    std::uint8_t unknown_264_26c[0x8];
    std::uint32_t ped_flags_26c; // +0x26C; update009C0B00; SDK CPed
    std::uint8_t unknown_270_29c[0x2C];
    std::uint32_t field_29c; // +0x29C; update009C0B00 index0xA7
    std::uint8_t unknown_2a0_2dc[0x3C];
    std::uint32_t weapon_object_address; // +0x2DC; update009C0B00 index0xB7; SDK CPed
    std::uint8_t unknown_2e0_3a8[0xC8];
    std::uint32_t field_3a8; // +0x3A8; update009C0B00 index0xEA
    std::uint8_t unknown_3ac_7c4[0x418];
    std::uint32_t field_7c4; // +0x7C4; update009C0B00 index0x1F1
    std::uint8_t unknown_7c8_a84[0x2BC];
    std::uint32_t field_a84; // +0xA84; update009C0B00 index0x2A1
    std::uint8_t unknown_a88_a94[0xC];
    std::uint32_t max_health_bits_a94; // +0xA94; ctor009C1AEA; SDK CPed
    std::uint8_t unknown_a98_ac0[0x28];
    std::uint32_t field_ac0; // +0xAC0; update009C0B00 index0x2B0
    std::uint8_t unknown_ac4_b38[0x74];
    std::uint32_t field_b38; // +0xB38; update009C0B00 index0x2CE
    std::uint8_t unknown_b3c_b40[0x4];
    std::uint32_t vehicle_address; // +0xB40; update009C0B00 index0x2D0; SDK CPed
    std::uint8_t unknown_b44_b90[0x4C];
    std::uint32_t field_b90; // +0xB90; update009C0B00 index0x2E4
    std::uint8_t unknown_b94_e70[0x2DC];
    std::uint8_t field_e70; // +0xE70; ctor009C1B40
    std::uint8_t field_e71; // +0xE71; ctor009C1B63
    std::uint8_t unknown_e72_e74[0x2];
    std::uint32_t field_e74; // +0xE74; ctor009C1B34
    std::uint32_t field_e78; // +0xE78; ctor009C1B3A
    std::uint32_t self_address_e7c; // +0xE7C; ctor009C1BCE
    // Constructor calls an embedded initializer at +E80; its extent is unproven.
    std::uint8_t unknown_e80_ea4[0x24];
    std::uint8_t field_ea4; // ctor009C1C04
    std::uint8_t field_ea5; // ctor009C1C0A
    std::uint8_t field_ea6; // ctor009C1BFE
    std::uint8_t field_ea7; // ctor009C1C10
    std::uint32_t component_models_address; // +0xEA8; ctor009C1BF4; SDK CPed
    std::uint32_t protected_handle_eac; // +0xEAC; helpers00447610/00447640
    std::uint32_t counter_eb0; // +0xEB0; ctor009C1C16; helper009BE610
    std::uint32_t counter_eb4; // +0xEB4; ctor009C1C1C; helper009BE610
    std::uint32_t field_eb8; // +0xEB8; ctor009C1C22
    std::uint32_t field_ebc; // +0xEBC; slot75/78
    std::uint32_t block_ec0[4]; // +0xEC0; slot76/79
    std::uint32_t block_ed0[4]; // +0xED0; slot77/80
    std::uint32_t field_ee0; // +0xEE0; ctor009C1C28
    std::uint32_t field_ee4; // +0xEE4; ctor009C1C30
    std::uint32_t field_ee8; // +0xEE8; ctor009C1C40
    std::uint32_t field_eec; // +0xEEC; ctor009C1C50
    std::uint32_t field_ef0; // +0xEF0; slot81; ctor009C1C58
    std::uint32_t field_ef4; // +0xEF4; ctor009C1C62
};

// The allocator initializes the ped pool with stride 0xF00 and 120 slots.
// This proves slot storage extent, not exact sizeof of the original class.
struct PlayerPedPoolSlotStorage {
    PlayerPedObservedStorage observed;
    std::uint8_t unknown_ef8_f00[8];
};
inline constexpr std::size_t PlayerPedPoolStride = 0xF00;
inline constexpr std::size_t PlayerPedObservedMinimum = 0xEF8;
static_assert(std::is_standard_layout_v<PlayerPedObservedStorage>);
static_assert(sizeof(PlayerPedObservedStorage) == PlayerPedObservedMinimum);
static_assert(sizeof(PlayerPedPoolSlotStorage) == PlayerPedPoolStride);
static_assert(offsetof(PlayerPedObservedStorage, vtable_address) == 0x0);
static_assert(offsetof(PlayerPedObservedStorage, matrix_address) == 0x20);
static_assert(offsetof(PlayerPedObservedStorage, entity_flags_28) == 0x28);
static_assert(offsetof(PlayerPedObservedStorage, alpha_63) == 0x63);
static_assert(offsetof(PlayerPedObservedStorage, field_68) == 0x68);
static_assert(offsetof(PlayerPedObservedStorage, network_object_address) == 0x6C);
static_assert(offsetof(PlayerPedObservedStorage, physical_flags_118) == 0x118);
static_assert(offsetof(PlayerPedObservedStorage, dead_flag_210) == 0x210);
static_assert(offsetof(PlayerPedObservedStorage, injured_flag_211) == 0x211);
static_assert(offsetof(PlayerPedObservedStorage, fatal_injury_flag_212) == 0x212);
static_assert(offsetof(PlayerPedObservedStorage, health_bits_214) == 0x214);
static_assert(offsetof(PlayerPedObservedStorage, player_index_218) == 0x218);
static_assert(offsetof(PlayerPedObservedStorage, is_player_219) == 0x219);
static_assert(offsetof(PlayerPedObservedStorage, drawable_info_address) == 0x21C);
static_assert(offsetof(PlayerPedObservedStorage, intelligence_address) == 0x224);
static_assert(offsetof(PlayerPedObservedStorage, player_info_address) == 0x228);
static_assert(offsetof(PlayerPedObservedStorage, ped_flags_260) == 0x260);
static_assert(offsetof(PlayerPedObservedStorage, ped_flags_26c) == 0x26C);
static_assert(offsetof(PlayerPedObservedStorage, field_29c) == 0x29C);
static_assert(offsetof(PlayerPedObservedStorage, weapon_object_address) == 0x2DC);
static_assert(offsetof(PlayerPedObservedStorage, field_3a8) == 0x3A8);
static_assert(offsetof(PlayerPedObservedStorage, field_7c4) == 0x7C4);
static_assert(offsetof(PlayerPedObservedStorage, field_a84) == 0xA84);
static_assert(offsetof(PlayerPedObservedStorage, max_health_bits_a94) == 0xA94);
static_assert(offsetof(PlayerPedObservedStorage, field_ac0) == 0xAC0);
static_assert(offsetof(PlayerPedObservedStorage, field_b38) == 0xB38);
static_assert(offsetof(PlayerPedObservedStorage, vehicle_address) == 0xB40);
static_assert(offsetof(PlayerPedObservedStorage, field_b90) == 0xB90);
static_assert(offsetof(PlayerPedObservedStorage, field_e70) == 0xE70);
static_assert(offsetof(PlayerPedObservedStorage, field_e71) == 0xE71);
static_assert(offsetof(PlayerPedObservedStorage, field_e74) == 0xE74);
static_assert(offsetof(PlayerPedObservedStorage, field_e78) == 0xE78);
static_assert(offsetof(PlayerPedObservedStorage, self_address_e7c) == 0xE7C);
static_assert(offsetof(PlayerPedObservedStorage, field_ea4) == 0xEA4);
static_assert(offsetof(PlayerPedObservedStorage, field_ea5) == 0xEA5);
static_assert(offsetof(PlayerPedObservedStorage, field_ea6) == 0xEA6);
static_assert(offsetof(PlayerPedObservedStorage, field_ea7) == 0xEA7);
static_assert(offsetof(PlayerPedObservedStorage, component_models_address) == 0xEA8);
static_assert(offsetof(PlayerPedObservedStorage, protected_handle_eac) == 0xEAC);
static_assert(offsetof(PlayerPedObservedStorage, counter_eb0) == 0xEB0);
static_assert(offsetof(PlayerPedObservedStorage, counter_eb4) == 0xEB4);
static_assert(offsetof(PlayerPedObservedStorage, field_eb8) == 0xEB8);
static_assert(offsetof(PlayerPedObservedStorage, field_ebc) == 0xEBC);
static_assert(offsetof(PlayerPedObservedStorage, block_ec0) == 0xEC0);
static_assert(offsetof(PlayerPedObservedStorage, block_ed0) == 0xED0);
static_assert(offsetof(PlayerPedObservedStorage, field_ee0) == 0xEE0);
static_assert(offsetof(PlayerPedObservedStorage, field_ee4) == 0xEE4);
static_assert(offsetof(PlayerPedObservedStorage, field_ee8) == 0xEE8);
static_assert(offsetof(PlayerPedObservedStorage, field_eec) == 0xEEC);
static_assert(offsetof(PlayerPedObservedStorage, field_ef0) == 0xEF0);
static_assert(offsetof(PlayerPedObservedStorage, field_ef4) == 0xEF4);
}

// ======================================================================
// Update
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Player update transcription requires MSVC x86.
#endif
namespace reiv::game::player_update {
// Complete caller transcription, with external functions and globals explicit.
// ISOLATED FIXTURES ONLY: shared mutable storage is not thread-safe or a game binding.
// No live-game replacement is installed. Raw callback pointers retain original ABI.
inline std::uint32_t g00D50398=0; // original storage VA 0x00D50398, exact operand widths below
inline std::uint32_t g00D582A0=0; // original storage VA 0x00D582A0, exact operand widths below
inline std::uint32_t g00D796E4=0; // original storage VA 0x00D796E4, exact operand widths below
inline std::uint32_t g00D81944=0; // original storage VA 0x00D81944, exact operand widths below
inline std::uint32_t g00D81958=0; // original storage VA 0x00D81958, exact operand widths below
inline std::uint32_t g00D819B8=0; // original storage VA 0x00D819B8, exact operand widths below
inline std::uint32_t g00D8F340=0; // original storage VA 0x00D8F340, exact operand widths below
inline std::uint32_t g00DC9290=0; // original storage VA 0x00DC9290, exact operand widths below
inline std::uint32_t g00DCB2AC=0; // original storage VA 0x00DCB2AC, exact operand widths below
inline std::uint32_t g00E3447C=0; // original storage VA 0x00E3447C, exact operand widths below
inline std::uint32_t g00EBDED4=0; // original storage VA 0x00EBDED4, exact operand widths below
inline std::uint32_t g00F0E4A0=0; // original storage VA 0x00F0E4A0, exact operand widths below
inline std::uint32_t g00F21A70=0; // original storage VA 0x00F21A70, exact operand widths below
inline std::uint32_t g00F317B8=0; // original storage VA 0x00F317B8, exact operand widths below
inline std::uint32_t g010D0170=0; // original storage VA 0x010D0170, exact operand widths below
inline std::uint32_t g010E1984=0; // original storage VA 0x010E1984, exact operand widths below
inline std::uint32_t g011DDE74=0; // original storage VA 0x011DDE74, exact operand widths below
inline std::uint32_t g011DDE7C=0; // original storage VA 0x011DDE7C, exact operand widths below
inline std::uint32_t g011DDF38=0; // original storage VA 0x011DDF38, exact operand widths below
inline std::uint32_t g01618020=0; // original storage VA 0x01618020, exact operand widths below
inline std::uint32_t g016180E8=0; // original storage VA 0x016180E8, exact operand widths below
inline std::uint32_t g016180EC=0; // original storage VA 0x016180EC, exact operand widths below
inline std::uint32_t g016180F0=0; // original storage VA 0x016180F0, exact operand widths below
inline std::uint32_t g016180F4=0; // original storage VA 0x016180F4, exact operand widths below
inline std::uint32_t g016180F8=0; // original storage VA 0x016180F8, exact operand widths below
inline std::uint32_t g0161810C=0; // original storage VA 0x0161810C, exact operand widths below
inline std::uint32_t g01618110=0; // original storage VA 0x01618110, exact operand widths below
inline std::uint32_t g01724286=0; // original storage VA 0x01724286, exact operand widths below
inline unsigned char object0168F910[16]{}; // opaque context identity, dependency owns layout
inline void* call00401950=nullptr;
inline void* call004269B0=nullptr;
inline void* call004389D0=nullptr;
inline void* call00462F90=nullptr;
inline void* call0088F5D0=nullptr;
inline void* call0089EA80=nullptr;
inline void* call008AADC0=nullptr;
inline void* call008AE670=nullptr;
inline void* call0091A050=nullptr;
inline void* call0091A0A0=nullptr;
inline void* call00922850=nullptr;
inline void* call00924E80=nullptr;
inline void* call00976E90=nullptr;
inline void* call0097D7C0=nullptr;
inline void* call00987730=nullptr;
inline void* call009A9CF0=nullptr;
inline void* call009BE5D0=nullptr;
inline void* call009BE7D0=nullptr;
inline void* call009BEE70=nullptr;
inline void* call009BEED0=nullptr;
inline void* call009BFD80=nullptr;
inline void* call009E6630=nullptr;
inline void* call00AA80D0=nullptr;
inline void* call00AA83F0=nullptr;
inline void* call00AB3B60=nullptr;
inline void* call00AFE160=nullptr;
inline void* call00AFEA00=nullptr;
// FLD helper bound as a dependency so the relocated clone can patch it.
inline void* helperF0000001=reinterpret_cast<void*>(&reiv::core::x87::Load);
// All dependencies must be bound before use; original caller uses AL return.
std::uint8_t __fastcall Update(void* object, void*);
}

// ======================================================================
// ModelReset
// ======================================================================
namespace reiv { namespace game {
struct PlayerPedModelResetDependencies {
    const volatile std::uint32_t* sourceD50398;
    volatile std::uint32_t* globalF1D9D8;
    void (*call8A92C0)(void*,std::uint32_t);
    void (*call8A07E0)(void*,std::uint32_t);
    void (*call8A70C0)(void*,std::uint32_t,std::uint32_t);
    void (*call89C8B0)(void*,std::uint32_t);
    void (*virtualSlot68)(void*);
    void (*call9BF0D0)(void*,std::uint32_t,std::uint32_t,std::uint32_t);
    void (*call8793F0)(void*);
};
class PlayerPedModelReset {    static std::uint32_t Read(const void*p,unsigned offset);    static void Write(void*p,unsigned offset,std::uint32_t v);    static void* Member(std::uint32_t bits);public:

    // VA 0x009BF660. One byte-valued stack argument; original RET 4.
    // MOVSS global transfer is a bit copy, with no numeric float conversion.
    static void Reset(void* player,std::uint8_t argument,const PlayerPedModelResetDependencies& d);

};
} }

// ======================================================================
// ReferenceClear
// ======================================================================
namespace reiv { namespace game {
struct PlayerPedReferenceClearDependencies {
    void (*call9E6580)(void* receiver,std::uint32_t* field); // thiscall receiver, RET 4
};
class PlayerPedReferenceClear {public:

    // VA 0x009BEED0. Zero is written after the external call, including if
    // the external call rewrites the pointer field. No complete layout claimed.
    static void ClearFieldE74(void* object,const PlayerPedReferenceClearDependencies& d);

};
} }

// ======================================================================
// ValueAdjustment
// ======================================================================
namespace reiv::game::player_adjustment {
// Complete own caller reconstruction in C++ (CPlayerPed.cpp). Dependencies and storage are explicit.
// ISOLATED SINGLE-THREAD FIXTURES ONLY; no game-global mapping or installed hook.
inline std::uint32_t g00D5A154=0;
inline std::uint32_t g00D819B4=0;
inline std::uint32_t g00DCEA38=0;
inline std::uint32_t g00DECD60=0;
inline std::uint32_t g011DDE7C=0;
inline std::uint32_t g01618104=0;
inline void* call004389D0=nullptr; // exact original stack contract must be supplied
inline void* call00462F90=nullptr; // exact original stack contract must be supplied
inline void* call00962B20=nullptr; // exact original stack contract must be supplied
// x87 compare (reiv::core::x87::Greater, X87Compare.cpp); bound by the consumer.
inline void* helperF0000002=nullptr;
std::uint8_t __fastcall Adjust(void* object, void*, std::uint32_t flag, float value);
}

// ======================================================================
// InputSelection
// ======================================================================
namespace reiv::game::player_input {
// Complete own caller reconstruction in C++ (CPlayerPed.cpp). Dependencies and storage are explicit.
// ISOLATED SINGLE-THREAD FIXTURES ONLY; no game-global mapping or installed hook.
inline std::uint32_t g010F8044=0;
inline std::uint32_t g011DDF38=0;
inline void* call004255A0=nullptr; // exact original stack contract must be supplied
inline void* call00426780=nullptr; // exact original stack contract must be supplied
inline void* call00426910=nullptr; // exact original stack contract must be supplied
inline void* call00462F90=nullptr; // exact original stack contract must be supplied
inline void* call00785EB0=nullptr; // exact original stack contract must be supplied
inline void* call0089E300=nullptr; // exact original stack contract must be supplied
inline void* call008FF470=nullptr; // exact original stack contract must be supplied
inline void* call00924E80=nullptr; // exact original stack contract must be supplied
inline void* call009252D0=nullptr; // exact original stack contract must be supplied
inline void* call00987730=nullptr; // exact original stack contract must be supplied
inline void* call0099C5E0=nullptr; // exact original stack contract must be supplied
inline void* call009A9CF0=nullptr; // exact original stack contract must be supplied
inline void* call009AA330=nullptr; // exact original stack contract must be supplied
inline void* call009AC110=nullptr; // exact original stack contract must be supplied
inline void* call009ADB90=nullptr; // exact original stack contract must be supplied
inline void* call009B3B00=nullptr; // exact original stack contract must be supplied
inline void* call009BE4A0=nullptr; // exact original stack contract must be supplied
inline void* call009BE5D0=nullptr; // exact original stack contract must be supplied
inline void* call009C5D60=nullptr; // exact original stack contract must be supplied
void __fastcall Select(void* object, void*);
}

// ======================================================================
// StateHelpers
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Player state helpers require MSVC x86.
#endif
namespace reiv::game::player_detail {
using StateQueryCallback = float(__cdecl*)(std::uint32_t selector);
struct StateHelperDependencies {
    const volatile std::uint32_t* sourceD50398;
    volatile std::uint32_t* destinationF1D9D8;
    StateQueryCallback query962B20;
};
// Bodies have proved player receivers at original callsites; the original
// defining C++ class is not inferred from proximity. No live hooks are installed.
// Null player-info paths retain original low-memory fault behavior.
// VA 0x009BF070. MOVSS copies the global as bits before the state write.
void ClearState3D8(void* player, const StateHelperDependencies& d);

// VA 0x009BF2D0. Preserve callback output in ST0 and the destination captured
// before the callback. A C++ float temporary can add an unwanted rounding store.
void __fastcall StoreQuery7(void* player, const StateHelperDependencies* dependencies);
// VA 0x009BF310. The FSTP destination is latched; the flag destination is
// reloaded from player+228 after the callback, allowing dependency mutations.
void __fastcall StoreQuery8AndClearFlag(void* player, const StateHelperDependencies* dependencies);
}

// ======================================================================
// ActionRange
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Player operations require MSVC x86.
#endif
namespace reiv::game::player_action_range {
// Complete own caller reconstruction in C++ (CPlayerPed.cpp). Dependencies and storage are explicit.
// ISOLATED SINGLE-THREAD FIXTURES ONLY; no game-global mapping or installed hook.
inline std::uint32_t g00FC7EFF=0;
inline std::uint32_t g010C7A08=0;
inline std::uint32_t g010F8044=0;
inline void* call00462F90=nullptr; // exact original stack contract must be supplied
inline void* call00924E80=nullptr; // exact original stack contract must be supplied
inline void* call009A9EF0=nullptr; // exact original stack contract must be supplied
inline void* call009C1300=nullptr; // exact original stack contract must be supplied
inline void* call00C28820=nullptr; // exact original stack contract must be supplied
std::uint8_t __fastcall Act(void* object, void*, std::uint32_t flag);
}

// ======================================================================
// ActionRequest
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Player operations require MSVC x86.
#endif
namespace reiv::game::player_action_request {
// Complete own caller reconstruction in C++ (CPlayerPed.cpp). Dependencies and storage are explicit.
// ISOLATED SINGLE-THREAD FIXTURES ONLY; no game-global mapping or installed hook.
inline std::uint32_t g010F8044=0;
inline void* call00462F90=nullptr; // exact original stack contract must be supplied
inline void* call00924E80=nullptr; // exact original stack contract must be supplied
inline void* call009A9CF0=nullptr; // exact original stack contract must be supplied
inline void* call009A9EF0=nullptr; // exact original stack contract must be supplied
inline void* call009C1300=nullptr; // exact original stack contract must be supplied
std::uint8_t __fastcall Act(void* object, void*, std::uint32_t flag, std::uint32_t argument);
}

// ======================================================================
// ActionSelection
// ======================================================================
// 0x009C1300 receives the embedded object at CPlayerPed + 0xE7C, not the player.
// The original FS:[0x2C] TLS-vector read is explicitly bound through g0000002C.
// Recursion calls this reconstruction. C28820 must be the canonical no-effect RET.
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Player operations require MSVC x86.
#endif
namespace reiv::game::player_action_selection {
// Complete own caller reconstruction in C++ (CPlayerPed.cpp). Dependencies and storage are explicit.
// ISOLATED SINGLE-THREAD FIXTURES ONLY; no game-global mapping or installed hook.
inline std::uint32_t g0000002C=0;
inline std::uint32_t g00D50398=0;
inline std::uint32_t g00D81958=0;
inline std::uint32_t g00DC9290=0;
inline std::uint32_t g00DCB2A8=0;
inline std::uint32_t g00DCE03C=0;
inline std::uint32_t g00DECD60=0;
inline std::uint32_t g00EBDEE4=0;
inline std::uint32_t g00EBE128=0;
inline std::uint32_t g00EBE294=0;
inline std::uint32_t g00F2F869=0;
inline std::uint32_t g00F2F86A=0;
inline std::uint32_t g00F317A8=0;
inline std::uint32_t g00F317AC=0;
inline std::uint32_t g00F317B0=0;
inline std::uint32_t g00F317B4=0;
inline std::uint32_t g011DC4C0=0;
inline std::uint32_t g011DC4C4=0;
inline std::uint32_t g011DC4C8=0;
inline std::uint32_t g011DC4E0=0;
inline std::uint32_t g011DC4E4=0;
inline std::uint32_t g011DC4E8=0;
inline std::uint32_t g01618101=0;
inline std::uint32_t g01618106=0;
inline std::uint32_t g017237B0=0;
inline void* call00441F20=nullptr; // exact original stack contract must be supplied
inline void* call00462F90=nullptr; // exact original stack contract must be supplied
inline void* call009BF360=nullptr; // exact original stack contract must be supplied
inline void* call009BF390=nullptr; // exact original stack contract must be supplied
inline void* call009BF420=nullptr; // exact original stack contract must be supplied
inline void* call009C03E0=nullptr; // exact original stack contract must be supplied
inline void* call009C0660=nullptr; // exact original stack contract must be supplied
inline void* call009C07A0=nullptr; // exact original stack contract must be supplied
inline void* call009C1300=nullptr; // exact original stack contract must be supplied
inline void* call009E9090=nullptr; // exact original stack contract must be supplied
inline void* call009E9340=nullptr; // exact original stack contract must be supplied
inline void* call00C28820=nullptr; // exact original stack contract must be supplied
inline void* call00D0C8E4=nullptr; // exact original stack contract must be supplied
std::uint32_t __fastcall Select(void* embeddedReceiver, void*, std::uint32_t flags, std::uint32_t rangeBits, std::uint32_t argument, float* output, std::uint32_t last);
}

// ======================================================================
// ReceiverHelpers
// ======================================================================
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Receiver helpers require MSVC x86.
#endif
namespace reiv::game::player_receiver_helpers {
// Player receiver proven; original declaring C++ class remains unknown.
// Complete caller ASM; raw EAX APIs describe bits, not the native semantic return type.
// Shared callback bindings are restricted to sequential isolated fixtures.
inline void* call0089DFB0=nullptr;
inline void* call008A3390=nullptr;
inline void* call00921320=nullptr;
inline void* call00921E00=nullptr;
inline void* call00922020=nullptr;
inline void* call00924E80=nullptr;
std::uint8_t __fastcall TestEitherPredicate(void* player, void*);
std::uint32_t __fastcall SetPairFirstRaw(void* player, void*, std::uint32_t a1, std::uint32_t a2);
std::uint32_t __fastcall SetPairSecondRaw(void* player, void*, std::uint32_t a1, std::uint32_t a2);
std::uint32_t __fastcall GetRelatedRaw(void* player, void*);
std::uint8_t __fastcall TestActionAllowed(void* player, void*, std::uint32_t action, std::uint32_t flag);
}

// ======================================================================
// RelatedFlags
// ======================================================================
namespace reiv::game {
struct PlayerPedRelatedFlagDependencies {
    const void* (*getBlock4389D0)(void* player);
    void* (*enumerateA66B70)(std::uint32_t receiverBits, std::uint32_t index);
    void (*virtualSlot12)(void* player, std::uint32_t argument);
    std::uint32_t base1662178;
    const std::uint8_t* flags16180E0; // Seven original bytes; read after the virtual callback.
};
class PlayerPedRelatedFlags {    static std::uint32_t Read(const void* p, std::uint32_t off);    static void Write(void* p, std::uint32_t off, std::uint32_t x);public:

    // 0x009BF250: complete caller. Player receiver confirmed, original declaring class unknown.
    // Returns opaque EAX bits to preserve every original return path, without native type claims.
    // Dependencies are supplied explicitly; isolated sequential fixtures only.
    static std::uint32_t UpdateRaw(void* player,const PlayerPedRelatedFlagDependencies& deps);

};
}


namespace reiv { namespace game {
struct PlayerPedInfoFlagDependencies {
    void* context;
    void (*call009BF0D0)(void*, void* player, std::uint32_t, std::uint32_t, std::uint32_t);
};

// Dependencies of CPlayerPed 0x009BFAF0.
struct PlayerPedScanDependencies {
    void* context;
    const float* g00D50960;
    const float* g00D5A154;
    const float* g00DECD60;
    const std::uint32_t* g011DDE74;
    void (*call0081CA00)(void*, const float* position, float radius, std::uint32_t, std::int32_t* count, std::uint32_t limit,
                         void** entries, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void* (*call00A26FC0)(void*, void* entry);
};

// Reconstructed operations on an existing object. No complete layout or ownership.
// Offsets and names describe machine-code behavior, not gameplay semantics.
class CPlayerPed {
    static std::uint32_t Read(const void* object, std::uint32_t offset) {
        std::uint32_t value; std::memcpy(&value, static_cast<const unsigned char*>(object) + offset, 4); return value;
    }
    static void Write(void* object, std::uint32_t offset, std::uint32_t value) {
        std::memcpy(static_cast<unsigned char*>(object) + offset, &value, 4);
    }
public:
    CPlayerPed() = delete;
    // VA 0x009BFCC0 / 0x009BFD20: set or clear one bit of (object+0x228)+0x60+0x3D0.
    static void SetInfoFlag200(void* object, std::uint8_t enable, const PlayerPedInfoFlagDependencies& deps);
    static void SetInfoFlag400(void* object, std::uint8_t enable, const PlayerPedInfoFlagDependencies& deps);
    // Additional confirmed own callers. ASM bindings are isolated single-thread fixtures.
    static void ClearReferenceE74(void* object, const PlayerPedReferenceClearDependencies& deps) { PlayerPedReferenceClear::ClearFieldE74(object, deps); }
    static std::uint8_t AdjustValueIsolated(void* object, std::uint32_t flag, float value) { return player_adjustment::Adjust(object, nullptr, flag, value); }
    static void SelectInputIsolated(void* object) { player_input::Select(object, nullptr); }
    static std::uint8_t ActInRangeIsolated(void* object, std::uint32_t flag) { return player_action_range::Act(object, nullptr, flag); }
    static std::uint8_t RequestActionIsolated(void* object, std::uint32_t flag, std::uint32_t argument) { return player_action_request::Act(object, nullptr, flag, argument); }
    // Receiver proven as player; convenience APIs do not recover original C++ declarations.
    // Raw returns preserve EAX bits without inventing native semantic return types.
    static std::uint8_t TestEitherPredicate(void* object) { return player_receiver_helpers::TestEitherPredicate(object, nullptr); }
    static std::uint32_t DispatchPairFirstRaw(void* object, std::uint32_t a1, std::uint32_t a2) { return player_receiver_helpers::SetPairFirstRaw(object, nullptr, a1, a2); }
    static std::uint32_t DispatchPairSecondRaw(void* object, std::uint32_t a1, std::uint32_t a2) { return player_receiver_helpers::SetPairSecondRaw(object, nullptr, a1, a2); }
    static std::uint32_t DispatchRelatedRaw(void* object) { return player_receiver_helpers::GetRelatedRaw(object, nullptr); }
    static std::uint8_t TestActionAllowed(void* object, std::uint32_t action, std::uint32_t flag) { return player_receiver_helpers::TestActionAllowed(object, nullptr, action, flag); }
    static std::uint32_t UpdateRelatedFlagsRaw(void* object, const PlayerPedRelatedFlagDependencies& deps) { return PlayerPedRelatedFlags::UpdateRaw(object, deps); }
    // Player-receiver routines; original declaring C++ class is not recovered.
    static void ClearState3D8(void* object, const player_detail::StateHelperDependencies& deps) { player_detail::ClearState3D8(object, deps); }
    static void StoreQuery7(void* object, const player_detail::StateHelperDependencies& deps) { player_detail::StoreQuery7(object, &deps); }
    static void StoreQuery8AndClearFlag(void* object, const player_detail::StateHelperDependencies& deps) { player_detail::StoreQuery8AndClearFlag(object, &deps); }
    // VA 0x009BF660. Complete own caller; external reset methods remain callbacks.
    static void ResetModelState(void* object, std::uint8_t argument, const PlayerPedModelResetDependencies& deps) { PlayerPedModelReset::Reset(object, argument, deps); }
    // VA 0x009C0B00, slot 29. Complete ASM caller, isolated bindings only.
    // Shared player_update globals/callbacks require exclusive fixture ownership.
    static std::uint8_t UpdateIsolated(void* object) { return player_update::Update(object, nullptr); }
    // VA 0x009C1910; constructor body with explicit dependency contracts.
    static void* Construct(void* object, std::uint32_t a1, std::uint32_t a2, std::uint32_t a3, const PlayerPedConstructionDependencies& deps) { return PlayerPedConstruction::Construct(object, a1, a2, a3, deps); }
    static void* ResolveIfPlayerFlags(const void* object, const PlayerPedNonvirtualDependencies& deps) { return PlayerPedNonvirtual::ResolveIfPlayerFlags(object, deps); }
    static void CallBlockIfPlayerFlags(void* object, const PlayerPedNonvirtualDependencies& deps) { PlayerPedNonvirtual::CallBlockIfPlayerFlags(object, deps); }
    static void InitializeRelations(void* object, const PlayerPedInitializationDependencies& deps) { PlayerPedNonvirtual::InitializeRelations(object, deps); }
    static void AdvanceFieldEE0(void* object, const PlayerPedAccumulationGlobals& globals) { PlayerPedAccumulation::AdvanceFieldEE0(object, globals); }
    static std::uint8_t TestFieldEE4(const void* object, const PlayerPedExtraFieldsGlobals& globals) { return PlayerPedExtraFields::TestFieldEE4(object, globals); }
    static void ResetFieldEEC(void* object, const PlayerPedExtraFieldsGlobals& globals) { PlayerPedExtraFields::ResetFieldEEC(object, globals); }
    // These reconstructed bodies require explicitly supplied external dependencies.
    // They do not resolve or install native game hooks automatically.
    static void Destroy(void* object, const PlayerPedDestructionDependencies& deps) { PlayerPedDestruction::Destroy(object, deps); }
    static void* DestroyDeleting(void* object, std::uint32_t flags, const PlayerPedDestructionDependencies& deps) { return PlayerPedDestruction::DestroyDeleting(object, flags, deps); }
    static std::uint32_t ApplyModel(void* object, std::uint32_t model, const PlayerPedControlDependencies& deps) { return PlayerPedControl::ApplyModel(object, model, deps); }
    static void* CreateControl(void* object, std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t e, std::uint32_t count, const PlayerPedControlDependencies& deps) { return PlayerPedControl::CreateControl(object, a, b, c, e, count, deps); }
    static void UpdateCounter(void* object, const PlayerPedCounterDependencies& deps) { PlayerPedCounter::Update(object, deps); }
    static void UpdateSlot73(void* object, const PlayerPedCounterDependencies& deps) { PlayerPedCounter::UpdateSlot73(object, deps); }
    static void SetProtectedAndFlags(void* object, float value, const player_detail::ProtectedCallbacks& deps) { player_detail::SetProtectedAndFlags(object, &deps, value); }
    static void SetProtectedAndFlagsWithUnused(void* object, float value, std::uint32_t unused, const player_detail::ProtectedCallbacks& deps) { player_detail::SetProtectedAndFlagsWithUnused(object, &deps, value, unused); }
    static void AddProtectedAndFlags(void* object, float value, const player_detail::ProtectedCallbacks& deps) { player_detail::AddProtectedAndFlags(object, &deps, value); }
    static float GetPlayerProtected(void* object, const player_detail::ProtectedCallbacks& deps) { return player_detail::GetPlayerProtected(object, &deps); }
    // VA 0x007BDC00 / slot 48; return-register bits, semantic type unknown.
    static std::uint32_t ReturnZeroSlot48() { return 0; }
    // VA 0x00CFAEE0 / slot 74; original defines AL only.
    static std::uint8_t ReturnOneSlot74() { return 1; }
    // VA 0x009C1C90, virtual slot 75.
    static std::uint32_t GetFieldEBC(const void* object) { return Read(object, 0xEBC); }
    // VA 0x009C1CA0, virtual slot 76.
    static void* GetBlockEC0(void* object) { return static_cast<unsigned char*>(object) + 0xEC0; }
    // VA 0x009C1CB0, virtual slot 77.
    static void* GetBlockED0(void* object) { return static_cast<unsigned char*>(object) + 0xED0; }
    // VA 0x009C1CC0, virtual slot 78.
    static void SetFieldEBC(void* object, std::uint32_t value) { Write(object, 0xEBC, value); }
    // VA 0x009C1D90 / slot 79; x87/SSE-specific implementation.
    static void CopyBlockEC0(void* object, const void* input) { player_detail::CopyBlockEC0(object, input); }
    // VA 0x009C1DD0 / slot 80; x87/SSE-specific implementation.
    static void CopyBlockED0(void* object, const void* input) { player_detail::CopyBlockED0(object, input); }
    // VA 0x009C1CD0, virtual slot 81.
    static void SetFieldEF0(void* object, std::uint32_t value) { Write(object, 0xEF0, value); }
    static void ScanNearbyEntries(void* object, const PlayerPedScanDependencies& deps); // 0x009BFAF0
};
} }

namespace reiv { namespace memory_map { namespace type_05a24c6871b3ba9f {
inline constexpr char name[] = "CPlayerPed";
inline constexpr char mangled[] = ".?AVCPlayerPed@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CPed;CPhysical;CDynamicEntity;CEntity;CVirtualBase";
inline constexpr std::uint32_t type_descriptor_va = 0x00f317bcu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00b317bcu;
inline constexpr bool in_sdk = false;
inline constexpr std::uint32_t locators[] = {0x00ec58acu};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d819c4u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_05a24c6871b3ba9f {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 82u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x009c2260u, 0x005c2260u, 0x00d819c4u, 0, "FUN_009c2260", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a48eb0u, 0x00648eb0u, 0x00d819c4u, 1, "FUN_00a48eb0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a48e40u, 0x00648e40u, 0x00d819c4u, 2, "FUN_00a48e40", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089ed00u, 0x0049ed00u, 0x00d819c4u, 3, "FUN_0089ed00", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e1960u, 0x005e1960u, 0x00d819c4u, 4, "FUN_009e1960", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e9e10u, 0x005e9e10u, 0x00d819c4u, 5, "FUN_009e9e10", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e1ed0u, 0x005e1ed0u, 0x00d819c4u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0410u, 0x005e0410u, 0x00d819c4u, 7, "FUN_009e0410", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0440u, 0x005e0440u, 0x00d819c4u, 8, "FUN_009e0440", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d819c4u, 9, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d819c4u, 10, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d819c4u, 11, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0089e4b0u, 0x0049e4b0u, 0x00d819c4u, 12, "FUN_0089e4b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447ba0u, 0x00047ba0u, 0x00d819c4u, 13, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c0aa0u, 0x005c0aa0u, 0x00d819c4u, 14, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e69e0u, 0x005e69e0u, 0x00d819c4u, 15, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c520u, 0x0049c520u, 0x00d819c4u, 16, "FUN_0089c520", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c5a0u, 0x0049c5a0u, 0x00d819c4u, 17, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e18a0u, 0x005e18a0u, 0x00d819c4u, 18, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c560u, 0x0049c560u, 0x00d819c4u, 19, "FUN_0089c560", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e05c0u, 0x005e05c0u, 0x00d819c4u, 20, "FUN_009e05c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e04d0u, 0x005e04d0u, 0x00d819c4u, 21, "FUN_009e04d0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0490u, 0x005e0490u, 0x00d819c4u, 22, "FUN_009e0490", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0610u, 0x005e0610u, 0x00d819c4u, 23, "FUN_009e0610", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0660u, 0x005e0660u, 0x00d819c4u, 24, "FUN_009e0660", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0690u, 0x005e0690u, 0x00d819c4u, 25, "FUN_009e0690", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e06c0u, 0x005e06c0u, 0x00d819c4u, 26, "FUN_009e06c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0bd0u, 0x005e0bd0u, 0x00d819c4u, 27, "FUN_009e0bd0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00707920u, 0x00307920u, 0x00d819c4u, 28, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x009c0b00u, 0x005c0b00u, 0x00d819c4u, 29, "FUN_009c0b00", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447970u, 0x00047970u, 0x00d819c4u, 30, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete XOR AL,AL/RET 12 body; three synthetic arguments discarded; low-byte zero checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a8cc0u, 0x004a8cc0u, 0x00d819c4u, 31, "FUN_008a8cc0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089d360u, 0x0049d360u, 0x00d819c4u, 32, "FUN_0089d360", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a3850u, 0x004a3850u, 0x00d819c4u, 33, "FUN_008a3850", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e1b70u, 0x005e1b70u, 0x00d819c4u, 34, "FUN_009e1b70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a3b30u, 0x004a3b30u, 0x00d819c4u, 35, "FUN_008a3b30", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d819c4u, 36, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00d819c4u, 37, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete RET 4 body; one explicit synthetic stack argument discarded; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a3ec0u, 0x004a3ec0u, 0x00d819c4u, 38, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a5060u, 0x004a5060u, 0x00d819c4u, 39, "FUN_008a5060", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447c10u, 0x00047c10u, 0x00d819c4u, 40, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447c00u, 0x00047c00u, 0x00d819c4u, 41, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a6780u, 0x004a6780u, 0x00d819c4u, 42, "FUN_008a6780", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c100u, 0x0049c100u, 0x00d819c4u, 43, "FUN_0089c100", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008aac30u, 0x004aac30u, 0x00d819c4u, 44, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089f050u, 0x0049f050u, 0x00d819c4u, 45, "FUN_0089f050", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c200u, 0x0049c200u, 0x00d819c4u, 46, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1e10u, 0x005c1e10u, 0x00d819c4u, 47, "FUN_009c1e10", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x007bdc00u, 0x003bdc00u, 0x00d819c4u, 48, "FUN_007bdc00", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00549100u, 0x00149100u, 0x00d819c4u, 49, "FUN_00549100", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_only machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00549100u, 0x00149100u, 0x00d819c4u, 50, "FUN_00549100", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_only machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a8340u, 0x004a8340u, 0x00d819c4u, 51, "FUN_008a8340", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b90u, 0x00047b90u, 0x00d819c4u, 52, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447b90u, 0x00047b90u, 0x00d819c4u, 53, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a3250u, 0x004a3250u, 0x00d819c4u, 54, "FUN_008a3250", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac520u, 0x004ac520u, 0x00d819c4u, 55, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b20u, 0x00047b20u, 0x00d819c4u, 56, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/game/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; comparison/bit/scalar bodies only; EDX/high return not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0089efe0u, 0x0049efe0u, 0x00d819c4u, 57, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a15e0u, 0x004a15e0u, 0x00d819c4u, 58, "FUN_008a15e0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a477f0u, 0x006477f0u, 0x00d819c4u, 59, "unknown_entry", "CPhysical::GetVelocity", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CPhysical.h:46", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1cf0u, 0x005c1cf0u, 0x00d819c4u, 60, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1d20u, 0x005c1d20u, 0x00d819c4u, 61, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1d50u, 0x005c1d50u, 0x00d819c4u, 62, "FUN_009c1d50", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1ce0u, 0x005c1ce0u, 0x00d819c4u, 63, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a49650u, 0x00649650u, 0x00d819c4u, 64, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a7d70u, 0x004a7d70u, 0x00d819c4u, 65, "FUN_008a7d70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b40u, 0x00047b40u, 0x00d819c4u, 66, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/game/evidence/scalar-runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; comparison/bit/scalar bodies only; EDX/high return not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447b50u, 0x00047b50u, 0x00d819c4u, 67, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a48550u, 0x00648550u, 0x00d819c4u, 68, "FUN_00a48550", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a9070u, 0x004a9070u, 0x00d819c4u, 69, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac540u, 0x004ac540u, 0x00d819c4u, 70, "FUN_008ac540", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089dce0u, 0x0049dce0u, 0x00d819c4u, 71, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009be780u, 0x005be780u, 0x00d819c4u, 72, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009be770u, 0x005be770u, 0x00d819c4u, 73, "FUN_009be770", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00cfaee0u, 0x008faee0u, 0x00d819c4u, 74, "FUN_00cfaee0", "CBaseModelInfo::GetModelType", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CModelInfo.h:39; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x009c1c90u, 0x005c1c90u, 0x00d819c4u, 75, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x009c1ca0u, 0x005c1ca0u, 0x00d819c4u, 76, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; address_offset; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x009c1cb0u, 0x005c1cb0u, 0x00d819c4u, 77, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; address_offset; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x009c1cc0u, 0x005c1cc0u, 0x00d819c4u, 78, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; set_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x009c1d90u, 0x005c1d90u, 0x00d819c4u, 79, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1dd0u, 0x005c1dd0u, 0x00d819c4u, 80, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009c1cd0u, 0x005c1cd0u, 0x00d819c4u, 81, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; set_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
