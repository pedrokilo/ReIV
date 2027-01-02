#include "grcIndexBufferD3D.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr std::uint32_t kLockReadOnly = 0x10;
constexpr std::uint32_t kLockDoNotWait = 0x4000;
constexpr std::uint32_t kWasStillDrawing = 0x8876021C;

// Métodos COM: IDirect3DIndexBuffer9::Lock/Unlock e IDirect3DDevice9::CreateIndexBuffer.
std::uint32_t LockBuffer(void* buffer, std::uint32_t* data, std::uint32_t flags) {
    using Fn = std::uint32_t(__stdcall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t*, std::uint32_t);
    return reinterpret_cast<Fn>(Slot(buffer, 11))(buffer, 0, 0, data, flags);
}
void UnlockBuffer(void* buffer) {
    reinterpret_cast<std::uint32_t(__stdcall*)(void*)>(Slot(buffer, 12))(buffer);
}
void* Buffer(const void* self) { return Pointer(Read32(self, 0x0C)); }
std::uint32_t Bytes(const void* self) { return Read32(self, 0x04) * 2; }
std::uint32_t Pages(std::uint32_t bytes) { return (bytes + 0xFFF) & 0xFFFFF000u; }

// Inicialización perezosa de la cola de liberación (bit 0 de 0x01A4FBC4).
void InitQueue(const grcIndexBufferD3DDependencies& deps) {
    if (*deps.initFlags01A4FBC4 & 1) return;
    *deps.initFlags01A4FBC4 |= 1;
    deps.call006242D0(deps.context);
    deps.call00D0CA92(deps.context, deps.function00D49250);
}
void FreeParentData(void* self, const grcIndexBufferD3DDependencies& deps) {
    const std::uint32_t data = Read32(self, 0x08);
    Write32(self, 0x00, deps.vtable00EBB320);
    if (data) Free(deps.threadSlots(deps.context), Pointer(data));
    Write32(self, 0x00, deps.vtable00D52950);
}
void CopyShadow(void* self, std::uint32_t data, const grcIndexBufferD3DDependencies& deps) {
    const std::uint32_t size = Bytes(self);
    deps.copy00D10D10(deps.context, Pointer(data), Pointer(Read32(self, 0x10)), size);
    UnlockBuffer(Buffer(self));
}
}  // namespace

void* grcIndexBufferD3D::DeletingDestructor(void* self, std::uint32_t flags, const grcIndexBufferD3DDependencies& deps) {
    Destructor(self, deps);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

void grcIndexBufferD3D::Create(void* self, const grcIndexBufferD3DDependencies& deps) {
    // D3DPOOL_MANAGED (1) salvo que alguna bandera pida D3DPOOL_DEFAULT (0).
    const std::uint32_t pool = (*deps.flag018A8627 || *deps.flag018A8634) ? 0 : 1;
    Write32(self, 0x14, pool);
    const std::uint32_t usage = pool ? 0 : 8;  // D3DUSAGE_WRITEONLY
    void* const device = *deps.device0188AB48;
    using Fn = std::uint32_t(__stdcall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    const Fn create = reinterpret_cast<Fn>(Slot(device, 27));
    create(device, Bytes(self), usage, 101 /* D3DFMT_INDEX16 */, pool, static_cast<unsigned char*>(self) + 0x0C, nullptr);
    if (!pool && !*deps.flag018A8634) deps.call0064F0E0(deps.context, self);
    const std::uint32_t size = Bytes(self);
    *deps.bytes018A8730 += size;
    *deps.alignedBytes018A8734 += Pages(size);
}

void grcIndexBufferD3D::Destructor(void* self, const grcIndexBufferD3DDependencies& deps) {
    Write32(self, 0x00, deps.vtable00EBB4D4);
    deps.call0064F120(deps.context, self);
    const std::uint32_t buffer = Read32(self, 0x0C);
    if (buffer) {
        if (*deps.mode00FC7E7B == 0x78) {
            Free(deps.threadSlots(deps.context), Pointer(buffer));
        } else {
            InitQueue(deps);
            deps.call006237D0(deps.context, deps.queue019AF3A8, Buffer(self));
        }
        const std::uint32_t size = Bytes(self);
        *deps.bytes018A8730 -= size;
        *deps.alignedBytes018A8734 -= Pages(size);
    }
    if (*deps.listHead018A8738 == Address(self)) *deps.listHead018A8738 = Read32(self, 0x1C);
    if (const std::uint32_t next = Read32(self, 0x1C)) Write32(Pointer(next), 0x20, Read32(self, 0x20));
    if (const std::uint32_t previous = Read32(self, 0x20)) Write32(Pointer(previous), 0x1C, Read32(self, 0x1C));
    FreeParentData(self, deps);
}

void* grcIndexBufferD3D::Lock(void* self, std::uint32_t flags, const grcIndexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x0C)) return Pointer(Read32(self, 0x08));
    if (const std::uint32_t shadow = Read32(self, 0x10)) {
        Write32(self, 0x18, flags);
        return Pointer(shadow);
    }
    for (;;) {
        std::uint32_t data = 0;
        const std::uint32_t result = LockBuffer(Buffer(self), &data, flags | kLockDoNotWait);
        if (!result) return Pointer(data);
        if (result != kWasStillDrawing) return nullptr;
        deps.sleep(deps.context, 0);
    }
}

void* grcIndexBufferD3D::LockReadOnly(void* self, const grcIndexBufferD3DDependencies& deps) {
    return Lock(self, kLockReadOnly, deps);
}
void* grcIndexBufferD3D::LockWrite(void* self, const grcIndexBufferD3DDependencies& deps) { return Lock(self, 0, deps); }

void grcIndexBufferD3D::Unlock(void* self, const grcIndexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x0C)) return;
    if (!Read32(self, 0x10)) {
        UnlockBuffer(Buffer(self));
        return;
    }
    const std::uint32_t flags = Read32(self, 0x18);
    if (flags & kLockReadOnly) return;
    std::uint32_t data = 0;
    const std::uint32_t result = LockBuffer(Buffer(self), &data, flags);
    if (data && !result) CopyShadow(self, data, deps);
}

bool grcIndexBufferD3D::Release(void* self, const grcIndexBufferD3DDependencies& deps) {
    if (Read32(self, 0x0C) && !Read32(self, 0x14)) {
        const std::uint32_t size = Bytes(self);
        *deps.bytes018A8730 -= size;
        *deps.alignedBytes018A8734 -= Pages(size);
        InitQueue(deps);
        deps.call006237D0(deps.context, deps.queue019AF3A8, Buffer(self));
        Write32(self, 0x0C, 0);
    }
    return true;
}

bool grcIndexBufferD3D::Restore(void* self, const grcIndexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x0C)) {
        Create(self, deps);
        Upload(self, deps);
    }
    return true;
}

void grcIndexBufferD3D::Upload(void* self, const grcIndexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x0C) || !Read32(self, 0x10)) return;
    std::uint32_t data = 0;
    const std::uint32_t result = LockBuffer(Buffer(self), &data, 0);
    if (data && !result) CopyShadow(self, data, deps);
}

void* grcIndexBufferD3D::ParentDeletingDestructor(void* self, std::uint32_t flags,
    const grcIndexBufferD3DDependencies& deps) {
    FreeParentData(self, deps);
    if (flags & 1) Free(deps.threadSlots(deps.context), self);
    return self;
}
} }
