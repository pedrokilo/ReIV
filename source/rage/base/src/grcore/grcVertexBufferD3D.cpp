#include "grcVertexBufferD3D.h"
#include "core/GameAbi.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr std::uint32_t kLockReadOnly = 0x10;
constexpr std::uint32_t kLockNoSysLock = 0x800;
constexpr std::uint32_t kLockDiscard = 0x2000;
constexpr std::uint32_t kLockDoNotWait = 0x4000;
constexpr std::uint32_t kWasStillDrawing = 0x8876021C;
constexpr std::uint32_t kWaitTries = 1000;

// Métodos COM: IDirect3DVertexBuffer9::Lock/Unlock e IDirect3DDevice9::CreateVertexBuffer.
std::uint32_t LockBuffer(void* buffer, void* data, std::uint32_t flags) {
    using Fn = std::uint32_t(__stdcall*)(void*, std::uint32_t, std::uint32_t, void*, std::uint32_t);
    return reinterpret_cast<Fn>(Slot(buffer, 11))(buffer, 0, 0, data, flags);
}
void UnlockBuffer(void* buffer) {
    reinterpret_cast<std::uint32_t(__stdcall*)(void*)>(Slot(buffer, 12))(buffer);
}
void CallVirtual(void* self, unsigned slot) {
    reinterpret_cast<void(__thiscall*)(void*)>(Slot(self, slot))(self);
}
// Ranura 15 del asignador del hilo: cierto mientras se carga un recurso.
bool AllocatorSlot15(const grcVertexBufferD3DDependencies& deps) {
    void* const allocator = ThreadAllocator(deps.threadSlots(deps.context));
    return reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(Slot(allocator, 15))(allocator) != 0;
}
void* Buffer(const void* self) { return Pointer(Read32(self, 0x1C)); }
std::uint32_t Size(const void* self) { return Read16(self, 0x04) * Read32(self, 0x0C); }
std::uint32_t Pages(std::uint32_t bytes) { return (bytes + 0xFFF) & 0xFFFFF000u; }
std::uint32_t DiscardFlag(const void* self) { return Read8(self, 0x07) ? kLockDiscard : 0; }
void SubtractStatistics(const void* self, const grcVertexBufferD3DDependencies& deps) {
    const std::uint32_t size = Size(self);
    *deps.bytes018A873C -= size;
    *deps.alignedBytes018A8740 -= Pages(size);
}
// Inicialización perezosa de la cola de recursos (bit 0 de 0x01A4FBC4).
void InitQueue(const grcVertexBufferD3DDependencies& deps) {
    if (*deps.initFlags01A4FBC4 & 1) return;
    *deps.initFlags01A4FBC4 |= 1;
    deps.call006242D0(deps.context);
    deps.call00D0CA92(deps.context, deps.function00D49250);
}
void QueueBuffer(const void* self, const grcVertexBufferD3DDependencies& deps) {
    InitQueue(deps);
    deps.call006237D0(deps.context, deps.queue019AF3A8, Buffer(self));
}
void LinkIntoList(void* self, const grcVertexBufferD3DDependencies& deps) {
    const std::uint32_t head = *deps.listHead01896C6C;
    Write32(self, 0x00, deps.vtable00EBB4F0);
    Write32(self, 0x20, 0);
    Write32(self, 0x24, 0);
    Write32(self, 0x28, 0);
    Write32(self, 0x30, 0);
    Write32(self, 0x2C, head);
    *deps.listHead01896C6C = Address(self);
    if (head) Write32(Pointer(head), 0x30, Address(self));
}
std::uint8_t MarkLocked(void* self, const grcVertexBufferD3DDependencies& deps) {
    Write8(self, 0x06, 1);
    Write32(self, 0x14, deps.currentThreadId(deps.context));
    return Read8(self, 0x06);
}
// Espera a que otro hilo desbloquee, como mucho kWaitTries veces.
void WaitUnlocked(const void* self, const grcVertexBufferD3DDependencies& deps) {
    for (std::uint32_t tries = kWaitTries; Read8(self, 0x06) && tries; --tries) deps.sleep(deps.context, 0);
}
std::uint8_t LockResource(void* self, const grcVertexBufferD3DDependencies& deps) {
    Write32(self, 0x08, Read32(self, 0x18));
    return MarkLocked(self, deps);
}
std::uint8_t LockShadow(void* self, std::uint32_t shadow, std::uint32_t flags, const grcVertexBufferD3DDependencies& deps) {
    Write32(self, 0x28, flags);
    Write32(self, 0x08, shadow);
    return MarkLocked(self, deps);
}
std::uint8_t LockOnce(void* self, std::uint32_t flags, const grcVertexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x1C)) return Read8(self, 0x06);
    if (const std::uint32_t shadow = Read32(self, 0x20)) return LockShadow(self, shadow, flags, deps);
    if (!LockBuffer(Buffer(self), static_cast<unsigned char*>(self) + 0x08, flags)) return MarkLocked(self, deps);
    return Read8(self, 0x06);
}
}  // namespace

