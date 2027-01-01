#pragma once
#include <cstdint>

// GTA IV PC 1.0.7.0, x86. Reference from docs/MemoryMap/classes.csv.
// RTTI type: CPed
// Own slot bodies have scoped reconstruction evidence; layout and inheritance remain unverified.
// Runtime VA = module base + RVA; these addresses are not instances.

namespace reiv::game {
// External callees and globals of the CPed vtable slots below. Every binding is
// explicit; none of these dependencies is reconstructed here. Callbacks take the
// context first, then ECX (when the callee is thiscall), then the stack arguments.
struct PedSlotDependencies {
    void* context;
    // Globals, addressed by their original VA (base 0x400000).
    const void* const* table015F73B0; // indexed by the signed word at object+0x2E
    const std::uint32_t* g0165D2E4;
    std::uint32_t* g01639450;
    const std::uint32_t* g01666884;
    const std::uint32_t* g01666880;
    const std::uint32_t* g00F36DFC;
    const float* g00D5A154;
    const std::uint8_t* g010C7CD0;
    const std::uint32_t* g010D0170;
    const std::uint32_t* g010E1984;
    const std::uint32_t* g00E3447C;
    const std::uint32_t* g00F0E4A0;
    const float* g00DECD60;
    const std::uint32_t* g016B775C;
    const std::uint32_t* g01706E98;
    const float* g00D529C4;
    // Callees.
    void (*call00A4AF20)(void*, void* object);
    void* (*call009E7080)(void*, void* object);
    std::uint32_t (*call008AAC50)(void*, void* object);
    std::uint32_t (*call00A476B0)(void*, void* object);
    const void* (*call009E6AF0)(void*, void* object);
    const void* (*call009E6B00)(void*, void* object);
    std::uint32_t (*call008A33F0)(void*, void* object, std::uint32_t, std::uint32_t);
    std::uint8_t (*call009E7CF0)(void*, void* object);
    void (*call009E3110)(void*, void* object, void* block, void* drawable);
    void (*call008DB8B0)(void*, void* object, void* block, void* drawable);
    std::uint32_t (*call009E6A80)(void*, void* object);
    void (*call00AA7D70)(void*, void* target);
    void (*call00AA7E00)(void*, void* target, std::uint32_t);
    std::uint32_t (*call00AA7DA0)(void*, void* target);
    std::uint32_t (*call0089D8F0)(void*, void* object, std::uint32_t);
    void (*call008A4730)(void*, void* object, std::uint32_t);
    void (*call00A4A320)(void*, void* object, std::uint32_t);
    void (*call00686AD0)(void*, void* target, std::uint32_t, std::uint32_t);
    std::uint32_t (*call008A6910)(void*, void* object, std::uint32_t, std::uint32_t, std::uint32_t);
    std::uint32_t (*call00A486E0)(void*, void* object);
    std::uint32_t (*call008A08A0)(void*, void* object);
    void* (*call00A4C560)(void*, void* pool, std::uint32_t handle);
    std::uint32_t (*call00A40220)(void*, void* target, void* object, std::int32_t);
    std::uint32_t (*call00A41600)(void*, void* target, void* object);
    std::uint32_t (*call007D6880)(void*, void* object, void* output, const void* offset);
    std::uint32_t (*call009E8390)(void*, void* object, void* output);
    float (*call009E8490)(void*, void* object, void* output);
    void (*call0098AA80)(void*, std::uint32_t value, std::uint32_t* result);
    void (*call0089E0E0)(void*, void* target, void* object);
    void (*call009E6580)(void*, void* target, void* field);
    void (*call005171A0)(void*, void* target, const void* matrix);
    void (*call0069C760)(void*, void* target, std::uint32_t);
    void (*call005D35A0)(void*, void* target, const void* matrix);
    void (*call0069AE50)(void*, void* target, std::uint32_t);
    void (*call00699F90)(void*, void* target, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call0069A240)(void*, void* target, std::uint32_t, std::uint32_t);
    void (*call009E7140)(void*, void* object, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra);
    void (*call00A48A40)(void*, void* object, std::uint32_t, std::uint32_t);
    void (*call0089C2C0)(void*, void* object, std::uint32_t);
    void (*call00A48770)(void*, void* object, std::uint32_t);
    std::uint8_t (*call0089C890)(void*, void* object);
    std::uint32_t (*call00A4B8D0)(void*, std::uint32_t, std::uint32_t);
    const void* (*call004D9100)(void*, void* object, std::uint32_t);
    std::uint8_t (*call00444370)(void*);
    void (*call00A66860)(void*, void* target, void* object);
    std::uint8_t (*call009C3090)(void*, void* target);
    std::uint8_t (*call009C2680)(void*, void* target);
    void (*call00952250)(void*, void* target);
    std::uint32_t (*call009DFF40)(void*, void* object);
    void (*call009E8280)(void*, void* object, void* output);
    void (*call009E6A10)(void*, void* object, void* argument);
    void (*call0053BDA0)(void*, void* target, void* field);
    void (*call009EBE30)(void*, void* target, void* argument);
    void* (*call0059A640)(void*, void* target, std::uint32_t);
    void (*call00CBA1F0)(void*, void* target, void* field);
    std::uint32_t (*call009EA680)(void*, void* object);
    void (*call00C79660)(void*, void* pool, void* item);
    std::uint8_t (*call0089BA00)(void*, void* matrix, float);
    void (*call0089E6B0)(void*, void* matrix);
    std::uint32_t (*call009EAF60)(void*, void* object, void* matrix, std::uint32_t, std::uint32_t);
    void (*call00A47AE0)(void*, void* object, std::uint32_t);
    // Small slots and slot 34. Addresses returned or read by the bodies.
    const std::uint32_t* g012308B0;
    const void* address00F21F10;
    const void* address00F21F20;
    void* const* g018A82AC;
    void* const* g018A839C;
    const std::uint32_t* g018A8C60; // four consecutive dwords
    const float* g011DDE7C;
    const float* g011DDE8C;
    std::uint32_t (*call008AAA80)(void*, void* object, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call008AC1E0)(void*, void* object);
    void (*call00448300)(void*, void* pool, void* object);
    void (*call00A47930)(void*, void* object, float);
    void (*call00A47950)(void*, void* object, float, std::uint32_t);
    void (*call00A47970)(void*, void* object, float);
    std::uint32_t (*call0089E5A0)(void*, void* object, float);
    void* (*call00439CB0)(void*, void* pool);
    std::uint32_t (*call00496EB0)(void*, void* target, void* object, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call0049F330)(void*, void* target, std::uint32_t);
    void (*call009C31D0)(void*, void* target);
    std::uint8_t (*call007955D0)(void*);
    void (*call009EFB80)(void*, void* target, void* object, float);
    // Slots 3, 5, 26 and 29. Sine and cosine are the CRT double functions.
    double (*cos00D112E3)(void*, double);
    double (*sin00D1112B)(void*, double);
    void (*call00506C80)(void*, float* matrix, const float* vector, const void* other);
    void (*call006A3960)(void*, void* target, std::uint32_t index, std::uint32_t argument);
    void (*call00818110)(void*, std::int32_t x, std::int32_t y, std::int32_t priority, void* object);
    void* (*call0096D520)(void*, void* pool);
    const std::uint8_t* g016B7758; // address of the pool pointer of the single-link nodes
    std::uint8_t* address011A7160; // 16x16 records of five list heads
    std::uint8_t* address011A8568; // 120x120 records of three list heads
    std::uint8_t* address011D2870; // 30x30 list heads
    const std::uint32_t* g011DDF38;
    const float* g011DC4E0; // three consecutive floats
    void (*call00446970)(void*, void* object);
    void (*call00AAF6F0)(void*, void* target);
    void (*call00A5CF70)(void*, void* target);
    void (*call00C28820)(void*, void* target);
    void (*call009E6630)(void*, void* object);
    void (*call0089EAB0)(void*, void* target, void* object);
    void (*call009C4590)(void*, void* target);
    void (*call00A49290)(void*, void* object);
    void (*call00CFAEE0)(void*, void* object);
    void (*call0089CE20)(void*, void* object);
    void (*call009C4940)(void*, void* target);
    void (*call0089FFB0)(void*, void* object);
    void (*call009AC500)(void*, void* target, void* object);
    void (*call0089D3A0)(void*, void* object, std::uint32_t);
    std::uint32_t (*call00426850)(void*, void* target, std::uint32_t);
    void (*call0089D6C0)(void*, void* object);
    void (*call0089FE30)(void*, void* object);
    void (*call008A0720)(void*, void* object);
    void (*call008A74E0)(void*, void* object);
    void (*call008A02D0)(void*, void* object);
    void (*call008AACD0)(void*, void* object);
    void (*call00972470)(void*, void* target, void* object);
    void (*call00D0D21A)(void*);
    void (*call009F70A0)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call0083B900)(void*, std::uint32_t);
    void (*call008A2F00)(void*, void* object);
    std::uint8_t (*call008A5700)(void*, void* object);
    std::uint8_t (*call009E6BD0)(void*, void* object, std::uint32_t);
    void (*call008AA480)(void*, void* object, std::uint32_t);
    void (*call008A2CF0)(void*, void* object);
    // Slots 4, 35, 39 and 42.
    void (*call009E6D80)(void*, void* object);
    void (*call009E0090)(void*, void* object, std::int32_t* innerMinimum, std::int32_t* outerMinimum,
                         std::int32_t* innerMaximum, std::int32_t* outerMaximum);
    const std::uint8_t* g01135BCC;
    const std::uint32_t* g015349DC;
    void* (*call00426AB0)(void*, void* object);
    void* (*call007BDD80)(void*, std::uint32_t size, std::uint32_t argument);
    std::uint32_t (*call004479A0)(void*, void* object);
    std::uint32_t (*call00447A20)(void*, void* object);
    std::uint8_t (*call009E2390)(void*, void* member);
    // The stack arguments, first argument first: 10, 5, 14 and 10 dwords.
    void* (*call007C2B00)(void*, void* created, const std::uint32_t* arguments);
    void* (*call007C30E0)(void*, void* created, const std::uint32_t* arguments);
    void* (*call007C2BF0)(void*, void* created, const std::uint32_t* arguments);
    void* (*call007C2D50)(void*, void* created, const std::uint32_t* arguments);
    void (*call00404E90)(void*, void* target);
    const float* g00D79274;
    const float* g00DCC5F8;
    const void* (*call00447A60)(void*, void* object, std::uint32_t index);
    const std::uint8_t* g01706658; // address of a pool pointer
    const std::uint8_t* g01706660; // address of a pool pointer
    const float* g00D50398;
    const float* g00D85E58;
    void* (*call00C70E60)(void*, void* target, std::uint32_t);
    void (*call00686A20)(void*, void* target, std::uint32_t, std::uint32_t);
    void (*call0089C350)(void*, void* object, void* target);
    void* (*call004011D0)(void*, std::uint32_t size);
    void* (*call006AC130)(void*, void* memory);
    void* (*call0069AD80)(void*, void* memory, std::uint32_t);
    void (*call006AC410)(void*, void* target, std::uint32_t, const float* vector);
    void (*call0069ADF0)(void*, void* target, void* argument);
    void* (*call00C72280)(void*, void* target, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call0089C370)(void*, void* object, void* target);
    std::uint32_t (*call00C6E8E0)(void*, void* target, void* field, std::uint32_t, std::uint32_t, void* object, std::uint32_t);
    // Slots 27, 31 and 70.
    const float* g0108A350;
    const float* g0108A354;
    const float* g0108A358;
    const std::uint32_t* g00EBE060; // sign-clearing mask
    const float* g00EBDED0;
    const float* g00EBDEE4;
    const float* g00EBDFF0;
    const float* g00EBDFFC;
    std::uint8_t* address0110A890;
    void (*call009C4DF0)(void*, void* target, std::uint32_t);
    void (*call00923A20)(void*);
    void (*call00924D90)(void*, const float* vector);
    void (*call0089C390)(void*, void* object, std::uint32_t, std::uint32_t);
    void (*call009E1F70)(void*, void* object);
    void (*call00A47660)(void*, void* object);
    void (*call009E1190)(void*, void* object);
    void (*call00688F70)(void*, void* target, std::uint32_t);
    void (*call006A4470)(void*, void* target, std::uint32_t index, float value, std::uint32_t argument);
    void (*call007C8C00)(void*, void* manager, void* object);
    void (*call00A4A890)(void*, void* object);
    void (*call008AB200)(void*, void* object);
    std::uint8_t (*call00462F90)(void*);
    void (*call009EA460)(void*, void* object);
    double (*atan200D123AC)(void*, double y, double x);
    float (*call00A4E400)(void*, float angle);
    void (*call005BE050)(void*, float* matrix, const void* quaternion);
    void (*call00513430)(void*, float* matrix, const float* other);
    void (*call00A47750)(void*, void* object, const float* vector);
    // Slot 65. The five 0x005D3xxx buffer helpers work on a caller local of 0xCC4 bytes.
    const std::uint32_t* g012308BC;
    const void* const* g00F40494;
    const void* const* g00F4049C;
    const void* const* g00F404A0;
    const void* const* g00F404A4;
    const float* g00D6982C;
    const float* g00D694DC;
    const std::uint32_t* g00EBE02C; // raw bits of a float
    const void* address00D694E4; // strings of the module, passed by address
    const void* address00D694F0;
    const void* address00D694FC;
    const void* address00D69504;
    void (*call0089BF80)(void*, void* member, void* object);
    void* (*call0089EA80)(void*, void* target);
    std::uint32_t (*call005B1C30)(void*, const void* text, std::uint32_t seed);
    void (*call008A7890)(void*, void* object);
    void (*call008A28B0)(void*, void* object);
    std::uint8_t (*call009C2960)(void*, void* target, float step);
    std::uint8_t (*call00497360)(void*, void* target);
    std::uint8_t (*query0089D3A0)(void*, void* object, std::uint32_t argument);
    const void* (*call00A4B940)(void*, void* object, std::uint32_t);
    void (*call005D3060)(void*, void* buffer);
    void (*call005D3260)(void*, void* buffer, const void* name, const void* text);
    void (*call005D34D0)(void*, void* buffer, const void* name, float x, float y, float z);
    void* (*call009E86F0)(void*, void* object);
    void (*call005D32F0)(void*, void* buffer, const void* name, float value);
    void (*call005D36C0)(void*, void* target, const void* name, void* buffer);
    void (*call005D3090)(void*, void* buffer);
    void (*call005D3390)(void*, void* buffer, const void* name, std::uint32_t value);
    void (*call00C72BD0)(void*, void* field, float step);
    void (*call008A23C0)(void*, void* object);
    void (*call008A2980)(void*, void* object, float step, std::uint32_t lastFrame);
    void (*call0089D270)(void*, void* object, float step);
    void (*call005D3740)(void*, void* target, std::uint32_t value);
    std::uint8_t (*call004967C0)(void*, const void* vector);
    // Slots 51 and 58.
    const std::uint8_t* g015BFF22;
    const std::uint8_t* g00F22034;
    const std::uint8_t* g00F36DF8;
    const std::uint8_t* g0122F8BD;
    const float* g0122F888;
    const float* g0122E204;
    const float* g0122E200;
    const float* g00DAFA18;
    const float* g00EBE0D8;
    const float* g00EBE344;
    const float* g00EBE4C0;
    const float* g00DCE034;
    const float* g00EBDFA4;
    const float* g00F22024;
    const float* g00F22028;
    const float* g00F2202C;
    const float* g00F22030;
    const std::uint32_t* g00F22284;
    // Module statics of slot 51: 0x01230160..0x012301A7 (four lazily built vectors,
    // their guard bits at +0x40 and a minimum at +0x44).
    std::uint32_t* address01230160;
    const float* g00EBDED4;
    const float* g00EBE35C;
    const float* g00EBE00C;
    const std::uint32_t* g00F21EDC;
    const std::uint32_t* g0122F8C4;
    const float* g00DCEA38;
    const float* g00DCB2A4;
    const float* g00DCC5FC;
    const float* g00D57060;
    const float* g00F21EE0;
    const float* g00F21ED4;
    const float* g00D69824;
    const float* g00F21ECC;
    const float* g00F21ED0;
    const float* g00EBE65C;
    const float* g00F21D2C;
    const void* address00425360; // element constructor given to 0x00401020
    void (*call009E14A0)(void*, void* object);
    void (*call009DFED0)(void*, void* object);
    void (*call00A4BCF0)(void*, void* target, void* object);
    void (*call00959A20)(void*, void* member);
    void (*call008A4D00)(void*, void* object, float* matrix, std::uint32_t id);
    // The floats of this call travel as their raw bits.
    void (*call008C60E0)(void*, std::uint32_t, std::uint32_t, std::uint32_t, const float* first, const float* second,
                         const float* third, const float* fourth, std::uint32_t value, std::uint32_t, std::uint32_t,
                         std::uint32_t width, std::uint32_t height, std::uint32_t depth, std::uint32_t, std::uint32_t,
                         std::uint32_t);
    void (*call0089E930)(void*, void* object, const float* position, std::uint32_t, std::uint32_t);
    void (*call008A09E0)(void*, void* object);
    void (*call00401020)(void*, void* buffer, std::uint32_t size, std::uint32_t count, const void* constructor);
    std::uint8_t (*call008A13B0)(void*, const float* position, float* minimum, float* maximum, float radius, float step,
                                 float length, float* normal, std::uint32_t* result);
    const float* (*call0069A800)(void*);
    void (*call00A47C30)(void*, void* object, float* vector);
    void (*call00534930)(void*, void* segment, const float* first, const float* second);
    std::int32_t (*call006A6FC0)(void*, void* world, const void* segment, void* entries, std::uint32_t, std::uint32_t,
                                 std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    std::int32_t (*call006A71C0)(void*, void* world, const float* first, const float* second, float, void* entries,
                                 std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
                                 std::uint32_t);
    void* (*call00A72220)(void*, std::uint32_t handle);
    std::uint8_t (*call004E0460)(void*, void* target);
    void* (*call00426800)(void*, void* target);
    void (*call00AAE360)(void*, void* member, std::uint32_t, void* target, std::uint32_t);
    void (*call009E6550)(void*, void* target, void* field);
};

// External callees and globals of the non-virtual CPed methods. Callbacks take the
// context first, then ECX (when the callee is thiscall), then the stack arguments.
struct PedMethodDependencies {
    void* context;
    // Globals, addressed by their original VA (base 0x400000).
    const std::uint32_t* g011DDE74;
    const float* g00DCEA38;
    const float* g00D8F340;
    const float* g00EBE034;
    const std::uint32_t* g017237B0; // TLS slot index
    const std::uint32_t* g01666880;
    std::uint8_t* address01662178;  // table with stride 0x5C
    // Callees.
    void (*call00686AD0)(void*, void* object, std::uint32_t, std::uint32_t);
    std::uint8_t (*call009C5D60)(void*, void* vehicle, void* ped);
    void (*call009E6580)(void*, void* object, void* slot);
    void (*call008A6910)(void*, void* ped, std::uint32_t, std::uint32_t, std::uint32_t);
    std::int32_t (*call0089E250)(void*, void* ped);
    std::int32_t (*call009E3000)(void*, void* ped, std::uint32_t);
    void (*call00C68930)(void*, void* object, void* ped);
    void (*call0089BD00)(void*, void* object, void* slot);
    void (*call009C5B00)(void*, void* vehicle, std::uint32_t);
    void (*call009C5760)(void*, void* vehicle, void* ped);
    void (*call009E3980)(void*, void* ped, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call009E30A0)(void*, void* ped, std::uint32_t, std::uint32_t);
    void (*call009E3540)(void*, void* ped, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call008A57E0)(void*, void* ped, std::uint32_t, std::uint32_t);
    std::uint8_t (*call008A5700)(void*, void* ped);
    std::uint32_t (*call00A476B0)(void*, void* ped);
    void (*call00ABCFD0)(void*, void* object, void* ped, std::uint32_t);
    std::uint8_t (*call00426910)(void*, void* object, std::uint32_t, std::uint32_t);
    std::uint8_t (*call009C3090)(void*, void* object);
    void (*call005171A0)(void*, void* object, std::uint32_t);
    void (*call006A3960)(void*, void* object, std::uint32_t, std::uint32_t);
    void* (*call008788D0)(void*, std::uint32_t);
    std::uint8_t (*call00A66C40)(void*, void* entry, void* ped);
};

// Dependencies of the non-virtual CPed routines (second group).
struct PedRoutineDependencies {
    void* context;
    // Globals, addressed by their original VA (base 0x400000).
    const float* g00DCB2AC;
    const float* g00D50398;
    const float* g00DCD0EC;
    const float* g00DCB2A8;
    const float* g016394E4;
    const std::uint32_t* g0108A340; // four raw dwords
    const std::uint32_t* g00F36DB0; // four raw dwords
    const void* table015F73B0;      // pointers indexed by the signed word at +0x2E
    const float* g00EBE008;
    const std::uint8_t* g00F27A40;
    const std::uint8_t* const* g018A82AC; // address of a pool pointer
    const float* g00E998B0;
    const std::uint32_t* g011DDE84;
    const void* address00E93B80;
    const void* address00E93B8C;
    // Callees.
    std::uint32_t (*call00A58E00)(void*, void* member);
    void (*call00A58E60)(void*, void* member, void** list);
    void (*call008A0540)(void*, void* ped, void* entry, float length, std::uint32_t index);
    void* (*call009E86F0)(void*, void* ped);
    void (*call00A47C30)(void*, void* ped, const float* vector);
    std::uint8_t (*call0089E1F0)(void*, void* ped);
    std::int32_t (*call0089E250)(void*, void* ped);
    std::int32_t (*call009E3000)(void*, void* ped, std::uint32_t);
    std::uint32_t (*call009E3020)(void*, void* ped, std::uint32_t);
    void (*call008A57E0)(void*, void* ped, std::uint32_t, std::uint32_t);
    void (*call008AB9C0)(void*, void* ped, float* first, float* second);
    std::uint32_t (*call008A5780)(void*, void* ped, std::uint32_t);
    std::uint8_t (*call009E30F0)(void*, void* ped);
    void (*call009E3540)(void*, void* ped, std::uint32_t, std::uint32_t index, std::uint32_t, std::uint32_t, const float* first, const float* second);
    std::uint8_t (*call008A5700)(void*, void* ped);
    std::uint32_t (*call00A4B8D0)(void*, std::uint32_t, std::uint32_t);
    const void* (*call0089E980)(void*, void* ped, std::uint32_t);
    void (*call0089D1B0)(void*, void* ped, std::uint32_t);
    void (*call0089F9C0)(void*, void* ped);
    std::uint32_t (*call00A28660)(void*, float);
    std::uint32_t (*call00426850)(void*, void* list, std::uint32_t);
    void (*call00987730)(void*, std::uint32_t, void* position, void* ped, std::uint32_t, std::uint32_t, float);
    void* (*call009EBFF0)(void*, void* object, std::uint32_t, std::uint32_t);
    std::uint8_t (*call00426910)(void*, void* object, std::uint32_t, std::uint32_t);
    std::uint8_t (*call0089C780)(void*, void* ped);
    void (*call00A4DBC0)(void*, void* object, float);
    std::uint8_t (*call00444410)(void*, void* ped);
    std::uint8_t (*call00445FD0)(void*);
    std::uint8_t (*call0080E600)(void*, std::uint32_t);
    std::uint32_t (*call00812700)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, const void*);
    void (*call00810DC0)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*call0080E720)(void*, std::uint32_t, std::uint32_t, float);
    void (*call007E6DF0)(void*, const void* text, void* wide);
    void (*call00811200)(void*, std::uint32_t, std::uint32_t, void* wide);
    void (*call0080E620)(void*, std::uint32_t, std::uint32_t);
};

