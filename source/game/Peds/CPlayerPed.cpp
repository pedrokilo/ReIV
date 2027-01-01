#include "game/Peds/CPlayerPed.h"
#include "core/X87.h"
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include <initializer_list>

// ======================================================================
// FloatCopy
// ======================================================================
namespace reiv::game::player_detail {
// The original order is observable when source and destination overlap: the
// first three values are read before any store, the fourth after them. The first
// and fourth go through x87 (signaling NaNs are quieted); the others are raw bits.
static void CopyBlock(void* object, const void* input, std::uint32_t offset) {
    auto* out = static_cast<std::uint8_t*>(object) + offset;
    const auto* in = static_cast<const std::uint8_t*>(input);
    const float first = core::x87::Load(*reinterpret_cast<const float*>(in));
    std::uint32_t second, third;
    std::memcpy(&second, in + 4, 4);
    std::memcpy(&third, in + 8, 4);
    std::memcpy(out, &first, 4);
    std::memcpy(out + 4, &second, 4);
    std::memcpy(out + 8, &third, 4);
    const float fourth = core::x87::Load(*reinterpret_cast<const float*>(in + 12));
    std::memcpy(out + 12, &fourth, 4);
}

void CopyBlockEC0(void* object, const void* input) { CopyBlock(object, input, 0xEC0); }

void CopyBlockED0(void* object, const void* input) { CopyBlock(object, input, 0xED0); }
}

// ======================================================================
// Destruction
// ======================================================================
namespace reiv { namespace game {
std::uint32_t PlayerPedDestruction::Read(const void* p, std::uint32_t offset) {
        std::uint32_t value;
        std::memcpy(&value, reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(p) + offset), 4);
        return value;
    }

void PlayerPedDestruction::Write(void* p, std::uint32_t offset, std::uint32_t value) {
        std::memcpy(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(p) + offset), &value, 4);
    }

void* PlayerPedDestruction::Pointer(std::uint32_t value) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)); }

void* PlayerPedDestruction::Member228(void* object) {
        const auto value = Read(object, 0x228);
        return value ? Pointer(value + 0x60u) : nullptr;
    }

    // VA 0x009C1E60, complete body ending in JMP 0x008AC1E0.
    // Requires readable [member228 + 0x3E4/0x3E8], as does the original.
    // The EA8 pointer and member228 are deliberately re-read after callbacks.
void PlayerPedDestruction::Destroy(void* object, const PlayerPedDestructionDependencies& d) {
        auto owned = Read(object, 0xEA8);
        Write(object, 0, d.playerVtable);
        if (owned) {
            d.call8DD270(d.context, Pointer(owned));
            owned = Read(object, 0xEA8);
            if (owned) {
                d.call8DD8B0(d.context, Pointer(owned));
                d.call5B1C10(d.context, Pointer(owned));
            }
            Write(object, 0xEA8, 0);
        }
        for (const std::uint32_t offset : {0x3E4u, 0x3E8u}) {
            const auto handle = Read(Member228(object), offset);
            if (handle) {
                const auto first = d.call92F4D0(d.context, d.load1548F88(d.context), handle);
                const auto second = d.call8631E0(d.context, first);
                d.call9C0A70(d.context, second);
                Write(Member228(object), offset, 0);
            }
        }
        d.call920CD0(d.context, Member228(object), 0);
        d.call4475F0(d.context, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 0xEAC));
        d.call8AC1E0(d.context, object);
    }

    // VA 0x009C2260, scalar deleting-destructor wrapper, RET 4.
    // Return is the original pointer, even when the allocator has released it.
void* PlayerPedDestruction::DestroyDeleting(void* object, std::uint32_t flags, const PlayerPedDestructionDependencies& d) {
        Destroy(object, d);
        if (flags & 1u) d.call448300(d.context, d.load18A82AC(d.context), object);
        return object;
    }
} }

// ======================================================================
// Control
// ======================================================================
namespace reiv { namespace game {
std::uint32_t PlayerPedControl::Read(const void* p, unsigned offset) {
        std::uint32_t value;std::memcpy(&value,static_cast<const unsigned char*>(p)+offset,4);return value;
    }

void PlayerPedControl::Write(void* p,unsigned offset,std::uint32_t value) {std::memcpy(static_cast<unsigned char*>(p)+offset,&value,4);}

    // VA 0x009C0AA0, slot 14. Raw EAX result; its gameplay meaning is unknown.
std::uint32_t PlayerPedControl::ApplyModel(void* object,std::uint32_t model,const PlayerPedControlDependencies& d) {
        const auto descriptor=d.modelAt15F73B0(d.context,model);
        std::uint8_t flag;std::memcpy(&flag,static_cast<const unsigned char*>(descriptor)+0x8C,1);
        if(!flag)return d.call8AC500(d.context,object,model);
        d.call8DB2B0(d.context,model);
        d.call8AC500(d.context,object,model);
        // The original SETNE CL leaves high bits of ECX unspecified; 9BF660
        // reads only its argument's low byte (CMP BYTE [ESP+8],0).
        d.call9BF660(d.context,object,static_cast<std::uint8_t>(Read(object,0x68)!=0xFFFFFFFFu));
        return d.call8DD530(d.context,object,Read(object,0x21C));
    }

    // VA 0x009C1E10, slot 47, five stack arguments, RET 20.
void* PlayerPedControl::CreateControl(void* object,std::uint32_t a,std::uint32_t b,std::uint32_t c,std::uint32_t e,std::uint32_t count,const PlayerPedControlDependencies& d) {
        auto allocated=d.call439CB0(d.context,d.load18A839C(d.context));
        auto created=allocated?d.call4F4D20(d.context,allocated,object,0,a,b,c,e):nullptr;
        Write(object,0x6C,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(created)));
        // Deliberately invoked even for null, matching the original caller.
        d.call49F330(d.context,created,count);
        return reinterpret_cast<void*>(static_cast<std::uintptr_t>(Read(object,0x6C)));
    }
} }

// ======================================================================
// Counter
// ======================================================================
namespace reiv { namespace game {
namespace {
static std::uint32_t Read32(const void* p, std::uint32_t offset) {
    std::uint32_t v; std::memcpy(&v, static_cast<const std::uint8_t*>(p) + offset, 4); return v;
}
static void Write32(void* p, std::uint32_t offset, std::uint32_t v) {
    std::memcpy(static_cast<std::uint8_t*>(p) + offset, &v, 4);
}
static std::uint8_t Read8(const void* p, std::uint32_t offset) {
    return static_cast<const std::uint8_t*>(p)[offset];
}
static void* Pointer(std::uint32_t bits) {
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(bits));
}
static void* QueryReceiver(void* player) {
    // x86 addition wraps; the original has no null-pointer fallback.
    return Pointer(Read32(player, 0x224) + 0x2E0u);
}
}

// RVA 0x005BE610. Unsigned arithmetic preserves x86 counter overflow.
void PlayerPedCounter::Update(void* player, const PlayerPedCounterDependencies& d) {
    if (Read8(player, 0x219) == 0) return;
    void* receiver = QueryReceiver(player);
    if (d.query426910(receiver, 0x410, 0) == 0 &&
        d.query426910(receiver, 0x41E, 0) == 0) return;
    void* related = d.resolve9BE5D0(player);
    if (related == nullptr) return; // explicit original branch
    std::uint32_t value = 0;
    std::uint8_t flag = 0;
    bool eligible = true;
    bool stateEight = false;
    if (d.state9C2720(Pointer(Read32(player, 0x224)), &value, &flag) != 0) {
        eligible = value == 5 || value == 8;
        stateEight = value == 8;
    }
    if (d.query426910(QueryReceiver(player), 0x413, 0) != 0) {
        const auto delta = d.ticks448330();
        const auto bits = Read32(player, 0xEB0) - delta;
        Write32(player, 0xEB0, (bits & 0x80000000u) ? 0u : bits); // JNS
    } else if (!stateEight) {
        const auto delta = d.ticks448330();
        const auto bits = Read32(player, 0xEB0) + delta;
        // CMP bits,10000/JLE uses a signed comparison, even after overflow.
        Write32(player, 0xEB0, !(bits & 0x80000000u) && bits > 10000u ? 10000u : bits);
    }
    const auto difference = static_cast<std::uint8_t>(Read8(related, 0x26DE) ^ Read8(related, 0x26DC));
    const bool retain = eligible && (stateEight ||
        (difference > 100u && difference < *d.thresholdF2F067));
    Write32(player, 0xEB4, Read32(player, 0xEB0));
    if (!retain) Write32(player, 0xEB0, 0);
}
// RVA 0x005BE770, CPlayerPed virtual slot 73.
void PlayerPedCounter::UpdateSlot73(void* player, const PlayerPedCounterDependencies& d) {
    d.before8A3990(player);
    Update(player, d);
}
} }

// ======================================================================
// ProtectedValue
// ======================================================================
namespace reiv::game::player_detail {
void* __fastcall WriteProtected(void* field, const ProtectedCallbacks* callbacks, float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    callbacks->set(*static_cast<const std::uint32_t*>(field), 0, bits);
    return field;
}

float __fastcall ReadProtected(void* field, const ProtectedCallbacks* callbacks) {
    std::uint32_t bits = 0;
    callbacks->get(*static_cast<const std::uint32_t*>(field), 0, &bits);
    float value;
    std::memcpy(&value, &bits, 4);
    return core::x87::Load(value);
}

void __fastcall UpdateValueFlags(void* object, void*, float value) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    bytes[0x212] = FlagThreshold50 > value;
    bytes[0x211] = FlagThreshold100 > value;
    bytes[0x210] = 0.0f >= value;
    std::memcpy(bytes + 0x214, &value, 4);
}

static void* ProtectedField(void* object) { return static_cast<std::uint8_t*>(object) + 0xEAC; }

void __fastcall SetProtectedAndFlags(void* object, const ProtectedCallbacks* callbacks, float value) {
    WriteProtected(ProtectedField(object), callbacks, core::x87::Load(value));
    UpdateValueFlags(object, nullptr, core::x87::Load(value));
}