bool grcVertexBufferD3D::RestoreAll(const grcVertexBufferD3DDependencies& deps) {
    for (std::uint32_t node = *deps.listHead01896C6C; node; node = Read32(Pointer(node), 0x2C))
        CallVirtual(Pointer(node), 6);
    return true;
}

void* grcVertexBufferD3D::Constructor(void* self, std::uint32_t count, std::uint32_t format, std::uint32_t dynamic,
    const grcVertexBufferD3DDependencies& deps) {
    deps.call0063C770(deps.context, self, count, format, dynamic);
    LinkIntoList(self, deps);
    if (AllocatorSlot15(deps)) {
        Write32(self, 0x18, deps.call005A89E0(deps.context, Size(self), 0x10));
        Write32(self, 0x1C, 0);
    } else {
        Create(self, deps);
    }
    return self;
}

void* grcVertexBufferD3D::DeletingDestructor(void* self, std::uint32_t flags, const grcVertexBufferD3DDependencies& deps) {
    Destructor(self, deps);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

void* grcVertexBufferD3D::ResourceConstructor(void* self, const grcVertexBufferD3DDependencies& deps) {
    deps.call0063C860(deps.context, self);
    LinkIntoList(self, deps);
    if (!Read32(self, 0x18)) return self;
    Write8(self, 0x07, 0);
    Create(self, deps);
    const grcVertexBufferD3DLockScope scope = { deps.vtable00EB7F18, self, self, Read8(self, 0x06) };
    if (!scope.wasLocked) CallVirtual(self, Read8(self, 0x07) ? 3 : 1);
    if (const std::uint32_t data = Read32(self, 0x18))
        deps.call00640D40(deps.context, &scope, Pointer(data), Size(self));
    Write32(self, 0x18, 0);
    if (Read8(self, 0x06) && !scope.wasLocked) CallVirtual(self, 4);
    return self;
}

void grcVertexBufferD3D::Destructor(void* self, const grcVertexBufferD3DDependencies& deps) {
    const bool locked = Read8(self, 0x06) != 0;
    Write32(self, 0x00, deps.vtable00EBB4F0);
    if (locked) Unlock(self, deps);
    FreeShadow(self, deps);
    const std::uint32_t buffer = Read32(self, 0x1C);
    if (buffer) {
        SubtractStatistics(self, deps);
        if (*deps.mode00FC7E7B == 0x78) Free(deps.threadSlots(deps.context), Pointer(buffer));
        else QueueBuffer(self, deps);
        Write32(self, 0x1C, 0);
    }
    if (*deps.listHead01896C6C == Address(self)) *deps.listHead01896C6C = Read32(self, 0x2C);
    if (const std::uint32_t next = Read32(self, 0x2C)) Write32(Pointer(next), 0x30, Read32(self, 0x30));
    if (const std::uint32_t previous = Read32(self, 0x30)) Write32(Pointer(previous), 0x2C, Read32(self, 0x2C));
    ParentDestructor(self, deps);
}

void grcVertexBufferD3D::ReleaseBuffer(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (Read32(self, 0x1C) && !AllocatorSlot15(deps)) {
        const std::uint32_t queue = deps.call00623F10(deps.context);
        deps.call006237D0(deps.context, queue, Buffer(self));
    }
    Write32(self, 0x1C, 0);
}

void grcVertexBufferD3D::Create(void* self, const grcVertexBufferD3DDependencies& deps) {
    // D3DPOOL_MANAGED (1) salvo búfer dinámico o banderas que pidan D3DPOOL_DEFAULT (0).
    const bool dynamic = Read8(self, 0x07) != 0;
    std::uint32_t usage = dynamic ? 0x200 : 0;  // D3DUSAGE_DYNAMIC
    const std::uint32_t pool = (dynamic || *deps.flag018A8627 || *deps.flag018A8634) ? 0 : 1;
    Write32(self, 0x24, pool);
    if (!pool) usage |= 8;  // D3DUSAGE_WRITEONLY
    void* const device = *deps.device0188AB48;
    using Fn = std::uint32_t(__stdcall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
    const Fn create = reinterpret_cast<Fn>(Slot(device, 26));
    create(device, Size(self), usage, 0, pool, static_cast<unsigned char*>(self) + 0x1C, nullptr);
    if (!pool && !*deps.flag018A8634) CreateShadow(self, deps);
    const std::uint32_t size = Size(self);
    *deps.bytes018A873C += size;
    *deps.alignedBytes018A8740 += Pages(size);
}

void grcVertexBufferD3D::CreateShadow(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (Read8(self, 0x07) || Read32(self, 0x20)) return;
    InitQueue(deps);
    Write32(self, 0x20, deps.call00625F60(deps.context, Buffer(self), deps.queue019AF3A8));
}

void grcVertexBufferD3D::FreeShadow(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x20)) return;
    InitQueue(deps);
    std::uint32_t mutex = *deps.mutex0188ABD0;
    const std::uint32_t shadow = Read32(self, 0x20);
    if (mutex) {
        deps.waitForSingleObject(deps.context, mutex, 0xFFFFFFFFu);
        mutex = *deps.mutex0188ABD0;
    }
    if (shadow) {
        deps.call00626680(deps.context, deps.queue019AF3A8, shadow, 0);
        mutex = *deps.mutex0188ABD0;
    }
    if (mutex) deps.releaseMutex(deps.context, mutex);
    Write32(self, 0x20, 0);
}