// Reconstructed virtual slots of CPed (vtable 0x00D69844): those CPlayerPed
// (0x00D819C4) inherits unchanged and, listed last, some that it overrides. Operations on an existing object: no layout,
// inheritance or ownership is reconstructed, and no native ABI is provided.
// Names describe offsets and callees, not gameplay meaning. The class that
// originally declared each slot is not recovered.
class CPed {
public:
    CPed() = delete;
    // Only AL is defined for the boolean results.
    static std::uint8_t ReturnFalseSlot9(); // 0x005FDCD0, slots 9, 10, 11, 36
    static void SetFlag24Bit5AndForward(void* object, std::uint32_t argument); // 0x0089E4B0, slot 12
    static void ForwardToObjects7C0(void* object, std::uint32_t argument); // 0x0089C560, slot 19
    static float GetHeightWithOffsetFC(void* object, const PedSlotDependencies& deps); // 0x009E0490, slot 22
    static const void* GetMatrixRow20(void* object, const PedSlotDependencies& deps); // 0x009E0660, slot 24
    static const void* GetMatrixRow10(void* object, const PedSlotDependencies& deps); // 0x009E0690, slot 25
    static std::uint8_t ReturnTrueSlot28(); // 0x00707920, slot 28
    static std::uint8_t ReturnFalseSlot30(); // 0x00447970, slot 30
    static void EmptySlot37(); // 0x00550FF0, slot 37
    static std::uint32_t GetField7C4(const void* object); // 0x00447C10, slot 40
    static std::uint32_t GetField7BC(const void* object); // 0x00447C00, slot 41
    static void EmptySlot49(); // 0x00549100, slots 49, 50
    static std::uint32_t GetField21C(const void* object); // 0x00447B90, slots 52, 53
    static std::uint32_t DispatchByByte6C(void* object, const PedSlotDependencies& deps); // 0x008AC520, slot 55
    static std::uint32_t GetInvertedBit3Field118(const void* object); // 0x00447B20, slot 56
    static void SetVectorSlot2(void* object, const void* input, std::uint8_t skipNotify, std::uint32_t argument); // 0x00A48E40, slot 2
    static void* GetVectorSlot59(void* object, void* output, const PedSlotDependencies& deps); // 0x00A477F0, slot 59
    static std::uint32_t ReturnOneSlot66(); // 0x00447B40, slot 66
    static void CopyBlock200(void* object, const void* input); // 0x00447B50, slot 67
    static void SyncFlagsFromObjectB40(void* object, const PedSlotDependencies& deps); // 0x0089DCE0, slot 71
    static std::uint32_t ForwardSlot13(void* object, const PedSlotDependencies& deps); // 0x00447BA0
    static std::uint8_t RunDrawableCallsSlot16(void* object, const PedSlotDependencies& deps); // 0x0089C520
    static std::uint32_t ForwardSlot17(void* object, const PedSlotDependencies& deps); // 0x0089C5A0
    static std::uint32_t RefreshObject224Slot32(void* object, const PedSlotDependencies& deps); // 0x0089D360
    static std::uint32_t ForwardSlot38(void* object, const PedSlotDependencies& deps); // 0x008A3EC0
    static void ResetAndForwardSlot69(void* object, std::uint32_t argument, const PedSlotDependencies& deps); // 0x008A9070
    static std::uint32_t DispatchRelatedSlot44(void* object, const PedSlotDependencies& deps); // 0x008AAC30
    static std::uint32_t ForwardSlot72(void* object, const PedSlotDependencies& deps); // 0x009BE780
    static std::uint32_t LookupIndex48Slot7(void* object, const PedSlotDependencies& deps); // 0x009E0410
    static std::uint32_t ReleaseIndex48Slot8(void* object, const PedSlotDependencies& deps); // 0x009E0440
    static std::uint32_t TransformSlot20(void* object, void* output, const PedSlotDependencies& deps); // 0x009E05C0
    static float TransformAndHeightSlot23(void* object, void* output, const PedSlotDependencies& deps); // 0x009E0610
    // The callee receives the address of a local copy of the argument, not of the
    // caller's stack slot.
    static std::uint32_t FilterArgumentSlot15(void* object, std::uint32_t argument, const PedSlotDependencies& deps); // 0x009E69E0
    static void DetachObject1BCSlot68(void* object, const PedSlotDependencies& deps); // 0x00A48550
    static void NotifyObject38Slot43(void* object, const PedSlotDependencies& deps); // 0x0089C100
    static void CollectRelatedSlot46(void* object, std::uint32_t* array, std::int32_t* count, std::int32_t limit, std::uint32_t extra, const PedSlotDependencies& deps); // 0x0089C200
    static void CheckObject7C4Slot57(void* object, std::uint32_t first, std::uint32_t second, const PedSlotDependencies& deps); // 0x0089EFE0
    static void CheckDistance7C4Slot45(void* object, std::uint32_t reset, const PedSlotDependencies& deps); // 0x0089F050
    // The fourth component of the vector handed to the callee is undefined in the
    // original (stack residue); here it is zero.
    static std::uint32_t UpdateMember80Slot54(void* object, const PedSlotDependencies& deps); // 0x008A3250
    static std::uint32_t PreUpdateSlot33(void* object, const PedSlotDependencies& deps); // 0x008A3850
    static void* TransformPointSlot21(void* object, void* output, const PedSlotDependencies& deps); // 0x009E04D0
    static void CollectFromMembersSlot18(void* object, void* argument, const PedSlotDependencies& deps); // 0x009E18A0
    static void ReleaseList70Slot6(void* object, const PedSlotDependencies& deps); // 0x009E1ED0
    // The four fourth components of the local matrix are undefined in the
    // original; here they are zero.
    static std::uint32_t SetMatrixSlot1(void* object, const void* matrix, std::uint8_t skipNotify, std::uint32_t argument, const PedSlotDependencies& deps); // 0x00A48EB0
    static std::uint32_t UpdateFlags118Slot64(void* object, const PedSlotDependencies& deps); // 0x00A49650