void __fastcall SetProtectedAndFlagsWithUnused(void* object, const ProtectedCallbacks* callbacks, float value, std::uint32_t) {
    SetProtectedAndFlags(object, callbacks, value);
}

void __fastcall AddProtectedAndFlags(void* object, const ProtectedCallbacks* callbacks, float value) {
    const float current = ReadProtected(ProtectedField(object), callbacks);
    const float sum = core::x87::Add(current, value);
    WriteProtected(ProtectedField(object), callbacks, sum);
    UpdateValueFlags(object, nullptr, sum);
}

float __fastcall GetPlayerProtected(void* object, const ProtectedCallbacks* callbacks) {
    return ReadProtected(ProtectedField(object), callbacks);
}
}

// ======================================================================
// Construction
// ======================================================================
namespace reiv { namespace game {
std::uint32_t PlayerPedConstruction::R(const void* p, std::uint32_t off) {
        std::uint32_t v; std::memcpy(&v, static_cast<const std::uint8_t*>(p)+off,4); return v;
    }

void PlayerPedConstruction::W(void* p, std::uint32_t off, std::uint32_t value) {
        std::memcpy(static_cast<std::uint8_t*>(p)+off,&value,4);
    }

void PlayerPedConstruction::B(void* p, std::uint32_t off, std::uint8_t value) {
        static_cast<std::uint8_t*>(p)[off]=value;
    }

std::uint8_t PlayerPedConstruction::Byte(const void* p, std::uint32_t off) {
        return static_cast<const std::uint8_t*>(p)[off];
    }

std::uint32_t PlayerPedConstruction::Bits(const void* p) {
        return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p));
    }

void* PlayerPedConstruction::P(std::uint32_t bits) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(bits)); }

void* PlayerPedConstruction::Add(void* p, std::uint32_t off) { return P(Bits(p)+off); }

void* PlayerPedConstruction::LinkReceiver(void* player) {
        const auto value=R(player,0x228); return P(value?value+0x60u:0u);
    }

    // FLD/FSTP keeps original single-precision conversion behavior for NaNs.
std::uint32_t PlayerPedConstruction::LoadStoreX87(std::uint32_t bits) {
        float value;
        std::memcpy(&value,&bits,4);
        const float loaded=reiv::core::x87::Load(value);
        std::uint32_t result;
        std::memcpy(&result,&loaded,4);
        return result;
    }

    // value * scale * range on the x87 stack under the caller's precision and
    // rounding control, converted with truncation (core/X87, built /arch:IA32).
std::uint32_t PlayerPedConstruction::RandomOffset(std::uint32_t random, std::uint32_t scaleBits, std::uint32_t rangeBits) {
        float scale, range;
        std::memcpy(&scale, &scaleBits, 4);
        std::memcpy(&range, &rangeBits, 4);
        return reiv::core::x87::TruncatedProduct(random & 0xFFFFu, scale, range);
    }

void* PlayerPedConstruction::Construct(void* player, std::uint32_t a1, std::uint32_t a2, std::uint32_t a3,
                           const PlayerPedConstructionDependencies& d) {
        d.base8ABF10(player,a1,a2);
        W(player,0,d.address(0x00D819C4));
        d.embeddedC68B50(Add(player,0xE80));
        d.embedded4475C0(Add(player,0xEAC));
        W(player,0xEBC,d.readGlobal32(0x012308B0));
        W(player,0xEC0,d.readGlobal32(0x00F21F10));
        W(player,0xEC4,d.readGlobal32(0x00F21F14));
        W(player,0xEC8,d.readGlobal32(0x00F21F18));
        W(player,0xED0,d.readGlobal32(0x00F21F20));
        W(player,0xED4,d.readGlobal32(0x00F21F24));
        const auto ed8=d.readGlobal32(0x00F21F28);
        W(player,0xED8,ed8);
        d.blockB2A8F0(Add(player,0x80),1);
        d.blockB29E50(Add(player,0x80));
        d.writeGlobal32(0x01724200,0);
        W(player,0x228,Bits(d.resolve817F20(a3)));
        if(d.readGlobal32(0x010D0170)!=1 && d.readGlobal32(0x010E1984)==d.readGlobal32(0x00E3447C) &&
           d.readGlobal32(0x00F0E4A0)!=0x12) {
            d.link920CD0(LinkReceiver(player),player);
            d.link921050(LinkReceiver(player));
        }
        d.writeGlobal32(0x01724210,100);
        W(LinkReceiver(player),0x3D4,0xFFFFFFFFu);
        W(P(R(player,0x21C)),0x12C,0);
        if(Byte(player,0x218)==0 || Byte(player,0x219)==0) d.initialize9BE4C0(player);
        const auto time=d.readGlobal32(0x011DDE74);
        const auto random=d.randomD0D21A();
        const auto scale=d.readGlobal32(0x00EBE1D8);
        const auto range=d.readGlobal32(0x00D819BC);
        d.writeGlobal32(0x016180EC,time-RandomOffset(random,scale,range)+60000u);
        W(player,0x260,R(player,0x260)|0x80u);
        const auto hash=d.hash8631E0(d.address(0x00D8195C));
        const auto initial=d.readGlobal32(0x00D8D70C);
        d.writeGlobal32(0x016180FC,hash);
        W(player,0xA94,initial);
        d.value447610(Add(player,0xEAC),LoadStoreX87(d.readGlobal32(0x00D8D70C)));
        d.flags89E5A0(player,LoadStoreX87(R(player,0xA94)));
        d.reset9720E0(Add(P(R(player,0x21C)),0x110));
        d.writeGlobal32(0x01724214,d.address(0x016180E8));
        auto link=LinkReceiver(player);
        W(player,0xE74,0); W(player,0xE78,0); B(player,0xE70,0);
        const auto value=d.readGlobal32(0x00D50978);
        B(link,0x416,0);
        auto target=P(R(player,0x224));
        B(player,0xE71,0); W(target,0xEC,value); W(target,0xE8,2);
        if(d.readGlobal32(0x010D0170)==1 || d.readGlobal32(0x010E1984)!=d.readGlobal32(0x00E3447C) ||
           d.readGlobal32(0x00F0E4A0)==0x12) {
            const auto index=d.index797D70();
            const auto comparison=d.readGlobal32(0x010D00A0);
            auto selected=d.readGlobal32(0x010CF7E0);
            if(comparison==index) selected+=1;
            W(player,0x68,selected);
        }
        const auto message=d.readGlobal32(0x01724240);
        const auto window=d.readGlobal32(0x01724234);
        d.sendMessageA(window,message,0,d.address(0x01724200));
        W(player,0xE7C,Bits(player));
        auto allocation=d.allocate4011D0(0x60);
        if(allocation) allocation=d.create8DA9A0(allocation);
        // Original reads this+228 before finishing the final field writes.
        auto finalReceiver=P(R(player,0x228));
        W(player,0xEA8,Bits(allocation)); B(player,0x63,0xFF);
        B(player,0xEA6,0); B(player,0xEA4,0); B(player,0xEA5,0); B(player,0xEA7,0);
        W(player,0xEB0,0); W(player,0xEB4,0); W(player,0xEB8,0);
        W(player,0xEE0,0); W(player,0xEE4,0);
        W(player,0xEE8,d.readGlobal32(0x00D81958));
        W(player,0xEEC,d.readGlobal32(0x00D81958));
        W(player,0xEF0,0xFFFFFFFFu); W(player,0xEF4,0);
        if(d.flag878A00(finalReceiver)) d.writeGlobal8(0x00F3FDDC,1);
        return player;
    }
} }

// ======================================================================
// Nonvirtual
// ======================================================================
namespace reiv { namespace game {
std::uint32_t PlayerPedNonvirtual::R(const void* p, unsigned off) {
        std::uint32_t v; std::memcpy(&v,static_cast<const std::uint8_t*>(p)+off,4); return v;
    }

void PlayerPedNonvirtual::W(void* p, unsigned off, std::uint32_t value) {
        std::memcpy(static_cast<std::uint8_t*>(p)+off,&value,4);
    }

void* PlayerPedNonvirtual::Pointer(std::uint32_t bits) {return reinterpret_cast<void*>(static_cast<std::uintptr_t>(bits));}

void* PlayerPedNonvirtual::LinkReceiver(void* player) {
        const auto bits=R(player,0x228);return Pointer(bits?bits+0x60u:0u);
    }

bool PlayerPedNonvirtual::Enabled(const void* player) {
        auto bytes=static_cast<const std::uint8_t*>(player);
        return bytes[0x218]==0 && bytes[0x219]!=0;
    }

    // VA 0x009BE4C0. Captured write destination survives create callback.
    // Null dependent pointers remain invalid, as in the original low-address accesses.
void PlayerPedNonvirtual::InitializeRelations(void* player, const PlayerPedInitializationDependencies& d) {
        const auto oldHandle=R(LinkReceiver(player),0x3D4);
        if(!(oldHandle&0x80000000u)) {
            auto receiver=Pointer(d.table1662170+oldHandle*0x5Cu);
            d.resetA677D0(receiver,1,1);
        }
        auto destination=LinkReceiver(player);
        const auto created=d.createA66F20(player);
        W(destination,0x3D4,created);
        auto handle=R(LinkReceiver(player),0x3D4);
        d.linkA67AA0(Pointer(d.table1662170+8u+handle*0x5Cu),player);
        handle=R(LinkReceiver(player),0x3D4);
        d.startA67D70(Pointer(d.table1662170+handle*0x5Cu));
        auto link=LinkReceiver(player);
        W(link,0x3D0,R(link,0x3D0)&0xFFFFFEFFu);
        link=LinkReceiver(player);
        W(link,0x3D0,R(link,0x3D0)&0xFFFFFDFFu);
        link=LinkReceiver(player);
        W(link,0x3D0,R(link,0x3D0)&0xFFFFFBFFu);
    }

    // VA 0x009BE5D0; original tail-calls global helper 0x007C3900.
void* PlayerPedNonvirtual::ResolveIfPlayerFlags(const void* player, const PlayerPedNonvirtualDependencies& d) {
        return Enabled(player)?d.resolve7C3900():nullptr;
    }

