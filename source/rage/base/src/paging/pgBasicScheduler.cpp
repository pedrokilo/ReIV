#include "pgBasicScheduler.h"

namespace reiv { namespace rage {
using namespace abi;

namespace {
constexpr std::size_t kBuffers = 0x28, kBufferSize = 0x604;
using Callback = std::uint32_t(__cdecl*)(std::uint32_t request, std::uint32_t buffer, std::uint32_t argument);

std::uint32_t Buffer(const void* self, std::uint32_t index) {
    return Address(self) + kBuffers + index * kBufferSize;
}
std::uint32_t Notify(const void* self, std::uint32_t callback, std::uint32_t request, std::uint32_t argument) {
    const std::uint32_t index = (Read32(Pointer(request), 8) >> 30) & 1;
    return reinterpret_cast<Callback>(callback)(request, Buffer(self, index), argument);
}
void ResetPriority(void* self, const pgBasicSchedulerDependencies& deps) {
    Write32(self, 8, Read32(deps.constant00EBDECC, 0));
}
}  // namespace

void* pgBasicScheduler::DeletingDestructor(void* self, std::uint32_t flags,
                                           const pgBasicSchedulerDependencies& deps) {
    const bool current = *deps.global018A860C == Address(self);
    Write32(self, 0, deps.vtable00EBA17C);
    if (current) *deps.global018A860C = 0;
    if (flags & 1) Free(deps.threadSlots(deps.context), self);
    return self;
}

std::uint32_t pgBasicScheduler::Slot1(void* self, void* request, float priority, std::uint32_t callback,
                                      std::uint32_t, std::uint32_t, std::uint32_t argument) {
    if (!(Read32(request, 8) & 0x30000000u) && *reinterpret_cast<const float*>(Address(self) + 8) > priority
        && Read32(request, 4) != 0xFFFFFFFFu) {
        Write32(self, 0x0C, Address(request));
        *reinterpret_cast<float*>(Address(self) + 8) = priority;
        Write32(self, 0x18, callback);
        Write32(self, 0x1C, argument);
    }
    const std::uint32_t flags = Read32(request, 8);
    if ((flags & 0x30000000u) != 0x20000000u || !callback) return flags;
    return Notify(self, callback, Address(request), argument);
}

std::uint32_t pgBasicScheduler::Slot2(void* self, std::uint32_t request,
                                      const pgBasicSchedulerDependencies& deps) {
    const std::uint32_t pending = Read32(self, 0x0C);
    if (pending != request) return pending;
    Write32(self, 0x0C, 0);
    ResetPriority(self, deps);
    Write32(self, 0x18, 0);
    return 0;
}

std::uint32_t pgBasicScheduler::Slot3(void* self) {
    Write32(self, 0xC34, 0);
    if (Read32(self, 0x14)) {
        Write32(self, 0x10, Read32(self, 4));
        Write32(self, 0x24, Read32(self, 0x20));
    }
    Write32(self, 4, 0);
    return 0;
}

std::uint32_t pgBasicScheduler::Slot4(void* self, void* request, const pgBasicSchedulerDependencies& deps) {
    void* const first = Pointer(Buffer(self, Read32(self, 0xC30)));
    Write16(first, 2, 0);
    Write16(first, 0, 0);
    Write32(request, 8, (Read32(request, 8) & 0xBFFFFFFFu) | (Read32(self, 0xC30) << 30));
    const std::uint32_t handle = deps.issue005C9930(request, Pointer(Buffer(self, Read32(self, 0xC30))));
    Write32(self, 0xC30, Read32(self, 0xC30) ^ 1);
    Write32(self, 0xC34, handle);
    return (handle & 0xFFFFFF00u) | (handle ? 1u : 0u);  // el original devuelve bool en AL
}

std::uint32_t pgBasicScheduler::Slot5(void* self, const pgBasicSchedulerDependencies& deps) {
    std::uint32_t result = Read32(self, 0x10);
    if (result) {
        result = Notify(self, Read32(self, 0x14), result, Read32(self, 0x24));
        Write32(self, 0x10, 0);
    }
    if (!Read32(self, 4)) {
        result = Read32(self, 0x0C);
        if (result) {
            const std::uint32_t request = result;
            const std::uint32_t argument = Read32(self, 0x1C), callback = Read32(self, 0x18);
            Write32(self, 0x20, argument);
            Write32(self, 4, request);
            Write32(self, 0x14, callback);
            result = reinterpret_cast<std::uint32_t(__fastcall*)(void*, void*, std::uint32_t)>(
                Slot(self, 4))(self, nullptr, request);  // ranura 4: emitir
            if (!(result & 0xFF)) {
                Write32(self, 4, 0);
            } else {
                result = Read32(self, 4);
                if (result) {
                    void* const active = Pointer(result);
                    Write32(active, 8, (Read32(active, 8) & 0xDFFFFFFFu) | 0x10000000u);
                }
            }
        }
    }
    Write32(self, 0x0C, 0);
    ResetPriority(self, deps);
    return result;
}

std::uint32_t pgBasicScheduler::Slot6(void* self) {
    const std::uint32_t handle = Read32(self, 0xC34), active = Read32(self, 4);
    if (handle) {
        Write32(Pointer(handle), 0x604, 0);
        Write32(self, 0xC34, 0);
        Write32(Pointer(active), 8, Read32(Pointer(active), 8) & 0xCFFFFFFFu);
        Write32(self, 4, 0);
        Write32(self, 0x10, 0);
    }
    return active;
}

std::uint32_t pgBasicScheduler::Slot7(const void* self) {
    return Read32(self, 4) || Read32(self, 0xC34) || Read32(self, 0x0C) ? 1u : 0u;
}

void pgBasicScheduler::Slot8(void* self, std::uint32_t request) {
    if (Read32(self, 0x0C) == request) Write32(self, 0x0C, 0);
    if (Read32(self, 0x10) == request) Write32(self, 0x10, 0);
    if (Read32(self, 4) == request) Write32(self, 4, 0);
}
} }