    // Slots that CPlayerPed overrides (only CPed reaches these bodies), except
    // slot 34, which CPlayerPed inherits.
    static void* DeletingSlot0(void* object, std::uint32_t flags, const PedSlotDependencies& deps); // 0x008ACAC0
    static std::uint32_t ForwardSlot14(void* object, std::uint32_t argument, const PedSlotDependencies& deps); // 0x008AC500
    static void ResetBlockE0Slot34(void* object, const PedSlotDependencies& deps); // 0x009E1B70
    static std::uint32_t CreateObject6CSlot47(void* object, std::uint32_t first, std::uint32_t second, std::uint32_t third,
                                              std::uint32_t fourth, std::uint32_t fifth, const PedSlotDependencies& deps); // 0x00447BB0
    static std::uint32_t ReturnOneSlot48(); // 0x0074BEB0
    static std::uint32_t ForwardFloatSlot60(void* object, const float& value, const PedSlotDependencies& deps); // 0x008AC150
    static std::uint32_t ForwardFloatSlot61(void* object, const float& value, std::uint32_t argument, const PedSlotDependencies& deps); // 0x008AC180
    static std::uint32_t ForwardFloatSlot62(void* object, const float& value, const PedSlotDependencies& deps); // 0x008AC1B0
    static float GetField1F0(const void* object); // 0x00447B30, slot 63
    static void UpdateMembersSlot73(void* object, const PedSlotDependencies& deps); // 0x008A3990
    static std::uint32_t GetGlobalSlot75(const PedSlotDependencies& deps); // 0x00447C20
    static const void* GetAddressSlot76(const PedSlotDependencies& deps); // 0x00447C30
    static const void* GetAddressSlot77(const PedSlotDependencies& deps); // 0x00447C40
    static void SetHeadingSlot3(void* object, const float& heading, const PedSlotDependencies& deps); // 0x0089ED00
    static void AddToSectorsSlot5(void* object, const float* rect, const PedSlotDependencies& deps); // 0x009E9E10
    static float* ComputeRectSlot26(void* object, float* rect, const PedSlotDependencies& deps); // 0x009E06C0
    static std::uint8_t UpdateSlot29(void* object, const PedSlotDependencies& deps); // 0x008AADC0