    // VA 0x009BEE70; original passes receiver+0x2B0 and one zero argument.
void PlayerPedNonvirtual::CallBlockIfPlayerFlags(void* player, const PlayerPedNonvirtualDependencies& d) {
        if(Enabled(player)) {
            const auto receiverBits=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(player))+0x2B0u;
            d.call9A9EF0(reinterpret_cast<void*>(static_cast<std::uintptr_t>(receiverBits)),0);
        }
    }
} }

// ======================================================================
// Accumulation
// ======================================================================
namespace reiv { namespace game {
    // VA 0x009BF5F0. SSE intrinsics preserve NaNs, MXCSR, and store order.
    // COMISS runs before the EE0 store, as in the original. Unordered and <= skip the reset.
    // Operand order of MULSS/ADDSS decides which NaN payload propagates.
void PlayerPedAccumulation::AdvanceFieldEE0(void* object, const PlayerPedAccumulationGlobals& globals) {
        const auto value=globals.value11DDE7C;
        const auto multiplier=globals.multiplierDCC5EC;
        const auto limit=globals.limitD81948;
        const auto reset=globals.resetD81950;
        const auto field=reinterpret_cast<float*>(static_cast<std::uint8_t*>(object)+0xEE0);
        __m128 sum=_mm_mul_ss(_mm_load_ss(reinterpret_cast<const float*>(value)),_mm_load_ss(reinterpret_cast<const float*>(multiplier)));
        sum=_mm_add_ss(sum,_mm_load_ss(field));
        const int above=_mm_comigt_ss(sum,_mm_load_ss(reinterpret_cast<const float*>(limit)));
        _mm_store_ss(field,sum);
        if(above) {
            _mm_store_ss(field+1,_mm_load_ss(reinterpret_cast<const float*>(reset)));
            _mm_store_ss(field,_mm_setzero_ps());
        }
    }
} }

// ======================================================================
// ExtraFields
// ======================================================================
namespace reiv { namespace game {
    // VA 0x009BF5D0. The original defines AL only. Unordered COMISS returns one.
std::uint8_t PlayerPedExtraFields::TestFieldEE4(const void* object, const PlayerPedExtraFieldsGlobals& globals) {
        const auto limit=globals.limitDECD60;
        const auto field=reinterpret_cast<const float*>(static_cast<const std::uint8_t*>(object)+0xEE4);
        return _mm_comigt_ss(_mm_load_ss(field),_mm_load_ss(reinterpret_cast<const float*>(limit)))?std::uint8_t{0}:std::uint8_t{1};
    }

    // VA 0x009BF640. Ordered zero/negative resets; unordered comparison skips.
void PlayerPedExtraFields::ResetFieldEEC(void* object, const PlayerPedExtraFieldsGlobals& globals) {
        const auto reset=globals.resetD81958;
        const auto field=reinterpret_cast<float*>(static_cast<std::uint8_t*>(object)+0xEEC);
        if(_mm_comige_ss(_mm_setzero_ps(),_mm_load_ss(field)))
            _mm_store_ss(field,_mm_load_ss(reinterpret_cast<const float*>(reset)));
    }
} }

// ======================================================================
// ModelReset
// ======================================================================
namespace reiv { namespace game {
std::uint32_t PlayerPedModelReset::Read(const void*p,unsigned offset) {std::uint32_t v;std::memcpy(&v,static_cast<const unsigned char*>(p)+offset,4);return v;}

void PlayerPedModelReset::Write(void*p,unsigned offset,std::uint32_t v) {std::memcpy(static_cast<unsigned char*>(p)+offset,&v,4);}

void* PlayerPedModelReset::Member(std::uint32_t bits) {return reinterpret_cast<void*>(static_cast<std::uintptr_t>(bits+0x60u));}

    // VA 0x009BF660. One byte-valued stack argument; original RET 4.
    // MOVSS global transfer is a bit copy, with no numeric float conversion.
void PlayerPedModelReset::Reset(void* player,std::uint8_t argument,const PlayerPedModelResetDependencies& d) {
        *d.globalF1D9D8=*d.sourceD50398;
        Write(player,0x24,Read(player,0x24)|1u);
        Write(player,0xA80,0);
        d.call8A92C0(player,0);
        d.call8A07E0(player,1);
        d.call8A70C0(player,0,0xFFFFFFFFu);
        d.call89C8B0(player,0xFFFFFFFFu);
        auto member=Read(player,0x228);
        Write(player,0x26C,Read(player,0x26C)|0x20000u);
        if(member&&member+0x60u)Write(Member(member),0x3D0,Read(Member(member),0x3D0)&~2u);
        d.virtualSlot68(player);
        Write(player,0x24,Read(player,0x24)|1u);
        if(!argument)d.call9BF0D0(player,1,0,1);
        member=Read(player,0x228);
        if(member&&member+0x60u)d.call8793F0(Member(member));
    }
} }

// ======================================================================
// ReferenceClear
// ======================================================================
namespace reiv { namespace game {
    // VA 0x009BEED0. Zero is written after the external call, including if
    // the external call rewrites the pointer field. No complete layout claimed.
void PlayerPedReferenceClear::ClearFieldE74(void* object,const PlayerPedReferenceClearDependencies& d) {
        auto field=reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(object)+0xE74);
        std::uint32_t value;std::memcpy(&value,field,4);
        if(value){
            d.call9E6580(reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)),field);
            const std::uint32_t zero=0;std::memcpy(field,&zero,4);
        }
    }
} }

// ======================================================================
// StateHelpers
// ======================================================================
namespace reiv::game::player_detail {
void ClearState3D8(void* player, const StateHelperDependencies& d) {
    std::uint32_t info;
    std::memcpy(&info, static_cast<unsigned char*>(player) + 0x228, 4);
    const std::uint32_t member = info ? info + 0x60u : 0u;
    const auto p = reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(member));
    if ((p[0x3D0] & 2) == 0) return;
    std::uint32_t state;
    std::memcpy(&state, p + 0x3D8, 4);
    if (!state) return;
    const auto bits = *d.sourceD50398;
    const std::uint32_t zero = 0;
    std::memcpy(p + 0x3D8, &zero, 4);
    *d.destinationF1D9D8 = bits;
}

// Player info +0x60, or zero when the player has no info (the original then
// faults on a low address).
static std::uint32_t StateMember(const void* player) {
    std::uint32_t info;
    std::memcpy(&info, static_cast<const unsigned char*>(player) + 0x228, 4);
    return info ? info + 0x60u : 0u;
}

// The destination is latched before the callback. The callback result is stored
// directly, with a single FSTP (checked in the generated code).
void __fastcall StoreQuery7(void* player, const StateHelperDependencies* dependencies) {
    auto* destination = reinterpret_cast<float*>(static_cast<std::uintptr_t>(StateMember(player) + 0x3B4u));
    *destination = dependencies->query962B20(7);
}

// The flag destination is reloaded from player+228 after the callback.
void __fastcall StoreQuery8AndClearFlag(void* player, const StateHelperDependencies* dependencies) {
    auto* destination = reinterpret_cast<float*>(static_cast<std::uintptr_t>(StateMember(player) + 0x3E0u));
    *destination = dependencies->query962B20(8);
    auto* flags = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uintptr_t>(StateMember(player) + 0x3D0u));
    *flags &= 0xFFFFFF7Fu;
}
}

// ======================================================================
// ActionRange
// ======================================================================
namespace reiv::game::player_action_range {
namespace {
std::uint32_t Read(std::uint32_t address) {
    std::uint32_t value;
    std::memcpy(&value, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), 4);
    return value;
}
std::uint8_t ReadByte(std::uint32_t address) { return *reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(address)); }
void* Pointer(std::uint32_t address) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)); }
std::uint32_t Bits(const void* pointer) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)); }
__m128 Single(std::uint32_t address) { return _mm_load_ss(static_cast<const float*>(Pointer(address))); }
}

// 0x009C1F90
std::uint8_t __fastcall Act(void* object, void*, std::uint32_t flag) {
    using Lookup = std::uint32_t(__cdecl*)(std::uint32_t);
    using Query = std::uint8_t(__cdecl*)();
    using Measure = void(__cdecl*)(std::uint32_t, std::uint32_t, float*);
    using Create = std::uint32_t(__thiscall*)(void*, std::uint32_t, float, std::uint32_t, std::uint32_t, std::uint32_t);
    using Apply = void(__thiscall*)(void*, std::uint32_t);
    const std::uint32_t player = Bits(object);
    void* const embedded = Pointer(player + 0x2B0u);

    const std::uint32_t current = Read(player + 0x2C8u);
    const std::uint32_t info = reinterpret_cast<Lookup>(call00924E80)(Read(player + 0x2B0u + (current + 5u) * 12u));
    float speed = _mm_cvtss_f32(Single(info + 0x14u));
    if (g010F8044 == 2u && reinterpret_cast<Query>(call00462F90)()) {
        const std::uint32_t link = Read(player + 0x228u);
        if (link) _mm_store_ss(&speed, _mm_mul_ss(Single(link + 0x5A8u), _mm_load_ss(&speed)));
    }

    const std::uint32_t id = (flag & 0xFFu) ? 0x22E3u : 0x26E3u;
    const std::uint32_t target = Read(player + 0x3A8u);
    bool measure = false;
    if (target) {
        if (!(Read(Read(player + 0xE7Cu) + 0x264u) & 0x800000u) && g010C7A08 != 0u &&
            (!reinterpret_cast<Query>(call00462F90)() || static_cast<std::uint8_t>(g00FC7EFF) != 0)) {
            measure = true;
        } else {
            measure = (id & 0x1000u) != 0u ||
                ((Read(target + 0x28u) & 0x3C0u) == 0xC0u && (Read(target + 0x270u) & 0x10u) != 0u);
        }
    }

    if (measure) {
        const std::uint32_t other = Read(player + 0x3A8u);
        const std::uint32_t matrix = Read(other + 0x20u);
        const std::uint32_t position = matrix ? matrix + 0x30u : other + 0x10u;
        const std::uint32_t own = Read(player + 0x20u);
        const std::uint32_t matrix2 = Read(other + 0x20u);
        const __m128 dx = _mm_sub_ss(Single(position), Single(own + 0x30u));
        const std::uint32_t position2 = matrix2 ? matrix2 + 0x30u : other + 0x10u;
        const __m128 dy = _mm_sub_ss(Single(position2 + 4u), Single(own + 0x34u));
        reinterpret_cast<Measure>(call00C28820)(other, player, &speed);
        const __m128 distance = _mm_sqrt_ss(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(dx, dx)));
        if (_mm_comige_ss(_mm_load_ss(&speed), distance)) return 1;
        reinterpret_cast<Apply>(call009A9EF0)(embedded, 0u);
        return 0;
    }

    const std::uint32_t variant = Read(info + 0xCu) == 1u ? 0x36F3u : id;
    // The original passes the value through FLD/FSTP.
    const float passed = reiv::core::x87::Load(speed);
    const std::uint32_t created = reinterpret_cast<Create>(call009C1300)(Pointer(player + 0xE7Cu), variant, passed, 0u, 0u, 0u);
    if (!created) return 0;
    reinterpret_cast<Apply>(call009A9EF0)(embedded, created);
    const std::uint32_t link = Read(player + 0x228u);
    // Without player info the original writes to address 0x415 and faults.
    const std::uint32_t member = link ? link + 0x60u : 0u;
    *static_cast<volatile std::uint8_t*>(Pointer(member + 0x415u)) = 1;
    return 1;
}
}

