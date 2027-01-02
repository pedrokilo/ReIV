// Detours de la base del motor (docs/MemoryMap/EngineBase.md, P5 y P6). ABI nativa de la original; las de
// registros van por manejador (Bridge.h). No usan globales ni guardan estado: solo los objetos que reciben.
#include "Replacements.h"
#include "ReplacementsBatch10.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;

bool __fastcall D_datBitStream_Write(void* self, void*, u32 a0, u32 a1);
Site S_datBitStream_Write = { "datBitStream", "Write", 0x00441C30, 5, { 0x56, 0x8B, 0xF1, 0x32, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datBitStream_Write), KeepMask(&D_datBitStream_Write) };
bool __fastcall D_datBitStream_Write(void* self, void*, u32 a0, u32 a1) {
    Count(S_datBitStream_Write);
    return rage::datBitStream::Write(self, a0, static_cast<std::int32_t>(a1));
}

bool __fastcall D_datBitStream_Read(void* self, void*, u32 a0, u32 a1);
Site S_datBitStream_Read = { "datBitStream", "Read", 0x00441D00, 5, { 0x56, 0x8B, 0xF1, 0x32, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datBitStream_Read), KeepMask(&D_datBitStream_Read) };
bool __fastcall D_datBitStream_Read(void* self, void*, u32 a0, u32 a1) {
    Count(S_datBitStream_Read);
    return rage::datBitStream::Read(self, static_cast<u32*>(abi::Pointer(a0)), static_cast<std::int32_t>(a1));
}

void __cdecl D_datBitStream_CopyBitsIn(u32 a0, u32 a1, u32 a2, u32 a3);
Site S_datBitStream_CopyBitsIn = { "datBitStream", "CopyBitsIn", 0x005B8D50, 5, { 0x8B, 0x44, 0x24, 0x10, 0x53 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datBitStream_CopyBitsIn), KeepMask(&D_datBitStream_CopyBitsIn) };
void __cdecl D_datBitStream_CopyBitsIn(u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_datBitStream_CopyBitsIn);
    rage::datBitStream::CopyBitsIn(static_cast<std::uint8_t*>(abi::Pointer(a0)), a1, static_cast<std::int32_t>(a2), static_cast<std::int32_t>(a3));
}

void __cdecl D_datBitStream_ExtractBits(u32 a0, u32 a1, u32 a2, u32 a3);
Site S_datBitStream_ExtractBits = { "datBitStream", "ExtractBits", 0x005B8CE0, 6, { 0x8B, 0x4C, 0x24, 0x10, 0x8B, 0xC1 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datBitStream_ExtractBits), KeepMask(&D_datBitStream_ExtractBits) };
void __cdecl D_datBitStream_ExtractBits(u32 a0, u32 a1, u32 a2, u32 a3) {
    Count(S_datBitStream_ExtractBits);
    rage::datBitStream::ExtractBits(static_cast<const std::uint8_t*>(abi::Pointer(a0)), static_cast<u32*>(abi::Pointer(a1)), static_cast<std::int32_t>(a2), static_cast<std::int32_t>(a3));
}

u32 __fastcall D_fiStream_Read(void* self, void*, u32 a0, u32 a1);
Site S_fiStream_Read = { "fiStream", "Read", 0x005B5080, 5, { 0x51, 0x55, 0x56, 0x33, 0xED }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fiStream_Read), KeepMask(&D_fiStream_Read) };
u32 __fastcall D_fiStream_Read(void* self, void*, u32 a0, u32 a1) {
    Count(S_fiStream_Read);
    return static_cast<u32>(rage::fiStream::Read(self, abi::Pointer(a0), static_cast<std::int32_t>(a1)));
}

u32 __fastcall D_fiStream_Write(void* self, void*, u32 a0, u32 a1);
Site S_fiStream_Write = { "fiStream", "Write", 0x005B5180, 7, { 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fiStream_Write), KeepMask(&D_fiStream_Write) };
u32 __fastcall D_fiStream_Write(void* self, void*, u32 a0, u32 a1) {
    Count(S_fiStream_Write);
    return static_cast<u32>(rage::fiStream::Write(self, abi::Pointer(a0), static_cast<std::int32_t>(a1)));
}

u32 __fastcall D_fiStream_Flush(void* self, void*);
Site S_fiStream_Flush = { "fiStream", "Flush", 0x005B52F0, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_fiStream_Flush), KeepMask(&D_fiStream_Flush) };
u32 __fastcall D_fiStream_Flush(void* self, void*) {
    Count(S_fiStream_Flush);
    return static_cast<u32>(rage::fiStream::Flush(self));
}

u32 __cdecl H_fiStream_WriteAll(Frame& f);
Site S_fiStream_WriteAll = { "fiStream", "WriteAll", 0x005AC2D0, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_fiStream_WriteAll), 0, true };
u32 __cdecl H_fiStream_WriteAll(Frame& f) {
    Count(S_fiStream_WriteAll);
    // Longitud en EDI; devuelve solo AL.
    const bool done = rage::fiStream::WriteAll(Ptr(f.args[0]), Ptr(f.args[1]), Ptr<const void>(f.args[2]), static_cast<std::int32_t>(f.edi));
    f.eax = (f.eax & 0xFFFFFF00u) | (done ? 1u : 0u);
    return 12;
}

u32 __cdecl H_atDelegate_Bind(Frame& f);
Site S_atDelegate_Bind = { "atDelegate", "Bind", 0x005AF9F0, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atDelegate_Bind), 0, true };
u32 __cdecl H_atDelegate_Bind(Frame& f) {
    Count(S_atDelegate_Bind);
    // Sin objeto la original deja además ECX = this (ya está) y EDX = función.
    if (!f.args[0]) f.edx = f.args[1];
    f.eax = U32(rage::atDelegate::Bind(Ptr(f.ecx), Ptr(f.args[0]), f.args[1], Ptr<const void>(f.args[2]), f.args[3]));
    return 16;
}

}  // namespace

extern Site* const Batch10Sites[] = {
    &S_datBitStream_Write,
    &S_datBitStream_Read,
    &S_datBitStream_CopyBitsIn,
    &S_datBitStream_ExtractBits,
    &S_fiStream_Read,
    &S_fiStream_Write,
    &S_fiStream_Flush,
    &S_fiStream_WriteAll,
    &S_atDelegate_Bind,
};
extern const std::size_t Batch10SiteCount = 9;

}  // namespace reiv::hooks