    // Inherited by CPlayerPed.
    // 9E0090 receives the addresses of four local bounds of this code.
    static void AddToSectorsSlot4(void* object, const PedSlotDependencies& deps); // 0x009E1960
    // The fourth stack argument of the original is never read. Where the original
    // passes a dword of which it only computed the low byte, the upper bytes
    // here are zero. Always returns zero.
    static std::uint32_t CreateEffectsSlot35(void* object, std::uint32_t mode, std::uint32_t second, std::uint32_t third,
                                             const PedSlotDependencies& deps); // 0x008A3B30
    // In the blended case the fourth component is undefined in the original
    // (stack residue); here it is zero.
    static float* GetPositionSlot39(void* object, float* output, const PedSlotDependencies& deps); // 0x008A5060
    // 6AC410 receives the address of a local vector of this code.
    static std::uint32_t CreateMembers7BCSlot42(void* object, const PedSlotDependencies& deps); // 0x008A6780
    // 8 floats: minimum then maximum corner of the world bounding box. The two fourth
    // components are stack residue in the original; here they are zero.
    static float* ComputeBoundingBoxSlot27(void* object, float* output, const PedSlotDependencies& deps); // 0x009E0BD0
    // The fourth component of the vector handed to the callees is zero here.
    static void ResetAtPositionSlot31(void* object, const float* position, std::uint8_t keepTarget,
                                      const PedSlotDependencies& deps); // 0x008A8CC0
    // The fourth column of the matrix and fourth component of the vector handed
    // to the callees are zero here; the original never computes them.
    static void UpdateAttachmentSlot70(void* object, const PedSlotDependencies& deps); // 0x008AC540
    // Returns the original EAX: 0 on the early exit, 1 otherwise. The upper bytes of
    // the flags given to 0x0089D3A0 and 0x008A2980 that the original never
    // computes are zero here.
    static std::uint32_t ProcessSlot65(void* object, float step, std::uint8_t skipWhenAttached,
                                       std::uint32_t frame, const PedSlotDependencies& deps); // 0x008A7D70
    // Slot 51. Fourth components of the local vectors handed to 0x008C60E0 are
    // stack residue in the original; here they are zero.
    static void UpdateEffectsSlot51(void* object, const PedSlotDependencies& deps); // 0x008A8340
    // Slot 58. The argument points to a matrix; fourth components of local vectors
    // handed to callees are zero here.
    static void UpdateGroundSlot58(void* object, const float* matrix, const PedSlotDependencies& deps); // 0x008A15E0