// ======================================================================
// ActionRequest
// ======================================================================
namespace reiv::game::player_action_request {
namespace {
std::uint32_t Read(std::uint32_t address) {
    std::uint32_t value;
    std::memcpy(&value, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), 4);
    return value;
}
void* Pointer(std::uint32_t address) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)); }
std::uint32_t Bits(const void* pointer) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)); }
}

// 0x009C2180. 0x00C28820 is not used by this caller.
std::uint8_t __fastcall Act(void* object, void*, std::uint32_t flag, std::uint32_t argument) {
    using Current = std::uint32_t(__thiscall*)(void*);
    using Lookup = std::uint32_t(__cdecl*)(std::uint32_t);
    using Query = std::uint8_t(__cdecl*)();
    using Create = std::uint32_t(__thiscall*)(void*, std::uint32_t, float, std::uint32_t, std::uint32_t, std::uint32_t);
    using Apply = void(__thiscall*)(void*, std::uint32_t);
    const std::uint32_t player = Bits(object);
    void* const embedded = Pointer(player + 0x2B0u);

    const std::uint32_t current = reinterpret_cast<Current>(call009A9CF0)(embedded);
    if (!current) return 0;
    const std::uint32_t info = reinterpret_cast<Lookup>(call00924E80)(Read(current + 0x18u));
    float speed = _mm_cvtss_f32(_mm_load_ss(static_cast<const float*>(Pointer(info + 0x14u))));
    if (g010F8044 == 2u && reinterpret_cast<Query>(call00462F90)()) {
        const std::uint32_t link = Read(player + 0x228u);
        if (link)
            _mm_store_ss(&speed, _mm_mul_ss(_mm_load_ss(static_cast<const float*>(Pointer(link + 0x5A8u))), _mm_load_ss(&speed)));
    }
    // The original passes the value through FLD/FSTP.
    const float passed = reiv::core::x87::Load(speed);
    const std::uint32_t id = (argument & 0xFFu) ? 0x22E4u : 0x22E8u;
    const std::uint32_t created = reinterpret_cast<Create>(call009C1300)(Pointer(player + 0xE7Cu), id, passed, flag, 0u, 0u);
    if (!created) return 0;
    reinterpret_cast<Apply>(call009A9EF0)(embedded, created);
    const std::uint32_t link = Read(player + 0x228u);
    // Without player info the original writes to address 0x415 and faults.
    const std::uint32_t target = link ? link + 0x60u : 0u;
    *static_cast<volatile std::uint8_t*>(Pointer(target + 0x415u)) = 1;
    return 1;
}
}

// ======================================================================
// ActionSelection
// ======================================================================
namespace reiv::game::player_action_selection {
namespace {
std::uint32_t Read(std::uint32_t address) {
    std::uint32_t value;
    std::memcpy(&value, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), 4);
    return value;
}
std::uint8_t ReadByte(std::uint32_t address) { return *reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(address)); }
void* Pointer(std::uint32_t address) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)); }
std::uint32_t Bits(const void* pointer) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)); }
__m128 Single(std::uint32_t address) { return _mm_load_ss(static_cast<const float*>(Pointer(address))); }
__m128 Global(const std::uint32_t& bits) { return _mm_load_ss(reinterpret_cast<const float*>(&bits)); }
__m128 Value(const float& value) { return _mm_load_ss(&value); }
float Scalar(__m128 value) { return _mm_cvtss_f32(value); }
float FromBits(std::uint32_t bits) { float value; std::memcpy(&value, &bits, 4); return value; }
std::uint32_t ToBits(float value) { std::uint32_t bits; std::memcpy(&bits, &value, 4); return bits; }

// Locals of 0x009C1300 that live in memory. Their stack addresses differ from the
// original (accepted difference, see reversing/CPlayerPed/Actions.md).
struct Frame {
    std::uint8_t hit;
    float score;
    std::uint32_t best;
    float range;
    float priority;
    float extra;
    float bestScore;
    float bestExtra;
    float weight;
    float total;
    std::uint32_t pointFlags;
    float direction;
    float toTarget[4];
    std::uint32_t keepZero;
    float reach;
    float cameraVector[4];
    float forwardVector[4];
    std::uint8_t iterator[0x30];
};
}