std::uint8_t grcVertexBufferD3D::Lock(void* self, const grcVertexBufferD3DDependencies& deps) {
    WaitUnlocked(self, deps);
    if (AllocatorSlot15(deps)) return LockResource(self, deps);
    if (!Read32(self, 0x1C)) return Read8(self, 0x06);
    if (const std::uint32_t shadow = Read32(self, 0x20)) return LockShadow(self, shadow, 0, deps);
    void* buffer = Buffer(self);
    const std::uint32_t flags = DiscardFlag(self) | kLockDoNotWait | kLockNoSysLock;
    std::uint32_t result = LockBuffer(buffer, static_cast<unsigned char*>(self) + 0x08, flags);
    while (result) {
        if (result == kWasStillDrawing) deps.sleep(deps.context, 0);
        result = LockBuffer(Buffer(self), static_cast<unsigned char*>(self) + 0x08, flags);
    }
    return MarkLocked(self, deps);
}

std::uint8_t grcVertexBufferD3D::LockReadOnly(void* self, const grcVertexBufferD3DDependencies& deps) {
    WaitUnlocked(self, deps);
    if (AllocatorSlot15(deps)) return LockResource(self, deps);
    return LockOnce(self, kLockReadOnly | kLockNoSysLock, deps);
}

std::uint8_t grcVertexBufferD3D::LockNoWait(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (AllocatorSlot15(deps)) return LockResource(self, deps);
    return LockOnce(self, DiscardFlag(self), deps);
}

bool grcVertexBufferD3D::Unlock(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (Read32(self, 0x1C)) {
        if (AllocatorSlot15(deps)) {
            LockBuffer(Buffer(self), static_cast<unsigned char*>(self) + 0x08, 0);
            Write8(self, 0x06, 1);
            // field_06 vale 1: las llamadas virtuales de bloqueo/desbloqueo del original no se alcanzan.
            const grcVertexBufferD3DLockScope scope = { deps.vtable00EB7F18, self, self, Read8(self, 0x06) };
            const std::uint32_t stride = Read8(Pointer(Read32(self, 0x10)), 0x04);
            const std::uint32_t size = stride * Read16(self, 0x04);
            deps.call00640D40(deps.context, &scope, Pointer(Read32(self, 0x18)), size);
        }
        if (Read32(self, 0x20)) {
            const std::uint32_t flags = Read32(self, 0x28);
            if (!(flags & kLockReadOnly)) {
                std::uint32_t data = 0;
                const std::uint32_t result = LockBuffer(Buffer(self), &data, flags);
                if (data && !result) {
                    const std::uint32_t size = Size(self);
                    deps.copy00D10D10(deps.context, Pointer(data), Pointer(Read32(self, 0x20)), size);
                    UnlockBuffer(Buffer(self));
                }
            }
        } else {
            UnlockBuffer(Buffer(self));
            Write8(self, 0x06, 0);
        }
    }
    Write32(self, 0x14, 0xFFFFFFFFu);
    Write8(self, 0x06, 0);
    return true;
}

bool grcVertexBufferD3D::Release(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (Read32(self, 0x1C) && !Read32(self, 0x24)) {
        SubtractStatistics(self, deps);
        QueueBuffer(self, deps);
        Write32(self, 0x1C, 0);
    }
    return true;
}

bool grcVertexBufferD3D::Restore(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x1C)) {
        Create(self, deps);
        Upload(self, deps);
    }
    return true;
}

void grcVertexBufferD3D::Upload(void* self, const grcVertexBufferD3DDependencies& deps) {
    if (!Read32(self, 0x1C) || !Read32(self, 0x20)) return;
    std::uint32_t data = 0;
    const std::uint32_t result = LockBuffer(Buffer(self), &data, 0);
    if (data && !result) {
        const std::uint32_t size = Size(self);
        deps.copy00D10D10(deps.context, Pointer(data), Pointer(Read32(self, 0x20)), size);
        UnlockBuffer(Buffer(self));
    }
}

void* grcVertexBufferD3D::ParentDeletingDestructor(void* self, std::uint32_t flags,
    const grcVertexBufferD3DDependencies& deps) {
    ParentDestructor(self, deps);
    if ((flags & 1) && self) Free(deps.threadSlots(deps.context), self);
    return self;
}

void grcVertexBufferD3D::ParentDestructor(void* self, const grcVertexBufferD3DDependencies& deps) {
    const std::uint32_t format = Read32(self, 0x10);
    Write32(self, 0x00, deps.vtable00EBB2D0);
    if (format) Free(deps.threadSlots(deps.context), Pointer(format));
    if (const std::uint32_t data = Read32(self, 0x18)) Free(deps.threadSlots(deps.context), Pointer(data));
    Write32(self, 0x00, deps.vtable00D52950);
}
} }