    // Non-virtual methods. ECX was a ped in every direct caller inspected; the
    // declaring class is not recovered. Names describe offsets and callees.
    static std::uint8_t GetByteA71(const void* object);                                   // 0x0089C0F0
    static void SetByteA71(void* object, std::uint8_t value);                             // 0x0089C0E0
    static void SetFieldBB0To1B6(void* object);                                           // 0x0089CE20
    static std::uint32_t GetBlock60Of228(const void* object);                             // 0x004389D0
    static void SetFloatAB0(void* object, const float& value);                            // 0x0089D0F0
    static void SetFloatAB4(void* object, const float& value);                            // 0x0089D110
    static std::uint32_t GetFieldB40IfFlag26C(const void* object);                        // 0x00426AB0
    static void SetState7C8(void* object, std::uint32_t value, const PedMethodDependencies& deps);     // 0x0089C390
    static void AttachMember7C0(void* object, void* member, const PedMethodDependencies& deps);        // 0x0089C350
    static void AttachMember7C4(void* object, void* member, const PedMethodDependencies& deps);        // 0x0089C370
    static std::uint8_t QueryObjectB40(void* object, const PedMethodDependencies& deps);               // 0x0089DFB0
    static void SetTimedFloatA74(void* object, const float& value, const PedMethodDependencies& deps); // 0x0089D040
    static void ReleaseListD68(void* object, const PedMethodDependencies& deps);                       // 0x0089E070
    static void ExpireState7C8(void* object, const PedMethodDependencies& deps);                       // 0x008AACD0
    static std::uint32_t TestState210(const void* object);                                             // 0x00444410
    static std::uint8_t CompareIndex264(void* object, const PedMethodDependencies& deps);              // 0x008A5700
    static std::uint32_t TestFlags26C(const void* object);                                             // 0x00426A30
    static void ReleaseObjectD78(void* object, const PedMethodDependencies& deps);                     // 0x0089DC70
    static void ReleaseSlotD30(void* object, const PedMethodDependencies& deps);                       // 0x0089C980
    static void DetachObjectB40(void* object, std::uint32_t argument, const PedMethodDependencies& deps); // 0x0089D8F0
    static void SetThresholdFlags214(void* object, const float& value, const PedMethodDependencies& deps); // 0x0089E5A0
    static void ReleaseState264(void* object, std::uint8_t immediate, const PedMethodDependencies& deps);  // 0x008AA480
    static std::uint32_t DispatchTask38(void* object, const PedMethodDependencies& deps);              // 0x008AAC50
    static void UpdateMember7C4(void* object, std::uint8_t release, const PedMethodDependencies& deps);    // 0x0089C2C0
    static std::uint8_t TestAvailability(void* object, std::uint8_t first, std::uint8_t second,
                                         const PedMethodDependencies& deps);                           // 0x008A33F0
    static void ApplyHeadingAB0(void* object, const PedMethodDependencies& deps);                      // 0x008A28B0
    // Non-virtual routines, second group. Where the original hands a callee a stack
    // local that it never initialized, the rebuild hands it zeros.
    static void UpdateFloatD38(void* object, const PedRoutineDependencies& deps); // 0x008A0720
    static void ApplyScaledVectorA90(void* object, const float& step, const PedRoutineDependencies& deps); // 0x0089D270
    static std::uint8_t SetState264(void* object, std::uint32_t argument, const PedRoutineDependencies& deps); // 0x008AC9D0
    static std::uint8_t CopyMatrix(void* object, void* output, std::uint32_t argument, const PedRoutineDependencies& deps); // 0x008A4D00
    static void UpdateStateB90(void* object, const PedRoutineDependencies& deps); // 0x008A08A0
    static void UpdateVectorBE0(void* object, const PedRoutineDependencies& deps); // 0x0089FE30
    static void UpdateHandle7A8(void* object, const PedRoutineDependencies& deps); // 0x00446970
};
}