// 0x009C1300.
__declspec(noinline) __declspec(safebuffers) std::uint32_t __fastcall Select(void* embeddedReceiver, void*, std::uint32_t flags, std::uint32_t rangeBits, std::uint32_t argument, float* output, std::uint32_t last) {
    namespace x87 = reiv::core::x87;
    using Begin = void(__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, float);
    using Next = std::uint32_t(__thiscall*)(void*);
    using Filter = std::uint8_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, float, std::uint8_t*, std::uint32_t);
    using Score = float(__thiscall*)(void*, std::uint32_t, const float*, std::uint32_t, float, std::uint32_t, std::uint32_t);
    using Factor = float(__thiscall*)(void*, std::uint32_t);
    using Check = std::uint8_t(__thiscall*)(void*, std::uint32_t);
    using Visible = std::uint8_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    using Camera = std::uint32_t(__cdecl*)();
    using Query = std::uint8_t(__cdecl*)();
    using Format = void(__cdecl*)(char*, std::uint32_t, ...);
    using End = void(__thiscall*)(void*);

    Frame f;
    f.best = 0;
    f.bestScore = 0.0f;
    f.bestExtra = 0.0f;
    f.priority = 0.0f;
    const std::uint32_t self = Bits(embeddedReceiver);
    const std::uint8_t modeA = static_cast<std::uint8_t>(g00F2F869);
    if (!modeA) flags &= ~2u;
    const bool busy = Read(Read(self) + 0xD78u) != 0u;
    const std::uint8_t modeB = static_cast<std::uint8_t>(g01618106);
    if (busy || !modeB) flags &= ~1u;
    if (!modeA && !modeB) flags |= 0x10u;
    if (static_cast<std::uint8_t>(g00F2F86A) == 0) flags &= ~0x100u;

    std::uint32_t mask = (flags & 0x20u) ? 1u : 0u;
    if (flags & 0x40u) mask |= 2u;
    if (flags & 0x80u) mask |= 4u;
    if (flags & 0x100u) mask |= 0x40u;
    reinterpret_cast<Begin>(call009E9090)(f.iterator, mask, argument, 0u, x87::Load(FromBits(g00EBE294)));
    std::uint32_t candidate = reinterpret_cast<Next>(call009E9340)(f.iterator);

    f.range = Scalar(_mm_mul_ss(Global(g00F317A8), Global(g00EBE128)));
    f.pointFlags = flags & 4u;
    if (f.pointFlags || (flags & 8u)) f.range = Scalar(_mm_mul_ss(Global(g00F317AC), Global(g00EBE128)));
    f.keepZero = flags & 0x10u;
    if (f.keepZero) f.range = Scalar(Global(g00EBDEE4));

    for (; candidate; candidate = reinterpret_cast<Next>(call009E9340)(f.iterator)) {
        const float range = FromBits(rangeBits);
        f.hit = 0;
        if (!reinterpret_cast<Filter>(call009C03E0)(embeddedReceiver, flags, candidate, x87::Load(range), &f.hit, last) && !f.hit)
            continue;

        f.score = 0.0f;
        f.weight = f.extra = Scalar(Global(g00D50398));
        f.direction = Scalar(Global(g00D81958));
        if (flags & 1u) {
            const std::uint32_t matrix = Read(Read(self) + 0x20u);
            f.forwardVector[0] = Scalar(Single(matrix + 0x10u));
            f.forwardVector[1] = Scalar(Single(matrix + 0x14u));
            f.forwardVector[2] = Scalar(Single(matrix + 0x18u));
            f.score = reinterpret_cast<Score>(call009C07A0)(embeddedReceiver, candidate, f.forwardVector, matrix + 0x30u,
                x87::Load(f.range), 0u, flags);
            f.direction = Scalar(Global(g00D50398));
        }
        float factor = f.direction;
        if (flags & 2u) {
            const std::uint32_t matrix = Read(Read(self) + 0x20u);
            f.cameraVector[0] = Scalar(Global(g011DC4C0));
            f.cameraVector[1] = Scalar(Global(g011DC4C4));
            f.cameraVector[2] = Scalar(Global(g011DC4C8));
            const float value = reinterpret_cast<Score>(call009C07A0)(embeddedReceiver, candidate, f.cameraVector, matrix + 0x30u,
                x87::Load(f.range), 0u, flags);
            factor = Scalar(_mm_mul_ss(Value(f.direction), Global(g00DCE03C)));
            f.score = x87::Add(value, f.score);
        }
        f.score = Scalar(_mm_mul_ss(Value(factor), Value(f.score)));

        if (f.pointFlags || (flags & 8u)) {
            f.toTarget[0] = Scalar(Global(g011DC4C0));
            f.toTarget[1] = Scalar(Global(g011DC4C4));
            f.toTarget[2] = Scalar(Global(g011DC4C8));
            if (argument) {
                const std::uint32_t camera = reinterpret_cast<Camera>(call00441F20)();
                const __m128 dy = _mm_sub_ss(Single(camera + 4u), Global(g011DC4E4));
                const __m128 dz = _mm_sub_ss(Single(camera + 8u), Global(g011DC4E8));
                const __m128 dx = _mm_sub_ss(Single(camera), Global(g011DC4E0));
                const __m128 length = _mm_add_ss(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(dz, dz)), _mm_mul_ss(dx, dx));
                __m128 inverse = _mm_setzero_ps();
                if (Scalar(length) != 0.0f)
                    inverse = _mm_div_ss(Global(g00D50398), _mm_sqrt_ss(length));
                f.toTarget[0] = Scalar(_mm_mul_ss(inverse, dx));
                f.toTarget[1] = Scalar(_mm_mul_ss(dy, inverse));
                f.toTarget[2] = Scalar(_mm_mul_ss(dz, inverse));
            }
            // 0x011DC4E0 is passed as the literal game address, as in the original.
            if (f.pointFlags)
                f.score = x87::Add(reinterpret_cast<Score>(call009C07A0)(embeddedReceiver, candidate, f.toTarget, 0x011DC4E0u,
                    x87::Load(f.range), 1u, flags), f.score);
            if (flags & 8u)
                f.score = x87::Add(reinterpret_cast<Score>(call009C07A0)(embeddedReceiver, candidate, f.toTarget, 0x011DC4E0u,
                    x87::Load(f.range), 2u, flags), f.score);
        }

        if (!(f.score != Scalar(Global(g00DECD60))) && !f.keepZero) continue;
        if (flags & 0x400u)
            f.weight = x87::Multiply(reinterpret_cast<Factor>(call009BF390)(embeddedReceiver, candidate), FromBits(g00F317B4));
        f.reach = x87::Multiply(reinterpret_cast<Factor>(call009BF420)(embeddedReceiver, candidate), FromBits(g00F317B0));
        if (flags & 0x200u) f.extra = f.reach;

        __m128 total = _mm_add_ss(_mm_mul_ss(Value(f.weight), Value(f.score)), Value(f.extra));
        f.total = Scalar(total);
        if (static_cast<std::uint8_t>(g01618101) != 0) {
            reinterpret_cast<Visible>(call009C0660)(embeddedReceiver, candidate, 0u, (flags >> 14) & 0xFFFFFF01u);
            const std::uint32_t block = Read(g0000002C + g017237B0 * 4u);
            reinterpret_cast<Format>(call00D0C8E4)(static_cast<char*>(Pointer(block + 0x4D0u)), 0x00D81968u,
                static_cast<double>(f.total), static_cast<double>(f.score), static_cast<double>(f.weight), static_cast<double>(f.extra));
            total = Value(f.total);
        }
        if (f.best && !_mm_comigt_ss(total, Value(f.bestScore))) continue;

        if (!f.hit) {
            // 0x009BF360 leaves XMM0 (the total) untouched in the original.
            bool visible = false;
            if (reinterpret_cast<Check>(call009BF360)(embeddedReceiver, candidate))
                visible = reinterpret_cast<Visible>(call009C0660)(embeddedReceiver, candidate, 0u, (flags >> 14) & 0xFFFFFF01u) != 0;
            if (!visible) {
                f.bestScore = f.total;
                f.best = candidate;
                f.bestExtra = f.extra;
                continue;
            }
        }
        if (_mm_comigt_ss(Value(f.extra), Value(f.priority))) f.priority = f.extra;
    }

    if (output) *output = f.bestExtra;
    std::uint32_t result = f.best;
    if (_mm_comige_ss(Global(g00DC9290), _mm_div_ss(Value(f.bestExtra), Global(g00F317B0)))) {
        if (!output) {
            __m128 value = Value(f.priority);
            f.hit = 0;
            bool nested = false;
            if (_mm_comigt_ss(value, Value(f.bestExtra)) && !(flags & 0x4000u)) {
                const float range = FromBits(rangeBits);
                flags |= 0x4000u;
                f.bestScore = 0.0f;
                const std::uint32_t found = Select(embeddedReceiver, nullptr, flags, ToBits(x87::Load(range)), argument, &f.bestScore, 0u);
                if (found && _mm_comigt_ss(_mm_div_ss(Value(f.bestScore), Global(g00F317B0)), Global(g00DC9290))) {
                    f.hit = 1;
                    result = found;
                    nested = true;
                } else {
                    value = Value(f.priority);
                }
            }
            if (!nested) {
                if (_mm_comigt_ss(_mm_div_ss(value, Global(g00F317B0)), Global(g00DCB2A8))) f.best = 0;
                result = f.best;
            }
            if (reinterpret_cast<Query>(call00462F90)() && !f.hit && !(ReadByte(Read(self) + 0x267u) & 1)) {
                if (!result || (Read(result + 0x28u) & 0x3C0u) != 0xC0u || ReadByte(result + 0xA70u) != 2) {
                    f.best = 0;
                    result = 0;
                }
            }
        }
    }
    reinterpret_cast<End>(call00C28820)(f.iterator);
    return result;
}
}

// ======================================================================
// ReceiverHelpers
// ======================================================================
namespace reiv::game::player_receiver_helpers {
namespace {
std::uint32_t Read(std::uint32_t address) {
    std::uint32_t value;
    std::memcpy(&value, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), 4);
    return value;
}
void* Pointer(std::uint32_t address) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)); }
std::uint32_t Bits(const void* pointer) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)); }

// Player info +0x60, or zero when the player has no info.
std::uint32_t Member(const void* player) {
    const std::uint32_t info = Read(Bits(player) + 0x228u);
    return info ? info + 0x60u : 0u;
}

std::uint32_t SetPair(void* target, void* player, std::uint32_t a1, std::uint32_t a2) {
    using Set = std::uint32_t(__thiscall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    const std::uint32_t member = Member(player);
    const std::uint32_t position = Read(Bits(player) + 0x20u) + 0x30u;
    return reinterpret_cast<Set>(target)(Pointer(member), Pointer(position), a1, a2, 1u);
}
}

// 0x009BE5F0
std::uint8_t __fastcall TestEitherPredicate(void* player, void*) {
    using Predicate = std::uint8_t(__thiscall*)(void*);
    if (reinterpret_cast<Predicate>(call008A3390)(player)) return 1;
    return reinterpret_cast<Predicate>(call0089DFB0)(player) ? std::uint8_t{1} : std::uint8_t{0};
}

// 0x009BEEF0
std::uint32_t __fastcall SetPairFirstRaw(void* player, void*, std::uint32_t a1, std::uint32_t a2) {
    return SetPair(call00921E00, player, a1, a2);
}

// 0x009BEF20
std::uint32_t __fastcall SetPairSecondRaw(void* player, void*, std::uint32_t a1, std::uint32_t a2) {
    return SetPair(call00922020, player, a1, a2);
}

// 0x009BEF70. The original tail-jumps; the callee result is returned unchanged.
std::uint32_t __fastcall GetRelatedRaw(void* player, void*) {
    using Get = std::uint32_t(__thiscall*)(void*);
    return reinterpret_cast<Get>(call00921320)(Pointer(Member(player)));
}

// 0x009BE790
std::uint8_t __fastcall TestActionAllowed(void* player, void*, std::uint32_t action, std::uint32_t flag) {
    using Lookup = std::uint32_t(__cdecl*)(std::uint32_t);
    const std::uint32_t info = reinterpret_cast<Lookup>(call00924E80)(action);
    const std::uint32_t current = Read(Bits(player) + Read(info + 4u) * 12u + 0x2ECu);
    if (current == action || current == 0u) return 1;
    return (flag & 0xFFu) == 0u ? std::uint8_t{1} : std::uint8_t{0};
}
}

// ======================================================================
// RelatedFlags
// ======================================================================
namespace reiv::game {
std::uint32_t PlayerPedRelatedFlags::Read(const void* p, std::uint32_t off) { std::uint32_t x; std::memcpy(&x,static_cast<const unsigned char*>(p)+off,4);return x; }

void PlayerPedRelatedFlags::Write(void* p, std::uint32_t off, std::uint32_t x) { std::memcpy(static_cast<unsigned char*>(p)+off,&x,4); }

    // 0x009BF250: complete caller. Player receiver confirmed, original declaring class unknown.
    // Returns opaque EAX bits to preserve every original return path, without native type claims.
    // Dependencies are supplied explicitly; isolated sequential fixtures only.
std::uint32_t PlayerPedRelatedFlags::UpdateRaw(void* player,const PlayerPedRelatedFlagDependencies& deps) {
        static_assert(sizeof(void*)==4,"Related flags preserve x86 pointer/return bits.");
        std::uint32_t result=0;
        for(std::uint32_t index=0;index<7;++index) {
            const auto block=deps.getBlock4389D0(player);
            const auto receiver=Read(block,0x3D4)*std::uint32_t{0x5C}+deps.base1662178;
            auto candidate=deps.enumerateA66B70(receiver,index);
            result=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(candidate));
            if(!candidate||*(static_cast<unsigned char*>(candidate)+0xA70)==2)continue;
            deps.virtualSlot12(player,1);
            if((*(static_cast<unsigned char*>(candidate)+0x26C)&4)==0)Write(candidate,0x24,Read(candidate,0x24)|1);
            result=((std::uint32_t{deps.flags16180E0[index]}<<12)^Read(candidate,0x260))&0x1000;
            Write(candidate,0x260,Read(candidate,0x260)^result);
        }
        return result;
    }
}