namespace reiv { namespace memory_map { namespace type_ed2d58262c404aa3 {
inline constexpr char name[] = "CPed";
inline constexpr char mangled[] = ".?AVCPed@@";
inline constexpr char kind[] = "class";
inline constexpr char section[] = ".data";
inline constexpr char status[] = "exe_rtti_with_vtable";
inline constexpr char bases[] = "CPhysical;CDynamicEntity;CEntity;CVirtualBase";
inline constexpr std::uint32_t type_descriptor_va = 0x0108f53cu;
inline constexpr std::uint32_t type_descriptor_rva = 0x00c8f53cu;
inline constexpr bool in_sdk = true;
inline constexpr std::uint32_t locators[] = {0x00ec17a0u};
inline constexpr std::uint32_t locators_count = 1u;
inline constexpr std::uint32_t vtables[] = {0x00d69844u};
inline constexpr std::uint32_t vtables_count = 1u;
} } }
// BEGIN GENERATED PENDING HOOK ADDRESSES
#include "core/PendingHook.h"
namespace reiv { namespace memory_map { namespace type_ed2d58262c404aa3 {
// Destinations from the inventory; names/ABI remain candidates. Never auto-install.
inline constexpr std::uint32_t pending_hook_count = 90u;
inline constexpr PendingHook pending_hook_storage[] = {
    {0x008acac0u, 0x004acac0u, 0x00d69844u, 0, "FUN_008acac0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a48eb0u, 0x00648eb0u, 0x00d69844u, 1, "FUN_00a48eb0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a48e40u, 0x00648e40u, 0x00d69844u, 2, "FUN_00a48e40", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089ed00u, 0x0049ed00u, 0x00d69844u, 3, "FUN_0089ed00", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e1960u, 0x005e1960u, 0x00d69844u, 4, "FUN_009e1960", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e9e10u, 0x005e9e10u, 0x00d69844u, 5, "FUN_009e9e10", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e1ed0u, 0x005e1ed0u, 0x00d69844u, 6, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0410u, 0x005e0410u, 0x00d69844u, 7, "FUN_009e0410", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0440u, 0x005e0440u, 0x00d69844u, 8, "FUN_009e0440", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d69844u, 9, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d69844u, 10, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d69844u, 11, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x0089e4b0u, 0x0049e4b0u, 0x00d69844u, 12, "FUN_0089e4b0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447ba0u, 0x00047ba0u, 0x00d69844u, 13, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac500u, 0x004ac500u, 0x00d69844u, 14, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e69e0u, 0x005e69e0u, 0x00d69844u, 15, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c520u, 0x0049c520u, 0x00d69844u, 16, "FUN_0089c520", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c5a0u, 0x0049c5a0u, 0x00d69844u, 17, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e18a0u, 0x005e18a0u, 0x00d69844u, 18, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c560u, 0x0049c560u, 0x00d69844u, 19, "FUN_0089c560", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e05c0u, 0x005e05c0u, 0x00d69844u, 20, "FUN_009e05c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e04d0u, 0x005e04d0u, 0x00d69844u, 21, "FUN_009e04d0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0490u, 0x005e0490u, 0x00d69844u, 22, "FUN_009e0490", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0610u, 0x005e0610u, 0x00d69844u, 23, "FUN_009e0610", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0660u, 0x005e0660u, 0x00d69844u, 24, "FUN_009e0660", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0690u, 0x005e0690u, 0x00d69844u, 25, "FUN_009e0690", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e06c0u, 0x005e06c0u, 0x00d69844u, 26, "FUN_009e06c0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e0bd0u, 0x005e0bd0u, 0x00d69844u, 27, "FUN_009e0bd0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00707920u, 0x00307920u, 0x00d69844u, 28, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008aadc0u, 0x004aadc0u, 0x00d69844u, 29, "FUN_008aadc0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447970u, 0x00047970u, 0x00d69844u, 30, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete XOR AL,AL/RET 12 body; three synthetic arguments discarded; low-byte zero checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a8cc0u, 0x004a8cc0u, 0x00d69844u, 31, "FUN_008a8cc0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089d360u, 0x0049d360u, 0x00d69844u, 32, "FUN_0089d360", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a3850u, 0x004a3850u, 0x00d69844u, 33, "FUN_008a3850", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009e1b70u, 0x005e1b70u, 0x00d69844u, 34, "FUN_009e1b70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a3b30u, 0x004a3b30u, 0x00d69844u, 35, "FUN_008a3b30", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d69844u, 36, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00d69844u, 37, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete RET 4 body; one explicit synthetic stack argument discarded; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a3ec0u, 0x004a3ec0u, 0x00d69844u, 38, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a5060u, 0x004a5060u, 0x00d69844u, 39, "FUN_008a5060", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447c10u, 0x00047c10u, 0x00d69844u, 40, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447c00u, 0x00047c00u, 0x00d69844u, 41, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a6780u, 0x004a6780u, 0x00d69844u, 42, "FUN_008a6780", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c100u, 0x0049c100u, 0x00d69844u, 43, "FUN_0089c100", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008aac30u, 0x004aac30u, 0x00d69844u, 44, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089f050u, 0x0049f050u, 0x00d69844u, 45, "FUN_0089f050", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089c200u, 0x0049c200u, 0x00d69844u, 46, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447bb0u, 0x00047bb0u, 0x00d69844u, 47, "FUN_00447bb0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0074beb0u, 0x0034beb0u, 0x00d69844u, 48, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00549100u, 0x00149100u, 0x00d69844u, 49, "FUN_00549100", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_only machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00549100u, 0x00149100u, 0x00d69844u, 50, "FUN_00549100", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_only machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a8340u, 0x004a8340u, 0x00d69844u, 51, "FUN_008a8340", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b90u, 0x00047b90u, 0x00d69844u, 52, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447b90u, 0x00047b90u, 0x00d69844u, 53, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_u32; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x008a3250u, 0x004a3250u, 0x00d69844u, 54, "FUN_008a3250", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac520u, 0x004ac520u, 0x00d69844u, 55, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b20u, 0x00047b20u, 0x00d69844u, 56, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/game/evidence/runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; comparison/bit/scalar bodies only; EDX/high return not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x0089efe0u, 0x0049efe0u, 0x00d69844u, 57, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a15e0u, 0x004a15e0u, 0x00d69844u, 58, "FUN_008a15e0", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a477f0u, 0x006477f0u, 0x00d69844u, 59, "unknown_entry", "CPhysical::GetVelocity", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CPhysical.h:46", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac150u, 0x004ac150u, 0x00d69844u, 60, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac180u, 0x004ac180u, 0x00d69844u, 61, "FUN_008ac180", "CPed::SetHealth", "docs/MemoryMap/virtual_slots.csv; sdk_exact_owner_slot contrib/IV SDK/IV-SDK-main/include/CPed.h:176", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac1b0u, 0x004ac1b0u, 0x00d69844u, 62, "unknown_entry", "CPed::AddHealth", "docs/MemoryMap/virtual_slots.csv; sdk_exact_owner_slot contrib/IV SDK/IV-SDK-main/include/CPed.h:180", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b30u, 0x00047b30u, 0x00d69844u, 63, "unknown_entry", "CPhysical::GetHealth", "docs/MemoryMap/virtual_slots.csv; sdk_shared_virtual_target contrib/IV SDK/IV-SDK-main/include/CPhysical.h:63; reversing/PendingAnalysis/game/evidence/runtime-summary.json; 64 isolated-storage calls; get_float; complete entry bytes checked; full object guard; synthetic x86 convention only; not original class ABI or reconstruction", AddressOrigin::VirtualSlot, true, false, false},
    {0x00a49650u, 0x00649650u, 0x00d69844u, 64, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a7d70u, 0x004a7d70u, 0x00d69844u, 65, "FUN_008a7d70", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447b40u, 0x00047b40u, 0x00d69844u, 66, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ComplexValidation/game/evidence/scalar-runtime-summary.json; 64 isolated-object samples; full body/envelope bytes checked; full memory guard; synthetic x86 convention; original class ABI and gameplay not established; comparison/bit/scalar bodies only; EDX/high return not established", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447b50u, 0x00047b50u, 0x00d69844u, 67, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00a48550u, 0x00648550u, 0x00d69844u, 68, "FUN_00a48550", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a9070u, 0x004a9070u, 0x00d69844u, 69, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008ac540u, 0x004ac540u, 0x00d69844u, 70, "FUN_008ac540", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x0089dce0u, 0x0049dce0u, 0x00d69844u, 71, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x009be780u, 0x005be780u, 0x00d69844u, 72, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x008a3990u, 0x004a3990u, 0x00d69844u, 73, "FUN_008a3990", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x005fdcd0u, 0x001fdcd0u, 0x00d69844u, 74, "FUN_005fdcd0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_al_zero machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447c20u, 0x00047c20u, 0x00d69844u, 75, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ", AddressOrigin::VirtualSlot, false, false, false},
    {0x00447c30u, 0x00047c30u, 0x00d69844u, 76, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00447c40u, 0x00047c40u, 0x00d69844u, 77, "unknown_entry", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/GameValidation/evidence/runtime-summary.json; 64 calls of complete return_eax_constant machine-code body; return mask checked; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00d69844u, 78, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete RET 4 body; one explicit synthetic stack argument discarded; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00d69844u, 79, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete RET 4 body; one explicit synthetic stack argument discarded; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x00550ff0u, 0x00150ff0u, 0x00d69844u, 80, "FUN_00550ff0", "", "docs/MemoryMap/virtual_slots.csv; ; reversing/ExtraStubValidation/evidence/runtime-summary.json; 64 calls; complete RET 4 body; one explicit synthetic stack argument discarded; no class ABI or gameplay semantics established; inferred descriptive name", AddressOrigin::VirtualSlot, true, false, false},
    {0x009be7d0u, 0x005be7d0u, 0x00000000u, -1, "CPed::ProcessWeaponSwitch", "CPed::ProcessWeaponSwitch", "contrib/IV SDK/IV-SDK-main/include/CPed.h:164; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
    {0x009be5d0u, 0x005be5d0u, 0x00000000u, -1, "CPed::GetPadFromPlayer", "CPed::GetPadFromPlayer", "contrib/IV SDK/IV-SDK-main/include/CPed.h:168; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
    {0x00426ab0u, 0x00026ab0u, 0x00000000u, -1, "CPed::GetVehicle", "CPed::GetVehicle", "contrib/IV SDK/IV-SDK-main/include/CPed.h:172; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
    {0x008a28b0u, 0x004a28b0u, 0x00000000u, -1, "CPed::ProcessHeading", "CPed::ProcessHeading", "contrib/IV SDK/IV-SDK-main/include/CPed.h:184; sdk_reference_not_validated", AddressOrigin::SdkFunctionReference, false, false, false},
    {0x00a47990u, 0x00647990u, 0x00000000u, -1, "CPed::SetLastDamageEntity", "CPed::SetLastDamageEntity", "contrib/Plugin SDK (es el mismo que se usa para GTA SA)/plugin-sdk-master/plugin_IV/game_IV/CPed.cpp:14; plugin_iv_unique_pattern_not_validated", AddressOrigin::PluginIvPatternReference, false, false, false},
    {0x008a70c0u, 0x004a70c0u, 0x00000000u, -1, "CPed::SetDuck", "CPed::SetDuck", "contrib/Plugin SDK (es el mismo que se usa para GTA SA)/plugin-sdk-master/plugin_IV/game_IV/CPed.cpp:18; plugin_iv_unique_pattern_not_validated", AddressOrigin::PluginIvPatternReference, false, false, false},
    {0x00b4ef10u, 0x0074ef10u, 0x00000000u, -1, "CPed::SetMoney", "CPed::SetMoney", "contrib/Plugin SDK (es el mismo que se usa para GTA SA)/plugin-sdk-master/plugin_IV/game_IV/CPed.cpp:22; plugin_iv_unique_pattern_not_validated", AddressOrigin::PluginIvPatternReference, false, false, false},
    {0x008aa480u, 0x004aa480u, 0x00000000u, -1, "CPed::RemoveHelmet", "CPed::RemoveHelmet", "contrib/Plugin SDK (es el mismo que se usa para GTA SA)/plugin-sdk-master/plugin_IV/game_IV/CPed.cpp:34; plugin_iv_unique_pattern_not_validated", AddressOrigin::PluginIvPatternReference, false, false, false},
    {0x00803e10u, 0x00403e10u, 0x00000000u, -1, "CPed::IsPedDead", "CPed::IsPedDead", "contrib/Plugin SDK (es el mismo que se usa para GTA SA)/plugin-sdk-master/plugin_IV/game_IV/CPed.cpp:54; plugin_iv_unique_pattern_not_validated", AddressOrigin::PluginIvPatternReference, false, false, false},
};
inline constexpr const PendingHook* pending_hooks = pending_hook_storage;
} } }
// END GENERATED PENDING HOOK ADDRESSES