// ======================================================================
// InfoFlags
// ======================================================================
namespace reiv::game {
namespace {
// Without an info object the original reads and writes address 0x3D0 and faults;
// the same address is used here.
volatile std::uint32_t& InfoFlags(void* object) {
    std::uint32_t owner;
    std::memcpy(&owner, static_cast<const std::uint8_t*>(object) + 0x228, 4);
    const std::uintptr_t info = owner ? static_cast<std::uintptr_t>(owner) + 0x60 : 0;
    return *reinterpret_cast<volatile std::uint32_t*>(info + 0x3D0);
}
}

void CPlayerPed::SetInfoFlag200(void* object, std::uint8_t enable, const PlayerPedInfoFlagDependencies& deps) {
    if (!enable) { InfoFlags(object) &= ~0x200u; return; }
    InfoFlags(object) |= 0x200u;
    deps.call009BF0D0(deps.context, object, 1, 0, 1);
}

void CPlayerPed::SetInfoFlag400(void* object, std::uint8_t enable, const PlayerPedInfoFlagDependencies& deps) {
    if (!enable) { InfoFlags(object) &= ~0x400u; return; }
    InfoFlags(object) |= 0x400u;
    deps.call009BF0D0(deps.context, object, 0, 0, 1);
}
}

// ======================================================================
// NearbyScan
// ======================================================================
namespace reiv { namespace game {
void CPlayerPed::ScanNearbyEntries(void* object, const PlayerPedScanDependencies& deps) {
    const auto read = [](const void* base, std::uint32_t offset) {
        std::uint32_t value;
        std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset, 4);
        return value;
    };
    const auto pointer = [read](const void* base, std::uint32_t offset) {
        return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(read(base, offset)));
    };
    const auto scalar = [](const void* base, std::uint32_t offset) {
        return _mm_load_ss(reinterpret_cast<const float*>(static_cast<const std::uint8_t*>(base) + offset));
    };
    const std::uint8_t* matrix = nullptr;
    if ((static_cast<const std::uint8_t*>(object)[0x26C] & 4) && read(object, 0xB40))
        matrix = pointer(pointer(object, 0xB40), 0x20);
    else
        matrix = pointer(object, 0x20);
    // The fourth component of both vectors is never computed by the original.
    __declspec(align(16)) float origin[4] = {};
    std::memcpy(origin, matrix + 0x30, 12);
    const float radius = core::x87::Load(*deps.g00D50960);
    __declspec(align(16)) float position[4] = {};
    std::memcpy(position, pointer(object, 0x20) + 0x30, 12);
    std::int32_t count = 0;
    void* entries[6] = {};
    deps.call0081CA00(deps.context, position, radius, 1, &count, 6, entries, 0, 1, 0, 0, 0);
    for (std::int32_t i = 0; i < count; ++i) {
        std::uint8_t* const entry = static_cast<std::uint8_t*>(entries[i]);
        if (entry[0x1108] == 2) continue;
        const std::uint32_t kind = (read(entry, 0x28) >> 10) & 0x1F;
        if (kind == 0 || kind == 4) continue;
        const std::uint8_t* const other = pointer(entry, 0x20);
        const __m128 dz = _mm_sub_ss(scalar(other, 0x38), _mm_load_ss(&origin[2]));
        const __m128 x = _mm_load_ss(&origin[0]);
        const __m128 y = _mm_load_ss(&origin[1]);
        const __m128 dx = _mm_sub_ss(scalar(other, 0x30), x);
        const __m128 dy = _mm_sub_ss(scalar(other, 0x34), y);
        const __m128 distance = _mm_add_ss(_mm_add_ss(_mm_mul_ss(dz, dz), _mm_mul_ss(dx, dx)), _mm_mul_ss(dy, dy));
        std::uint8_t state;
        std::uint32_t delay;
        if (_mm_comigt_ss(distance, _mm_load_ss(deps.g00D5A154))) {
            state = 1;
            delay = 0x1388;
        } else {
            const std::uint8_t* const again = pointer(entry, 0x20);
            const __m128 along = _mm_mul_ss(_mm_sub_ss(x, scalar(again, 0x30)), scalar(again, 0x10));
            const __m128 across = _mm_mul_ss(_mm_sub_ss(y, scalar(again, 0x34)), scalar(again, 0x14));
            state = _mm_comigt_ss(_mm_add_ss(across, along), _mm_load_ss(deps.g00DECD60)) ? 3 : 9;
            delay = 0x7D0;
        }
        std::uint8_t* const record = static_cast<std::uint8_t*>(deps.call00A26FC0(deps.context, entry));
        if (!record) continue;
        record[0x2A] = state;
        const std::uint32_t until = *deps.g011DDE74 + delay;
        std::memcpy(record + 0x10, &until, 4);
    }
}
} }

// ======================================================================
// Update / Adjust / Select
// ======================================================================
// Shared accessors for the three large callers. Raw offsets only: no layout is
// claimed, and a null base stays a null-relative address so faults are kept.
namespace reiv::game::player_raw {
namespace {
__forceinline std::uint32_t Address(const void* p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }
__forceinline std::uint8_t& U8(std::uint32_t address) { return *reinterpret_cast<std::uint8_t*>(address); }
__forceinline std::uint32_t& U32(std::uint32_t address) { return *reinterpret_cast<std::uint32_t*>(address); }
__forceinline std::int32_t S32(std::uint32_t address) { return *reinterpret_cast<std::int32_t*>(address); }
__forceinline float& F32(std::uint32_t address) { return *reinterpret_cast<float*>(address); }
__forceinline float& G32(std::uint32_t& global) { return reinterpret_cast<float&>(global); }
__forceinline std::uint32_t Bits(float value) { std::uint32_t bits; std::memcpy(&bits, &value, 4); return bits; }
// [player+228]+0x60, reloaded on every use like the original.
__forceinline std::uint32_t Block(std::uint32_t self) { const std::uint32_t member = U32(self + 0x228); return member ? member + 0x60 : 0; }
}
}

namespace reiv::game::player_update {
using namespace player_raw;

__declspec(safebuffers) std::uint8_t __fastcall Update(void* object, void*) {
    using Cdecl0 = std::uint32_t(__cdecl*)();
    using CdeclBool = std::uint8_t(__cdecl*)();
    using Random = std::int32_t(__cdecl*)(std::int32_t low, std::int32_t high);
    using This0 = std::uint32_t(__thiscall*)(std::uint32_t);
    using ThisBool = std::uint8_t(__thiscall*)(std::uint32_t);
    using Load = float(__cdecl*)(const float&);
    const Load load = reinterpret_cast<Load>(helperF0000001); // FLD: quiets signaling NaNs
    const std::uint32_t self = Address(object);

    if ((U8(self + 0x218) != 0 && U8(self + 0x219) != 0) || g010D0170 == 1 || g010E1984 != g00E3447C || g00F0E4A0 == 0x12) {
        reinterpret_cast<This0>(call008AADC0)(self);
        return 1;
    }

    U32(self + 0x28) |= 0x10000000;
    U8(self + 0xE71) = 0;
    if (U8(Block(self) + 0x3BC) != 0) U8(Block(self) + 0x3BC) += 0xFF;
    if (U8(Block(self) + 0x3BC) == 0) U32(Block(self) + 0x3CC) = 0;
    if (U8(self + 0x219) != 0) {
        U8(Block(self) + 0x415) = 0;
        if (U8(Block(self) + 0x416) != 0) U8(Block(self) + 0x415) = 1;
    }

    if (g016180E8 != 1 && static_cast<std::int32_t>(g016180EC) < static_cast<std::int32_t>(g011DDE74)) {
        if (g016180F0 == 0) {
            if (reinterpret_cast<Random>(call00401950)(0, 100) > 90) {
                using Create = std::uint32_t(__thiscall*)(std::uint32_t, std::uint32_t);
                const std::uint32_t source = reinterpret_cast<Create>(call0088F5D0)(g01618020, g00F21A70);
                std::uint32_t delay;
                if (!(U8(Address(&g01618110)) & 1)) {
                    g01618110 |= 1;
                    delay = static_cast<std::uint32_t>(reinterpret_cast<Random>(call00401950)(45, 90)) * 1000u;
                    g0161810C = delay;
                } else {
                    delay = g0161810C;
                }
                using Build = std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
                using Submit = void(__thiscall*)(void*, std::uint32_t);
                const std::uint32_t built = reinterpret_cast<Build>(call00AFE160)(object0168F910, source, Bits(load(G32(g00F317B8))), delay);
                reinterpret_cast<Submit>(call00AFEA00)(object0168F910, built);
                g016180F4 = g011DDE74 + g0161810C;
                g016180F0 = 1;
            }
        } else if (static_cast<std::int32_t>(g016180F4) < static_cast<std::int32_t>(g011DDE74)) {
            if (reinterpret_cast<Random>(call00401950)(0, 100) > 90) g016180F0 = 0;
        }
    }

    if (U8(Block(self) + 0x3DD) != 0) {
        if (static_cast<std::int32_t>(U8(Block(self) + 0x3DC)) - 1 <= 0) {
            U8(Block(self) + 0x3DC) = 0;
            U8(Block(self) + 0x3DD) = 0;
        } else {
            U8(Block(self) + 0x3DC) += 0xFF;
        }
    }

    if (U8(self + 0x118) & 1) {
        const std::uint32_t transform = U32(self + 0x20);
        const __m128 y = _mm_load_ss(&F32(transform + 0x34));
        const __m128 z = _mm_load_ss(&F32(transform + 0x38));
        const __m128 x = _mm_load_ss(&F32(transform + 0x30));
        const __m128 sum = _mm_add_ss(_mm_add_ss(_mm_mul_ss(y, y), _mm_mul_ss(z, z)), _mm_mul_ss(x, x));
        U32(self + 0xB38) = (_mm_cvtss_f32(sum) > G32(g00D819B8)) ? g00D81944 : g00D582A0;
    }
    {
        const float timer = F32(self + 0xEE4);
        if (timer > 0.0f) F32(self + 0xEE4) = timer - G32(g011DDE7C);
    }
    {
        const float timer = F32(self + 0xEE0);
        if (timer > 0.0f) {
            const __m128 step = _mm_mul_ss(_mm_load_ss(&G32(g011DDE7C)), _mm_load_ss(&G32(g00DC9290)));
            _mm_store_ss(&F32(self + 0xEE0), _mm_sub_ss(_mm_set_ss(timer), step));
        }
    }

    reinterpret_cast<This0>(call008AADC0)(self);
    U32(self + 0x29C) |= 0x20;
    const std::uint32_t related = reinterpret_cast<This0>(call009BE5D0)(self);
    {
        const std::uint32_t entity = U32(self + 0xAC0);
        if (entity && (U32(entity + 0x28) & 0x3C0) == 0x80 && U32(entity + 0x1354) == 0 && (U8(entity + 0xF6F) & 0x40)) {
            const std::uint32_t nested = U32(entity + 0xFA0);
            if (nested && U32(U32(nested + 0x21C) + 0x12C) == 2 && !(U8(Address(&g011DDF38)) & 0x3F)) {
                using Notify = void(__cdecl*)(std::uint32_t, std::uint32_t, std::uint32_t);
                reinterpret_cast<Notify>(call00AB3B60)(10, entity, self);
            }
        }
    }
    {
        const std::uint32_t vehicle = (U8(self + 0x26C) & 4) ? U32(self + 0xB40) : 0;
        using Move = void(__thiscall*)(std::uint32_t, std::uint32_t, std::uint32_t);
        reinterpret_cast<Move>(call00922850)(Block(self), U32(self + 0x20) + 0x30, vehicle);
    }
    reinterpret_cast<This0>(call009E6630)(self);

    if (U32(self + 0x3A8) != 0) {
        const std::uint32_t tasks = self + 0x2B0;
        if (reinterpret_cast<This0>(call009A9CF0)(tasks)) {
            const std::uint32_t action = reinterpret_cast<This0>(call009A9CF0)(tasks);
            using Info = std::uint32_t(__cdecl*)(std::uint32_t);
            const std::uint32_t info = reinterpret_cast<Info>(call00924E80)(U32(action + 0x18));
            if (U32(info + 0xC) != 1) {
                // The original leaves this local uninitialized; the callee builds it.
                alignas(16) std::uint32_t event[8] = {};
                using Construct = void(__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
                reinterpret_cast<Construct>(call0091A050)(event, self, U32(self + 0x3A8), 0);
                // 00AA83F0 takes no arguments; the three words pushed before it in the original belong to 00AA80D0.
                const std::uint32_t queue = reinterpret_cast<Cdecl0>(call00AA83F0)();
                using Add = void(__thiscall*)(std::uint32_t, void*, std::uint32_t, std::uint32_t);
                reinterpret_cast<Add>(call00AA80D0)(queue, event, 0, 1);
                using Destroy = void(__thiscall*)(void*);
                reinterpret_cast<Destroy>(call0091A0A0)(event);
            }
        }
        reinterpret_cast<This0>(call009BEED0)(self);
    }

    if (related) {
        const std::uint32_t current = U32(self + 0x38);
        if (current && current == U32(self + 0x7C4)) {
            const std::uint32_t link = U32(self + 0x2DC);
            const std::uint32_t animation = link ? U32(link + 0x25C) : 0;
            if (animation && reinterpret_cast<ThisBool>(call004269B0)(animation) &&
                static_cast<std::uint8_t>(U8(related + 0x26DE) ^ U8(related + 0x26DC)) > 0x7F) {
                const std::uint32_t task = reinterpret_cast<This0>(call0089EA80)(U32(self + 0x224));
                if (!task || reinterpret_cast<This0>(U32(U32(task) + 0xC))(task) != 0x841) {
                    {
                        alignas(16) std::uint32_t first[4] = {}, second[4] = {}; // outputs, never read back
                        const std::uint32_t target = U32(self + 0x2DC);
                        using Prepare = void(__thiscall*)(std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
                        reinterpret_cast<Prepare>(call00976E90)(U32(target + 0x25C), target, U32(target + 0x20), first, second);
                    }
                    const std::uint32_t ratio = Bits(load(G32(g00EBDED4)));
                    const std::uint32_t target = U32(self + 0x2DC);
                    using Play = void(__thiscall*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
                                                   std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
                    reinterpret_cast<Play>(call0097D7C0)(U32(target + 0x25C), self, U32(target + 0x20), 0, 0, 0, 0, 0, 0, ratio);
                }
            }
        }
    }

    {
        const std::uint32_t mode = U32(self + 0xB90);
        bool apply = false;
        std::uint32_t speed = 0x3F800000; // FLD1
        if (mode == 3) {
            apply = true;
            if (g016180E8 != 1 && static_cast<std::int32_t>(g016180EC) < static_cast<std::int32_t>(g011DDE74)) speed = Bits(load(G32(g00DCB2AC)));
            else speed = Bits(load(G32(g00D796E4)));
        } else if (mode != 4 && (mode != 0 || ((U8(self + 0x26C) & 4) && U32(self + 0xB40) != 0))) {
            apply = true;
            if (g016180E8 != 1 && static_cast<std::int32_t>(g016180EC) < static_cast<std::int32_t>(g011DDE74)) speed = Bits(load(G32(g00DCB2AC)));
        }
        if (apply) {
            using Apply = void(__thiscall*)(std::uint32_t, std::uint32_t, std::uint32_t);
            reinterpret_cast<Apply>(call009BFD80)(self, 0, speed);
        }
    }

    if (U32(self + 0xA84) == 1 || U32(self + 0xA84) == 2) {
        reinterpret_cast<This0>(call009BEE70)(self);
        return 1;
    }

    {
        alignas(16) std::uint32_t buffer[8] = {};
        using Velocity = std::uint32_t(__thiscall*)(std::uint32_t, void*);
        const std::uint32_t velocity = reinterpret_cast<Velocity>(U32(U32(self) + 0xEC))(self, buffer);
        const __m128 y = _mm_load_ss(&F32(velocity + 4));
        const __m128 x = _mm_load_ss(&F32(velocity));
        const std::uint32_t member = U32(self + 0x228);
        const __m128 squared = _mm_add_ss(_mm_mul_ss(y, y), _mm_mul_ss(x, x));
        const float length = _mm_cvtss_f32(_mm_sqrt_ss(squared));
        if (G32(g00DC9290) > length) {
            if (U32((member ? member + 0x60 : 0) + 0x3C0) == 0) {
                const std::uint32_t until = g011DDE74 + 0x1F4;
                const std::uint32_t data = reinterpret_cast<This0>(call004389D0)(self);
                U32(data + 0x3C0) = until;
            } else {
                std::uint32_t data = reinterpret_cast<This0>(call004389D0)(self);
                if (g011DDE74 > U32(data + 0x3C0)) {
                    data = reinterpret_cast<This0>(call004389D0)(self);
                    U32(data + 0x3D0) |= 1;
                }
            }
        } else {
            U32((member ? member + 0x60 : 0) + 0x3C0) = 0;
            U32(Block(self) + 0x3D0) &= 0xFFFFFFFE;
        }
    }

    {
        const std::uint32_t tasks = self + 0x2B0;
        if (reinterpret_cast<This0>(call009A9CF0)(tasks)) {
            const std::uint32_t action = reinterpret_cast<This0>(call009A9CF0)(tasks);
            if (U32(action + 0x1C) == 1) {
                const std::uint32_t data = reinterpret_cast<This0>(call004389D0)(self);
                U32(data + 0x3F8) = g011DDE74;
            }
        }
    }

    {
        const std::uint32_t vehicle = U32(self + 0xB40);
        if (vehicle && g016180E8 != 1 && static_cast<std::int32_t>(g016180EC) < static_cast<std::int32_t>(g011DDE74)) {
            U32(vehicle + 0x10C8) = g00D50398;
            if (reinterpret_cast<Random>(call00401950)(0, 100) > 95) U8(U32(self + 0xB40) + 0xF64) |= 0x80;
            const std::uint32_t last = g016180F8;
            if (!last || U32(self + 0xB40) != last) {
                const std::uint32_t next = U32(self + 0xB40);
                const std::uint32_t amount = Bits(load(G32(g00D8F340)));
                g016180F8 = next;
                using Set = void(__thiscall*)(std::uint32_t, std::uint32_t);
                reinterpret_cast<Set>(call008AE670)(U32(self + 0xB40) + 0x1120, amount);
            }
        }
    }

    if (U8(Address(&g01724286)) == 0 || reinterpret_cast<CdeclBool>(call00462F90)()) reinterpret_cast<This0>(call009BE7D0)(self);

    using Emit = void(__cdecl*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    if (U32(self + 0xB0) != 0 && S32(self + 0xB8) > 0) {
        const std::uint32_t entity = U32(self + 0xAC0);
        if (entity && (U32(entity + 0x28) & 0x3C0) == 0x100) {
            const float timer = F32(self + 0xEE8) - G32(g011DDE7C);
            F32(self + 0xEE8) = timer;
            if (timer <= 0.0f) {
                reinterpret_cast<Emit>(call00987730)(2, U32(self + 0x20) + 0x30, self, 0, 0, 0);
                U32(self + 0xEE8) = g00D81958;
            }
        }
    }
    {
        float timer = F32(self + 0xEEC);
        if (timer > 0.0f) {
            timer = timer - G32(g011DDE7C);
            F32(self + 0xEEC) = timer;
            if (timer <= 0.0f) reinterpret_cast<Emit>(call00987730)(0x15, U32(self + 0x20) + 0x30, self, 0, 0, 0);
        }
    }
    {
        const std::int32_t remaining = S32(self + 0xEF4);
        if (remaining > 0) U32(self + 0xEF4) = static_cast<std::uint32_t>(remaining - 1);
    }
    return 1;
}
}

namespace reiv::game::player_adjustment {
using namespace player_raw;

__declspec(safebuffers) std::uint8_t __fastcall Adjust(void* object, void*, std::uint32_t flag, float value) {
    using CdeclBool = std::uint8_t(__cdecl*)();
    using Lookup = std::uint32_t(__thiscall*)(std::uint32_t);
    // ST0 result of 00962B20 (the original loads it from a single, so a double keeps it).
    using Cap = double(__cdecl*)(std::uint32_t);
    using Greater = bool(__cdecl*)(const double&, const float&);
    const std::uint32_t self = Address(object);
    const __m128 k = _mm_load_ss(&G32(g00DCEA38));
    float step;
    _mm_store_ss(&step, _mm_mul_ss(_mm_mul_ss(_mm_load_ss(&G32(g011DDE7C)), _mm_load_ss(&value)), k));

    if (static_cast<std::uint8_t>(flag) != 0) {
        if (reinterpret_cast<CdeclBool>(call00462F90)()) return 1;
        const std::uint32_t member = U32(self + 0x228);
        if (U8(member + 0x546) != 0) return 1;
        if (U8((member ? member + 0x60 : 0) + 0x3D0) & 2) return 1;
        if (!(value != G32(g00DECD60))) return 1;
        if (U8(Address(&g01618104)) != 0) return 1;
        std::uint32_t data = reinterpret_cast<Lookup>(call004389D0)(self);
        if (!(F32(data + 0x3B4) > G32(g00D819B4))) return 0;
        data = reinterpret_cast<Lookup>(call004389D0)(self);
        const float reduced = F32(data + 0x3B4) - step;
        // Bit copies, not a float ternary: MAXSS would turn a denormal into zero under DAZ.
        const std::uint32_t result = G32(g00D819B4) > reduced ? g00D819B4 : Bits(reduced);
        data = reinterpret_cast<Lookup>(call004389D0)(self);
        U32(data + 0x3B4) = result;
        return 1;
    }

    const std::uint32_t captured = Block(self); // latched before the callee
    const double cap = reinterpret_cast<Cap>(call00962B20)(7);
    if (reinterpret_cast<Greater>(helperF0000002)(cap, F32(captured + 0x3B4))) {
        const std::uint32_t data = Block(self);
        const __m128 gain = _mm_mul_ss(_mm_mul_ss(_mm_load_ss(&G32(g011DDE7C)), _mm_load_ss(&value)), _mm_load_ss(&G32(g00D5A154)));
        _mm_store_ss(&F32(data + 0x3B4), _mm_add_ss(gain, _mm_load_ss(&F32(data + 0x3B4))));
    }
    return 0;
}
}

namespace reiv::game::player_input {
using namespace player_raw;

__declspec(safebuffers) void __fastcall Select(void* object, void*) {
    using Cdecl0 = std::uint32_t(__cdecl*)();
    using CdeclBool = std::uint8_t(__cdecl*)();
    using Cdecl1 = std::uint32_t(__cdecl*)(std::uint32_t);
    using CdeclBool1 = std::uint8_t(__cdecl*)(std::uint32_t);
    using This0 = std::uint32_t(__thiscall*)(std::uint32_t);
    using ThisBool = std::uint8_t(__thiscall*)(std::uint32_t);
    using ThisBool1 = std::uint8_t(__thiscall*)(std::uint32_t, std::uint32_t);
    using Request = void(__thiscall*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    using Emit = void(__cdecl*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    const std::uint32_t self = Address(object);
    const ThisBool pressed = reinterpret_cast<ThisBool>(call00426780);
    const std::uint32_t input = reinterpret_cast<This0>(call009BE5D0)(self);
    // A button is active when its two bytes differ in the top bit.
    const auto changed = [input](std::uint32_t current, std::uint32_t previous) {
        return static_cast<std::uint8_t>(U8(input + current) ^ U8(input + previous)) > 0x7F;
    };

    if (!(U8(self + 0x2A0) & 0x10) && !(U32(self + 0x264) & 0x80000000)) {
        // Task request (00 9AA330 arguments), filled by the branch that selects one.
        std::uint32_t first = 0, second = 0, third = 0, fourth = 0, wanted = 0;
        if (!input) goto queries;
        {
            const std::uint32_t tick = g011DDF38;
            if (U32(Block(self) + 0x3C4) == tick) goto queries;
            U32(Block(self) + 0x3C4) = tick;
        }
        if (U32(self + 0xB40) != 0 && (U8(self + 0x26C) & 4)) {
            if (reinterpret_cast<Cdecl0>(call008FF470)()) goto queries;
            const std::uint8_t enabled = U8(input + 0x328D);
            const bool forward = enabled && pressed(input + 0x2D98);
            const bool backward = enabled && pressed(input + 0x2DA8);
            bool primary = forward;
            if (!primary && U8(input + 0x328C) != 0) {
                const std::uint32_t vehicle = U32(self + 0xB40);
                bool ready = false;
                if (!reinterpret_cast<ThisBool>(call009BE4A0)(vehicle) && U32(vehicle + 0x1354) != 2) {
                    using Allowed = std::uint8_t(__thiscall*)(std::uint32_t, std::uint32_t);
                    ready = reinterpret_cast<Allowed>(call009C5D60)(vehicle, self) != 0;
                }
                if (ready) primary = reinterpret_cast<ThisBool>(call00785EB0)(input + 0x2938) && !(U8(U32(self + 0xB40) + 0xF71) & 1);
                else primary = pressed(input + 0x2938) != 0;
            }
            // Jump tables 009BEE54 (primary: modes 2..5) and 009BEE44 (backward: modes 20..23).
            std::uint32_t base;
            if (primary) base = 2;
            else if (backward) base = 20;
            else goto weapons;
            const std::uint32_t state = reinterpret_cast<This0>(call0089E300)(self) - 0xB;
            if (state > 3) goto queries;
            first = base + state; second = 4; third = 0; fourth = self;
            goto request;
        weapons:
            if (pressed(input + 0x2CF8) && S32(self + 0x304) > 0) wanted = 2;
            else if (pressed(input + 0x2D18) && S32(self + 0x31C) > 0) wanted = 4;
            else if (pressed(input + 0x2D58) && S32(self + 0x34C) > 0) wanted = 8;
            else {
                if (U32(U32(self + 0xB40) + 0x1350) != 1) goto queries;
                if (!pressed(input + 0x2D08)) goto queries;
                const std::uint32_t slot = U32(self + 0x310);
                if (!reinterpret_cast<Cdecl1>(call00924E80)(slot)) goto queries;
                if (!reinterpret_cast<ThisBool1>(call009252D0)(reinterpret_cast<Cdecl1>(call00924E80)(slot), self)) goto queries;
                if (slot != 0x16 && slot != 0x1A) goto queries;
                wanted = 3;
            }
            if (wanted == U32(self + 0x2C8)) goto queries;
            first = 0; second = wanted; third = 0; fourth = 0;
            goto request;
        }

        if (U8(input + 0x328C) != 0 && changed(0x280E, 0x280C)) {
            if (changed(0x271E, 0x271C) && S32(self + 0x34C) > 0) wanted = 8;
            else if (changed(0x272E, 0x272C) && S32(self + 0x304) > 0) wanted = 2;
            else if (changed(0x27EE, 0x27EC) && (S32(self + 0x328) > 0 || S32(self + 0x31C) > 0)) {
                reinterpret_cast<Cdecl1>(call004255A0)(0x40);
                if (!pressed(input + 0x27E8)) goto queries;
                wanted = 4;
                if (S32(self + 0x328) > 0) {
                    if (U32(self + 0x2C8) != 5) { wanted = 5; goto chosen; }
                    if (U32(self + 0x31C) == 0) wanted = 5;
                }
            } else {
                if (!changed(0x27FE, 0x27FC) || S32(self + 0x310) <= 0) goto queries;
                wanted = 3;
            }
        } else {
            if (reinterpret_cast<CdeclBool1>(call009B3B00)(1)) goto queries;
            if (reinterpret_cast<CdeclBool>(call009ADB90)()) goto queries;
            if (pressed(input + 0x2718)) { first = 1; second = 0; third = 1; fourth = 0; goto request; }
            if (pressed(input + 0x2728)) { first = 6; second = 0; third = 1; fourth = 0; goto request; }
            if (pressed(input + 0x2CD8)) wanted = 0;
            else if (pressed(input + 0x2CE8) && S32(self + 0x2F8) > 0) wanted = 1;
            else if (pressed(input + 0x2CF8) && S32(self + 0x304) > 0) wanted = 2;
            else if (pressed(input + 0x2D08) && S32(self + 0x310) > 0) wanted = 3;
            else if (pressed(input + 0x2D18) && S32(self + 0x31C) > 0) wanted = 4;
            else if (pressed(input + 0x2D28) && S32(self + 0x328) > 0) wanted = 5;
            else if (pressed(input + 0x2D38) && S32(self + 0x334) > 0) wanted = 6;
            else if (pressed(input + 0x2D48) && S32(self + 0x340) > 0) wanted = 7;
            else if (pressed(input + 0x2D58) && S32(self + 0x34C) > 0) wanted = 8;
            else if (pressed(input + 0x2D68) && S32(self + 0x358) > 0) wanted = 9;
            else goto queries;
        }
        if (wanted == U32(self + 0x2C8)) goto queries;
    chosen:
        first = 0; second = wanted; third = 1; fourth = 0;
    request:
        reinterpret_cast<Request>(call009AA330)(self + 0x2B0, first, second, third, fourth);
    queries:
        if (reinterpret_cast<CdeclBool>(call00462F90)()) {
            const std::uint32_t tasks = self + 0x2B0;
            if (!reinterpret_cast<This0>(call009A9CF0)(tasks) && !(U8(self + 0x26C) & 4)) {
                const std::uint32_t animations = U32(self + 0x224) + 0x2E0;
                using Playing = std::uint8_t(__thiscall*)(std::uint32_t, std::uint32_t, std::uint32_t);
                if (!reinterpret_cast<Playing>(call00426910)(animations, 8, 0) &&
                    !reinterpret_cast<Playing>(call00426910)(animations, 0x13F, 0)) {
                    using Find = std::uint32_t(__thiscall*)(std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t);
                    if (reinterpret_cast<Find>(call009AC110)(tasks, self, -1, 0)) {
                        const std::uint32_t entry = U32(tasks + (U32(tasks + 0x18) + 5) * 12);
                        reinterpret_cast<Emit>(call00987730)(3, U32(self + 0x20) + 0x30, self, 0, entry, 0);
                    }
                }
            }
        }
    }

    if (static_cast<std::int32_t>(g010F8044) >= 2) {
        bool notify = false;
        if (U8(input + 0x328D) == 0) {
            notify = changed(0x27FE, 0x27FC) && !changed(0x27FF, 0x27FC) &&
                     ((U32(self + 0xB40) != 0 && (U8(self + 0x26C) & 4)) || !changed(0x280E, 0x280C));
        } else {
            notify = changed(0x321E, 0x321C) && !changed(0x321F, 0x321C);
        }
        if (notify) reinterpret_cast<Cdecl1>(call0099C5E0)(self);
    }
}
}
